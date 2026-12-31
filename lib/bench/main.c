// The testing/benchmark header provides a benchmark runner that
// measures time, throughput (MB/s), and allocations (B/op, allocs/op).

#include "so/strings/strings.h"
#include "so/testing/benchmark.h"

// We'll benchmark this simple implementation of an integer minimum.
static so_int int_min(so_int a, so_int b) {
    return a < b ? a : b;
}

// A volatile sink prevents the compiler from eliminating measured work.
static volatile so_int sink;

// A benchmark is a static function taking a testing_b pointer.
static void bench_int_min(testing_b* b) {
    // Setup before the loop is not measured.
    so_int x = 1;
    so_int y = 2;

    // testing_b_loop scales the iteration count automatically so the
    // loop runs for about a second.
    while (testing_b_loop(b)) {
        // testing_keep hides constant inputs from the optimizer
        // so the call isn't folded out of the loop.
        testing_keep(&x);
        testing_keep(&y);
        sink = int_min(x, y);
    }
}

// Use testing_b_allocator to report allocations (B/op and allocs/op)
// and testing_b_set_bytes to report throughput (MB/s).
static void bench_clone(testing_b* b) {
    mem_allocator* a = testing_b_allocator(b);
    so_string str = strings_repeat(&mem_system, so_str("a"), 1024);
    testing_b_set_bytes(b, str.len);

    // Only the code inside the benchmarking loop is measured.
    while (testing_b_loop(b)) {
        so_string copy = strings_clone(a, str);
        testing_keep(&copy);
        mem_delete_string(a, copy);
    }

    // Cleanup after the loop is not measured.
    mem_delete_string(&mem_system, str);
}

// Register benchmarks in a suite and pass the suites to testing_bench_main.
static const testing_benchmark benchmarks[] = {
    {"int_min", bench_int_min},
    {"clone", bench_clone},
};

int main(int argc, char** argv) {
    const testing_bench_suite suites[] = {
        {"app", benchmarks, so_countof(benchmarks)},
    };
    // Pass "-n N" for a fixed iteration count, or a prefix like "app.int_min" to filter.
    return testing_bench_main(argc, argv, suites, so_countof(suites));
}
