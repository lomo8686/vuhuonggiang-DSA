#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "dsa.h"

/* VI: Hiển thị trạng thái chưa hoàn thành khi cần.
 * EN: Display the unfinished status when needed.
 */
static bool show_status(bool ready) {
    if (!ready) {
        puts("CHUA LAM — Chưa cài đặt hàm này.");
    }
    return ready;
}

/* VI: Thử thêm một người vào hàng chờ.
 * EN: Try to add a person to the waiting queue.
 */
static bool try_append_waiter(QUEUE *queue, Id id) {
    QUEUE_ELEM *node = qCreateElem(id);
    if (append_queue_node(queue, node)) {
        return true;
    }
    free(node);
    return false;
}

/* VI: So sánh thứ tự hai lớp theo khóa.
 * EN: Compare the order of two classes by key.
 */
static bool before_by_key(Record a, Record b, bool *before) {
    *before = compare_key(&a.key, &b.key) < 0;
    return true;
}

/* VI: Sắp xếp danh sách lớp và đếm số lần dịch.
 * EN: Sort the catalog and count shifts.
 */
static bool sort_insertion(Catalog *catalog, bool (*before)(Record, Record, bool *), size_t *shifts) {
    /* CH06 S13: the temporary record t is inserted at j inside a[0..i]. */
    Record *a = catalog->items;
    size_t n = catalog->count;
    *shifts = 0;
    for (size_t i = 1; i < n; ++i) {
        Record t = a[i];
        size_t j = i;
        while (j > 0) {
            bool precedes = false;
            if (!before(t, a[j - 1], &precedes)) {
                return false;
            }
            if (!precedes) {
                break;
            }
            size_t old = j;
            if (!shift_element_right(a, &j)) {
                return false;
            }
            require(j == old - 1, "Vị trí trống phải lùi một ô");
            ++*shifts;
        }
        a[j] = t;
    }
    return true;
}

/* VI: Tìm nhị phân một lớp theo khóa.
 * EN: Find a class by key using binary search.
 */
static bool binary_search(const Catalog *catalog, const Key *key, Search *result) {
    *result = (Search){SIZE_MAX, 0};
    /* CH07 S21: use the closed interval [lo, hi], including both ends. */
    require(catalog->count <= INT_MAX, "Số lớp vượt giới hạn tìm kiếm");
    const Record *list = catalog->items;
    int lo = 0, hi = (int)catalog->count - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int cmp = compare_key(&list[mid].key, key);
        ++result->comparisons;
        if (!cmp) {
            result->index = (size_t)mid;
            return true;
        }
        int old_lo = lo, old_hi = hi;
        if (!narrow_search_range(cmp, mid, &lo, &hi)) {
            return false;
        }
        require(old_lo <= lo && lo <= old_hi + 1 && old_lo - 1 <= hi && hi <= old_hi &&
                    (lo > old_lo || hi < old_hi),
                "Phạm vi tìm kiếm nhị phân (binary search) phải thu hẹp");
    }
    return true;
}

/* VI: Hiển thị kết quả và số lần so sánh.
 * EN: Display the search result and comparison count.
 */
static void print_search(const char *label, Search result) {
    printf("%s ", label);
    if (result.index == SIZE_MAX) {
        printf("Không tìm thấy");
    } else {
        printf("vi_tri=%zu", result.index);
    }
    printf(" so_sanh=%zu\n", result.comparisons);
}

/* VI: Tạo một cây mẫu từ danh sách học phần.
 * EN: Create a sample tree from the course list.
 */
static BT_NODE *demo_tree(bool skewed) {
    const IdList courses = load_courses();
    require(courses.count == 3, "Cây mẫu cần đúng 3 mã học phần");
    const size_t orders[2][3] = {{1, 0, 2}, {0, 1, 2}};
    BT_NODE *root = NULL;
    for (size_t i = 0; i < 3; ++i) {
        bstInsertNode(&root, courses.items[orders[skewed][i]]);
    }
    return root;
}

/* VI: Minh họa nhận đăng ký và đưa vào hàng chờ.
 * EN: Demonstrate enrollment and waiting-list admission.
 */
static void common_registration(const Catalog *catalog) {
    const Id arriving = make_id("1000");
    const char *aliases[] = {"C", "B"};
    for (size_t i = 0; i < 2; ++i) {
        const Record *record = record_by_alias(catalog, aliases[i]);
        Section section = load_section(aliases[i]);
        printf("Lớp %s, sức chứa %u, mã sinh viên đến đăng ký %s\n", aliases[i], record->capacity, arriving.text);
        show_section(&section);
        if (section.members.count < record->capacity) {
            push_id(&section.members, arriving);
            puts("Đã nhận đăng ký");
        } else {
            puts("Đã đưa vào hàng chờ");
            show_status(try_append_waiter(&section.waiting, arriving));
        }
        show_section(&section);
        qDestroy(&section.waiting);
    }
}

/* VI: In các trạng thái mẫu đã xác định sẵn của lớp B.
 * EN: Print the fixed example states for class B.
 */
static void common_cancel_replay(void) {
    QUEUE_ELEM waiting = {.data = {"1000"}};
    const Section before = {
        .members = {.items = {{"10076"}, {"10204"}}, .count = 2},
        .waiting = {.head = &waiting, .tail = &waiting, .count = 1},
        .history = {.top = -1},
    };
    const Section after = {
        .members = {.items = {{"1000"}, {"10204"}}, .count = 2},
        .history = {.elements = {{{"10076"}, {"1000"}, true}}, .top = 0},
    };
    puts("Lớp B trước khi hủy đăng ký của sinh viên 10076");
    show_section(&before);
    puts("Lớp B sau khi hủy đăng ký và cấp chỗ cho sinh viên trong hàng chờ");
    show_section(&after);
    puts("Lớp B sau khi hoàn tác");
    show_section(&before);
}

/* VI: Chạy các tình huống phần chung.
 * EN: Run the common scenarios.
 */
static void common(void) {
    Catalog catalog = load_catalog("data/sections.csv");
    printf("Mảng lớp có %zu bản ghi, sức chứa hiện tại là %zu bản ghi\n", catalog.count, catalog.capacity);
    show_catalog(&catalog);
    common_registration(&catalog);
    common_cancel_replay();

    size_t shifts;
    puts("Sắp xếp chèn (insertion sort) theo khóa (key) của lớp");
    bool sorted = sort_insertion(&catalog, before_by_key, &shifts);
    if (show_status(sorted)) {
        show_catalog(&catalog);
        printf("Số lần dịch phần tử: %zu\n", shifts);
    } else {
        free(catalog.items);
        catalog = load_catalog("data/sections_search.csv");
        puts("Dùng mảng lớp đã sắp xếp để thử chức năng tìm kiếm");
    }
    const Key keys[] = {make_key("105", "1", "Fall", 2009), make_key("105", "1", "Fall", 2011)};
    for (size_t i = 0; i < 2; ++i) {
        Search binary;
        printf("Tìm khóa (key) %s/%s/%s/%d\n", keys[i].course.text, keys[i].number.text, keys[i].semester.text,
               keys[i].year);
        print_search("Tìm tuần tự (sequential search)", searchSequential(&catalog, &keys[i]));
        if (show_status(binary_search(&catalog, &keys[i], &binary))) {
            print_search("Tìm nhị phân (binary search)", binary);
        }
    }
    free(catalog.items);

    for (size_t i = 0; i < 2; ++i) {
        BT_NODE *root = demo_tree(i != 0);
        IdList ids = {0};
        printf("Duyệt trung thứ tự (inorder traversal) cây tìm kiếm nhị phân (binary search tree, BST) thứ %zu\n", i + 1);
        if (show_status(traverse_inorder(root, &ids))) {
            show_ids(&ids);
            putchar('\n');
        }
        btDeleteNode(&root);
    }
}

/* VI: Chạy tình huống trọng tâm về mảng và sắp xếp.
 * EN: Run the assigned array or sorting scenario.
 */
static void focus_array(unsigned team, bool edge) {
    Catalog catalog = load_catalog(team == 1 ? "data/sections_search.csv" : "data/sections.csv");
    size_t shifts;
    if (team == 1) {
        Record added = {make_id("Them"), make_key(edge ? "101" : "158", "3", "Fall", 2010), 2, 0};
        puts("Mảng trước khi chèn");
        show_catalog(&catalog);
        if (show_status(team01(&catalog, added, &shifts))) {
            show_catalog(&catalog);
            printf("Số lần dịch phần tử: %zu\n", shifts);
        }
    } else {
        require(catalog.count == 3, "Dữ liệu mẫu để sắp xếp lớp cần đúng 3 bản ghi");
        catalog.items[0].enrolled = 2;
        catalog.items[1].enrolled = 1;
        catalog.items[2].enrolled = edge ? 1 : 2;
        show_catalog(&catalog);
        for (size_t i = 0; i < catalog.count; ++i) {
            Record row = catalog.items[i];
            printf("%s dang_ky=%u cho_con=%u\\n", row.alias.text, row.enrolled,
                   row.capacity - row.enrolled);
        }
        if (team == 7) {
            if (show_status(team07(&catalog, 2, &shifts))) {
                show_catalog(&catalog);
                printf("Số lần dịch phần tử: %zu\\n", shifts);
            }
        } else {
            size_t first = edge ? 1 : 0;
            size_t selected = SIZE_MAX;
            printf("Đoạn chỉ số [%zu, %zu)\\n", first, catalog.count);
            if (show_status(team08(&catalog, first, catalog.count, &selected))) {
                show_catalog(&catalog);
                printf("vi_tri_truoc_doi=%zu\\n", selected);
            }
        }
    }
    free(catalog.items);
}

/* VI: Chạy tình huống trọng tâm về hàng chờ và stack.
 * EN: Run the assigned queue or stack scenario.
 */
static void focus_queue(unsigned team, bool edge) {
    Section a = load_section(edge && (team == 2 || team == 3 || team == 4) ? "B" : "A");
    Section b = load_section("B");
    if (team == 2) {
        if (edge) {
            qRestoreFront(&a.waiting, make_id("1000"));
        }
        show_queue(&a.waiting);
        bool removed = false;
        Id id = make_id(edge ? "1000" : "10204");
        printf("Xóa mã sinh viên %s\n", id.text);
        if (show_status(team02(&a.waiting, id, &removed))) {
            printf("Đã xóa (1 = có, 0 = không): %d\n", removed);
            show_queue(&a.waiting);
        }
    } else if (team == 3) {
        qRestoreFront(&b.waiting, make_id("1018"));
        puts("Đợt một và đợt hai của cùng một lớp");
        show_queue(&a.waiting);
        show_queue(&b.waiting);
        if (show_status(team03(&a.waiting, &b.waiting))) {
            show_queue(&a.waiting);
            show_queue(&b.waiting);
        }
    } else if (team == 4) {
        puts("Hủy đăng ký của sinh viên 10076");
        show_section(&a);
        bool removed = false;
        Change change = {0};
        if (show_status(team04(&a, make_id("10076"), &removed, &change))) {
            if (removed) {
                stPush(&a.history, change);
            }
            printf("da_huy=%d cap_cho=%s\\n", removed,
                   removed && change.had_waiter ? change.promoted.text : "-");
            show_section(&a);
        }
    } else if (team == 5) {
        qDestroy(&a.waiting);
        a.members = (IdList){.items = {{"1000"}, {"1018"}}, .count = 2};
        if (edge) {
            a.members.items[1] = make_id("10033");
        }
        a.history = (STACK){
            .elements = {{{"10076"}, {"1000"}, true}, {{"1018"}, {"10033"}, true}},
            .top = edge ? 1 : 0,
        };
        qRestoreFront(&a.waiting, make_id("10204"));
        if (!edge) {
            qRestoreFront(&a.waiting, make_id("10033"));
        }
        show_section(&a);
        size_t steps = (size_t)(a.history.top + 1);
        for (size_t i = 0; i < steps; ++i) {
            Change change = stTop(&a.history);
            stPop(&a.history);
            if (!show_status(team05(&a, change))) {
                break;
            }
            show_section(&a);
        }
    } else {
        const Id id = make_id("1000");
        QUEUE *target = edge ? &a.waiting : &b.waiting;
        printf("Chèn mã sinh viên %s vào hàng chờ lớp %s\n", id.text, edge ? "A" : "B");
        show_queue(target);
        bool added = false;
        size_t position = 0;
        if (show_status(team06(target, id, &added, &position))) {
            printf("vi_tri_trong_hang=%zu\\n", position);
            printf("Đã thêm (1 = có, 0 = không): %d\n", added);
            show_queue(&a.waiting);
            show_queue(&b.waiting);
        }
    }
    qDestroy(&a.waiting);
    qDestroy(&b.waiting);
}

/* VI: Chạy tình huống trọng tâm về tìm kiếm.
 * EN: Run the assigned searching scenario.
 */
static void focus_search(unsigned team, bool edge) {
    Catalog catalog = load_catalog("data/sections_search.csv");
    require(catalog.count == 10, "Dữ liệu tìm kiếm mẫu cần đúng 10 lớp");
    if (team == 9) {
        Id course = make_id(edge ? "201" : "200");
        size_t first = SIZE_MAX, end = SIZE_MAX;
        printf("Tìm đoạn chứa các lớp có mã học phần %s\n", course.text);
        if (show_status(team09(&catalog, course, &first, &end))) {
            if (first == SIZE_MAX) {
                puts("Không tìm thấy lớp có mã học phần này");
            } else {
                printf("Đoạn chỉ số [%zu, %zu)\n", first, end);
            }
        }
    } else if (team == 10) {
        Key key = edge ? catalog.items[9].key : catalog.items[4].key;
        printf("Khóa (key) %s/%s/%s/%d, bước nhảy 3\n", key.course.text, key.number.text,
               key.semester.text, key.year);
        print_search("Tìm tuần tự (sequential search)", searchSequential(&catalog, &key));
        Search result = {SIZE_MAX, 0};
        size_t first = 0, past_end = 0, jump_comparisons = 0;
        while (first < catalog.count) {
            past_end = catalog.count - first < 3 ? catalog.count : first + 3;
            ++jump_comparisons;
            if (compare_key(&catalog.items[past_end - 1].key, &key) >= 0) {
                break;
            }
            first = past_end;
        }
        printf("Đoạn ứng viên [%zu, %zu), số lần so sánh pha nhảy: %zu\\n",
               first, past_end, jump_comparisons);
        if (show_status(team10(&catalog, &key, first, past_end, jump_comparisons, &result))) {
            print_search("Tìm kiếm nhảy (jump search)", result);
        }
    } else {
        Key key = catalog.items[edge ? 0 : 4].key;
        size_t swaps = 0;
        print_search("Tìm tuần tự (sequential search) trên mảng gốc", searchSequential(&catalog, &key));
        for (size_t i = 0; i < 3; ++i) {
            Search result = {SIZE_MAX, 0};
            bool ready = team == 11 ? team11(&catalog, &key, &result)
                                    : team12(&catalog, &key, &result, &swaps);
            if (!show_status(ready)) {
                break;
            }
            print_search("Vị trí trước khi cập nhật", result);
            if (team == 12) {
                printf("tong_so_lan_doi=%zu\\n", swaps);
            }
            show_catalog(&catalog);
        }
    }
    free(catalog.items);
}

/* VI: Chạy tình huống trọng tâm về cây.
 * EN: Run the assigned tree scenario.
 */
static void focus_tree(unsigned team, bool edge) {
    BT_NODE *root = NULL;
    if (team == 13) {
        Catalog catalog = load_catalog("data/sections_search.csv");
        require(catalog.count == 10, "Dữ liệu đếm lớp mẫu cần đúng 10 lớp");
        Id courses[] = {catalog.items[0].key.course, catalog.items[edge ? 1 : 2].key.course};
        printf("Chèn mã học phần %s và %s\n", courses[0].text, courses[1].text);
        if (show_status(team13(&root, courses[0]) && team13(&root, courses[1]))) {
            show_tree_counts(root);
        }
        free(catalog.items);
    } else if (team == 14) {
        Id key = make_id(edge ? "138" : "137");
        for (size_t i = 0; i < 2; ++i) {
            root = demo_tree(i != 0);
            IdList trail = {0};
            bool found = false;
            printf("Cây tìm kiếm nhị phân (binary search tree, BST) thứ %zu, tìm mã %s\n", i + 1, key.text);
            if (show_status(team14(root, key, &trail, &found))) {
                show_ids(&trail);
                printf(" so_nut=%zu tim_thay=%d\n", trail.count, found);
            }
            btDeleteNode(&root);
        }
    } else {
        root = demo_tree(false);
        Id low = make_id(edge ? "106" : "105");
        Id high = make_id(edge ? "136" : "137");
        printf("Khoảng đóng [%s, %s]\n", low.text, high.text);
        IdList matches = {0};
        if (show_status(team15(root, low, high, &matches))) {
            show_ids(&matches);
            putchar('\n');
        }
    }
    btDeleteNode(&root);
}

/* VI: Chọn chế độ chạy theo tham số dòng lệnh.
 * EN: Select the run mode from command-line arguments.
 */
int main(int argc, char **argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (argc == 2 && !strcmp(argv[1], "common")) {
        common();
        return EXIT_SUCCESS;
    }
    if (argc == 4 && !strcmp(argv[1], "team")) {
        char *end = NULL;
        long team = strtol(argv[2], &end, 10);
        bool edge = !strcmp(argv[3], "edge");
        if (!*end && team >= 1 && team <= 15 && (edge || !strcmp(argv[3], "normal"))) {
            if (team == 1 || team == 7 || team == 8) {
                focus_array((unsigned)team, edge);
            } else if (team <= 6) {
                focus_queue((unsigned)team, edge);
            } else if (team <= 12) {
                focus_search((unsigned)team, edge);
            } else {
                focus_tree((unsigned)team, edge);
            }
            return EXIT_SUCCESS;
        }
    }
    fprintf(stderr, "Cách dùng: ac2050 common | ac2050 team SO_NHOM normal|edge\n");
    return EXIT_FAILURE;
}
