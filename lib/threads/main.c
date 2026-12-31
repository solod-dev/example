// The sync package provides OS threads for concurrent execution.

#include "so/fmt/fmt.h"
#include "so/sync/sync.h"

// Pass inputs and collect results through an argument struct.
// Each thread gets its own element, so no synchronization is needed.
typedef struct {
    so_int id;
    so_int in;
    so_int out;
} job;

static void worker(void* arg) {
    job* j = (job*)arg;
    j->out = j->in * 2;
}

int main(void) {
    // Launch 3 threads concurrently. The jobs array lives until after
    // all threads have been joined, so each pointer stays valid.
    enum { n_jobs = 3 };
    job jobs[n_jobs] = {
        {.id = 1, .in = 10},
        {.id = 2, .in = 21},
        {.id = 3, .in = 32},
    };

    sync_thread threads[n_jobs];
    for (so_int i = 0; i < n_jobs; i++) {
        threads[i] = sync_thread_start(worker, &jobs[i]);
    }

    // Every started thread must be joined (or detached) exactly once.
    // sync_thread_join blocks until the thread finishes, then releases its resources.
    for (so_int i = 0; i < n_jobs; i++) {
        sync_thread_join(threads[i]);
        fmt_printf("job %d: %d -> %d\n", fmt_int(jobs[i].id),
                   fmt_int(jobs[i].in), fmt_int(jobs[i].out));
    }
}
