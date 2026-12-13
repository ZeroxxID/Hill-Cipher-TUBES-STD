#include <cstdlib>
#include <sstream>
#include "hill.h"

static string readLine(const string &prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) {
        cout << endl << "Input berakhir. Program ditutup." << endl;
        exit(0);
    }
    return s;
}

static int readInt(const string &prompt) {
    while (true) {
        string s = readLine(prompt);
        stringstream ss(s);
        int v;
        char extra;
        if ((ss >> v) && !(ss >> extra)) {
            return v;
        }
        cout << "Masukkan angka bulat." << endl;
    }
}

static int countChild(adrP P) {
    int n = 0;
    for (adrC C = P->child.first; C != NULL; C = C->next) n++;
    return n;
}

static void menuTambahPengguna(ListParent &L) {
    User u;
    u.id = readInt("ID pengguna : ");
    u.name = readLine("Nama        : ");
    if (u.name.empty()) {
        cout << "Nama tidak boleh kosong." << endl;
        return;
    }
    adrP P = createParent(u);
    if (!insertParent(L, P)) {
        delete P;
        cout << "ID pengguna sudah dipakai." << endl;
        return;
    }
    cout << "Pengguna berhasil ditambahkan." << endl;
}

static void menuHapusPengguna(ListParent &L) {
    if (L.first == NULL) {
        cout << "Data pengguna masih kosong." << endl;
        return;
    }
    int id = readInt("ID pengguna yang dihapus: ");
    if (deleteParent(L, id)) {
        cout << "Pengguna dan seluruh riwayat pesannya dihapus." << endl;
    } else {
        cout << "Pengguna tidak ditemukan." << endl;
    }
}

static void menuCariPengguna(ListParent &L) {
    if (L.first == NULL) {
        cout << "Data pengguna masih kosong." << endl;
        return;
    }
    int id = readInt("ID pengguna : ");
    adrP P = findParent(L, id);
    if (P == NULL) {
        cout << "Pengguna tidak ditemukan." << endl;
        return;
    }
    cout << "Ditemukan: [" << P->info.id << "] " << P->info.name
         << " (" << countChild(P) << " pesan)" << endl;
}

static void menuTambahPesan(ListParent &L) {
    if (L.first == NULL) {
        cout << "Data pengguna masih kosong. Tambah pengguna dulu." << endl;
        return;
    }
    adrP P = findParent(L, readInt("ID pengguna : "));
    if (P == NULL) {
        cout << "Pengguna tidak ditemukan." << endl;
        return;
    }
    Cipher c;
    c.id = readInt("ID pesan    : ");
    if (findChild(P, c.id) != NULL) {
        cout << "ID pesan sudah dipakai pada pengguna ini." << endl;
        return;
    }
    c.to = readLine("Penerima    : ");
    if (c.to.empty()) {
        cout << "Penerima tidak boleh kosong." << endl;
        return;
    }
    string raw = readLine("Pesan       : ");
    c.message = normalizeText(raw);
    if (c.message.empty()) {
        cout << "Pesan harus berisi minimal satu huruf A-Z." << endl;
        return;
    }
    c.originalLength = (int)c.message.size();

    Matrix K;
    if (!selectKey(K, c.key)) {
        cout << "Pilihan atau kunci tidak valid." << endl;
        return;
    }
    c.ciphertext = encryptHill(c.message, K);
    deleteMatrix(K);

    adrC C = createChild(c);
    if (!insertChild(P, C)) {
        delete C;
        cout << "Pesan gagal disimpan." << endl;
        return;
    }
    cout << "Pesan (dinormalisasi): " << c.message << endl;
    cout << "Cipherteks            : " << c.ciphertext << endl;
    cout << "Pesan berhasil disimpan." << endl;
}

static void menuHapusPesan(ListParent &L) {
    adrP P = findParent(L, readInt("ID pengguna : "));
    if (P == NULL) {
        cout << "Pengguna tidak ditemukan." << endl;
        return;
    }
    if (P->child.first == NULL) {
        cout << "Belum ada riwayat pesan." << endl;
        return;
    }
    if (deleteChild(P, readInt("ID pesan    : "))) {
        cout << "Pesan dihapus." << endl;
    } else {
        cout << "Pesan tidak ditemukan." << endl;
    }
}

static void menuCariPesan(ListParent &L) {
    adrP P = findParent(L, readInt("ID pengguna : "));
    if (P == NULL) {
        cout << "Pengguna tidak ditemukan." << endl;
        return;
    }
    if (P->child.first == NULL) {
        cout << "Belum ada riwayat pesan." << endl;
        return;
    }
    adrC C = findChild(P, readInt("ID pesan    : "));
    if (C == NULL) {
        cout << "Pesan tidak ditemukan." << endl;
        return;
    }
    cout << "Ke         : " << C->info.to << endl;
    cout << "Kunci      : " << C->info.key << endl;
    cout << "Cipherteks : " << C->info.ciphertext << endl;

    Matrix K;
    string plain;
    if (buildKeyMatrix(C->info.key, K) && decryptHill(C->info.ciphertext, K, plain)) {
        cout << "Dekripsi   : " << removePadding(plain, C->info.originalLength) << endl;
    } else {
        cout << "Dekripsi gagal." << endl;
    }
    deleteMatrix(K);
}

// data contoh Laporan Tahap 1: 4 parent, 5 child
static void addSample(ListParent &L, int idUser, int idCipher, const string &to,
                      const string &msg, const string &key) {
    adrP P = findParent(L, idUser);
    if (P == NULL || findChild(P, idCipher) != NULL) return;
    Matrix K;
    if (!buildKeyMatrix(key, K)) return;
    Cipher c;
    c.id = idCipher;
    c.to = to;
    c.key = key;
    c.message = normalizeText(msg);
    c.originalLength = (int)c.message.size();
    c.ciphertext = encryptHill(c.message, K);
    deleteMatrix(K);
    adrC C = createChild(c);
    if (!insertChild(P, C)) delete C;
}

static void muatContoh(ListParent &L) {
    const char *names[4] = {"Andi", "Budi", "Citra", "Dewi"};
    for (int i = 0; i < 4; i++) {
        User u;
        u.id = 101 + i;
        u.name = names[i];
        adrP P = createParent(u);
        if (!insertParent(L, P)) delete P;
    }
    addSample(L, 101, 1, "Budi", "HELP", "DDCF");
    addSample(L, 101, 2, "Citra", "BELAJAR", "DDCF");
    addSample(L, 102, 3, "Andi", "STRUKTUR DATA", "HILL");
    addSample(L, 102, 4, "Citra", "TUGAS BESAR", "HILL");
    addSample(L, 103, 5, "Andi", "DATA", "GYBNQKURP");
    cout << "Data contoh dimuat (data yang ID-nya sudah ada dilewati)." << endl;
}

static void bebaskan(ListParent &L) {
    while (L.first != NULL) {
        deleteParent(L, L.first->info.id);
    }
}

void runMenu(ListParent &L) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl << "=== HILL CIPHER MESSAGE MANAGER ===" << endl;
        cout << "1. Tambah pengguna" << endl;
        cout << "2. Hapus pengguna" << endl;
        cout << "3. Cari pengguna" << endl;
        cout << "4. Tampilkan pengguna" << endl;
        cout << "5. Tambah pesan (enkripsi)" << endl;
        cout << "6. Hapus pesan" << endl;
        cout << "7. Cari pesan (dan dekripsi)" << endl;
        cout << "8. Tampilkan pesan milik pengguna" << endl;
        cout << "9. Tampilkan semua data" << endl;
        cout << "10. Muat data contoh" << endl;
        cout << "0. Keluar" << endl;
        pilih = readInt("Pilih: ");
        cout << endl;

        switch (pilih) {
            case 1: menuTambahPengguna(L); break;
            case 2: menuHapusPengguna(L); break;
            case 3: menuCariPengguna(L); break;
            case 4: printParent(L); break;
            case 5: menuTambahPesan(L); break;
            case 6: menuHapusPesan(L); break;
            case 7: menuCariPesan(L); break;
            case 8: {
                adrP P = findParent(L, readInt("ID pengguna : "));
                if (P == NULL) cout << "Pengguna tidak ditemukan." << endl;
                else printChild(P);
                break;
            }
            case 9: printAll(L); break;
            case 10: muatContoh(L); break;
            case 0: cout << "Program selesai." << endl; break;
            default: cout << "Pilihan tidak tersedia." << endl;
        }
    }
    bebaskan(L);
}
