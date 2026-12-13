#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

#define LIST_INITIAL_CAPACITY 16

struct list {
    void **data;
    size_t size;
    size_t capacity;
};

list *list_create(void)
{
    list *l = malloc(sizeof(*l));
    if (l == NULL) {
        return NULL;
    }

    l->data = malloc(LIST_INITIAL_CAPACITY * sizeof(void *));
    if (l->data == NULL) {
        free(l);
        return NULL;
    }

    l->size = 0;
    l->capacity = LIST_INITIAL_CAPACITY;
    return l;
}

void list_free(list *l)
{
    if (l == NULL) {
        return;
    }
    free(l->data);
    free(l);
}

size_t list_size(const list *l)
{
    return l->size;
}

static bool list_grow(list *l)
{
    if (l->capacity > SIZE_MAX / 2 / sizeof(void *)) {
        return false;
    }

    size_t new_capacity = l->capacity * 2;
    void **new_data = realloc(l->data, new_capacity * sizeof(void *));
    if (new_data == NULL) {
        return false;
    }

    l->data = new_data;
    l->capacity = new_capacity;
    return true;
}

bool list_add(list *l, void *element)
{
    if (l->size == l->capacity && !list_grow(l)) {
        return false;
    }
    l->data[l->size++] = element;
    return true;
}

void *list_get(const list *l, size_t index)
{
    if (index >= l->size) {
        return NULL;
    }
    return l->data[index];
}

size_t list_index_of(const list *l, const void *element)
{
    for (size_t i = 0; i < l->size; i++) {
        if (l->data[i] == element) {
            return i;
        }
    }
    return LIST_NOT_FOUND;
}

bool list_contains(const list *l, const void *element)
{
    return list_index_of(l, element) != LIST_NOT_FOUND;
}

bool list_remove_at(list *l, size_t index)
{
    if (index >= l->size) {
        return false;
    }

    memmove(&l->data[index], &l->data[index + 1],
            (l->size - index - 1) * sizeof(void *));
    l->size--;
    return true;
}

bool list_remove(list *l, const void *element)
{
    size_t index = list_index_of(l, element);
    if (index == LIST_NOT_FOUND) {
        return false;
    }
    return list_remove_at(l, index);
}
