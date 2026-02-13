typedef struct hashtable hashtable_t;

hashtable_t *ht_create(size_t capacity);
void ht_destroy(hashtable_t *ht);

int ht_put(hashtable_t *ht, const char *key, int value);
int ht_get(hashtable_t *ht, const char *key, int* out);
int ht_remove(hashtable_t *ht, const char *key);
size_t ht_size(hashtable_t *ht);
