#include <stdio.h>

#include "list.h"

int main(void)
{
    const char *names[] = { "Ada", "Brian", "Dennis" };

    list *l = list_create();
    if (l == NULL) {
        return 1;
    }

    for (size_t i = 0; i < 3; i++) {
        list_add(l, (void *)names[i]);
    }
    printf("Size: %zu\n", list_size(l));
    printf("Element 1: %s\n", (const char *)list_get(l, 1));

    list_remove(l, names[1]);
    printf("After removing Brian, size: %zu\n", list_size(l));
    printf("Dennis is at index %zu\n", list_index_of(l, names[2]));
    printf("Element 5: %s\n", list_get(l, 5) == NULL ? "NULL" : "found");

    list_free(l);
    return 0;
}
