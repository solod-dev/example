// A wait groups allows to waits for a collection
// of concurrent tasks to finish.

#include <stdatomic.h>

#include "so/fmt/fmt.h"
#include "so/sync/sync.h"

// All workers use a shared atomic counter.
typedef struct {
    sync_wait_group wg;
    _Atomic so_int total;
} state;

// A worker increments the counter once, then finishes.
static void worker(void* arg) {
    state* st = (state*)arg;
    // Use C11 <stdatomic.h> for lock-free atomic updates.
    atomic_fetch_add(&st->total, 1);
    // Decrement the wait group counter when the task finishes.
    sync_wait_group_done(&st->wg);
}

int main(void) {
    // Set the number of tasks to wait for before launching threads.
    // A zero-initialized wait group is ready to use (no init or free needed).
    state st = {0};
    enum { n_workers = 4 };
    sync_wait_group_add(&st.wg, n_workers);

    for (so_int i = 0; i < n_workers; i++) {
        // Detach each thread since we synchronize through the wait group
        // rather than joining individual threads.
        sync_thread_detach(sync_thread_start(worker, &st));
    }

    // Block until all workers have called sync_wait_group_done.
    sync_wait_group_wait(&st.wg);
    fmt_printf("completed = %d\n", fmt_int(atomic_load(&st.total)));
}
