#include "kmer.h"

HashTable *kmer_distribution(const char *dna, size_t n, size_t k, HashFn hash)
{
    if (k < 1 || k > n) return NULL;          // no k-mers to count

    HashTable *ht = ht_create(n, k, hash);    // table of size n, as specified
    
    if (!ht) return NULL;

    for (size_t i = 0; i + k <= n; i++)       // n - k + 1 windows
    {                                   
        if (ht_increment(ht, dna + i) != 0) {
            ht_destroy(ht);
            return NULL;
        }
    }
    
    return ht;
}

BST *kmer_distribution_bst(const char *dna, size_t n, size_t k)
{
    if (k < 1 || k > n) return NULL;          // no k-mers to count

    BST *bst = bst_create(k);
    if (!bst) return NULL;

    for (size_t i = 0; i + k <= n; i++)       // n - k + 1 windows
    {
        if (bst_insert(bst, dna + i) != 0) {
            bst_destroy(bst);
            return NULL;
        }
    }

    return bst;
}