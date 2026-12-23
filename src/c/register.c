#include "../header/register.h"
#include "../header/interface.h"
#include <ctype.h>

int compare_case_insensitive(const char* a, const char* b) {
    while (*a && *b) {
        if (tolower(*a) != tolower(*b)) return 0;
        a++; b++;
    }
    return *a == *b;
}
boolean is_username_valid(const char* username) {
    if (!username || !username[0]) return false;
    for (int i = 0; username[i]; i++) {
        if (!((username[i] >= 'a' && username[i] <= 'z') ||
              (username[i] >= 'A' && username[i] <= 'Z'))) {
            return false;
        }
    }
    return true;
    
}

void register_pasien(ListUser *lUser, User *new_user) {
    char username[MAX_FIELD];
    char password[MAX_FIELD];

    // Input username
    printf("masukkan username: \n");
    if (scanf("%127s", username) != 1) {
        bersihkan_buffer();
        return;
    }

    if (!is_username_valid(username)) {
        printf("Format username tidak valid.\n");
        bersihkan_buffer();
        return;
    }

    // Input password
    printf("masukkan password: \n");
    if (scanf("%127s", password) != 1) {
        bersihkan_buffer();
        return;
    }
    bersihkan_buffer();

    // Cek username unik
    for (int i = 0; i < lUser->jumlahuser; i++) {
        if (compare_case_insensitive(lUser->users[i].username, username)) {
            printf("Username sudah digunakan.\n");
            return;
        }
    }

    // Buat user baru
    CreateUser(new_user);
    int max_id_saat_ini = 0;
    for (int k = 0; k < lUser->jumlahuser; k++) {
        if (lUser->users[k].id > max_id_saat_ini) {
            max_id_saat_ini = lUser->users[k].id;
        }
    }
    
    new_user->id = idTerkecil(*lUser);

    strncpy(new_user->username, username, MAX_FIELD);
    strncpy(new_user->password, password, MAX_FIELD);
    strncpy(new_user->role, "pasien", MAX_FIELD);

    // Tambah ke list 

    int jumlahUserSebelumInsert = lUser->jumlahuser;
    InsUser(lUser, *new_user);

 if (lUser->jumlahuser > jumlahUserSebelumInsert || lUser->jumlahuser == MAX_FIELD && jumlahUserSebelumInsert < MAX_FIELD) {
        printf("Data user berhasil ditambahkan:\n");
        printf("Username: %s\n", new_user->username);
        printf("Role: %s\n", new_user->role);
        printf("ID: %d\n", new_user->id);
    } else {
        printf("Gagal menambahkan user baru");

    }
}


