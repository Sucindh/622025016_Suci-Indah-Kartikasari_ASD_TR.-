#include "hash_table.h"

unsigned int hash_function_id(int pet_id) {
    unsigned int val = (pet_id >= 0) ? (unsigned int)pet_id : (unsigned int)(-pet_id);
    val = (val * 2654435761u) >> 3;
    return val % (unsigned int)HASH_BUCKETS;
}

void ht_init(PetHashTable *ht) {
    for (int i = 0; i < HASH_BUCKETS; i++) {
        ht->buckets[i] = NULL;
    }
    ht->total_entries = 0;
}

int ht_insert(PetHashTable *ht, const PetRecord *rec) {
    unsigned int idx = hash_function_id(rec->id);
    HashEntry *curr = ht->buckets[idx];
    while (curr != NULL) {
        if (curr->pet_id == rec->id) {
            snprintf(curr->pet_name, sizeof(curr->pet_name), "%s", rec->name);
            snprintf(curr->service, sizeof(curr->service), "%s", rec->service);
            curr->priority = rec->priority;
            return 1;
        }
        curr = curr->next;
    }

    HashEntry *entry = (HashEntry *)malloc(sizeof(HashEntry));
    if (!entry) {
        printf("[!] Gagal mengalokasikan memori hash entry.\n");
        return 0;
    }
    entry->pet_id = rec->id;
    snprintf(entry->pet_name, sizeof(entry->pet_name), "%s", rec->name);
    snprintf(entry->service, sizeof(entry->service), "%s", rec->service);
    entry->priority = rec->priority;
    entry->next = ht->buckets[idx];
    ht->buckets[idx] = entry;
    ht->total_entries++;
    return 1;
}

HashEntry *ht_search(const PetHashTable *ht, int pet_id, int *steps_out) {
    unsigned int idx = hash_function_id(pet_id);
    HashEntry *curr = ht->buckets[idx];
    int steps = 0;
    while (curr != NULL) {
        steps++;
        if (curr->pet_id == pet_id) {
            if (steps_out) *steps_out = steps;
            return curr;
        }
        curr = curr->next;
    }
    if (steps_out) *steps_out = steps;
    return NULL;
}

int ht_delete(PetHashTable *ht, int pet_id) {
    unsigned int idx = hash_function_id(pet_id);
    HashEntry *curr = ht->buckets[idx];
    HashEntry *prev = NULL;
    while (curr != NULL) {
        if (curr->pet_id == pet_id) {
            if (prev == NULL) {
                ht->buckets[idx] = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            ht->total_entries--;
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    return 0;
}

void ht_display(const PetHashTable *ht) {
    printf("\n--- HASH TABLE INDEKS CEPAT ID HEWAN (Total: %d, Bucket: %d, Chaining) ---\n",
           ht->total_entries, HASH_BUCKETS);
    for (int i = 0; i < HASH_BUCKETS; i++) {
        if (ht->buckets[i] != NULL) {
            printf("Bucket [%02d]: ", i);
            HashEntry *curr = ht->buckets[i];
            while (curr != NULL) {
                printf("(ID:%d | %s | %s)", curr->pet_id, curr->pet_name, curr->service);
                if (curr->next != NULL) printf(" -> ");
                curr = curr->next;
            }
            printf("\n");
        }
    }
}

void ht_free(PetHashTable *ht) {
    for (int i = 0; i < HASH_BUCKETS; i++) {
        HashEntry *curr = ht->buckets[i];
        while (curr != NULL) {
            HashEntry *next = curr->next;
            free(curr);
            curr = next;
        }
        ht->buckets[i] = NULL;
    }
    ht->total_entries = 0;
}
