// The maps package provides typed, allocator-backed hash maps.

#include "so/fmt/fmt.h"
#include "so/maps/maps.h"
#include "so/mem/mem.h"

// Define a map[string]int type.
maps_define(str_int_map, so_string, so_int);

int main(void) {
    // Create a new map with a given initial capacity.
    // The second argument is an allocator.
    str_int_map m = maps_new(str_int_map, &mem_system, 8);
    so_string alice = so_str("alice"), bob = so_str("bob");
    so_string carol = so_str("carol"), dave = so_str("dave");

    // Add or update key-value pairs.
    maps_set(&m, alice, 25);
    maps_set(&m, bob, 30);
    maps_set(&m, carol, 28);

    // Retrieve a value by key (returns zero value if missing).
    so_int val = maps_get(&m, alice);
    fmt_printf("alice = %d\n", fmt_int(val));
    val = maps_get(&m, bob);
    fmt_printf("bob = %d\n", fmt_int(val));
    val = maps_get(&m, dave);
    fmt_printf("dave = %d\n", fmt_int(val));

    // Check whether a key exists.
    bool ok = maps_has(&m, alice);
    fmt_printf("has alice = %t\n", fmt_bool(ok));
    ok = maps_has(&m, dave);
    fmt_printf("has dave = %t\n", fmt_bool(ok));

    // Get the number of entries.
    so_int count = maps_len(&m);
    fmt_printf("len = %d\n", fmt_int(count));

    // Iterate over all key-value pairs.
    // Order is not guaranteed.
    fmt_printf("all entries:\n");
    maps_iter it = maps_range(&m);
    while (maps_iter_next(&it)) {
        so_string k = maps_iter_key(&m, &it);
        so_int v = maps_iter_val(&m, &it);
        fmt_printf("  %s = %d\n", fmt_str(k), fmt_int(v));
    }

    // Remove a key-value pair.
    maps_delete(&m, bob);
    fmt_printf("after delete bob:\n");
    fmt_printf("  has bob = %t\n", fmt_bool(maps_has(&m, bob)));
    fmt_printf("  len = %d\n", fmt_int(maps_len(&m)));

    // Remove all entries but keep allocated memory.
    maps_clear(&m);
    fmt_printf("after clear: len = %d\n", fmt_int(maps_len(&m)));

    // Release the allocated memory.
    maps_free(&m);
}
