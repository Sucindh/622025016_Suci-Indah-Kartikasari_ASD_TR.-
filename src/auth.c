#include "auth.h"

void auth_init_default_if_empty(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp != NULL) {
        int ch = fgetc(fp);
        fclose(fp);
        if (ch != EOF) {
            return;
        }
    }

    fp = fopen(filename, "w");
    if (fp != NULL) {
        fprintf(fp, "admin|admin123|Staff\n");
        fprintf(fp, "groomer1|groom123|Groomer\n");
        fclose(fp);
    }
}

int auth_load_users(const char *filename, UserAccount users[], int max_users) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return 0;
    }

    char line[256];
    int count = 0;
    while (count < max_users && fgets(line, sizeof(line), fp) != NULL) {
        trim_newline(line);
        if (line[0] == '\0') continue;

        char *u = strtok(line, "|");
        char *p = strtok(NULL, "|");
        char *r = strtok(NULL, "|");
        if (u && p && r) {
            strncpy(users[count].username, u, MAX_USERNAME - 1);
            users[count].username[MAX_USERNAME - 1] = '\0';
            strncpy(users[count].password, p, MAX_PASSWORD - 1);
            users[count].password[MAX_PASSWORD - 1] = '\0';
            strncpy(users[count].role, r, sizeof(users[count].role) - 1);
            users[count].role[sizeof(users[count].role) - 1] = '\0';
            count++;
        }
    }

    fclose(fp);
    return count;
}

int auth_save_user(const char *filename, const UserAccount *user) {
    FILE *fp = fopen(filename, "a");
    if (!fp) {
        printf("[!] Gagal membuka berkas akun %s untuk menyimpan data.\n", filename);
        return 0;
    }
    fprintf(fp, "%s|%s|%s\n", user->username, user->password, user->role);
    fclose(fp);
    return 1;
}

static int username_exists(const UserAccount users[], int count, const char *username) {
    for (int i = 0; i < count; i++) {
        if (str_casecmp_custom(users[i].username, username) == 0) {
            return 1;
        }
    }
    return 0;
}

int auth_register(const char *filename, UserAccount users[], int *count) {
    if (*count >= MAX_USERS) {
        printf("[!] Kapasitas maksimum akun (%d) telah tercapai.\n", MAX_USERS);
        return 0;
    }

    UserAccount new_user;
    printf("\n=== REGISTER AKUN BARU MEOW&BARK ===\n");
    read_token_no_space("Masukkan username baru (tanpa spasi): ", new_user.username, sizeof(new_user.username));

    if (username_exists(users, *count, new_user.username)) {
        printf("[!] Username '%s' sudah terdaftar. Silakan gunakan username lain.\n", new_user.username);
        return 0;
    }

    read_token_no_space("Masukkan password (tanpa spasi): ", new_user.password, sizeof(new_user.password));
    if (strlen(new_user.password) < 4) {
        printf("[!] Password minimal 4 karakter.\n");
        return 0;
    }

    int role_choice = read_int_in_range("Pilih peran (1. Staff Kasir, 2. Groomer): ", 1, 2);
    snprintf(new_user.role, sizeof(new_user.role), "%s", (role_choice == 1) ? "Staff" : "Groomer");

    if (!auth_save_user(filename, &new_user)) {
        return 0;
    }

    users[*count] = new_user;
    (*count)++;
    printf("[OK] Akun '%s' (%s) berhasil didaftarkan dan disimpan ke %s.\n",
           new_user.username, new_user.role, filename);
    return 1;
}

int auth_login(const UserAccount users[], int count, char *logged_in_user, size_t size) {
    char input_user[MAX_USERNAME];
    char input_pass[MAX_PASSWORD];

    printf("\n=== LOGIN SISTEM MEOW&BARK ===\n");
    read_token_no_space("Username: ", input_user, sizeof(input_user));
    read_token_no_space("Password: ", input_pass, sizeof(input_pass));

    for (int i = 0; i < count; i++) {
        if (strcmp(users[i].username, input_user) == 0 && strcmp(users[i].password, input_pass) == 0) {
            snprintf(logged_in_user, size, "%s (%s)", users[i].username, users[i].role);
            printf("[OK] Login berhasil! Selamat datang, %s.\n", logged_in_user);
            return 1;
        }
    }

    printf("[!] Login gagal: username atau password tidak sesuai.\n");
    return 0;
}
