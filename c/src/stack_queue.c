#include "stack_queue.h"

#include <stdlib.h>

/* TODO: Implement IntStack and IntDeque (see theory/01_linear_structures.md)
 * - IntDeque MUST linearize wrapped elements into new buffer on resize!
 * - Use (head + size) % capacity for back slot; (head + capacity - 1) % capacity for push_front.
 */

bool stack_init(IntStack *s, size_t initial_cap) {
    (void)s;
    (void)initial_cap;
    return false;
}

void stack_free(IntStack *s) {
    (void)s;
}

size_t stack_size(const IntStack *s) {
    return s ? s->size : 0;
}

bool stack_is_empty(const IntStack *s) {
    return stack_size(s) == 0;
}

bool stack_push(IntStack *s, int64_t value) {
    (void)s;
    (void)value;
    return false;
}

bool stack_pop(IntStack *s, int64_t *out) {
    (void)s;
    (void)out;
    return false;
}

bool stack_peek(const IntStack *s, int64_t *out) {
    (void)s;
    (void)out;
    return false;
}

bool deque_init(IntDeque *dq, size_t initial_cap) {
    (void)dq;
    (void)initial_cap;
    return false;
}

void deque_free(IntDeque *dq) {
    (void)dq;
}

size_t deque_size(const IntDeque *dq) {
    return dq ? dq->size : 0;
}

bool deque_is_empty(const IntDeque *dq) {
    return deque_size(dq) == 0;
}

bool deque_push_front(IntDeque *dq, int64_t value) {
    (void)dq;
    (void)value;
    return false;
}

bool deque_push_back(IntDeque *dq, int64_t value) {
    (void)dq;
    (void)value;
    return false;
}

bool deque_pop_front(IntDeque *dq, int64_t *out) {
    (void)dq;
    (void)out;
    return false;
}

bool deque_pop_back(IntDeque *dq, int64_t *out) {
    (void)dq;
    (void)out;
    return false;
}

bool deque_peek_front(const IntDeque *dq, int64_t *out) {
    (void)dq;
    (void)out;
    return false;
}

bool deque_peek_back(const IntDeque *dq, int64_t *out) {
    (void)dq;
    (void)out;
    return false;
}
