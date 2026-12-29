// The mem package is responsible for manual memory management.
// It supports heap allocation for single values and slices,
// and custom allocators for more control.

#include "so/fmt/fmt.h"
#include "so/mem/mem.h"

typedef struct {
    so_int x, y;
} point;

so_define_slice(ints, so_int);
so_define_slice(points, point*);

int main(void) {
    // Allocate a single value on the heap.
    // Always pair mem_new with mem_delete to avoid leaks.
    // The first argument is an allocator.
    point* p = mem_new(&mem_system, point);
    p->x = 10;
    p->y = 20;
    fmt_printf("p = {%d %d}\n", fmt_int(p->x), fmt_int(p->y));
    mem_delete(&mem_system, p);

    // Allocate a slice with a given length and capacity.
    ints nums = mem_make_slice(&mem_system, ints, 4, 4);
    for (so_int i = 0; i < nums.len; i++) {
        so_at(nums, i) = (i + 1) * 10;
    }
    fmt_printf("nums = [%d %d %d %d]\n",
               fmt_int(so_at(nums, 0)), fmt_int(so_at(nums, 1)),
               fmt_int(so_at(nums, 2)), fmt_int(so_at(nums, 3)));
    mem_delete_slice(&mem_system, nums);

    // Arena uses a pre-allocated buffer for fast, linear allocation.
    // Individual deletes are not needed: mem_arena_reset reclaims
    // all memory at once. If the backing buffer is heap-allocated,
    // free it with mem_delete_slice when done.
    so_byte abuf[1024];
    so_bytes buf = so_make_slice(so_bytes, abuf);
    mem_arena arena = mem_new_arena(buf);
    mem_allocator a = mem_arena_as_allocator(&arena);

    // Allocate 10 points (16B x 10 = 160B) from the arena.
    point* pbuf[10];
    points pts = so_make_slice(points, pbuf);
    for (so_int i = 0; i < pts.len; i++) {
        point* pt = mem_new(&a, point);
        pt->x = i + 1;
        pt->y = (i + 1) * 2;
        so_at(pts, i) = pt;
    }
    fmt_printf("allocated %d points in arena\n", fmt_int(pts.len));
    fmt_printf("pts[0] = {%d %d}\n", fmt_int(so_at(pts, 0)->x), fmt_int(so_at(pts, 0)->y));
    fmt_printf("pts[9] = {%d %d}\n", fmt_int(so_at(pts, 9)->x), fmt_int(so_at(pts, 9)->y));

    // Reclaim all arena memory for reuse.
    mem_arena_reset(&arena);

    // If the buffer was heap-allocated, we'd need to free it here:
    // mem_delete_slice(&mem_system, buf);
}
