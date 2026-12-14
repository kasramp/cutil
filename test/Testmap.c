#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "unity.h"
#include "map.h"

static map *m;
static map *c;
static int values[100];
static char keys[100][16];

static size_t constant_hash(const char *key)
{
    (void)key;
    return 0;
}

void setUp(void)
{
    for (int i = 0; i < 100; i++) {
        values[i] = i;
        snprintf(keys[i], sizeof(keys[i]), "key-%d", i);
    }
    m = map_create();
    TEST_ASSERT_NOT_NULL(m);
    c = map_create_with_hash(constant_hash);
    TEST_ASSERT_NOT_NULL(c);
}

void tearDown(void)
{
    map_free(m);
    map_free(c);
    m = NULL;
    c = NULL;
}

void test_create_is_empty(void)
{
    TEST_ASSERT_EQUAL_UINT(0, map_size(m));
    TEST_ASSERT_EQUAL_UINT(16, map_bucket_count(m));
}

void test_create_with_null_hash(void)
{
    TEST_ASSERT_NULL(map_create_with_hash(NULL));
}

void test_put_and_get(void)
{
    TEST_ASSERT_TRUE(map_put(m, "apple", &values[1]));
    TEST_ASSERT_EQUAL_UINT(1, map_size(m));
    TEST_ASSERT_EQUAL_PTR(&values[1], map_get(m, "apple"));
}

void test_get_missing(void)
{
    TEST_ASSERT_NULL(map_get(m, "nothing"));
    TEST_ASSERT_FALSE(map_contains(m, "nothing"));
}

void test_put_overwrites(void)
{
    map_put(m, "apple", &values[1]);
    TEST_ASSERT_TRUE(map_put(m, "apple", &values[2]));
    TEST_ASSERT_EQUAL_UINT(1, map_size(m));
    TEST_ASSERT_EQUAL_PTR(&values[2], map_get(m, "apple"));
}

void test_key_is_copied(void)
{
    char buf[8] = "abc";

    map_put(m, buf, &values[3]);
    buf[0] = 'x';

    TEST_ASSERT_EQUAL_PTR(&values[3], map_get(m, "abc"));
    TEST_ASSERT_FALSE(map_contains(m, "xbc"));
}

void test_null_value_is_stored(void)
{
    TEST_ASSERT_TRUE(map_put(m, "empty", NULL));
    TEST_ASSERT_TRUE(map_contains(m, "empty"));
    TEST_ASSERT_NULL(map_get(m, "empty"));
}

void test_null_key(void)
{
    TEST_ASSERT_FALSE(map_put(m, NULL, &values[1]));
    TEST_ASSERT_NULL(map_get(m, NULL));
    TEST_ASSERT_FALSE(map_contains(m, NULL));
    TEST_ASSERT_FALSE(map_remove(m, NULL));
    TEST_ASSERT_EQUAL_UINT(0, map_size(m));
}

void test_collisions_keep_all_entries(void)
{
    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_TRUE(map_put(c, keys[i], &values[i]));
    }

    TEST_ASSERT_EQUAL_UINT(5, map_size(c));
    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_EQUAL_PTR(&values[i], map_get(c, keys[i]));
    }
}

void test_remove(void)
{
    map_put(m, "apple", &values[1]);

    TEST_ASSERT_TRUE(map_remove(m, "apple"));
    TEST_ASSERT_EQUAL_UINT(0, map_size(m));
    TEST_ASSERT_FALSE(map_contains(m, "apple"));
}

void test_remove_from_chain(void)
{
    /* the chain is c -> b -> a, newest entry first */
    map_put(c, "a", &values[0]);
    map_put(c, "b", &values[1]);
    map_put(c, "c", &values[2]);

    TEST_ASSERT_TRUE(map_remove(c, "b")); /* middle */
    TEST_ASSERT_EQUAL_PTR(&values[0], map_get(c, "a"));
    TEST_ASSERT_EQUAL_PTR(&values[2], map_get(c, "c"));

    TEST_ASSERT_TRUE(map_remove(c, "c")); /* head */
    TEST_ASSERT_EQUAL_PTR(&values[0], map_get(c, "a"));

    TEST_ASSERT_TRUE(map_remove(c, "a")); /* tail */
    TEST_ASSERT_EQUAL_UINT(0, map_size(c));
}

void test_remove_missing(void)
{
    map_put(m, "apple", &values[1]);
    TEST_ASSERT_FALSE(map_remove(m, "pear"));
    TEST_ASSERT_EQUAL_UINT(1, map_size(m));
}

void test_resize_at_load_factor(void)
{
    for (int i = 0; i < 12; i++) {
        map_put(m, keys[i], &values[i]);
    }
    TEST_ASSERT_EQUAL_UINT(16, map_bucket_count(m));

    map_put(m, keys[12], &values[12]);
    TEST_ASSERT_EQUAL_UINT(32, map_bucket_count(m));
}

void test_resize_keeps_entries(void)
{
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_TRUE(map_put(m, keys[i], &values[i]));
    }

    TEST_ASSERT_EQUAL_UINT(100, map_size(m));
    TEST_ASSERT_TRUE(map_size(m) * 4 <= map_bucket_count(m) * 3);
    for (int i = 0; i < 100; i++) {
        TEST_ASSERT_EQUAL_PTR(&values[i], map_get(m, keys[i]));
    }
}

void test_fnv1a(void)
{
    TEST_ASSERT_TRUE(map_hash_fnv1a("") == (size_t)UINT64_C(0xcbf29ce484222325));
    TEST_ASSERT_TRUE(map_hash_fnv1a("abc") == map_hash_fnv1a("abc"));
    TEST_ASSERT_TRUE(map_hash_fnv1a("a") != map_hash_fnv1a("b"));
}

void test_free_null(void)
{
    map_free(NULL);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_create_is_empty);
    RUN_TEST(test_create_with_null_hash);
    RUN_TEST(test_put_and_get);
    RUN_TEST(test_get_missing);
    RUN_TEST(test_put_overwrites);
    RUN_TEST(test_key_is_copied);
    RUN_TEST(test_null_value_is_stored);
    RUN_TEST(test_null_key);
    RUN_TEST(test_collisions_keep_all_entries);
    RUN_TEST(test_remove);
    RUN_TEST(test_remove_from_chain);
    RUN_TEST(test_remove_missing);
    RUN_TEST(test_resize_at_load_factor);
    RUN_TEST(test_resize_keeps_entries);
    RUN_TEST(test_fnv1a);
    RUN_TEST(test_free_null);

    return UNITY_END();
}
