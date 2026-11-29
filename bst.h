// this is the binary search tree for counting k-mers
#ifndef BST_H
#define BST_H

#include <stddef.h>

typedef struct BSTNode {
    char *key;              // the k-mer string
    int count;              // how many times it appeared
    struct BSTNode *left;   // smaller k-mers (alphabetical order)
    struct BSTNode *right;  // larger k-mers (alphabetical order)
} BSTNode;

typedef struct {
    BSTNode *root;          // top node of the tree (NULL if empty)
    size_t k;               // length of each k-mer
    size_t distinct;        // total unique k-mers in the tree
} BST;

// Creates a new, empty tree for k-mers of length k (returns NULL if out of memory)
BST *bst_create(size_t k);

// Checks if a k-mer is in the tree (returns 1 if found, 0 if not)
int bst_search(const BST *bst, const char *key);

// Adds a k-mer to the tree, or increases its count if it's already there.
// Returns 0 if it worked, or -1 if out of memory.
int bst_insert(BST *bst, const char *key);

// Gets how many times a k-mer appeared (returns 0 if not found)
int bst_get(const BST *bst, const char *key);

// Runs a function on every k-mer in alphabetical order
void bst_foreach(const BST *bst, void (*visit)(const char *key, int count, void *arg), void *arg);

// Deletes the tree and frees all its memory
void bst_destroy(BST *bst);

#endif