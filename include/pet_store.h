#ifndef PET_STORE_H
#define PET_STORE_H

#include "common.h"

typedef struct {
    PetRecord *items;
    int count;
    int capacity;
    int next_id;
} PetCatalog;

void catalog_init(PetCatalog *cat, int initial_capacity);
void catalog_free(PetCatalog *cat);
int catalog_ensure_capacity(PetCatalog *cat, int needed);
int catalog_load_from_file(PetCatalog *cat, const char *filename);
int catalog_save_to_file(const PetCatalog *cat, const char *filename);
void catalog_seed_default(PetCatalog *cat);
int catalog_add_pet(PetCatalog *cat, const PetRecord *rec);
void catalog_display_all(const PetCatalog *cat);

/* Topik 3: Sorting buatan sendiri (tanpa qsort) */
void catalog_sort_bubble(PetCatalog *cat, int sort_by, int descending);
void catalog_sort_selection(PetCatalog *cat, int sort_by, int descending);

/* Topik 5: Searching buatan sendiri (tanpa bsearch) */
int catalog_sequential_search_by_id(const PetCatalog *cat, int target_id);
void catalog_sequential_search_by_name(const PetCatalog *cat, const char *keyword);
int catalog_binary_search_by_id(const PetCatalog *cat, int target_id);

#endif
