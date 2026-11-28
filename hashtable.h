// chained hash table mapping k-mers to occurrence counts
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stddef.h>
#include "hash.h"



typedef struct Node 
{
    char *key;            // owned copy of the k-mer (null-terminated) 
    int count;            // number of occurrences 
    struct Node *next;    // next node in the same bucket (chaining)
} Node;



typedef struct 
{
    Node **buckets;       // array of `size` chain heads 
    size_t size;          // number of buckets 
    size_t k;             // key length 
    HashFn hash;          // hash function in use 
    size_t distinct;      // number of distinct keys stored 
    size_t collisions;    // new distinct keys inserted into a non-empty bucket 
} HashTable;


// Returns NULL on allocation failure
HashTable *ht_create(size_t size, size_t k, HashFn hash);

// Adds one occurrence of the k-mer starting at key. Returns 0 on success
int ht_increment(HashTable *ht, const char *key);

// Returns the count of `key`, or 0 if it is absent 
int ht_get(const HashTable *ht, const char *key);

// Calls visit(key, count, arg) once for every stored k-mer
void ht_foreach(const HashTable *ht, void (*visit)(const char *key, int count, void *arg), void *arg);

void ht_destroy(HashTable *ht);

#endif
