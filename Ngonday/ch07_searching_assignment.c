#include "ch07_searching.h"

/* VI: Thu hẹp khoảng tìm kiếm.
 * EN: Narrow the search interval.
 */
bool narrow_search_range(int comparison, int mid, int *lo, int *hi) {
    // TODO
    (void)comparison;
    (void)mid;
    (void)lo;
    (void)hi;
    return false;
}

/* VI: Tìm đoạn lớp theo mã học phần.
 * EN: Find the range of classes for a course ID.
 */
bool team09(const Catalog *catalog, Id course, size_t *first, size_t *past_end) {
    // TODO
    (void)catalog;
    (void)course;
    (void)first;
    (void)past_end;
    return false;
}

/* Tìm trong đoạn ứng viên của pha nhảy. */
bool team10(const Catalog *catalog, const Key *key, size_t first, size_t past_end, size_t jump_comparisons, Search *result) {
    // TODO
    (void)catalog;
    (void)key;
    (void)first;
    (void)past_end;
    (void)jump_comparisons;
    (void)result;
    return false;
}

/* VI: Tìm lớp và đưa kết quả lên đầu.
 * EN: Find a class and move the result to the front.
 */
bool team11(Catalog *catalog, const Key *key, Search *result) {
    // TODO
    (void)catalog;
    (void)key;
    (void)result;
    return false;
}

/* Tìm và đổi chỗ với phần tử trước, tích lũy số lần đổi. */
bool team12(Catalog *catalog, const Key *key, Search *result, size_t *swaps) {
    // TODO
    (void)catalog;
    (void)key;
    (void)result;
    (void)swaps;
    return false;
}

