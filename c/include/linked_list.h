#ifndef CORE_DS_LINKED_LIST_H
#define CORE_DS_LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Singly & Doubly Linked Lists of int64_t.
 * Theory: theory/01_linear_structures.md
 */

typedef struct SListNode {
    int64_t value;
    struct SListNode *next;
} SListNode;

typedef struct {
    SListNode *head;
    SListNode *tail;
    size_t size;
} SinglyList;

void    slist_init(SinglyList *list);
void    slist_free(SinglyList *list);
size_t  slist_size(const SinglyList *list);
bool    slist_push_front(SinglyList *list, int64_t value);
bool    slist_push_back(SinglyList *list, int64_t value);
bool    slist_pop_front(SinglyList *list, int64_t *out);
bool    slist_pop_back(SinglyList *list, int64_t *out);
bool    slist_get(const SinglyList *list, size_t index, int64_t *out);
bool    slist_remove_value(SinglyList *list, int64_t value);
void    slist_reverse(SinglyList *list);

typedef struct DListNode {
    int64_t value;
    struct DListNode *prev;
    struct DListNode *next;
} DListNode;

typedef struct {
    DListNode *head;
    DListNode *tail;
    size_t size;
} DoublyList;

void    dlist_init(DoublyList *list);
void    dlist_free(DoublyList *list);
size_t  dlist_size(const DoublyList *list);
bool    dlist_push_front(DoublyList *list, int64_t value);
bool    dlist_push_back(DoublyList *list, int64_t value);
bool    dlist_pop_front(DoublyList *list, int64_t *out);
bool    dlist_pop_back(DoublyList *list, int64_t *out);
bool    dlist_get(const DoublyList *list, size_t index, int64_t *out);
bool    dlist_unlink(DoublyList *list, DListNode *node);

#endif /* CORE_DS_LINKED_LIST_H */
