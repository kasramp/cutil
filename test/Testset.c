#include <stddef.h>
#include <stdio.h>

#include "unity.h"
#include "set.h"

static set *s;
static set *c;
static char names[100][16];

static size_t constant_hash(const char *key)
{
    (void)key;
    return 0;
}

void setUp(void)
{
    for (int i = 0; i < 100; i++) {
        snprintf(names[i], sizeof(names[i]), "name-%d", i);
    }
    s = set_create();
    TEST_ASSERT_NOT_NULL(s);
    c = set_create_with_hash(constant_hash);
    TEST_ASSERT_NOT_NULL(c);
}

void tearDown(void)
{
    set_free(s);
    set_free(c);
    s = NULL;
    c = NULL;
}

void test_create_is_empty(void)
{
    TEST_ASSERT_EQUAL_UINT(0, set_size(s));
}

void test_create_with_null_hash(void)
{
    TEST_ASSERT_NULL(set_create_with_hash(NULL));
}

void test_add_and_contains(void)
{
    TEST_ASSERT_TRUE(set_add(s, "apple"));
    TEST_ASSERT_EQUAL_UINT(1, set_size(s));
    TEST_ASSERT_TRUE(set_contains(s, "apple"));
}

void test_contains_missing(void)
{
    TEST_ASSERT_FALSE(set_contains(s, "nothing"));
}

void test_add_duplicate(void)
{
    TEST_ASSERT_TRUE(set_add(s, "apple"));
    TEST_ASSERT_FALSE(set_add(s, "apple"));
    TEST_ASSERT_EQUAL_UINT(1, set_size(s));
}

void test_element_is_copied(void)
{
    char buf[8] = "abc";

    set_add(s, buf);
    buf[0] = 'x';

    TEST_ASSERT_TRUE(set_contains(s, "abc"));
    TEST_ASSERT_FALSE(set_contains(s, "xbc"));
}

void test_null_element(void)
{
    TEST_ASSERT_FALSE(set_add(s, NULL));
    TEST_ASSERT_FALSE(set_contains(s, NULL));
    TEST_ASSERT_FALSE(set_remove(s, NULL));
    TEST_ASSERT_EQUAL_UINT(0, set_size(s));
}

void test_collisions_keep_all_elements(void)
{
    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_TRUE(set_add(c, names[i]));
    }
    TEST_ASSERT_FALSE(set_add(c, names[3]));

    TEST_ASSERT_EQUAL_UINT(5, set_size(c));
    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_TRUE(set_contains(c, names[i]));
    }
}

void test_remove(void)
{
    set_add(s, "apple");

    TEST_ASSERT_TRUE(set_remove(s, "apple"));
    TEST_ASSERT_EQUAL_UINT(0, set_size(s));
    TEST_ASSERT_FALSE(set_contains(s, "apple"));
}

void test_remove_missing(void)
{
    set_add(s, "apple");
    TEST_ASSERT_FALSE(set_remove(s, "pear"));
    TEST_ASSERT_EQUAL_UINT(1, set_size(s));
}

void test_add_after_remove(void)
{
    set_add(s, "apple");
    set_remove(s, "apple");

    TEST_ASSERT_TRUE(set_add(s, "apple"));
    TEST_ASSERT_EQUAL_UINT(1, set_size(s));
}

void test_grows_with_many_elements(void)
{
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_TRUE(set_add(s, names[i]));
    }
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_FALSE(set_add(s, names[i]));
    }

    TEST_ASSERT_EQUAL_UINT(100, set_size(s));
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_TRUE(set_contains(s, names[i]));
    }
}

void test_free_null(void)
{
    set_free(NULL);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_create_is_empty);
    RUN_TEST(test_create_with_null_hash);
    RUN_TEST(test_add_and_contains);
    RUN_TEST(test_contains_missing);
    RUN_TEST(test_add_duplicate);
    RUN_TEST(test_element_is_copied);
    RUN_TEST(test_null_element);
    RUN_TEST(test_collisions_keep_all_elements);
    RUN_TEST(test_remove);
    RUN_TEST(test_remove_missing);
    RUN_TEST(test_add_after_remove);
    RUN_TEST(test_grows_with_many_elements);
    RUN_TEST(test_free_null);

    return UNITY_END();
}
