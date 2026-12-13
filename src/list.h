#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include <stddef.h>

/* Returned by list_index_of when the element is not in the list. */
#define LIST_NOT_FOUND ((size_t)-1)

typedef struct list list;

list *list_create(void);
void list_free(list *l);

size_t list_size(const list *l);
bool list_add(list *l, void *element);
void *list_get(const list *l, size_t index);
size_t list_index_of(const list *l, const void *element);
bool list_contains(const list *l, const void *element);
bool list_remove_at(list *l, size_t index);
bool list_remove(list *l, const void *element);

#endif
