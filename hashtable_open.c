#include <stdlib.h>
#include <stddef.h>
#include <string.h>

#include "hashtable.h"

typedef struct item {
    char *key;
    int value;
    struct item_t *next;
} item_t;

#define DELETED (item_t *)0xFFFFFFFFFFF

typedef struct hashtable {
    item_t **items;
    size_t item_count;
    size_t capacity;
} hashtable_t;

hashtable_t *ht_create(size_t capacity) {
    hashtable_t *ht = malloc(sizeof(hashtable_t));
    ht->capacity = capacity;
    ht->item_count = 0;
    ht->items = malloc(sizeof(item_t *) * ht->capacity);
    for (size_t i = 0; i < capacity; i++) {
        ht->items[i] = NULL;
    }

    return ht;
}

void ht_destroy(hashtable_t *ht) {
    free(ht);
}

unsigned int hash(const char* key, size_t ht_capacity) {
    unsigned int hash_result = 0;
    for (size_t i = 0; i < strlen(key); i++) {
        hash_result += key[i];
        hash_result *= key[i];
    }
    return hash_result % ht_capacity;
}

item_t *item_create(const char* key, int value) {
    item_t *p = malloc(sizeof(item_t));
    p->key = strdup(key);
    p->value = value;
    p->next = NULL;

    return p;
}

void ht_resize(hashtable_t *ht) {
    size_t capacity_new = ht->capacity * 2;
    item_t **items_new = malloc(sizeof(item_t *) * capacity_new);
    for (unsigned int i = 0; i < ht->capacity; i++) {
        items_new[i] = NULL;
    }

    for (unsigned int index_old = 0; index_old < ht->capacity; index_old++) {
        if (ht->items[index_old] == NULL) {
            continue;
        }

        unsigned int index_hash = hash(ht->items[index_old]->key, capacity_new);

        for (unsigned int j = 0; j < capacity_new; j++) {
            unsigned int index_new = (index_hash + j) % capacity_new;
            if (items_new[index_new] == NULL) {
                items_new[index_new] = ht->items[index_old];
                break;
            }
        }
    }

    free(ht->items);
    ht->items = items_new;
    ht->capacity = capacity_new;
}

int ht_put(hashtable_t *ht, const char *key, int value) {
    if (ht->capacity == ht->item_count) {
        ht_resize(ht);
    }

    unsigned int index = hash(key, ht->capacity);

    for (size_t i = 0; i < ht->capacity; i++) {
        unsigned int current_index = (i + index) % ht->capacity;
        if (ht->items[current_index] == NULL || ht->items[current_index] == DELETED) {
            ht->items[current_index] = item_create(key, value);
            ht->item_count += 1;
            return 0;
        }

        if (strcmp((ht->items[current_index])->key, key) == 0) {
            (ht->items[current_index])->value = value;
            return 0;
        }
    }

    return 0;
}

int ht_get(hashtable_t *ht, const char *key, int* out) {
    if (ht == NULL || key == NULL || out == NULL) {
        return 1;
    }

    unsigned int index = hash(key, ht->capacity);
    for (unsigned int i = 0; i < ht->capacity; i++) {
        item_t *current = ht->items[(i + index) % ht->capacity];
        if (current == NULL) {
            return 1;
        }

        if (current == DELETED) continue;

        if (strcmp(current->key, key) == 0) {
            *out = current->value;
            return 0;
        }

    }

    return 1;
}

int ht_remove(hashtable_t *ht, const char *key) {
    unsigned int index = hash(key, ht->capacity);

    for (unsigned int i = 0; i < ht->capacity; i++) {
        unsigned int current_index = (index + i) % ht-> capacity;
        if (ht->items[current_index] == NULL) {
            return 1;
        }

        if (ht->items[current_index] == DELETED) {
            continue;
        }

        if (strcmp(ht->items[current_index]->key, key) == 0) {
            free(ht->items[current_index]->key);
            free(ht->items[current_index]);
            ht->items[current_index] = DELETED;
            ht->item_count -= 1;
            return 0;
        }
    }

    return 1;
}

size_t ht_size(hashtable_t *ht) {
    return ht->item_count;
}
