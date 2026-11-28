// separate-chaining hash table for k-mer counting
#include <stdlib.h>
#include <string.h>
#include "hashtable.h"

HashTable *ht_create(size_t size, size_t k, HashFn hash)
{
    HashTable *ht = malloc(sizeof *ht);

    if (!ht) return NULL;
    ht->buckets = calloc(size, sizeof *ht->buckets);

    if (!ht->buckets) { free(ht); return NULL; }
    ht->size = size;
    ht->k = k;
    ht->hash = hash;
    ht->distinct = 0;
    ht->collisions = 0;

    return ht;
}


// Finds the node for `key` in the bucket chain starting at `head`, or NULL
static Node *find_in_chain(Node *head, const char *key, size_t k)
{
    for (Node *n = head; n; n = n->next)
        if (memcmp(n->key, key, k) == 0)
            return n;

    return NULL;
}




int ht_increment(HashTable *ht, const char *key)
{
    size_t idx = ht->hash(key, ht->k) % ht->size;

    Node *found = find_in_chain(ht->buckets[idx], key, ht->k);
    if (found) 
    {                      
        found->count++;
        return 0;
    }

    Node *n = malloc(sizeof *n);      
    if (!n) 
        return -1;
    n->key = malloc(ht->k + 1);

    if (!n->key) 
    { 
        free(n); return -1; 
    }

    memcpy(n->key, key, ht->k);
    n->key[ht->k] = '\0';
    n->count = 1;

    if (ht->buckets[idx] != NULL)     
        ht->collisions++;

    n->next = ht->buckets[idx];       
    ht->buckets[idx] = n;
    ht->distinct++;

    return 0;
}





int ht_get(const HashTable *ht, const char *key)
{
    size_t idx = ht->hash(key, ht->k) % ht->size;
    Node *n = find_in_chain(ht->buckets[idx], key, ht->k);
    return n ? n->count : 0;
}





void ht_foreach(const HashTable *ht, void (*visit)(const char *key, int count, void *arg), void *arg)
{
    for (size_t i = 0; i < ht->size; i++)
        for (Node *n = ht->buckets[i]; n; n = n->next)
            visit(n->key, n->count, arg);
}





void ht_destroy(HashTable *ht)
{
    if (!ht) 
        return;

    for (size_t i = 0; i < ht->size; i++) 
    {
        Node *n = ht->buckets[i];
        while (n) 
        {
            Node *next = n->next;
            free(n->key);
            free(n);
            n = next;
        }
    }

    free(ht->buckets);
    free(ht);
}
