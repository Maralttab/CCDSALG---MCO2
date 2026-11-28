// hash functions for fixed-length k-mer keys
#ifndef HASH_H
#define HASH_H

#include <stddef.h>

typedef unsigned long (*HashFn)(const char *key, size_t len);

unsigned long hash_djb2(const char *key, size_t len);
unsigned long hash_fnv1a(const char *key, size_t len);

#endif
