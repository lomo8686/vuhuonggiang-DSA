#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ch08_trees.h"

/* VI: Tạo một nút cây cho mã học phần.
 * EN: Create a tree node for a course ID.
 */
BT_NODE *btCreateNode(Id id) {
    BT_NODE *node = malloc(sizeof *node);
    require(node != NULL, "Không cấp phát được nút cây");
    *node = (BT_NODE){id, 1, NULL, NULL};
    return node;
}

/* VI: Thêm mã học phần vào cây tìm kiếm nhị phân.
 * EN: Insert a course ID into the binary search tree.
 */
void bstInsertNode(BT_NODE **n, Id x) {
    /* CH08 S37: the numeric comparisons become comparisons of course IDs. */
    if (*n == NULL) {
        *n = btCreateNode(x);
    } else {
        int cmp = strcmp(x.text, (*n)->data.text);
        if (cmp < 0) {
            bstInsertNode(&(*n)->left, x);
        } else if (cmp > 0) {
            bstInsertNode(&(*n)->right, x);
        }
    }
}

/* VI: Hiển thị mã học phần và số lớp trong cây.
 * EN: Display course IDs and class counts in the tree.
 */
void show_tree_counts(const BT_NODE *root) {
    const BT_NODE *pending[LIMIT];
    size_t head = 0, count = 0;
    if (root) {
        pending[count++] = root;
    }
    printf("ma(so_lop):");
    while (head < count) {
        const BT_NODE *node = pending[head++];
        printf(" %s(%zu)", node->data.text, node->count);
        if (node->left) {
            require(count < LIMIT, "Cây mẫu quá lớn");
            pending[count++] = node->left;
        }
        if (node->right) {
            require(count < LIMIT, "Cây mẫu quá lớn");
            pending[count++] = node->right;
        }
    }
    putchar('\n');
}

/* VI: Giải phóng cây và xóa tham chiếu gốc.
 * EN: Free the tree and clear its root reference.
 */
void btDeleteNode(BT_NODE **n) {
    if (*n == NULL) {
        return;
    }
    btDeleteNode(&(*n)->left);
    btDeleteNode(&(*n)->right);
    free(*n);
    *n = NULL;
}
