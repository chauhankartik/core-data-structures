#ifndef CORE_DS_RING_BUFFER_H
#define CORE_DS_RING_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Fixed-capacity Ring Buffer (bounded FIFO queue).
 * Zero allocations on push/pop after initialization.
 * Theory: theory/01_linear_structures.md
 */
typedef struct {
    int64_t *data;
    size_t capacity;
    size_t head;
    size_t size;
} RingBuffer;

bool    rb_init(RingBuffer *rb, size_t capacity);
void    rb_free(RingBuffer *rb);
size_t  rb_size(const RingBuffer *rb);
size_t  rb_capacity(const RingBuffer *rb);
bool    rb_is_empty(const RingBuffer *rb);
bool    rb_is_full(const RingBuffer *rb);
bool    rb_push(RingBuffer *rb, int64_t value);       /* fails if full */
void    rb_push_overwrite(RingBuffer *rb, int64_t value); /* overwrites oldest if full */
bool    rb_pop(RingBuffer *rb, int64_t *out);
bool    rb_peek(const RingBuffer *rb, int64_t *out);

#endif /* CORE_DS_RING_BUFFER_H */
