#ifndef AUTH_H
#define AUTH_H

#include "common.h"

typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    char role[16];
} UserAccount;

void auth_init_default_if_empty(const char *filename);
int auth_load_users(const char *filename, UserAccount users[], int max_users);
int auth_save_user(const char *filename, const UserAccount *user);
int auth_register(const char *filename, UserAccount users[], int *count);
int auth_login(const UserAccount users[], int count, char *logged_in_user, size_t size);

#endif
