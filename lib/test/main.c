// The testing package provides a small test harness with checks,
// leak detection, panic testing, and a test runner.

#include "so/strings/strings.h"
#include "so/testing/testing.h"

// We'll be testing this simple implementation of an integer minimum.
static so_int int_min(so_int a, so_int b) {
    return a < b ? a : b;
}

// A test is a static function taking a testing_t pointer.
static void test_int_min_basic(testing_t* t) {
    so_int ans = int_min(2, -2);
    // testing_want_equal reports a failure and keeps running.
    // It works on integers, bools, so_string, and so_error*.
    testing_want_equal(t, ans, -2);

    // Checks return true if they passed, so return early to stop on failure.
    if (!testing_want_true(t, int_min(1, 2) == 1)) return;
}

// Writing tests can be repetitive, so it's idiomatic to use
// a table-driven style: list inputs and expected outputs in a table
// and loop over them.
static void test_int_min_table(testing_t* t) {
    static const struct {
        so_int a, b;
        so_int want;
    } tests[] = {
        {0, 1, 0},
        {1, 0, 0},
        {2, -2, -2},
        {0, -1, -1},
        {-1, 0, -1},
    };

    for (so_int i = 0; i < so_countof(tests); i++) {
        // testing_row records the row index so failures report "row i: ...".
        testing_row(t, i);
        testing_want_equal(t, int_min(tests[i].a, tests[i].b), tests[i].want);
    }
}

// testing_allocator returns a leak-tracking allocator. If any allocation
// is not freed before the test returns, the runner fails the test.
static void test_alloc(testing_t* t) {
    mem_allocator* a = testing_allocator(t);
    so_string s = strings_clone(a, so_str("hello"));
    testing_want_equal(t, s, so_str("hello"));
    mem_delete_string(a, s);  // comment out to fail the test
}

// testing_want_panic verifies that an expression triggers a panic.
static void test_panic(testing_t* t) {
    so_string s = so_str("hi");
    testing_want_panic(t, so_at(s, 5));
}

// Register tests in a suite and pass the suites to testing_main.
static const testing_test tests[] = {
    {"int_min_basic", test_int_min_basic},
    {"int_min_table", test_int_min_table},
    {"alloc", test_alloc},
    {"panic", test_panic},
};

int main(int argc, char** argv) {
    const testing_suite suites[] = {
        {"app", tests, so_countof(tests)},
    };
    // Pass -v to print each test, or a prefix like "app.int_min" to filter.
    return testing_main(argc, argv, suites, so_countof(suites));
}
