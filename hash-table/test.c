#include <assert.h>
#include <stdio.h>

#include "hash_table.h"

int main(void)
{
    HashTable table;
    long value;

    assert(ht_init(&table));
    assert(!ht_get(&table, "apple", &value));
    assert(!ht_remove(&table, "apple"));

    assert(ht_insert(&table, "apple", 10));
    assert(ht_insert(&table, "banana", 20));
    assert(ht_insert(&table, "cherry", 30));

    assert(ht_get(&table, "apple", &value));
    assert(value == 10);

    assert(ht_get(&table, "banana", &value));
    assert(value == 20);

    assert(ht_get(&table, "cherry", &value));
    assert(value == 30);

    assert(ht_insert(&table, "apple", 99));
    assert(ht_get(&table, "apple", &value));
    assert(value == 99);

    assert(ht_remove(&table, "banana"));
    assert(!ht_get(&table, "banana", &value));
    assert(!ht_remove(&table, "banana"));

    assert(ht_get(&table, "apple", &value));
    assert(value == 99);

    assert(ht_get(&table, "cherry", &value));
    assert(value == 30);

    assert(ht_remove(&table, "apple"));
    assert(ht_remove(&table, "cherry"));
    assert(!ht_remove(&table, "cherry"));

    for (long i = 0; i < 100; i++) {
        char key[32];
        snprintf(key, sizeof key, "key-%ld", i);
        assert(ht_insert(&table, key, i));
    }

    for (long i = 0; i < 100; i++) {
        char key[32];
        snprintf(key, sizeof key, "key-%ld", i);
        assert(ht_get(&table, key, &value));
        assert(value == i);
    }

    for (long i = 0; i < 50; i++) {
        char key[32];
        snprintf(key, sizeof key, "key-%ld", i);
        assert(ht_remove(&table, key));
    }

    for (long i = 50; i < 100; i++) {
        char key[32];
        snprintf(key, sizeof key, "key-%ld", i);
        assert(ht_get(&table, key, &value));
        assert(value == i);
    }

    ht_destroy(&table);
    ht_destroy(&table);

    printf("All tests pass\n");

    return 0;
}
