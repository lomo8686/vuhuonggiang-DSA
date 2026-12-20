#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ch07_searching.h"

/* VI: Tìm tuần tự một lớp theo khóa và đếm so sánh.
 * EN: Find a class sequentially by key and count comparisons.
 */
Search searchSequential(const Catalog *catalog, const Key *key) {
    /* CH07 S05: t is the index of the element being inspected. */
    const Record *a = catalog->items;
    size_t n = catalog->count;
    Search result = {SIZE_MAX, 0};
    for (size_t t = 0; t < n; ++t) {
        ++result.comparisons;
        if (!compare_key(&a[t].key, key)) {
            result.index = t;
            break;
        }
    }
    return result;
}

