#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "hashtable.h"

/* ===== test helpers ===== */
#define TEST(name) \
    do { printf("[TEST] %s...\n", name); } while (0)

#define PASS() \
    do { printf("  -> PASS\n\n"); } while (0)

/* ===== tests ===== */

static void test_create_destroy(void) {
    TEST("create / destroy");

    hashtable_t *ht = ht_create(16);
    assert(ht != NULL);
    assert(ht_size(ht) == 0);

    ht_destroy(ht);
    ht_destroy(NULL); /* must not crash */

    PASS();
}

static void test_basic_put_get(void) {
    TEST("basic put/get");

    hashtable_t *ht = ht_create(8);
    int out = 0;

    assert(ht_put(ht, "a", 1) == 0);
    assert(ht_size(ht) == 1);

    assert(ht_get(ht, "a", &out) == 0);
    assert(out == 1);

    ht_destroy(ht);
    PASS();
}

static void test_multiple_puts(void) {
    TEST("multiple puts");

    hashtable_t *ht = ht_create(8);

    ht_put(ht, "a", 1);
    ht_put(ht, "b", 2);
    ht_put(ht, "c", 3);

    assert(ht_size(ht) == 3);

    ht_destroy(ht);
    PASS();
}

static void test_duplicate_key_overwrite(void) {
    TEST("duplicate key overwrite");

    hashtable_t *ht = ht_create(8);
    int out;

    ht_put(ht, "dup", 10);
    ht_put(ht, "dup", 20);

    assert(ht_size(ht) == 1);
    assert(ht_get(ht, "dup", &out) == 0);
    assert(out == 20);

    ht_destroy(ht);
    PASS();
}

static void test_get_edge_cases(void) {
    TEST("get edge cases");

    hashtable_t *ht = ht_create(8);
    int out = 1234;

    assert(ht_get(ht, "missing", &out) != 0);
    assert(ht_get(ht, "missing", NULL) != 0);
    assert(ht_get(NULL, "a", &out) != 0);
    assert(ht_get(ht, NULL, &out) != 0);

    ht_destroy(ht);
    PASS();
}

static void test_remove(void) {
    TEST("remove");

    hashtable_t *ht = ht_create(8);

    ht_put(ht, "x", 42);
    assert(ht_size(ht) == 1);

    assert(ht_remove(ht, "x") == 0);
    assert(ht_size(ht) == 0);

    assert(ht_remove(ht, "x") != 0);
    assert(ht_remove(ht, "missing") != 0);

    ht_destroy(ht);
    PASS();
}

static void test_collisions(void) {
    TEST("collision handling");

    hashtable_t *ht = ht_create(2); /* force collisions */
    int out;

    ht_put(ht, "a", 1);
    ht_put(ht, "b", 2);
    ht_put(ht, "c", 3);
    ht_put(ht, "d", 4);

    assert(ht_size(ht) == 4);

    assert(ht_get(ht, "a", &out) == 0);
    assert(ht_get(ht, "b", &out) == 0);
    assert(ht_get(ht, "c", &out) == 0);
    assert(ht_get(ht, "d", &out) == 0);

    ht_destroy(ht);
    PASS();
}

static void test_remove_with_collisions(void) {
    TEST("remove with collisions (tombstone test)");

    hashtable_t *ht = ht_create(2);
    int out;

    ht_put(ht, "a", 1);
    ht_put(ht, "b", 2);
    ht_put(ht, "c", 3);

    assert(ht_remove(ht, "b") == 0);
    assert(ht_size(ht) == 2);

    assert(ht_get(ht, "a", &out) == 0);
    assert(ht_get(ht, "c", &out) == 0);
    assert(ht_get(ht, "b", &out) != 0);

    ht_destroy(ht);
    PASS();
}

static void test_string_edge_cases(void) {
    TEST("string edge cases");

    hashtable_t *ht = ht_create(8);
    int out;

    /* empty string */
    ht_put(ht, "", 123);
    assert(ht_get(ht, "", &out) == 0);
    assert(out == 123);

    /* long key */
    char longkey[4096];
    memset(longkey, 'a', sizeof(longkey) - 1);
    longkey[sizeof(longkey) - 1] = '\0';

    ht_put(ht, longkey, 99);
    assert(ht_get(ht, longkey, &out) == 0);
    assert(out == 99);

    /* same prefix */
    ht_put(ht, "key", 1);
    ht_put(ht, "key1", 2);
    ht_put(ht, "key2", 3);

    assert(ht_get(ht, "key", &out) == 0);
    assert(ht_get(ht, "key1", &out) == 0);
    assert(ht_get(ht, "key2", &out) == 0);

    ht_destroy(ht);
    PASS();
}

static void test_stress(void) {
    TEST("stress test");

    hashtable_t *ht = ht_create(128);
    char key[64];
    int out;

    for (int i = 0; i < 10000; i++) {
        sprintf(key, "key_%d", i);
        assert(ht_put(ht, key, i) == 0);
    }

    assert(ht_size(ht) == 10000);

    for (int i = 0; i < 10000; i++) {
        sprintf(key, "key_%d", i);
        assert(ht_get(ht, key, &out) == 0);
        assert(out == i);
    }

    for (int i = 0; i < 5000; i++) {
        sprintf(key, "key_%d", i);
        assert(ht_remove(ht, key) == 0);
    }

    assert(ht_size(ht) == 5000);

    ht_destroy(ht);
    PASS();
}

/* ===== main ===== */

int main(void) {
    printf("==== HASHTABLE TEST SUITE START ====\n\n");

    test_create_destroy();
    test_basic_put_get();
    test_multiple_puts();
    test_duplicate_key_overwrite();
    test_get_edge_cases();
    test_remove();
    test_collisions();
    test_remove_with_collisions();
    test_string_edge_cases();
    test_stress();

    printf("==== ALL TESTS PASSED ====\n");
    return 0;
}
