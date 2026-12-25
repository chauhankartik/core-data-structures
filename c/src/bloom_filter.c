#include "bloom_filter.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* TODO: Implement Bloom Filter (see theory/05_systems_structures.md)
 * - Compute optimal num_bits = ceil(-n * ln(p) / (ln(2)^2)) and
 *   num_hashes = max(1, round((num_bits / n) * ln(2))).
 * - Use two independent 64-bit hashes h1, h2 (e.g. FNV-1a + splitmix64/different seed)
 *   and probe (h1 + i * h2) % num_bits for i in 0..num_hashes-1.
 */

bool bf_init(BloomFilter *bf, size_t expected_items, double fp_rate) {
    (void)bf;
    (void)expected_items;
    (void)fp_rate;
    return false;
}

void bf_free(BloomFilter *bf) {
    (void)bf;
}

void bf_add(BloomFilter *bf, const void *data, size_t len) {
    (void)bf;
    (void)data;
    (void)len;
}

bool bf_might_contain(const BloomFilter *bf, const void *data, size_t len) {
    (void)bf;
    (void)data;
    (void)len;
    return false;
}

void bf_clear(BloomFilter *bf) {
    (void)bf;
}
