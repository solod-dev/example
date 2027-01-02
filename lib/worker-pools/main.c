// A worker pool processes jobs across a fixed number of threads,
// using a typed buffered channel from the sync package.

#include <stdatomic.h>

#include "so/fmt/fmt.h"
#include "so/sync/sync.h"

// Declare a typed, fixed-capacity buffered channel of so_int.
sync_define_chan(int_chan, so_int);

// All workers use a shared atomic counter.
typedef struct {
    int_chan jobs;
    _Atomic so_int total;
} pool;

// A worker processes values coming from the channel.
static void worker(void* arg) {
    pool* p = (pool*)arg;
    so_int job = 0;
    // sync_chan_recv blocks until a value is available, or returns false
    // once the channel is closed and all buffered values are drained.
    while (sync_chan_recv(&p->jobs, &job)) {
        atomic_fetch_add(&p->total, job);
    }
}

int main(void) {
    enum { n_workers = 4,
           q_len = 8 };
    // Create a stack-backed channel. It doesn't allocate on the heap,
    // but still needs sync_chan_free to release the internal resources.
    pool p = {.jobs = sync_stack_chan(int_chan, n_workers + q_len)};

    // Start the worker threads.
    sync_thread workers[n_workers];
    for (so_int i = 0; i < n_workers; i++) {
        workers[i] = sync_thread_start(worker, &p);
    }

    // Send 100 jobs to the pool, then close the channel to signal no more work.
    for (so_int i = 0; i < 100; i++) {
        sync_chan_send(&p.jobs, i);
    }
    sync_chan_close(&p.jobs);

    // Wait for all workers to finish and release channel resources.
    for (so_int i = 0; i < n_workers; i++) {
        sync_thread_join(workers[i]);
    }
    sync_chan_free(&p.jobs);

    fmt_printf("total = %d\n", atomic_load(&p.total));
}
