#include "common.h"
#include "auth.h"
#include "pet_store.h"
#include "queue_stack.h"
#include "hash_table.h"
#include "bst_index.h"
#include "station_graph.h"

static void sync_indexes_from_catalog(const PetCatalog *cat, PetHashTable *ht, BSTNode **bst_root) {
    ht_free(ht);
    ht_init(ht);
    bst_free(*bst_root);
    *bst_root = NULL;

    for (int i = 0; i < cat->count; i++) {
        int dummy = 0;
        ht_insert(ht, &cat->items[i]);
        *bst_root = bst_insert(*bst_root, &cat->items[i], &dummy);
    }
}

static void handle_add_pet(PetCatalog *cat, PetHashTable *ht, BSTNode **bst_root, ActionStack *history) {
    PetRecord rec;
    memset(&rec, 0, sizeof(rec));
    rec.id = cat->next_id;

    printf("\n=== TAMBAH DATA HEWAN & LAYANAN ===\n");
    read_line_non_empty("Nama hewan: ", rec.name, sizeof(rec.name));

    int sp = read_int_in_range("Jenis hewan (1. Kucing, 2. Anjing, 3. Kelinci): ", 1, 3);
    snprintf(rec.species, sizeof(rec.species), "%s", (sp == 1) ? "Kucing" : (sp == 2) ? "Anjing" : "Kelinci");

    int srv = read_int_in_range("Paket layanan (1. Full Grooming, 2. Bath & Brush, 3. Medicated Bath, 4. Nail & Ear Care): ", 1, 4);
    if (srv == 1) {
        snprintf(rec.service, sizeof(rec.service), "Full Grooming");
        rec.estimated_min = 50;
        rec.fee = 125000.0;
    } else if (srv == 2) {
        snprintf(rec.service, sizeof(rec.service), "Bath & Brush");
        rec.estimated_min = 35;
        rec.fee = 85000.0;
    } else if (srv == 3) {
        snprintf(rec.service, sizeof(rec.service), "Medicated Bath");
        rec.estimated_min = 45;
        rec.fee = 135000.0;
    } else {
        snprintf(rec.service, sizeof(rec.service), "Nail & Ear Care");
        rec.estimated_min = 20;
        rec.fee = 55000.0;
    }

    rec.priority = read_int_in_range("Prioritas antrean (1. Reguler, 2. Prioritas/Medis-Senior): ", 1, 2);
    read_line_non_empty("Tanggal masuk (YYYY-MM-DD): ", rec.check_in_date, sizeof(rec.check_in_date));

    if (!catalog_add_pet(cat, &rec)) {
        return;
    }

    const PetRecord *added = &cat->items[cat->count - 1];
    int inserted_bst = 0;
    ht_insert(ht, added);
    *bst_root = bst_insert(*bst_root, added, &inserted_bst);

    HistoryEvent ev;
    snprintf(ev.action_type, sizeof(ev.action_type), "ADD");
    ev.snapshot = *added;
    stack_push(history, &ev);

    catalog_save_to_file(cat, FILE_PETS);
    printf("[OK] Data hewan '%s' (ID: %d) berhasil ditambahkan.\n", added->name, added->id);
}

static void handle_sorting_menu(PetCatalog *cat) {
    if (cat->count == 0) {
        printf("[!] Tidak ada data hewan untuk diurutkan.\n");
        return;
    }
    printf("\n=== PENGURUTAN DATA (SORTING BUATAN SENDIRI) ===\n");
    int algo = read_int_in_range("Pilih algoritma (1. Bubble Sort, 2. Selection Sort): ", 1, 2);
    int field = read_int_in_range("Urutkan berdasarkan (1. ID Hewan, 2. Biaya Layanan, 3. Nama Hewan): ", 1, 3);
    int dir = read_int_in_range("Arah urutan (1. Ascending, 2. Descending): ", 1, 2);
    int desc = (dir == 2) ? 1 : 0;

    if (algo == 1) {
        catalog_sort_bubble(cat, field, desc);
        printf("[OK] Data berhasil diurutkan dengan Bubble Sort (%s).\n", desc ? "Descending" : "Ascending");
    } else {
        catalog_sort_selection(cat, field, desc);
        printf("[OK] Data berhasil diurutkan dengan Selection Sort (%s).\n", desc ? "Descending" : "Ascending");
    }
    catalog_display_all(cat);
}

static void handle_searching_menu(PetCatalog *cat, const PetHashTable *ht, BSTNode *bst_root) {
    if (cat->count == 0) {
        printf("[!] Katalog hewan kosong.\n");
        return;
    }

    printf("\n=== PENCARIAN DATA (SEQUENTIAL, BINARY, HASH & BST) ===\n");
    printf("1. Sequential Search berdasarkan Nama Hewan\n");
    printf("2. Binary Search berdasarkan ID Hewan (otomatis urut ID ascending)\n");
    printf("3. Hash Table Lookup berdasarkan ID Hewan\n");
    printf("4. BST Search berdasarkan ID Hewan\n");
    int mode = read_int_in_range("Pilih metode pencarian (1-4): ", 1, 4);

    if (mode == 1) {
        char key[MAX_NAME];
        read_line_non_empty("Masukkan nama/kata kunci hewan: ", key, sizeof(key));
        catalog_sequential_search_by_name(cat, key);
    } else if (mode == 2) {
        int target_id = read_int_in_range("Masukkan ID hewan: ", 1, 100000);
        catalog_sort_bubble(cat, 1, 0);
        int idx = catalog_binary_search_by_id(cat, target_id);
        if (idx >= 0) {
            printf("[FOUND - Binary Search] ");
            print_pet_row(&cat->items[idx]);
        } else {
            printf("[!] Hewan dengan ID %d tidak ditemukan.\n", target_id);
        }
    } else if (mode == 3) {
        int target_id = read_int_in_range("Masukkan ID hewan: ", 1, 100000);
        int steps = 0;
        HashEntry *res = ht_search(ht, target_id, &steps);
        if (res) {
            printf("[FOUND - Hash Bucket %u, %d langkah] ID: %d | Nama: %s | Layanan: %s | Prio: %d\n",
                   hash_function_id(target_id), steps, res->pet_id, res->pet_name, res->service, res->priority);
        } else {
            printf("[!] ID %d tidak ditemukan pada Hash Table (%d langkah pengecekan).\n", target_id, steps);
        }
    } else {
        int target_id = read_int_in_range("Masukkan ID hewan: ", 1, 100000);
        int cmp = 0;
        BSTNode *node = bst_search(bst_root, target_id, &cmp);
        if (node) {
            printf("[FOUND - BST Search, %d perbandingan] ID: %d | Nama: %s | Jenis: %s | Biaya: Rp%.0f\n",
                   cmp, node->key_id, node->pet_name, node->species, node->fee);
        } else {
            printf("[!] ID %d tidak ditemukan pada BST (%d perbandingan).\n", target_id, cmp);
        }
    }
}

static void handle_queue_and_stack_menu(PetCatalog *cat, GroomingQueue *q, ActionStack *history,
                                        PetHashTable *ht, BSTNode **bst_root) {
    printf("\n=== ANTREAN GROOMING (QUEUE) & RIWAYAT (STACK) ===\n");
    printf("1. Masukkan Hewan ke Antrean Grooming (Enqueue)\n");
    printf("2. Proses / Layani Hewan Terdepan (Dequeue)\n");
    printf("3. Lihat Antrean Grooming Aktif\n");
    printf("4. Lihat Stack Riwayat Aktivitas\n");
    printf("5. Undo Aktivitas Terakhir (Pop Stack)\n");
    int ch = read_int_in_range("Pilih aksi (1-5): ", 1, 5);

    if (ch == 1) {
        if (cat->count == 0) {
            printf("[!] Belum ada data hewan. Tambah data hewan terlebih dahulu.\n");
            return;
        }
        catalog_display_all(cat);
        int target_id = read_int_in_range("Masukkan ID hewan yang masuk antrean: ", 1, 100000);
        int idx = catalog_sequential_search_by_id(cat, target_id);
        if (idx < 0) {
            printf("[!] ID hewan %d tidak ditemukan.\n", target_id);
            return;
        }
        if (queue_enqueue(q, &cat->items[idx])) {
            HistoryEvent ev;
            snprintf(ev.action_type, sizeof(ev.action_type), "ENQUEUE");
            ev.snapshot = cat->items[idx];
            stack_push(history, &ev);
            printf("[OK] '%s' (ID: %d) masuk ke antrean grooming.\n", cat->items[idx].name, cat->items[idx].id);
        }
    } else if (ch == 2) {
        PetRecord served;
        if (queue_dequeue(q, &served)) {
            HistoryEvent ev;
            snprintf(ev.action_type, sizeof(ev.action_type), "DEQUEUE");
            ev.snapshot = served;
            stack_push(history, &ev);
            printf("[SELESAI] Hewan '%s' (ID: %d) telah selesai dilayani pada '%s'.\n",
                   served.name, served.id, served.service);
        } else {
            printf("[!] Antrean grooming kosong, tidak ada hewan untuk dilayani.\n");
        }
    } else if (ch == 3) {
        queue_display(q);
    } else if (ch == 4) {
        stack_display(history);
    } else {
        HistoryEvent last_ev;
        if (!stack_pop(history, &last_ev)) {
            printf("[!] Stack riwayat kosong, tidak ada aksi yang dapat di-undo.\n");
            return;
        }
        if (strcmp(last_ev.action_type, "ENQUEUE") == 0) {
            if (queue_remove_last_by_id(q, last_ev.snapshot.id)) {
                printf("[UNDO ENQUEUE] '%s' (ID: %d) berhasil dikeluarkan kembali dari antrean grooming.\n",
                       last_ev.snapshot.name, last_ev.snapshot.id);
            } else {
                printf("[UNDO ENQUEUE] '%s' (ID: %d) sudah tidak berada di dalam antrean aktif.\n",
                       last_ev.snapshot.name, last_ev.snapshot.id);
            }
        } else if (strcmp(last_ev.action_type, "DEQUEUE") == 0) {
            queue_enqueue(q, &last_ev.snapshot);
            printf("[UNDO DEQUEUE] '%s' (ID: %d) dikembalikan ke antrean grooming.\n",
                   last_ev.snapshot.name, last_ev.snapshot.id);
        } else if (strcmp(last_ev.action_type, "ADD") == 0) {
            int idx = catalog_sequential_search_by_id(cat, last_ev.snapshot.id);
            if (idx >= 0) {
                for (int i = idx; i < cat->count - 1; i++) {
                    cat->items[i] = cat->items[i + 1];
                }
                cat->count--;
                catalog_save_to_file(cat, FILE_PETS);
                sync_indexes_from_catalog(cat, ht, bst_root);
                printf("[UNDO ADD] Data hewan '%s' (ID: %d) dibatalkan dan dihapus.\n",
                       last_ev.snapshot.name, last_ev.snapshot.id);
            }
        }
    }
}

static void handle_bst_menu(BSTNode **bst_root, const PetCatalog *cat) {
    printf("\n=== INDEKS HIRARKIS BINARY SEARCH TREE (BST) ===\n");
    printf("1. Traversal In-Order (Terurut naik berdasarkan ID)\n");
    printf("2. Traversal Pre-Order\n");
    printf("3. Traversal Post-Order\n");
    printf("4. Hapus Node ID pada BST\n");
    printf("5. Bangun Ulang BST dari Katalog\n");
    int ch = read_int_in_range("Pilih operasi BST (1-5): ", 1, 5);

    if (ch == 1) {
        printf("\n[In-Order Traversal]:\n");
        if (!*bst_root) printf("(BST kosong)\n");
        else { bst_inorder(*bst_root); printf("\n"); }
    } else if (ch == 2) {
        printf("\n[Pre-Order Traversal]:\n");
        if (!*bst_root) printf("(BST kosong)\n");
        else { bst_preorder(*bst_root); printf("\n"); }
    } else if (ch == 3) {
        printf("\n[Post-Order Traversal]:\n");
        if (!*bst_root) printf("(BST kosong)\n");
        else { bst_postorder(*bst_root); printf("\n"); }
    } else if (ch == 4) {
        int del_id = read_int_in_range("Masukkan ID node yang ingin dihapus dari BST: ", 1, 100000);
        int deleted = 0;
        *bst_root = bst_delete(*bst_root, del_id, &deleted);
        if (deleted) {
            printf("[OK] Node dengan ID %d berhasil dihapus dari BST.\n", del_id);
        } else {
            printf("[!] Node dengan ID %d tidak ditemukan di BST.\n", del_id);
        }
    } else {
        bst_free(*bst_root);
        *bst_root = NULL;
        int dummy = 0;
        for (int i = 0; i < cat->count; i++) {
            *bst_root = bst_insert(*bst_root, &cat->items[i], &dummy);
        }
        printf("[OK] BST berhasil disinkronkan ulang dengan katalog (%d data).\n", cat->count);
    }
}

static void handle_graph_menu(StationGraph *g) {
    printf("\n=== JALUR STASIUN GROOMING (GRAPH: BFS & DFS) ===\n");
    graph_display(g);
    printf("\nDaftar indeks stasiun:\n");
    for (int i = 0; i < g->num_stations; i++) {
        printf("  %d = %s\n", i, g->labels[i]);
    }
    int start_idx = read_int_in_range("Pilih indeks stasiun awal: ", 0, g->num_stations - 1);
    int mode = read_int_in_range("Pilih penelusuran (1. BFS, 2. DFS, 3. Keduanya): ", 1, 3);
    if (mode == 1) {
        graph_bfs(g, start_idx);
    } else if (mode == 2) {
        graph_dfs(g, start_idx);
    } else {
        graph_bfs(g, start_idx);
        graph_dfs(g, start_idx);
    }
}

int main(void) {
    auth_init_default_if_empty(FILE_USERS);

    UserAccount users[MAX_USERS];
    int user_count = auth_load_users(FILE_USERS, users, MAX_USERS);

    PetCatalog catalog;
    catalog_init(&catalog, 16);
    if (catalog_load_from_file(&catalog, FILE_PETS) == 0) {
        catalog_seed_default(&catalog);
        catalog_save_to_file(&catalog, FILE_PETS);
    }

    GroomingQueue queue;
    queue_init(&queue);

    ActionStack history;
    stack_init(&history);

    PetHashTable hash_table;
    ht_init(&hash_table);

    BSTNode *bst_root = NULL;
    sync_indexes_from_catalog(&catalog, &hash_table, &bst_root);

    StationGraph graph;
    if (!graph_load_from_file(&graph, FILE_GRAPH)) {
        graph_init_default(&graph);
        graph_save_to_file(&graph, FILE_GRAPH);
    }

    int running = 1;
    while (running) {
        char active_user[MAX_USERNAME + 24] = "";
        int authenticated = 0;

        while (!authenticated && running) {
            printf("\n====================================================\n");
            printf("   MEOW&BARK: PET SHOP & ANTREAN GROOMING SYSTEM\n");
            printf("====================================================\n");
            printf("1. Login\n");
            printf("2. Register Akun Baru\n");
            printf("3. Keluar Aplikasi\n");

            int auth_choice = read_int_in_range("Pilih menu (1-3): ", 1, 3);
            if (auth_choice == 1) {
                authenticated = auth_login(users, user_count, active_user, sizeof(active_user));
            } else if (auth_choice == 2) {
                auth_register(FILE_USERS, users, &user_count);
            } else {
                running = 0;
            }
        }

        while (authenticated && running) {
            printf("\n----------------------------------------------------\n");
            printf(" Operator aktif: %s\n", active_user);
            printf("----------------------------------------------------\n");
            printf("1. Tambah Data Hewan & Layanan Grooming\n");
            printf("2. Tampilkan Semua Data Hewan\n");
            printf("3. Urutkan Data (Bubble Sort / Selection Sort)\n");
            printf("4. Cari Data (Sequential / Binary / Hash / BST)\n");
            printf("5. Kelola Antrean Grooming (Queue) & Riwayat (Stack)\n");
            printf("6. Kelola Indeks BST (Insert/Search/Delete/Traversal)\n");
            printf("7. Lihat Hash Table Indeks ID\n");
            printf("8. Analisis Jalur Stasiun Grooming (Graph BFS/DFS)\n");
            printf("9. Logout\n");

            int menu_choice = read_int_in_range("Pilih menu (1-9): ", 1, 9);
            switch (menu_choice) {
                case 1:
                    handle_add_pet(&catalog, &hash_table, &bst_root, &history);
                    break;
                case 2:
                    catalog_display_all(&catalog);
                    break;
                case 3:
                    handle_sorting_menu(&catalog);
                    break;
                case 4:
                    handle_searching_menu(&catalog, &hash_table, bst_root);
                    break;
                case 5:
                    handle_queue_and_stack_menu(&catalog, &queue, &history, &hash_table, &bst_root);
                    break;
                case 6:
                    handle_bst_menu(&bst_root, &catalog);
                    break;
                case 7:
                    ht_display(&hash_table);
                    break;
                case 8:
                    handle_graph_menu(&graph);
                    break;
                case 9:
                    printf("[OK] Anda telah logout dari sesi '%s'.\n", active_user);
                    authenticated = 0;
                    break;
                default:
                    printf("[!] Pilihan tidak dikenal.\n");
                    break;
            }
        }
    }

    catalog_save_to_file(&catalog, FILE_PETS);
    graph_save_to_file(&graph, FILE_GRAPH);

    queue_free(&queue);
    stack_free(&history);
    ht_free(&hash_table);
    bst_free(bst_root);
    catalog_free(&catalog);

    printf("Seluruh memori telah dibersihkan. Sampai jumpa di Meow&Bark!\n");
    return 0;
}
