#include "pet_store.h"

void catalog_init(PetCatalog *cat, int initial_capacity) {
    if (initial_capacity < 4) {
        initial_capacity = 4;
    }
    cat->items = (PetRecord *)malloc((size_t)initial_capacity * sizeof(PetRecord));
    cat->count = 0;
    cat->capacity = (cat->items != NULL) ? initial_capacity : 0;
    cat->next_id = 101;
}

void catalog_free(PetCatalog *cat) {
    if (!cat) return;
    free(cat->items);
    cat->items = NULL;
    cat->count = 0;
    cat->capacity = 0;
}

int catalog_ensure_capacity(PetCatalog *cat, int needed) {
    if (needed <= cat->capacity) {
        return 1;
    }
    int new_cap = (cat->capacity > 0) ? cat->capacity * 2 : 8;
    while (new_cap < needed) {
        new_cap *= 2;
    }
    PetRecord *resized = (PetRecord *)realloc(cat->items, (size_t)new_cap * sizeof(PetRecord));
    if (!resized) {
        printf("[!] Alokasi memori dinamis gagal saat memperluas katalog.\n");
        return 0;
    }
    cat->items = resized;
    cat->capacity = new_cap;
    return 1;
}

void catalog_seed_default(PetCatalog *cat) {
    PetRecord seeds[] = {
        {101, "Mochi", "Kucing", "Full Grooming", 2, 45, 110000.0, "2026-11-26"},
        {102, "Bruno", "Anjing", "Bath & Brush", 1, 35, 85000.0, "2026-11-26"},
        {103, "Luna", "Kucing", "Medicated Bath", 2, 40, 125000.0, "2026-11-26"},
        {104, "Rocky", "Anjing", "Full Grooming", 1, 60, 145000.0, "2026-11-26"},
        {105, "Nori", "Kucing", "Nail & Ear Care", 1, 20, 55000.0, "2026-11-26"},
        {106, "Milo", "Anjing", "Full Grooming", 2, 50, 130000.0, "2026-11-26"}
    };
    for (size_t i = 0; i < sizeof(seeds) / sizeof(seeds[0]); i++) {
        catalog_add_pet(cat, &seeds[i]);
    }
}

int catalog_load_from_file(PetCatalog *cat, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return 0;
    }

    char line[512];
    int loaded = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        trim_newline(line);
        if (line[0] == '\0') continue;

        PetRecord rec;
        char *tok_id = strtok(line, "|");
        char *tok_name = strtok(NULL, "|");
        char *tok_species = strtok(NULL, "|");
        char *tok_service = strtok(NULL, "|");
        char *tok_prio = strtok(NULL, "|");
        char *tok_min = strtok(NULL, "|");
        char *tok_fee = strtok(NULL, "|");
        char *tok_date = strtok(NULL, "|");

        if (tok_id && tok_name && tok_species && tok_service && tok_prio && tok_min && tok_fee && tok_date) {
            rec.id = atoi(tok_id);
            snprintf(rec.name, sizeof(rec.name), "%s", tok_name);
            snprintf(rec.species, sizeof(rec.species), "%s", tok_species);
            snprintf(rec.service, sizeof(rec.service), "%s", tok_service);
            rec.priority = atoi(tok_prio);
            rec.estimated_min = atoi(tok_min);
            rec.fee = atof(tok_fee);
            snprintf(rec.check_in_date, sizeof(rec.check_in_date), "%s", tok_date);

            if (catalog_ensure_capacity(cat, cat->count + 1)) {
                cat->items[cat->count] = rec;
                cat->count++;
                if (rec.id >= cat->next_id) {
                    cat->next_id = rec.id + 1;
                }
                loaded++;
            }
        }
    }

    fclose(fp);
    return loaded;
}

int catalog_save_to_file(const PetCatalog *cat, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("[!] Gagal menyimpan data ke %s.\n", filename);
        return 0;
    }

    for (int i = 0; i < cat->count; i++) {
        const PetRecord *p = &cat->items[i];
        fprintf(fp, "%d|%s|%s|%s|%d|%d|%.2f|%s\n",
                p->id, p->name, p->species, p->service,
                p->priority, p->estimated_min, p->fee, p->check_in_date);
    }

    fclose(fp);
    return 1;
}

int catalog_add_pet(PetCatalog *cat, const PetRecord *rec) {
    if (!catalog_ensure_capacity(cat, cat->count + 1)) {
        return 0;
    }
    cat->items[cat->count] = *rec;
    if (cat->items[cat->count].id <= 0) {
        cat->items[cat->count].id = cat->next_id;
    }
    if (cat->items[cat->count].id >= cat->next_id) {
        cat->next_id = cat->items[cat->count].id + 1;
    }
    cat->count++;
    return 1;
}

void catalog_display_all(const PetCatalog *cat) {
    printf("\n--- DAFTAR DATA HEWAN & LAYANAN GROOMING (%d data) ---\n", cat->count);
    if (cat->count == 0) {
        printf("Belum ada data hewan terdaftar.\n");
        return;
    }
    for (int i = 0; i < cat->count; i++) {
        printf("%2d. ", i + 1);
        print_pet_row(&cat->items[i]);
    }
}

static int compare_pet_records(const PetRecord *a, const PetRecord *b, int sort_by, int descending) {
    int cmp = 0;
    if (sort_by == 1) {
        /* Sort berdasarkan ID */
        if (a->id < b->id) cmp = -1;
        else if (a->id > b->id) cmp = 1;
    } else if (sort_by == 2) {
        /* Sort berdasarkan Biaya */
        if (a->fee < b->fee) cmp = -1;
        else if (a->fee > b->fee) cmp = 1;
    } else {
        /* Sort berdasarkan Nama Hewan */
        cmp = str_casecmp_custom(a->name, b->name);
    }
    return descending ? -cmp : cmp;
}

static void swap_pet_records(PetRecord *a, PetRecord *b) {
    PetRecord temp = *a;
    *a = *b;
    *b = temp;
}

/* Algoritma 1: Bubble Sort buatan sendiri */
void catalog_sort_bubble(PetCatalog *cat, int sort_by, int descending) {
    if (cat->count < 2) return;
    for (int i = 0; i < cat->count - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < cat->count - 1 - i; j++) {
            if (compare_pet_records(&cat->items[j], &cat->items[j + 1], sort_by, descending) > 0) {
                swap_pet_records(&cat->items[j], &cat->items[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

/* Algoritma 2: Selection Sort buatan sendiri */
void catalog_sort_selection(PetCatalog *cat, int sort_by, int descending) {
    if (cat->count < 2) return;
    for (int i = 0; i < cat->count - 1; i++) {
        int target_idx = i;
        for (int j = i + 1; j < cat->count; j++) {
            if (compare_pet_records(&cat->items[j], &cat->items[target_idx], sort_by, descending) < 0) {
                target_idx = j;
            }
        }
        if (target_idx != i) {
            swap_pet_records(&cat->items[i], &cat->items[target_idx]);
        }
    }
}

/* Sequential Search berdasarkan ID */
int catalog_sequential_search_by_id(const PetCatalog *cat, int target_id) {
    for (int i = 0; i < cat->count; i++) {
        if (cat->items[i].id == target_id) {
            return i;
        }
    }
    return -1;
}

/* Sequential Search berdasarkan Nama Hewan (mendukung pencocokan kata kunci) */
void catalog_sequential_search_by_name(const PetCatalog *cat, const char *keyword) {
    int found = 0;
    char lower_key[MAX_NAME];
    snprintf(lower_key, sizeof(lower_key), "%s", keyword);
    for (size_t i = 0; lower_key[i] != '\0'; i++) {
        if (lower_key[i] >= 'A' && lower_key[i] <= 'Z') {
            lower_key[i] = (char)(lower_key[i] - 'A' + 'a');
        }
    }

    for (int i = 0; i < cat->count; i++) {
        char lower_name[MAX_NAME];
        snprintf(lower_name, sizeof(lower_name), "%s", cat->items[i].name);
        for (size_t j = 0; lower_name[j] != '\0'; j++) {
            if (lower_name[j] >= 'A' && lower_name[j] <= 'Z') {
                lower_name[j] = (char)(lower_name[j] - 'A' + 'a');
            }
        }
        if (strstr(lower_name, lower_key) != NULL) {
            print_pet_row(&cat->items[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("[!] Data hewan dengan nama mengandung '%s' tidak ditemukan.\n", keyword);
    }
}

/* Binary Search berdasarkan ID pada array yang sudah terurut ascending ID */
int catalog_binary_search_by_id(const PetCatalog *cat, int target_id) {
    int low = 0;
    int high = cat->count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (cat->items[mid].id == target_id) {
            return mid;
        } else if (cat->items[mid].id < target_id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}
