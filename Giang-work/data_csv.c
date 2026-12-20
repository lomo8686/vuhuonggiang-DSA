#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dsa.h"

/* VI: Mở tệp CSV và đọc dòng tiêu đề.
 * EN: Open a CSV file and read its header.
 */
static FILE *open_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    require(file != NULL, filename);
    char header[256];
    require(fgets(header, sizeof header, file) != NULL, "Thiếu dòng tiêu đề CSV");
    return file;
}

/* VI: Đọc danh sách lớp từ tệp CSV.
 * EN: Load the class catalog from a CSV file.
 */
Catalog load_catalog(const char *filename) {
    Catalog catalog = {0};
    FILE *file = open_csv(filename);
    char line[256];
    while (fgets(line, sizeof line, file)) {
        Record record = {0};
        require(sscanf(line, "%31[^,],%31[^,],%31[^,],%31[^,],%d,%u", record.alias.text,
                       record.key.course.text, record.key.number.text, record.key.semester.text,
                       &record.key.year, &record.capacity) == 6,
                "Dòng dữ liệu lớp trong tệp CSV không hợp lệ");
        require(record.capacity > 0 && record.capacity <= LIMIT, "Sức chứa không hợp lệ");
        append_record(&catalog, record);
    }
    require(!ferror(file), "Lỗi đọc tệp CSV chứa danh sách lớp");
    fclose(file);
    return catalog;
}

/* VI: Đọc danh sách mã học phần.
 * EN: Load the list of course IDs.
 */
IdList load_courses(void) {
    IdList courses = {0};
    FILE *file = open_csv("data/courses.csv");
    char line[256], id[ID_SIZE];
    while (fgets(line, sizeof line, file)) {
        require(sscanf(line, "%31[^\r\n]", id) == 1, "Dòng dữ liệu học phần trong tệp CSV không hợp lệ");
        push_id(&courses, make_id(id));
    }
    require(!ferror(file), "Lỗi đọc tệp CSV chứa danh sách học phần");
    fclose(file);
    return courses;
}

/* VI: Đọc đăng ký và hàng chờ của lớp.
 * EN: Load a class's enrollments and waiting queue.
 */
Section load_section(const char *alias) {
    Section section = {0};
    stInit(&section.history);
    char row[256], id[ID_SIZE], section_alias[ID_SIZE];
    FILE *file = open_csv("data/enrollments.csv");
    while (fgets(row, sizeof row, file)) {
        require(sscanf(row, "%31[^,],%31[^\r\n]", id, section_alias) == 2, "Dòng dữ liệu đăng ký trong tệp CSV không hợp lệ");
        if (!strcmp(alias, section_alias)) {
            push_id(&section.members, make_id(id));
        }
    }
    require(!ferror(file), "Lỗi đọc tệp CSV chứa danh sách đăng ký");
    fclose(file);

    IdList waiting = {0};
    file = open_csv("data/waitlist.csv");
    while (fgets(row, sizeof row, file)) {
        unsigned position;
        require(sscanf(row, "%31[^,],%u,%31[^\r\n]", section_alias, &position, id) == 3,
                "Dòng dữ liệu hàng chờ trong tệp CSV không hợp lệ");
        if (strcmp(alias, section_alias)) {
            continue;
        }
        require(position == waiting.count + 1, "Thứ tự hàng chờ trong tệp CSV không hợp lệ");
        push_id(&waiting, make_id(id));
    }
    require(!ferror(file), "Lỗi đọc tệp CSV chứa hàng chờ");
    fclose(file);
    for (size_t i = waiting.count; i > 0; --i) {
        qRestoreFront(&section.waiting, waiting.items[i - 1]);
    }
    return section;
}

