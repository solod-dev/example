// The rand package provides functions
// for generating random numbers.

#include "so/fmt/fmt.h"
#include "so/rand/rand.h"

int main(void) {
    // Get the global per-thread generator.
    rand_rand* r = rand_global();

    // Generate some random integers n, 0 <= n < 100.
    so_int n1 = rand_rand_intn(r, 100);
    so_int n2 = rand_rand_intn(r, 100);
    fmt_printf("random ints = %v %v\n", fmt_int(n1), fmt_int(n2));

    // Generate a floating-point f, 0.0 <= f < 1.0.
    double f = rand_rand_float64(r);
    fmt_printf("random float = %v\n", fmt_float(f));

    // You can generate random floats in other ranges, like 5.0 <= f < 10.0.
    double f1 = rand_rand_float64(r) * 5 + 5;
    double f2 = rand_rand_float64(r) * 5 + 5;
    fmt_printf("random floats = %v %v\n", fmt_float(f1), fmt_float(f2));

    // If you want a fixed seed, create a new rand_source and pass
    // it into the rand_new constructor. rand_new_pcg creates a new
    // permuted congruential generator (PCG) source that requires
    // a seed of two uint64 numbers.
    rand_pcg pcg = rand_new_pcg(42, 0);
    rand_rand rs = rand_new(rand_pcg_as_source(&pcg));
    n1 = rand_rand_intn(&rs, 100);
    n2 = rand_rand_intn(&rs, 100);
    fmt_printf("random ints (seed 42) = %v %v\n", fmt_int(n1), fmt_int(n2));
}
