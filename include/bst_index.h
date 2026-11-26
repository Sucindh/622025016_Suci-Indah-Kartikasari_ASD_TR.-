#ifndef BST_INDEX_H
#define BST_INDEX_H

#include "common.h"

typedef struct BSTNode {
    int key_id;
    char pet_name[MAX_NAME];
    char species[MAX_SPECIES];
    double fee;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

BSTNode *bst_insert(BSTNode *root, const PetRecord *rec, int *inserted_flag);
BSTNode *bst_search(BSTNode *root, int key_id, int *comparisons);
BSTNode *bst_find_min(BSTNode *node);
BSTNode *bst_delete(BSTNode *root, int key_id, int *deleted_flag);
void bst_inorder(const BSTNode *root);
void bst_preorder(const BSTNode *root);
void bst_postorder(const BSTNode *root);
void bst_free(BSTNode *root);

#endif
