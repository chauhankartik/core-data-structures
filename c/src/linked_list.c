#include "linked_list.h"

#include <stdlib.h>

/* TODO: Implement SinglyList and DoublyList (see theory/01_linear_structures.md)
 * - Keep head, tail, and size strictly consistent on every edge case (0, 1, N nodes).
 * - In slist_reverse, handle empty and 1-node lists cleanly and swap head/tail.
 */

void slist_init(SinglyList *list) {
    if (!list) return;
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void slist_free(SinglyList *list) {
    (void)list;
}

size_t slist_size(const SinglyList *list) {
    return list ? list->size : 0;
}

bool slist_push_front(SinglyList *list, int64_t value) {
    (void)list;
    (void)value;
    return false;
}

bool slist_push_back(SinglyList *list, int64_t value) {
    (void)list;
    (void)value;
    return false;
}

bool slist_pop_front(SinglyList *list, int64_t *out) {
    (void)list;
    (void)out;
    return false;
}

bool slist_pop_back(SinglyList *list, int64_t *out) {
    (void)list;
    (void)out;
    return false;
}

bool slist_get(const SinglyList *list, size_t index, int64_t *out) {
    (void)list;
    (void)index;
    (void)out;
    return false;
}

bool slist_remove_value(SinglyList *list, int64_t value) {
    (void)list;
    (void)value;
    return false;
}

void slist_reverse(SinglyList *list) {
    (void)list;
}

void dlist_init(DoublyList *list) {
    if (!list) return;
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void dlist_free(DoublyList *list) {
    (void)list;
}

size_t dlist_size(const DoublyList *list) {
    return list ? list->size : 0;
}

bool dlist_push_front(DoublyList *list, int64_t value) {
    (void)list;
    (void)value;
    return false;
}

bool dlist_push_back(DoublyList *list, int64_t value) {
    (void)list;
    (void)value;
    return false;
}

bool dlist_pop_front(DoublyList *list, int64_t *out) {
    (void)list;
    (void)out;
    return false;
}

bool dlist_pop_back(DoublyList *list, int64_t *out) {
    (void)list;
    (void)out;
    return false;
}

bool dlist_get(const DoublyList *list, size_t index, int64_t *out) {
    (void)list;
    (void)index;
    (void)out;
    return false;
}

bool dlist_unlink(DoublyList *list, DListNode *node) {
    (void)list;
    (void)node;
    return false;
}
