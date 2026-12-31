// A mutex protects shared state across multiple threads.

#include "so/fmt/fmt.h"
#include "so/sync/sync.h"

// All workers use a shared non-atomic counter
// protected by a mutex.
typedef struct {
    sync_mutex mu;
    so_int count;
} counter;

// A worker increments the counter 1000 times.
static void worker(void* arg) {
    counter* c = (counter*)arg;
    for (so_int i = 0; i < 1000; i++) {
        // Lock the mutex before accessing the shared counter,
        // and unlock it as soon as the update is done.
        sync_mutex_lock(&c->mu);
        c->count++;
        sync_mutex_unlock(&c->mu);
    }
}

int main(void) {
    counter c = {0};
    // Initialize the mutex before use; free it when done.
    sync_mutex_init(&c.mu);

    // Launch the worker threads and wait for them to finish.
    enum { n_workers = 4 };
    sync_thread threads[n_workers];
    for (so_int i = 0; i < n_workers; i++) {
        threads[i] = sync_thread_start(worker, &c);
    }
    for (so_int i = 0; i < n_workers; i++) {
        sync_thread_join(threads[i]);
    }

    sync_mutex_free(&c.mu);
    fmt_printf("count = %d\n", fmt_int(c.count));
}
