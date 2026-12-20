#ifndef AC2050_DSA_COMMON_H
#define AC2050_DSA_COMMON_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { ID_SIZE = 32, LIMIT = 32 };
typedef struct {
    char text[ID_SIZE];
} Id;
typedef struct {
    Id items[LIMIT];
    size_t count;
} IdList;
typedef struct {
    Id course, number, semester;
    int year;
} Key;
typedef struct {
    Id alias;
    Key key;
    unsigned capacity, enrolled;
} Record;
typedef struct {
    Record *items;
    size_t count, capacity;
} Catalog;

void require(bool condition, const char *message);
Id make_id(const char *text);
Key make_key(const char *course, const char *number, const char *semester, int year);
bool same_id(Id a, Id b);
void push_id(IdList *list, Id id);
size_t find_id(const IdList *list, Id id);
Id remove_id_at(IdList *list, size_t index);
int compare_key(const Key *a, const Key *b);
void reserve_catalog(Catalog *catalog, size_t needed);
void append_record(Catalog *catalog, Record record);
Catalog load_catalog(const char *filename);
IdList load_courses(void);
const Record *record_by_alias(const Catalog *catalog, const char *alias);
void show_ids(const IdList *list);
void show_catalog(const Catalog *catalog);

#endif
