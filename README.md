# Meow&Bark: Sistem Manajemen Pet Shop & Antrean Grooming

- Nama          : Suci Indah Kartikasari
- NIM           : 622025016

## Deskripsi Aplikasi
Aplikasi konsol berbasis Bahasa C murni (`100% C`) untuk mengelola katalog hewan peliharaan & paket grooming, antrean grooming prioritas (`Queue`), riwayat & undo aktivitas nyata (`Stack`), pencarian cepat (`Sequential Search`, `Binary Search`, `Hash Table`, dan `Binary Search Tree`), serta analisis jalur antar-stasiun grooming (`Graph` dengan `BFS` dan `DFS`).

## Daftar Fitur & Penerapan Topik 1–8
1. **Autentikasi (`auth.c`):** Register akun baru dengan validasi username unik & input kosong, login permanen berbasis `data/users.txt`, serta logout.
2. **Refreshing C (`common.c`, `main.c`):** Menu modular dengan validasi input berbasis `fgets` + `strtol`/`strtod` agar tahan terhadap input salah tanpa *crash* atau *infinite loop*.
3. **Array, Pointer & File (`pet_store.c`):** Penyimpanan utama menggunakan `struct` dan array dinamis (`malloc`/`realloc`/`free`) dengan persistensi ke berkas `data/pets.txt`.
4. **Sorting (`pet_store.c`):** Implementasi mandiri **Bubble Sort** dan **Selection Sort** dengan opsi *Ascending* dan *Descending* (tanpa `qsort`).
5. **Stack & Queue (`queue_stack.c`):** *Priority Queue* linked-list untuk antrean grooming (`enqueue`, `dequeue`, `queue_remove_last_by_id`) dan *Stack* linked-list untuk riwayat serta fitur `Undo` nyata untuk aksi `ADD`, `ENQUEUE`, dan `DEQUEUE`.
6. **Searching (`pet_store.c`):** **Sequential Search** (ID & nama) dan **Binary Search** (ID terurut), lengkap dengan penanganan data tidak ditemukan.
7. **Hash Table (`hash_table.c`):** Fungsi hash mandiri dengan *separate chaining* untuk pencarian cepat berbasis ID unik.
8. **Tree (`bst_index.c`):** *Binary Search Tree* dengan operasi `insert`, `search`, `delete`, serta traversal `pre-order`, `in-order`, dan `post-order`.
9. **Graph (`station_graph.c`):** Representasi stasiun grooming dalam *adjacency matrix* tersimpan di `data/graph.txt`, dilengkapi `BFS` dan `DFS`.

## Cara Kompilasi & Menjalankan
```bash
gcc -Wall -Wextra -std=c11 src/*.c -Iinclude -o meow_and_bark
./meow_and_bark
```
*(Di Windows dengan MinGW-w64 / MSYS2 UCRT64: `gcc -Wall -Wextra -std=c11 src/*.c -Iinclude -o meow_and_bark.exe` lalu jalankan `./meow_and_bark.exe`)*
