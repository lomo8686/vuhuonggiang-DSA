#ifndef AC2050_CH08_TREES_H
#define AC2050_CH08_TREES_H

#include "dsa_common.h"

/* CH08 S09, S37: data stores the course ID. */
typedef struct _BT_NODE BT_NODE;
struct _BT_NODE {
    Id data;
    size_t count;
    BT_NODE *left;
    BT_NODE *right;
};

BT_NODE *btCreateNode(Id id);
void bstInsertNode(BT_NODE **root, Id id);
void show_tree_counts(const BT_NODE *root);
void btDeleteNode(BT_NODE **n);
bool traverse_inorder(const BT_NODE *n, IdList *result);
bool team13(BT_NODE **root, Id course);
bool team14(const BT_NODE *root, Id key, IdList *path, bool *found);
bool team15(const BT_NODE *root, Id low, Id high, IdList *result);

#endif
