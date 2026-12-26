#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdbool.h>
#include <stddef.h>

typedef struct HashNode HashNode;

struct HashNode {
    char *key;
    long value;
    HashNode *next;
};

typedef struct {
    HashNode **buckets;
    size_t size;
    size_t capacity;
} HashTable;

bool ht_init(HashTable *table);
void ht_destroy(HashTable *table);

bool ht_insert(HashTable *table, const char *key, long value);
bool ht_get(const HashTable *table, const char *key, long *out);
bool ht_remove(HashTable *table, const char *key);

#endif // HASH_TABLE_H
