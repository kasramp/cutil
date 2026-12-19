#include <stdlib.h>

#include "linkedlist.h"

typedef struct node {
    void *data;
    struct node *prev;
    struct node *next;
} node;

struct linkedlist {
    node *head;
    node *tail;
    size_t size;
};

linkedlist *linkedlist_create(void)
{
    linkedlist *l = malloc(sizeof(*l));
    if (l == NULL) {
        return NULL;
    }

    l->head = NULL;
    l->tail = NULL;
    l->size = 0;
    return l;
}

void linkedlist_free(linkedlist *l)
{
    if (l == NULL) {
        return;
    }

    node *n = l->head;
    while (n != NULL) {
        node *next = n->next;
        free(n);
        n = next;
    }
    free(l);
}

size_t linkedlist_size(const linkedlist *l)
{
    return l->size;
}

static node *node_create(void *element)
{
    node *n = malloc(sizeof(*n));
    if (n == NULL) {
        return NULL;
    }

    n->data = element;
    n->prev = NULL;
    n->next = NULL;
    return n;
}

bool linkedlist_add_first(linkedlist *l, void *element)
{
    node *n = node_create(element);
    if (n == NULL) {
        return false;
    }

    n->next = l->head;
    if (l->head != NULL) {
        l->head->prev = n;
    } else {
        l->tail = n;
    }
    l->head = n;
    l->size++;
    return true;
}

bool linkedlist_add_last(linkedlist *l, void *element)
{
    node *n = node_create(element);
    if (n == NULL) {
        return false;
    }

    n->prev = l->tail;
    if (l->tail != NULL) {
        l->tail->next = n;
    } else {
        l->head = n;
    }
    l->tail = n;
    l->size++;
    return true;
}

bool linkedlist_add(linkedlist *l, void *element)
{
    return linkedlist_add_last(l, element);
}

static node *node_at(const linkedlist *l, size_t index)
{
    if (index >= l->size) {
        return NULL;
    }

    node *n;
    if (index < l->size / 2) {
        n = l->head;
        for (size_t i = 0; i < index; i++) {
            n = n->next;
        }
    } else {
        n = l->tail;
        for (size_t i = l->size - 1; i > index; i--) {
            n = n->prev;
        }
    }
    return n;
}

void *linkedlist_get(const linkedlist *l, size_t index)
{
    node *n = node_at(l, index);
    return n == NULL ? NULL : n->data;
}

static node *node_find(const linkedlist *l, const void *element)
{
    for (node *n = l->head; n != NULL; n = n->next) {
        if (n->data == element) {
            return n;
        }
    }
    return NULL;
}

size_t linkedlist_index_of(const linkedlist *l, const void *element)
{
    size_t index = 0;
    for (node *n = l->head; n != NULL; n = n->next) {
        if (n->data == element) {
            return index;
        }
        index++;
    }
    return LINKEDLIST_NOT_FOUND;
}

bool linkedlist_contains(const linkedlist *l, const void *element)
{
    return node_find(l, element) != NULL;
}

static void node_unlink(linkedlist *l, node *n)
{
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        l->head = n->next;
    }

    if (n->next != NULL) {
        n->next->prev = n->prev;
    } else {
        l->tail = n->prev;
    }

    free(n);
    l->size--;
}

bool linkedlist_remove_at(linkedlist *l, size_t index)
{
    node *n = node_at(l, index);
    if (n == NULL) {
        return false;
    }

    node_unlink(l, n);
    return true;
}

bool linkedlist_remove(linkedlist *l, const void *element)
{
    node *n = node_find(l, element);
    if (n == NULL) {
        return false;
    }

    node_unlink(l, n);
    return true;
}
