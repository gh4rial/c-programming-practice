#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "hash_table.h"

static bool ht_resize(HashTable *table);

bool ht_init(HashTable *table)
{
    if (!table) {
        return false;
    }

    size_t capacity = 16;

    HashNode **buckets = calloc(capacity, sizeof *buckets);
    if (!buckets) {
        return false;
    }

    table->buckets = buckets;
    table->size = 0;
    table->capacity = capacity;

    return true;
}

void ht_destroy(HashTable *table)
{
    if (!table) {
        return;
    }

    for (size_t i = 0; i < table->capacity; i++) {
        HashNode *tmp;

        for (HashNode *p = table->buckets[i]; p != NULL; p = tmp) {
            tmp = p->next;
            free(p->key);
            free(p);
        }
    }

    free(table->buckets);
    table->buckets = NULL;
    table->size = 0;
    table->capacity = 0;
}

static size_t hash_key(const char *key)
{
    size_t key_len = strlen(key);
    size_t hash = 5381;

    for (size_t i = 0; i < key_len; i++) {
        hash = hash * 33 + (unsigned char)key[i];
    }

    return hash;
}

bool ht_insert(HashTable *table, const char *key, long value)
{
    if (!table || !table->buckets || !table->capacity || !key) {
        return false;
    }

    size_t index = hash_key(key) % table->capacity;

    for (HashNode *p = table->buckets[index]; p != NULL; p = p->next) {
        if (!strcmp(key, p->key)) {
            p->value = value;
            return true;
        }
    }

    size_t threshold = table->capacity - table->capacity / 4;

    if (table->size >= threshold) {
        if (!ht_resize(table)) {
            return false;
        }

        index = hash_key(key) % table->capacity;
    }


    HashNode *new_node = malloc(sizeof *new_node);
    if (!new_node) {
        return false;
    }

    size_t key_len = strlen(key);

    char *new_key = malloc(key_len+1);
    if (!new_key) {
        free(new_node);
        return false;
    }

    memcpy(new_key, key, key_len);
    new_key[key_len] = '\0';

    new_node->key = new_key;
    new_node->value = value;
    new_node->next = table->buckets[index];
    table->buckets[index] = new_node;

    table->size++;

    return true;
}

bool ht_get(const HashTable *table, const char *key, long *out)
{
    if (!table || !table->buckets || !table->capacity || !key || !out) {
        return false;
    }

    size_t index = hash_key(key) % table->capacity;

    for (HashNode *p = table->buckets[index]; p != NULL; p = p->next) {
        if (!strcmp(key, p->key)) {
            *out = p->value;
            return true;
        }
    }

    return false;
}


bool ht_remove(HashTable *table, const char *key)
{
    if (!table || !table->buckets || !table->capacity || !key) {
        return false;
    }

    size_t index = hash_key(key) % table->capacity;

    HashNode *prev = NULL;
    HashNode *curr = table->buckets[index];

    while (curr != NULL) {
        if (!strcmp(curr->key, key)) {
            if (prev) {
                prev->next = curr->next;
            } else {
                table->buckets[index] = curr->next;
            }

            free(curr->key);
            free(curr);

            table->size--;

            return true;
        }

        prev = curr;
        curr = curr->next;
    }

    return false;
}

static bool ht_resize(HashTable *table)
{
    if (!table || !table->capacity || !table->buckets) {
        return false;
    }

    if (table->capacity > SIZE_MAX/2) {
        return false;
    }

    size_t new_capacity = table->capacity*2;

    HashNode **new_buckets = calloc(new_capacity, sizeof *new_buckets);
    if (!new_buckets) {
        return false;
    }

    for (size_t i = 0; i < table->capacity; i++) {
        HashNode *tmp;

        for (HashNode *p = table->buckets[i]; p != NULL; p = tmp) {
            tmp = p->next;

            size_t index = hash_key(p->key) % new_capacity;

            p->next = new_buckets[index];
            new_buckets[index] = p;
        }
    }

    free(table->buckets);

    table->buckets = new_buckets;
    table->capacity = new_capacity;

    return true;
}

