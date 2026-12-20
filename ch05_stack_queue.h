#ifndef AC2050_CH05_STACK_QUEUE_H
#define AC2050_CH05_STACK_QUEUE_H

#include "dsa_common.h"

/* CH05 S30-S36: QUEUE_DATA is adapted from int to student ID. */
typedef Id QUEUE_DATA;
typedef struct _QUEUE_ELEM QUEUE_ELEM;
struct _QUEUE_ELEM {
    QUEUE_DATA data;
    QUEUE_ELEM *next;
};
typedef struct {
    QUEUE_ELEM *head;
    QUEUE_ELEM *tail;
    size_t count;
} QUEUE;
typedef struct {
    Id removed, promoted;
    bool had_waiter;
} Change;
/* CH05 S06-S11: elements and top have the same roles as on the slides. */
typedef Change STACK_DATA;
typedef struct {
    STACK_DATA elements[LIMIT];
    int top;
} STACK;
typedef struct {
    IdList members;
    QUEUE waiting;
    STACK history;
} Section;

QUEUE_ELEM *qCreateElem(Id id);
void qRestoreFront(QUEUE *queue, Id id);
int qIsEmpty(const QUEUE *s);
QUEUE_DATA qHead(const QUEUE *s);
void qDequeue(QUEUE *s);
Id qTake(QUEUE *queue);
void qDestroy(QUEUE *queue);
void stInit(STACK *pS);
int stIsEmpty(const STACK *pS);
void stPush(STACK *pS, STACK_DATA data);
STACK_DATA stTop(const STACK *pS);
void stPop(STACK *pS);
Section load_section(const char *alias);
void show_queue(const QUEUE *queue);
void show_section(const Section *section);
bool append_queue_node(QUEUE *s, QUEUE_ELEM *p);
bool team02(QUEUE *queue, Id id, bool *removed);
bool team03(QUEUE *first, QUEUE *second);
bool team04(Section *section, Id student, bool *removed, Change *change);
bool team05(Section *section, Change change);
bool team06(QUEUE *queue, Id id, bool *added, size_t *position);

#endif
