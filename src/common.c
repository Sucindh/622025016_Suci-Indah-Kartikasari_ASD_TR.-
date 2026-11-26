#include "common.h"

void clear_stdin_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* buang sisa karakter pada buffer */
    }
}

void trim_newline(char *str) {
    if (!str) return;
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[len - 1] = '\0';
        len--;
    }
}

int read_int_in_range(const char *prompt, int min_val, int max_val) {
    char buf[128];
    long val;
    char *endptr;

    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) {
            clearerr(stdin);
            printf("[!] Input tidak valid. Silakan coba lagi.\n");
            continue;
        }
        trim_newline(buf);
        if (buf[0] == '\0') {
            printf("[!] Input tidak boleh kosong. Masukkan angka (%d-%d).\n", min_val, max_val);
            continue;
        }
        val = strtol(buf, &endptr, 10);
        while (*endptr == ' ' || *endptr == '\t') {
            endptr++;
        }
        if (*endptr != '\0') {
            printf("[!] Input harus berupa bilangan bulat. Silakan coba lagi.\n");
            continue;
        }
        if (val < min_val || val > max_val) {
            printf("[!] Pilihan di luar rentang (%d sampai %d). Silakan coba lagi.\n", min_val, max_val);
            continue;
        }
        return (int)val;
    }
}

double read_double_min(const char *prompt, double min_val) {
    char buf[128];
    double val;
    char *endptr;

    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) {
            clearerr(stdin);
            printf("[!] Input tidak valid. Silakan coba lagi.\n");
            continue;
        }
        trim_newline(buf);
        if (buf[0] == '\0') {
            printf("[!] Input tidak boleh kosong.\n");
            continue;
        }
        val = strtod(buf, &endptr);
        while (*endptr == ' ' || *endptr == '\t') {
            endptr++;
        }
        if (*endptr != '\0') {
            printf("[!] Input harus berupa angka yang valid.\n");
            continue;
        }
        if (val < min_val) {
            printf("[!] Nilai minimal adalah %.0f.\n", min_val);
            continue;
        }
        return val;
    }
}

void read_line_non_empty(const char *prompt, char *dest, size_t size) {
    while (1) {
        printf("%s", prompt);
        if (!fgets(dest, (int)size, stdin)) {
            clearerr(stdin);
            printf("[!] Gagal membaca input. Silakan coba lagi.\n");
            continue;
        }
        trim_newline(dest);
        /* Cegah karakter pemisah '|' agar format .txt tetap rapi */
        for (size_t i = 0; dest[i] != '\0'; i++) {
            if (dest[i] == '|') {
                dest[i] = '/';
            }
        }
        if (dest[0] == '\0') {
            printf("[!] Input tidak boleh kosong. Silakan isi kembali.\n");
            continue;
        }
        return;
    }
}

void read_token_no_space(const char *prompt, char *dest, size_t size) {
    while (1) {
        printf("%s", prompt);
        if (!fgets(dest, (int)size, stdin)) {
            clearerr(stdin);
            printf("[!] Gagal membaca input. Silakan coba lagi.\n");
            continue;
        }
        trim_newline(dest);
        if (dest[0] == '\0') {
            printf("[!] Input tidak boleh kosong.\n");
            continue;
        }
        if (strchr(dest, ' ') != NULL || strchr(dest, '\t') != NULL || strchr(dest, '|') != NULL) {
            printf("[!] Input tidak boleh mengandung spasi atau karakter '|'.\n");
            continue;
        }
        return;
    }
}

int str_casecmp_custom(const char *a, const char *b) {
    while (*a && *b) {
        unsigned char ca = (unsigned char)*a;
        unsigned char cb = (unsigned char)*b;
        if (ca >= 'A' && ca <= 'Z') ca = (unsigned char)(ca - 'A' + 'a');
        if (cb >= 'A' && cb <= 'Z') cb = (unsigned char)(cb - 'A' + 'a');
        if (ca != cb) {
            return (int)ca - (int)cb;
        }
        a++;
        b++;
    }
    return (unsigned char)*a - (unsigned char)*b;
}

void print_pet_row(const PetRecord *p) {
    if (!p) return;
    printf("ID: %-3d | Nama: %-14s | Jenis: %-10s | Layanan: %-18s | Prio: %d | Durasi: %2dm | Biaya: Rp%.0f | Tgl: %s\n",
           p->id,
           p->name,
           p->species,
           p->service,
           p->priority,
           p->estimated_min,
           p->fee,
           p->check_in_date);
}
