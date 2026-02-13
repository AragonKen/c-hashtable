#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>

#include "hashtable.h"

typedef struct item {
    char *key;
    int value;
    struct item *next;
} item_t;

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
    // TODO: free all items member and its next child
    free(ht);
}

unsigned int hash(const char* key, size_t ht_capacity) {
    unsigned int hash_result = 0;
    for (int i = 0; i < strlen(key); i++) {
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

void item_destroy(item_t *item) {
    free(item->key);
    free(item);
}

int ht_put(hashtable_t *ht, const char *key, int value) {
    unsigned int index = hash(key, ht->capacity);

    item_t **current = &(ht->items[index]);
    while (*current != NULL) {
        if (strcmp((*current)->key, key) == 0) {
            (*current)->value = value;
            return 0;
        }

        current = &((*current)->next);
    }

    *current = item_create(key, value);
    ht->item_count += 1;
    return 0;
}

int ht_get(hashtable_t *ht, const char *key, int* out) {
    if (ht == NULL || key == NULL || out == NULL) {
        return 1;
    }
    
    unsigned int index = hash(key, ht->capacity);
    item_t *current = ht->items[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            *out = current->value;
            return 0;
        }

        current = current->next;
    }

    return 1;
}

int ht_remove(hashtable_t *ht, const char *key) {
    unsigned int index = hash(key, ht->capacity);

    if (ht->items[index] == NULL) return 1;

    item_t *current = ht->items[index];
    item_t *prev = NULL;

    while (current != NULL) {
        if (strcmp(key, current->key) == 0) {
            if (prev != NULL) {
                prev->next = current->next;
            } else {
                // the only time prev is null is when the deleted node is the root
                ht->items[index] = current->next;
            }
            item_destroy(current);
            ht->item_count -= 1;
            return 0;
        }

        prev = current;
        current = current->next;
    }

    return 1;
}

size_t ht_size(hashtable_t *ht) {
    return ht->item_count;
}
