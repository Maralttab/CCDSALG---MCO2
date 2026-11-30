#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "kmer.h"

// timing repetitions per configuration (average reported) 
#define REPS 5   

static double now_seconds(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

// Fills a new malloc'd string with n random characters from {a,c,g,t}
static char *random_dna(size_t n)
{
    static const char alphabet[] = "acgt";
    char *s = malloc(n + 1);

    if (!s) return NULL;
    for (size_t i = 0; i < n; i++)
        s[i] = alphabet[rand() % 4];
    s[n] = '\0';

    return s;
}



static void print_entry(const char *key, int count, void *arg)
{
    (void)arg;
    printf("%-10s %d\n", key, count);
}



static void run_demo(void)
{
    const char *dna = "taccaccaccatag";
    HashTable *ht = kmer_distribution(dna, strlen(dna), 6, hash_djb2);

    if (!ht) { fprintf(stderr, "demo failed\n"); return; }
    printf("6-mer distribution of %s:\n", dna);
    ht_foreach(ht, print_entry, NULL);
    ht_destroy(ht);

    BST *bst = kmer_distribution_bst(dna, strlen(dna), 6);
    if (!bst) { fprintf(stderr, "BST demo failed\n"); return; }
    printf("\n6-mer distribution of %s (BST - sorted):\n", dna);
    bst_foreach(bst, print_entry, NULL);
    bst_destroy(bst);
}




static void sum_counts(const char *key, int count, void *arg)
{
    (void)key;
    *(size_t *)arg += (size_t)count;
}




static void run_bench(void)
{
    const size_t lengths[] = {10000, 100000, 1000000};
    const size_t ks[] = {5, 6, 7};
    const struct { const char *name; HashFn fn; } fns[] = 
    {
        {"djb2", hash_djb2}, {"fnv1a", hash_fnv1a}
    };

    srand(12345);   
    printf("%-9s %-3s %-6s %-9s %-11s %-10s\n", "n", "k", "hash", "time(ms)", "collisions", "distinct");

    for (size_t a = 0; a < 3; a++)
    {
        char *dna = random_dna(lengths[a]);
        if (!dna) { fprintf(stderr, "out of memory\n"); return; }

        for (size_t b = 0; b < 3; b++) 
        {
            for (size_t c = 0; c < 2; c++)
            {
                double total = 0.0;
                size_t collisions = 0, distinct = 0;

                for (int r = 0; r < REPS; r++) 
                {
                    double t0 = now_seconds();
                    HashTable *ht = kmer_distribution(dna, lengths[a], ks[b], fns[c].fn);
                    double t1 = now_seconds();
                    if (!ht) 
                    { 
                        fprintf(stderr, "failed\n"); 
                        free(dna); 
                        
                        return; 
                    }

                
                    size_t sum = 0;
                    ht_foreach(ht, sum_counts, &sum);

                    if (sum != lengths[a] - ks[b] + 1)
                        fprintf(stderr, "WARNING: count mismatch\n");

                    total += t1 - t0;
                    collisions = ht->collisions;
                    distinct = ht->distinct;
                    ht_destroy(ht);
                }

                printf("%-9zu %-3zu %-6s %-9.3f %-11zu %-10zu\n", lengths[a], ks[b], fns[c].name, 1000.0 * total / REPS, collisions, distinct);
            }
            
            {
                double total = 0.0;
                size_t distinct = 0;

                for (int r = 0; r < REPS; r++)
                {
                    double t0 = now_seconds();
                    BST *bst = kmer_distribution_bst(dna, lengths[a], ks[b]);
                    double t1 = now_seconds();
                    if (!bst)
                    {
                        fprintf(stderr, "BST failed\n");
                        free(dna);
                        return;
                    }

                    size_t sum = 0;
                    bst_foreach(bst, sum_counts, &sum);
                    if (sum != lengths[a] - ks[b] + 1)
                        fprintf(stderr, "WARNING: BST count mismatch\n");

                    total += t1 - t0;
                    distinct = bst->distinct;
                    bst_destroy(bst);
                }

                printf("%-9zu %-3zu %-6s %-9.3f %-11s %-10zu\n",
                       lengths[a], ks[b], "bst", 1000.0 * total / REPS, "N/A", distinct);
            }     
        }

        free(dna);
    }
}


int main(int argc, char **argv)
{
    if 
        (argc == 2 && strcmp(argv[1], "demo") == 0) run_demo();
    else if 
        (argc == 2 && strcmp(argv[1], "bench") == 0) run_bench();
    else 
    { 
        fprintf(stderr, "usage: %s demo|bench\n", argv[0]); return 1; 
    }

    
    return 0;
}
