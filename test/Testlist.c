#include <stddef.h>

#include "unity.h"
#include "list.h"

static list *l;
static int values[100];

void setUp(void)
{
    for (int i = 0; i < 100; i++) {
        values[i] = i;
    }
    l = list_create();
    TEST_ASSERT_NOT_NULL(l);
}

void tearDown(void)
{
    list_free(l);
    l = NULL;
}

void test_create_is_empty(void)
{
    TEST_ASSERT_EQUAL_UINT(0, list_size(l));
}

void test_add_and_get(void)
{
    TEST_ASSERT_TRUE(list_add(l, &values[7]));
    TEST_ASSERT_EQUAL_UINT(1, list_size(l));
    TEST_ASSERT_EQUAL_PTR(&values[7], list_get(l, 0));
}

void test_get_out_of_range(void)
{
    TEST_ASSERT_NULL(list_get(l, 0));
    list_add(l, &values[1]);
    TEST_ASSERT_NULL(list_get(l, 1));
    TEST_ASSERT_NULL(list_get(l, LIST_NOT_FOUND));
}

void test_add_grows_past_initial_capacity(void)
{
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_TRUE(list_add(l, &values[i]));
    }

    TEST_ASSERT_EQUAL_UINT(100, list_size(l));
    TEST_ASSERT_EQUAL_PTR(&values[0], list_get(l, 0));
    TEST_ASSERT_EQUAL_PTR(&values[15], list_get(l, 15));
    TEST_ASSERT_EQUAL_PTR(&values[16], list_get(l, 16));
    TEST_ASSERT_EQUAL_PTR(&values[99], list_get(l, 99));
}

void test_index_of(void)
{
    list_add(l, &values[1]);
    list_add(l, &values[2]);
    TEST_ASSERT_EQUAL_UINT(1, list_index_of(l, &values[2]));
}

void test_index_of_not_found(void)
{
    list_add(l, &values[1]);
    TEST_ASSERT_TRUE(list_index_of(l, &values[2]) == LIST_NOT_FOUND);
}

void test_contains(void)
{
    list_add(l, &values[1]);
    TEST_ASSERT_TRUE(list_contains(l, &values[1]));
    TEST_ASSERT_FALSE(list_contains(l, &values[2]));
}

void test_remove_at_shifts_elements(void)
{
    for (int i = 0; i < 4; i++) {
        list_add(l, &values[i]);
    }

    TEST_ASSERT_TRUE(list_remove_at(l, 1));
    TEST_ASSERT_EQUAL_UINT(3, list_size(l));
    TEST_ASSERT_EQUAL_PTR(&values[0], list_get(l, 0));
    TEST_ASSERT_EQUAL_PTR(&values[2], list_get(l, 1));
    TEST_ASSERT_EQUAL_PTR(&values[3], list_get(l, 2));
    TEST_ASSERT_NULL(list_get(l, 3));
}

void test_remove_at_out_of_range(void)
{
    list_add(l, &values[1]);
    TEST_ASSERT_FALSE(list_remove_at(l, 1));
    TEST_ASSERT_EQUAL_UINT(1, list_size(l));
}

void test_remove_element(void)
{
    list_add(l, &values[1]);
    list_add(l, &values[2]);

    TEST_ASSERT_TRUE(list_remove(l, &values[1]));
    TEST_ASSERT_EQUAL_UINT(1, list_size(l));
    TEST_ASSERT_EQUAL_PTR(&values[2], list_get(l, 0));
}

void test_remove_missing_element(void)
{
    list_add(l, &values[1]);
    TEST_ASSERT_FALSE(list_remove(l, &values[2]));
    TEST_ASSERT_EQUAL_UINT(1, list_size(l));
}

void test_free_null(void)
{
    list_free(NULL);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_create_is_empty);
    RUN_TEST(test_add_and_get);
    RUN_TEST(test_get_out_of_range);
    RUN_TEST(test_add_grows_past_initial_capacity);
    RUN_TEST(test_index_of);
    RUN_TEST(test_index_of_not_found);
    RUN_TEST(test_contains);
    RUN_TEST(test_remove_at_shifts_elements);
    RUN_TEST(test_remove_at_out_of_range);
    RUN_TEST(test_remove_element);
    RUN_TEST(test_remove_missing_element);
    RUN_TEST(test_free_null);

    return UNITY_END();
}
