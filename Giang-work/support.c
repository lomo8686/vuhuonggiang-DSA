#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dsa.h"

/* VI: Dừng chương trình với thông báo nếu điều kiện sai.
 * EN: Stop the program with a message if the condition is false.
 */
void require(bool condition, const char *message) {
    if (condition) {
        return;
    }
    fprintf(stderr, "Lỗi: %s\n", message);
    exit(EXIT_FAILURE);
}

/* VI: Tạo mã từ chuỗi hợp lệ.
 * EN: Create an ID from a valid string.
 */
Id make_id(const char *text) {
    Id id = {{0}};
    require(*text && strlen(text) < sizeof id.text, "Mã không hợp lệ");
    strcpy(id.text, text);
    return id;
}

/* VI: Tạo khóa lớp từ thông tin học phần.
 * EN: Create a class key from course details.
 */
Key make_key(const char *course, const char *number, const char *semester, int year) {
    return (Key){make_id(course), make_id(number), make_id(semester), year};
}

/* VI: Kiểm tra hai mã có giống nhau không.
 * EN: Check whether two IDs are equal.
 */
bool same_id(Id a, Id b) {
    return strcmp(a.text, b.text) == 0;
}

/* VI: Thêm mã vào danh sách.
 * EN: Append an ID to the list.
 */
void push_id(IdList *list, Id id) {
    require(list->count < LIMIT, "Danh sách mã đã đầy");
    list->items[list->count++] = id;
}

/* VI: Tìm vị trí của mã trong danh sách.
 * EN: Find the position of an ID in the list.
 */
size_t find_id(const IdList *list, Id id) {
    for (size_t i = 0; i < list->count; ++i) {
        if (same_id(list->items[i], id)) {
            return i;
        }
    }
    return SIZE_MAX;
}

/* VI: Xóa và trả về mã tại vị trí cho trước.
 * EN: Remove and return the ID at the given position.
 */
Id remove_id_at(IdList *list, size_t index) {
    require(index < list->count, "Vị trí xóa không hợp lệ");
    Id id = list->items[index];
    --list->count;
    memmove(&list->items[index], &list->items[index + 1],
            (list->count - index) * sizeof *list->items);
    return id;
}

/* VI: So sánh hai khóa lớp.
 * EN: Compare two class keys.
 */
int compare_key(const Key *a, const Key *b) {
    int cmp = strcmp(a->course.text, b->course.text);
    if (cmp) {
        return cmp;
    }
    cmp = strcmp(a->number.text, b->number.text);
    if (cmp) {
        return cmp;
    }
    cmp = strcmp(a->semester.text, b->semester.text);
    if (cmp) {
        return cmp;
    }
    return (a->year > b->year) - (a->year < b->year);
}

/* VI: Đảm bảo danh sách lớp có đủ dung lượng.
 * EN: Ensure the catalog has sufficient capacity.
 */
void reserve_catalog(Catalog *catalog, size_t needed) {
    if (catalog->capacity >= needed) {
        return;
    }
    require(needed <= SIZE_MAX / sizeof *catalog->items, "Mảng lớp quá lớn");
    size_t capacity = catalog->capacity ? catalog->capacity : 2;
    while (capacity < needed) {
        if (capacity > SIZE_MAX / 2 / sizeof *catalog->items) {
            capacity = needed;
            break;
        }
        capacity *= 2;
    }
    Record *items = realloc(catalog->items, capacity * sizeof *items);
    require(items != NULL, "Không cấp phát được mảng lớp");
    catalog->items = items;
    catalog->capacity = capacity;
}

/* VI: Thêm một lớp vào danh sách.
 * EN: Append a class record to the catalog.
 */
void append_record(Catalog *catalog, Record record) {
    reserve_catalog(catalog, catalog->count + 1);
    catalog->items[catalog->count++] = record;
}

/* VI: Tìm lớp theo nhãn.
 * EN: Find a class record by its alias.
 */
const Record *record_by_alias(const Catalog *catalog, const char *alias) {
    for (size_t i = 0; i < catalog->count; ++i) {
        if (!strcmp(catalog->items[i].alias.text, alias)) {
            return &catalog->items[i];
        }
    }
    require(false, "Không tìm thấy lớp mẫu");
    return NULL;
}

/* VI: Hiển thị danh sách mã.
 * EN: Display a list of IDs.
 */
void show_ids(const IdList *list) {
    putchar('[');
    for (size_t i = 0; i < list->count; ++i) {
        if (i) {
            printf(", ");
        }
        printf("%s", list->items[i].text);
    }
    putchar(']');
}

/* VI: Hiển thị hàng chờ và trạng thái của nó.
 * EN: Display the waiting queue and its state.
 */
void show_queue(const QUEUE *queue) {
    printf("cho=[");
    for (const QUEUE_ELEM *node = queue->head; node; node = node->next) {
        if (node != queue->head) {
            printf(", ");
        }
        printf("%s", node->data.text);
    }
    printf("] dau=%s duoi=%s so_luong=%zu\n", queue->head ? queue->head->data.text : "-",
           queue->tail ? queue->tail->data.text : "-", queue->count);
}

/* VI: Hiển thị các lớp trong danh sách.
 * EN: Display the classes in the catalog.
 */
void show_catalog(const Catalog *catalog) {
    for (size_t i = 0; i < catalog->count; ++i) {
        const Record *record = &catalog->items[i];
        printf("%s(%s/%s/%s/%d) ", record->alias.text, record->key.course.text,
               record->key.number.text, record->key.semester.text, record->key.year);
    }
    putchar('\n');
}

/* VI: Hiển thị đăng ký, stack và hàng chờ của lớp.
 * EN: Display a class's enrollments, stack and waiting queue.
 */
void show_section(const Section *section) {
    printf("dang_ky=");
    show_ids(&section->members);
    printf(" stack=%d ", section->history.top + 1);
    show_queue(&section->waiting);
}
