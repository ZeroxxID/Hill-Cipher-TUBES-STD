#include "hill.h"

void createList(ListParent &L) {
    L.first = NULL;
}

adrP createParent(User data) {
    adrP P = new ElmParent;
    P->info = data;
    P->child.first = NULL;
    P->next = NULL;
    return P;
}

adrP findParent(ListParent L, int idUser) {
    adrP P = L.first;
    while (P != NULL && P->info.id != idUser) {
        P = P->next;
    }
    return P;
}

// false jika P NULL atau ID sudah dipakai (P tidak dimasukkan dan tidak di-delete)
bool insertParent(ListParent &L, adrP P) {
    if (P == NULL || findParent(L, P->info.id) != NULL) {
        return false;
    }
    P->next = NULL;
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrP last = L.first;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = P;
    }
    return true;
}

// menghapus parent beserta seluruh child miliknya
bool deleteParent(ListParent &L, int idUser) {
    adrP prev = NULL;
    adrP P = L.first;
    while (P != NULL && P->info.id != idUser) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }
    if (prev == NULL) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }
    adrC C = P->child.first;
    while (C != NULL) {
        adrC temp = C;
        C = C->next;
        delete temp;
    }
    delete P;
    return true;
}

void printParent(ListParent L) {
    if (L.first == NULL) {
        cout << "Data pengguna masih kosong." << endl;
        return;
    }
    for (adrP P = L.first; P != NULL; P = P->next) {
        cout << "[" << P->info.id << "] " << P->info.name << endl;
    }
}

void printAll(ListParent L) {
    if (L.first == NULL) {
        cout << "Data masih kosong." << endl;
        return;
    }
    for (adrP P = L.first; P != NULL; P = P->next) {
        cout << "[" << P->info.id << "] " << P->info.name << endl;
        if (P->child.first == NULL) {
            cout << "   Belum ada riwayat pesan." << endl;
        } else {
            for (adrC C = P->child.first; C != NULL; C = C->next) {
                cout << "   -> (" << C->info.id << ") ke " << C->info.to
                     << " | kunci " << C->info.key
                     << " | " << C->info.ciphertext << endl;
            }
        }
    }
}
