#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERNAME 32
#define MAX_PASSWORD 32
#define MAX_NAME 64
#define MAX_SPECIES 24
#define MAX_SERVICE 48
#define MAX_DATE 16
#define MAX_USERS 100
#define MAX_PETS 200
#define MAX_STATIONS 10
#define HASH_BUCKETS 31
#define BST_KEY_LEN 32

#define FILE_USERS "data/users.txt"
#define FILE_PETS "data/pets.txt"
#define FILE_GRAPH "data/graph.txt"

typedef struct {
    int id;
    char name[MAX_NAME];
    char species[MAX_SPECIES];
    char service[MAX_SERVICE];
    int priority;       /* 1 = Reguler, 2 = Prioritas / Medis-Senior */
    int estimated_min;  /* Estimasi durasi grooming (menit) */
    double fee;         /* Biaya layanan (IDR) */
    char check_in_date[MAX_DATE];
} PetRecord;

/* Input safety & string helpers */
void clear_stdin_buffer(void);
int read_int_in_range(const char *prompt, int min_val, int max_val);
double read_double_min(const char *prompt, double min_val);
void read_line_non_empty(const char *prompt, char *dest, size_t size);
void read_token_no_space(const char *prompt, char *dest, size_t size);
int str_casecmp_custom(const char *a, const char *b);
void trim_newline(char *str);
void print_pet_row(const PetRecord *p);

#endif
