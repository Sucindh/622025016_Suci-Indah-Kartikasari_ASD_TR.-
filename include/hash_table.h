#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "common.h"

typedef struct HashEntry {
    int pet_id;
    char pet_name[MAX_NAME];
    char service[MAX_SERVICE];
    int priority;
    struct HashEntry *next;
} HashEntry;

typedef struct {
    HashEntry *buckets[HASH_BUCKETS];
    int total_entries;
} PetHashTable;

unsigned int hash_function_id(int pet_id);
void ht_init(PetHashTable *ht);
int ht_insert(PetHashTable *ht, const PetRecord *rec);
HashEntry *ht_search(const PetHashTable *ht, int pet_id, int *steps_out);
int ht_delete(PetHashTable *ht, int pet_id);
void ht_display(const PetHashTable *ht);
void ht_free(PetHashTable *ht);

#endif
