#include "ring_buffer.h"

#include <stdlib.h>

/* TODO: Implement fixed-capacity RingBuffer (see theory/01_linear_structures.md)
 * - No allocations after rb_init.
 * - rb_push returns false when full.
 * - rb_push_overwrite advances head and replaces the oldest element when full.
 */

bool rb_init(RingBuffer *rb, size_t capacity) {
    (void)rb;
    (void)capacity;
    return false;
}

void rb_free(RingBuffer *rb) {
    (void)rb;
}

size_t rb_size(const RingBuffer *rb) {
    return rb ? rb->size : 0;
}

size_t rb_capacity(const RingBuffer *rb) {
    return rb ? rb->capacity : 0;
}

bool rb_is_empty(const RingBuffer *rb) {
    return rb_size(rb) == 0;
}

bool rb_is_full(const RingBuffer *rb) {
    return rb && rb->capacity > 0 && rb->size == rb->capacity;
}

bool rb_push(RingBuffer *rb, int64_t value) {
    (void)rb;
    (void)value;
    return false;
}

void rb_push_overwrite(RingBuffer *rb, int64_t value) {
    (void)rb;
    (void)value;
}

bool rb_pop(RingBuffer *rb, int64_t *out) {
    (void)rb;
    (void)out;
    return false;
}

bool rb_peek(const RingBuffer *rb, int64_t *out) {
    (void)rb;
    (void)out;
    return false;
}
