// unbalanced binary search tree for k-mer counting
#include <stdlib.h>
#include <string.h>
#include "bst.h"

BST *bst_create(size_t k)
{
    BST *bst = malloc(sizeof *bst);
    if (!bst) return NULL;

    bst->root = NULL;
    bst->k = k;
    bst->distinct = 0;
    return bst;
}

static BSTNode *create_node(const char *key, size_t k)
{
    BSTNode *n = malloc(sizeof *n);
    if (!n) return NULL;

    n->key = malloc(k + 1);
    if (!n->key) {
        free(n);
        return NULL;
    }

    memcpy(n->key, key, k);
    n->key[k] = '\0';
    n->count = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

int bst_search(const BST *bst, const char *key)
{
    if (!bst || !key) return 0;

    const BSTNode *curr = bst->root;
    while (curr) {
        int cmp = memcmp(key, curr->key, bst->k);
        if (cmp == 0)
            return 1;
        curr = (cmp < 0) ? curr->left : curr->right;
    }
    return 0;
}

int bst_insert(BST *bst, const char *key)
{
    if (!bst || !key) return -1;

    BSTNode **link = &bst->root;
    while (*link) {
        BSTNode *curr = *link;
        int cmp = memcmp(key, curr->key, bst->k);
        if (cmp == 0) {
            curr->count++;
            return 0;
        }
        link = (cmp < 0) ? &curr->left : &curr->right;
    }

    BSTNode *n = create_node(key, bst->k);
    if (!n) return -1;

    *link = n;
    bst->distinct++;
    return 0;
}

int bst_get(const BST *bst, const char *key)
{
    if (!bst || !key) return 0;

    const BSTNode *curr = bst->root;
    while (curr) {
        int cmp = memcmp(key, curr->key, bst->k);
        if (cmp == 0)
            return curr->count;
        curr = (cmp < 0) ? curr->left : curr->right;
    }
    return 0;
}

static void inorder_visit(const BSTNode *node, void (*visit)(const char *key, int count, void *arg), void *arg)
{
    if (!node) return;
    inorder_visit(node->left, visit, arg);
    visit(node->key, node->count, arg);
    inorder_visit(node->right, visit, arg);
}

void bst_foreach(const BST *bst, void (*visit)(const char *key, int count, void *arg), void *arg)
{
    if (!bst || !visit) return;
    inorder_visit(bst->root, visit, arg);
}

static void destroy_nodes(BSTNode *node)
{
    if (!node) return;
    destroy_nodes(node->left);
    destroy_nodes(node->right);
    free(node->key);
    free(node);
}

void bst_destroy(BST *bst)
{
    if (!bst) return;
    destroy_nodes(bst->root);
    bst->root = NULL;
    bst->distinct = 0;
    free(bst);
}