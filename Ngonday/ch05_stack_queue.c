#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ch05_stack_queue.h"

/* VI: Tạo một nút hàng chờ.
 * EN: Create a queue node.
 */
QUEUE_ELEM *qCreateElem(Id id) {
    QUEUE_ELEM *node = malloc(sizeof *node);
    require(node != NULL, "Không cấp phát được nút hàng chờ");
    *node = (QUEUE_ELEM){id, NULL};
    return node;
}

/* VI: Đưa một mã sinh viên về đầu hàng chờ.
 * EN: Restore a student ID to the front of the queue.
 */
void qRestoreFront(QUEUE *queue, Id id) {
    QUEUE_ELEM *node = qCreateElem(id);
    node->next = queue->head;
    queue->head = node;
    if (queue->tail == NULL) {
        queue->tail = node;
    }
    ++queue->count;
}

/* VI: Kiểm tra hàng chờ có rỗng không.
 * EN: Check whether the queue is empty.
 */
int qIsEmpty(const QUEUE *s) {
    return s->head == NULL;
}

/* VI: Lấy dữ liệu ở đầu hàng chờ.
 * EN: Get the data at the front of the queue.
 */
QUEUE_DATA qHead(const QUEUE *s) {
    require(!qIsEmpty(s), "Hàng chờ rỗng");
    return s->head->data;
}

/* VI: Xóa phần tử đầu hàng chờ.
 * EN: Remove the front queue element.
 */
void qDequeue(QUEUE *s) {
    /* CH05 S33, with the extra count field maintained. */
    if (qIsEmpty(s)) {
        return;
    }
    QUEUE_ELEM *p = s->head;
    s->head = p->next;
    free(p);
    if (s->head == NULL) {
        s->tail = NULL;
    }
    --s->count;
}

/* VI: Lấy và xóa phần tử đầu hàng chờ.
 * EN: Take and remove the front queue element.
 */
Id qTake(QUEUE *s) {
    Id data = qHead(s);
    qDequeue(s);
    return data;
}

/* VI: Giải phóng các nút hàng chờ.
 * EN: Free the queue nodes.
 */
void qDestroy(QUEUE *s) {
    while (!qIsEmpty(s)) {
        qDequeue(s);
    }
}

/* VI: Khởi tạo stack rỗng.
 * EN: Initialize an empty stack.
 */
void stInit(STACK *pS) {
    pS->top = -1;
}

/* VI: Kiểm tra stack có rỗng không.
 * EN: Check whether the stack is empty.
 */
int stIsEmpty(const STACK *pS) {
    return pS->top == -1;
}

/* VI: Thêm một thay đổi vào stack.
 * EN: Push a change onto the stack.
 */
void stPush(STACK *pS, STACK_DATA data) {
    require(pS->top < LIMIT - 1, "Ngăn xếp đã đầy");
    pS->top++;
    pS->elements[pS->top] = data;
}

/* VI: Lấy thay đổi ở đỉnh stack.
 * EN: Get the change at the top of the stack.
 */
STACK_DATA stTop(const STACK *pS) {
    require(!stIsEmpty(pS), "Ngăn xếp rỗng");
    return pS->elements[pS->top];
}

/* VI: Xóa thay đổi ở đỉnh stack.
 * EN: Remove the change at the top of the stack.
 */
void stPop(STACK *pS) {
    if (stIsEmpty(pS)) {
        return;
    }
    pS->top--;
}

