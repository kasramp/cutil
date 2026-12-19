#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdbool.h>
#include <stddef.h>

/* Returned by linkedlist_index_of when the element is not in the list. */
#define LINKEDLIST_NOT_FOUND ((size_t)-1)

typedef struct linkedlist linkedlist;

linkedlist *linkedlist_create(void);
void linkedlist_free(linkedlist *l);

size_t linkedlist_size(const linkedlist *l);
bool linkedlist_add(linkedlist *l, void *element);
bool linkedlist_add_first(linkedlist *l, void *element);
bool linkedlist_add_last(linkedlist *l, void *element);
void *linkedlist_get(const linkedlist *l, size_t index);
size_t linkedlist_index_of(const linkedlist *l, const void *element);
bool linkedlist_contains(const linkedlist *l, const void *element);
bool linkedlist_remove_at(linkedlist *l, size_t index);
bool linkedlist_remove(linkedlist *l, const void *element);

#endif
