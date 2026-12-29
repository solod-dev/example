// Sometimes you'd want to sort a collection by something
// other than its natural order. For example, sort strings
// by their length instead of alphabetically.

#include "so/cmp/cmp.h"
#include "so/fmt/fmt.h"
#include "so/slices/slices.h"

// Implement a comparison function for string lengths.
// It receives pointers to the slice elements.
static int len_cmp(const void* a, const void* b) {
    const so_string* sa = a;
    const so_string* sb = b;
    return cmp_compare(sa->len, sb->len);
}

// You can also sort values of user-defined types.
typedef struct {
    so_string name;
    so_int age;
} person;

so_define_slice(persons, person);

// age_cmp compares two people by age.
static int age_cmp(const void* a, const void* b) {
    const person* pa = a;
    const person* pb = b;
    return cmp_compare(pa->age, pb->age);
}

int main(void) {
    so_string fbuf[] = {so_str("peach"), so_str("banana"), so_str("kiwi")};
    so_strings fruits = so_make_slice(so_strings, fbuf);

    // Call the sorting function with our custom comparison
    // function to sort fruits by name length.
    slices_sort_func(fruits, len_cmp);
    fmt_printf("[%s %s %s]\n",
               fmt_str(so_at(fruits, 0)), fmt_str(so_at(fruits, 1)),
               fmt_str(so_at(fruits, 2)));

    person pbuf[] = {
        {.name = so_str("Jax"), .age = 37},
        {.name = so_str("TJ"), .age = 25},
        {.name = so_str("Alex"), .age = 72},
    };
    persons people = so_make_slice(persons, pbuf);

    // Sort people by age.
    slices_sort_func(people, age_cmp);
    fmt_printf("[{%s %d} {%s %d} {%s %d}]\n",
               fmt_str(so_at(people, 0).name), fmt_int(so_at(people, 0).age),
               fmt_str(so_at(people, 1).name), fmt_int(so_at(people, 1).age),
               fmt_str(so_at(people, 2).name), fmt_int(so_at(people, 2).age));
}
