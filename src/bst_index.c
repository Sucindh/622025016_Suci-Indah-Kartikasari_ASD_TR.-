#include "bst_index.h"

static BSTNode *create_bst_node(const PetRecord *rec) {
    BSTNode *node = (BSTNode *)malloc(sizeof(BSTNode));
    if (!node) {
        printf("[!] Gagal mengalokasikan node BST.\n");
        return NULL;
    }
    node->key_id = rec->id;
    snprintf(node->pet_name, sizeof(node->pet_name), "%s", rec->name);
    snprintf(node->species, sizeof(node->species), "%s", rec->species);
    node->fee = rec->fee;
    node->left = NULL;
    node->right = NULL;
    return node;
}

BSTNode *bst_insert(BSTNode *root, const PetRecord *rec, int *inserted_flag) {
    if (root == NULL) {
        if (inserted_flag) *inserted_flag = 1;
        return create_bst_node(rec);
    }
    if (rec->id < root->key_id) {
        root->left = bst_insert(root->left, rec, inserted_flag);
    } else if (rec->id > root->key_id) {
        root->right = bst_insert(root->right, rec, inserted_flag);
    } else {
        snprintf(root->pet_name, sizeof(root->pet_name), "%s", rec->name);
        snprintf(root->species, sizeof(root->species), "%s", rec->species);
        root->fee = rec->fee;
        if (inserted_flag) *inserted_flag = 0;
    }
    return root;
}

BSTNode *bst_search(BSTNode *root, int key_id, int *comparisons) {
    if (root == NULL) {
        return NULL;
    }
    if (comparisons) (*comparisons)++;
    if (key_id == root->key_id) {
        return root;
    } else if (key_id < root->key_id) {
        return bst_search(root->left, key_id, comparisons);
    } else {
        return bst_search(root->right, key_id, comparisons);
    }
}

BSTNode *bst_find_min(BSTNode *node) {
    BSTNode *curr = node;
    while (curr && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

BSTNode *bst_delete(BSTNode *root, int key_id, int *deleted_flag) {
    if (root == NULL) {
        return NULL;
    }
    if (key_id < root->key_id) {
        root->left = bst_delete(root->left, key_id, deleted_flag);
    } else if (key_id > root->key_id) {
        root->right = bst_delete(root->right, key_id, deleted_flag);
    } else {
        if (deleted_flag) *deleted_flag = 1;
        if (root->left == NULL) {
            BSTNode *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            BSTNode *temp = root->left;
            free(root);
            return temp;
        }
        BSTNode *successor = bst_find_min(root->right);
        root->key_id = successor->key_id;
        snprintf(root->pet_name, sizeof(root->pet_name), "%s", successor->pet_name);
        snprintf(root->species, sizeof(root->species), "%s", successor->species);
        root->fee = successor->fee;
        int ignored = 0;
        root->right = bst_delete(root->right, successor->key_id, &ignored);
    }
    return root;
}

void bst_inorder(const BSTNode *root) {
    if (!root) return;
    bst_inorder(root->left);
    printf("[ID:%d | %s | %s | Rp%.0f] ", root->key_id, root->pet_name, root->species, root->fee);
    bst_inorder(root->right);
}

void bst_preorder(const BSTNode *root) {
    if (!root) return;
    printf("[ID:%d | %s] ", root->key_id, root->pet_name);
    bst_preorder(root->left);
    bst_preorder(root->right);
}

void bst_postorder(const BSTNode *root) {
    if (!root) return;
    bst_postorder(root->left);
    bst_postorder(root->right);
    printf("[ID:%d | %s] ", root->key_id, root->pet_name);
}

void bst_free(BSTNode *root) {
    if (!root) return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
}
