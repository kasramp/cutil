#include <stddef.h>

#include "unity.h"
#include "linkedlist.h"

static linkedlist *l;
static int values[100];

void setUp(void)
{
    for (int i = 0; i < 100; i++) {
        values[i] = i;
    }
    l = linkedlist_create();
    TEST_ASSERT_NOT_NULL(l);
}

void tearDown(void)
{
    linkedlist_free(l);
    l = NULL;
}

void test_create_is_empty(void)
{
    TEST_ASSERT_EQUAL_UINT(0, linkedlist_size(l));
}

void test_add_and_get(void)
{
    TEST_ASSERT_TRUE(linkedlist_add(l, &values[7]));
    TEST_ASSERT_EQUAL_UINT(1, linkedlist_size(l));
    TEST_ASSERT_EQUAL_PTR(&values[7], linkedlist_get(l, 0));
}

void test_get_out_of_range(void)
{
    TEST_ASSERT_NULL(linkedlist_get(l, 0));
    linkedlist_add(l, &values[1]);
    TEST_ASSERT_NULL(linkedlist_get(l, 1));
    TEST_ASSERT_NULL(linkedlist_get(l, LINKEDLIST_NOT_FOUND));
}

void test_add_first(void)
{
    linkedlist_add_first(l, &values[1]);
    linkedlist_add_first(l, &values[2]);
    linkedlist_add_first(l, &values[3]);

    TEST_ASSERT_EQUAL_UINT(3, linkedlist_size(l));
    TEST_ASSERT_EQUAL_PTR(&values[3], linkedlist_get(l, 0));
    TEST_ASSERT_EQUAL_PTR(&values[2], linkedlist_get(l, 1));
    TEST_ASSERT_EQUAL_PTR(&values[1], linkedlist_get(l, 2));
}

void test_add_last_keeps_order(void)
{
    linkedlist_add_last(l, &values[1]);
    linkedlist_add_last(l, &values[2]);
    linkedlist_add(l, &values[3]);

    TEST_ASSERT_EQUAL_PTR(&values[1], linkedlist_get(l, 0));
    TEST_ASSERT_EQUAL_PTR(&values[2], linkedlist_get(l, 1));
    TEST_ASSERT_EQUAL_PTR(&values[3], linkedlist_get(l, 2));
}

void test_get_from_both_ends(void)
{
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_TRUE(linkedlist_add(l, &values[i]));
    }

    TEST_ASSERT_EQUAL_UINT(100, linkedlist_size(l));
    TEST_ASSERT_EQUAL_PTR(&values[0], linkedlist_get(l, 0));
    TEST_ASSERT_EQUAL_PTR(&values[49], linkedlist_get(l, 49));
    TEST_ASSERT_EQUAL_PTR(&values[50], linkedlist_get(l, 50));
    TEST_ASSERT_EQUAL_PTR(&values[99], linkedlist_get(l, 99));
}

void test_index_of(void)
{
    linkedlist_add(l, &values[1]);
    linkedlist_add(l, &values[2]);
    TEST_ASSERT_EQUAL_UINT(1, linkedlist_index_of(l, &values[2]));
}

void test_index_of_not_found(void)
{
    linkedlist_add(l, &values[1]);
    TEST_ASSERT_TRUE(linkedlist_index_of(l, &values[2]) == LINKEDLIST_NOT_FOUND);
}

void test_contains(void)
{
    linkedlist_add(l, &values[1]);
    TEST_ASSERT_TRUE(linkedlist_contains(l, &values[1]));
    TEST_ASSERT_FALSE(linkedlist_contains(l, &values[2]));
}

void test_remove_at_middle(void)
{
    for (int i = 0; i < 4; i++) {
        linkedlist_add(l, &values[i]);
    }

    TEST_ASSERT_TRUE(linkedlist_remove_at(l, 1));
    TEST_ASSERT_EQUAL_UINT(3, linkedlist_size(l));
    TEST_ASSERT_EQUAL_PTR(&values[0], linkedlist_get(l, 0));
    TEST_ASSERT_EQUAL_PTR(&values[2], linkedlist_get(l, 1));
    TEST_ASSERT_EQUAL_PTR(&values[3], linkedlist_get(l, 2));
    TEST_ASSERT_NULL(linkedlist_get(l, 3));
}

void test_remove_at_head(void)
{
    for (int i = 0; i < 3; i++) {
        linkedlist_add(l, &values[i]);
    }

    TEST_ASSERT_TRUE(linkedlist_remove_at(l, 0));
    TEST_ASSERT_EQUAL_UINT(2, linkedlist_size(l));
    TEST_ASSERT_EQUAL_PTR(&values[1], linkedlist_get(l, 0));
    TEST_ASSERT_EQUAL_PTR(&values[2], linkedlist_get(l, 1));
}

void test_remove_at_tail(void)
{
    for (int i = 0; i < 3; i++) {
        linkedlist_add(l, &values[i]);
    }

    TEST_ASSERT_TRUE(linkedlist_remove_at(l, 2));
    TEST_ASSERT_EQUAL_UINT(2, linkedlist_size(l));
    TEST_ASSERT_NULL(linkedlist_get(l, 2));

    /* the tail must point to the new last node */
    linkedlist_add(l, &values[5]);
    TEST_ASSERT_EQUAL_PTR(&values[1], linkedlist_get(l, 1));
    TEST_ASSERT_EQUAL_PTR(&values[5], linkedlist_get(l, 2));
}

void test_remove_at_out_of_range(void)
{
    linkedlist_add(l, &values[1]);
    TEST_ASSERT_FALSE(linkedlist_remove_at(l, 1));
    TEST_ASSERT_EQUAL_UINT(1, linkedlist_size(l));
}

void test_remove_only_element_then_add(void)
{
    linkedlist_add(l, &values[1]);

    TEST_ASSERT_TRUE(linkedlist_remove_at(l, 0));
    TEST_ASSERT_EQUAL_UINT(0, linkedlist_size(l));
    TEST_ASSERT_NULL(linkedlist_get(l, 0));

    linkedlist_add_first(l, &values[2]);
    linkedlist_add_last(l, &values[3]);
    TEST_ASSERT_EQUAL_PTR(&values[2], linkedlist_get(l, 0));
    TEST_ASSERT_EQUAL_PTR(&values[3], linkedlist_get(l, 1));
}

void test_remove_element(void)
{
    linkedlist_add(l, &values[1]);
    linkedlist_add(l, &values[2]);

    TEST_ASSERT_TRUE(linkedlist_remove(l, &values[1]));
    TEST_ASSERT_EQUAL_UINT(1, linkedlist_size(l));
    TEST_ASSERT_EQUAL_PTR(&values[2], linkedlist_get(l, 0));
}

void test_remove_missing_element(void)
{
    linkedlist_add(l, &values[1]);
    TEST_ASSERT_FALSE(linkedlist_remove(l, &values[2]));
    TEST_ASSERT_EQUAL_UINT(1, linkedlist_size(l));
}

void test_free_null(void)
{
    linkedlist_free(NULL);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_create_is_empty);
    RUN_TEST(test_add_and_get);
    RUN_TEST(test_get_out_of_range);
    RUN_TEST(test_add_first);
    RUN_TEST(test_add_last_keeps_order);
    RUN_TEST(test_get_from_both_ends);
    RUN_TEST(test_index_of);
    RUN_TEST(test_index_of_not_found);
    RUN_TEST(test_contains);
    RUN_TEST(test_remove_at_middle);
    RUN_TEST(test_remove_at_head);
    RUN_TEST(test_remove_at_tail);
    RUN_TEST(test_remove_at_out_of_range);
    RUN_TEST(test_remove_only_element_then_add);
    RUN_TEST(test_remove_element);
    RUN_TEST(test_remove_missing_element);
    RUN_TEST(test_free_null);

    return UNITY_END();
}
