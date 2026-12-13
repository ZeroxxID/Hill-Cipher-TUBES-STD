#include "hill.h"

// acak sampai valid (ordo 2 atau 3). Panggil srand() satu kali di main().
void generateHillKey(Matrix &K, int n) {
    if (n != 2 && n != 3) {
        n = 2;
    }
    while (true) {
        createMatrix(K, n, n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                insertElement(K, i, j, rand() % 26);
            }
        }
        if (isValidHillKey(K)) {
            return;
        }
        deleteMatrix(K);
    }
}

string matrixToKeyString(Matrix K) {
    string key = "";
    for (int i = 0; i < K.rows; i++) {
        for (int j = 0; j < K.cols; j++) {
            key += (char)('A' + mod(getElement(K, i, j), 26));
        }
    }
    return key;
}

static bool readLine(string &s) {
    return (bool)getline(cin, s);
}

// true jika K berisi kunci valid dan key terisi. Jika false, K kosong.
bool selectKey(Matrix &K, string &key) {
    K.rows = 0;
    K.cols = 0;
    K.rowHead = NULL;
    K.colHead = NULL;

    string pilih;
    cout << "1. Input manual" << endl;
    cout << "2. Auto generate" << endl;
    cout << "Pilih: ";
    if (!readLine(pilih)) return false;

    if (pilih == "1") {
        cout << "Kunci (4 atau 9 huruf): ";
        string input;
        if (!readLine(input)) return false;
        input = normalizeText(input);
        if (!buildKeyMatrix(input, K)) {
            return false;
        }
        if (!isValidHillKey(K)) {
            deleteMatrix(K);
            return false;
        }
        key = input;
        return true;
    }
    if (pilih == "2") {
        cout << "Ordo (2/3): ";
        string ordo;
        if (!readLine(ordo)) return false;
        if (ordo != "2" && ordo != "3") {
            return false;
        }
        generateHillKey(K, ordo == "2" ? 2 : 3);
        key = matrixToKeyString(K);
        cout << "Kunci dibuat: " << key << endl;
        return true;
    }
    return false;
}
