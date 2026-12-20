#ifndef AC2050_CH07_SEARCHING_H
#define AC2050_CH07_SEARCHING_H

#include "dsa_common.h"

typedef struct {
    size_t index, comparisons;
} Search;

Search searchSequential(const Catalog *catalog, const Key *key);
bool narrow_search_range(int comparison, int mid, int *lo, int *hi);
bool team09(const Catalog *catalog, Id course, size_t *first, size_t *past_end);
bool team10(const Catalog *catalog, const Key *key, size_t first, size_t past_end, size_t jump_comparisons, Search *result);
bool team11(Catalog *catalog, const Key *key, Search *result);
bool team12(Catalog *catalog, const Key *key, Search *result, size_t *swaps);

#endif
