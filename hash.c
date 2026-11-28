// implementations of the two hash functions used in the project. 
#include "hash.h"


unsigned long hash_djb2(const char *key, size_t len)
{
    unsigned long h = 5381UL;
    for (size_t i = 0; i < len; i++)
        h = ((h << 5) + h) + (unsigned char)key[i];
    
    return h;
}



unsigned long hash_fnv1a(const char *key, size_t len)
{
    unsigned long long h = 14695981039346656037ULL;

    for (size_t i = 0; i < len; i++) 
    {
        h ^= (unsigned char)key[i];
        h *= 1099511628211ULL;
    }
    return (unsigned long)h;
}
