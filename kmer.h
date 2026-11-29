// k-mer distribution using a hash table
#ifndef KMER_H
#define KMER_H

#include <stddef.h>
#include "hashtable.h"
#include "bst.h"

// Computes the k-mer distribution of dna[0..n-1] with a hash table of n buckets
// Returns NULL if k < 1, k > n, or on allocation failure. Caller must ht_destroy()
HashTable *kmer_distribution(const char *dna, size_t n, size_t k, HashFn hash);

#endif
