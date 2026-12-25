#ifndef CORE_DS_STACK_QUEUE_H
#define CORE_DS_STACK_QUEUE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Array-backed Stack (LIFO) and Circular Deque (double-ended queue).
 * Theory: theory/01_linear_structures.md
 */

typedef struct {
    int64_t *data;
    size_t size;
    size_t capacity;
} IntStack;

bool    stack_init(IntStack *s, size_t initial_cap);
void    stack_free(IntStack *s);
size_t  stack_size(const IntStack *s);
bool    stack_is_empty(const IntStack *s);
bool    stack_push(IntStack *s, int64_t value);
bool    stack_pop(IntStack *s, int64_t *out);
bool    stack_peek(const IntStack *s, int64_t *out);

typedef struct {
    int64_t *data;
    size_t head;
    size_t size;
    size_t capacity;
} IntDeque;

bool    deque_init(IntDeque *dq, size_t initial_cap);
void    deque_free(IntDeque *dq);
size_t  deque_size(const IntDeque *dq);
bool    deque_is_empty(const IntDeque *dq);
bool    deque_push_front(IntDeque *dq, int64_t value);
bool    deque_push_back(IntDeque *dq, int64_t value);
bool    deque_pop_front(IntDeque *dq, int64_t *out);
bool    deque_pop_back(IntDeque *dq, int64_t *out);
bool    deque_peek_front(const IntDeque *dq, int64_t *out);
bool    deque_peek_back(const IntDeque *dq, int64_t *out);

#endif /* CORE_DS_STACK_QUEUE_H */
