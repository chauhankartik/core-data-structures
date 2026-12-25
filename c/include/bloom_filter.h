#ifndef CORE_DS_BLOOM_FILTER_H
#define CORE_DS_BLOOM_FILTER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Probabilistic Bloom Filter using Kirsch-Mitzenmacher double hashing.
 * Theory: theory/05_systems_structures.md
 *
 * Guarantees: zero false negatives; tunable false-positive rate p.
 */
typedef struct {
    uint8_t *bits;
    size_t num_bits;
    size_t num_bytes;
    size_t num_hashes;
} BloomFilter;

bool    bf_init(BloomFilter *bf, size_t expected_items, double fp_rate);
void    bf_free(BloomFilter *bf);
void    bf_add(BloomFilter *bf, const void *data, size_t len);
bool    bf_might_contain(const BloomFilter *bf, const void *data, size_t len);
void    bf_clear(BloomFilter *bf);

#endif /* CORE_DS_BLOOM_FILTER_H */
