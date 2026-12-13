#include "hill.h"

adrC createChild(Cipher data) {
    adrC C = new ElmChild;
    C->info = data;
    C->next = NULL;
    return C;
}

adrC findChild(adrP P, int idCipher) {
    if (P == NULL) {
        return NULL;
    }
    adrC C = P->child.first;
    while (C != NULL && C->info.id != idCipher) {
        C = C->next;
    }
    return C;
}

// false jika P atau C NULL, atau ID cipher sudah dipakai pada parent ini
bool insertChild(adrP P, adrC C) {
    if (P == NULL || C == NULL || findChild(P, C->info.id) != NULL) {
        return false;
    }
    C->next = NULL;
    if (P->child.first == NULL) {
        P->child.first = C;
    } else {
        adrC last = P->child.first;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = C;
    }
    return true;
}

bool deleteChild(adrP P, int idCipher) {
    if (P == NULL) {
        return false;
    }
    adrC prev = NULL;
    adrC C = P->child.first;
    while (C != NULL && C->info.id != idCipher) {
        prev = C;
        C = C->next;
    }
    if (C == NULL) {
        return false;
    }
    if (prev == NULL) {
        P->child.first = C->next;
    } else {
        prev->next = C->next;
    }
    delete C;
    return true;
}

void printChild(adrP P) {
    if (P == NULL) {
        cout << "Pengguna tidak ditemukan." << endl;
        return;
    }
    if (P->child.first == NULL) {
        cout << "Belum ada riwayat pesan." << endl;
        return;
    }
    for (adrC C = P->child.first; C != NULL; C = C->next) {
        cout << "(" << C->info.id << ") ke " << C->info.to << endl;
        cout << "    kunci      : " << C->info.key << endl;
        cout << "    pesan      : " << C->info.message << endl;
        cout << "    cipherteks : " << C->info.ciphertext << endl;
    }
}
