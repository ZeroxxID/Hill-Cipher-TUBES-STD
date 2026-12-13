#include "hill.h"

// huruf besar A-Z saja; karakter lain dibuang
string normalizeText(string text) {
    string result = "";
    for (size_t i = 0; i < text.size(); i++) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') {
            result += (char)(c - 'a' + 'A');
        } else if (c >= 'A' && c <= 'Z') {
            result += c;
        }
    }
    return result;
}

// kunci 4 huruf (2x2) atau 9 huruf (3x3), diisi per baris
bool buildKeyMatrix(string key, Matrix &K) {
    key = normalizeText(key);
    int n;
    if (key.size() == 4) {
        n = 2;
    } else if (key.size() == 9) {
        n = 3;
    } else {
        return false;
    }
    createMatrix(K, n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            insertElement(K, i, j, key[i * n + j] - 'A');
        }
    }
    return true;
}

// valid jika persegi ordo 2 atau 3 dan determinan punya invers modulo 26
bool isValidHillKey(Matrix K) {
    if (K.rows != K.cols || (K.rows != 2 && K.rows != 3)) {
        return false;
    }
    return modInverse(determinant(K), 26) != -1;
}

string addPadding(string text, int blockSize) {
    if (blockSize <= 0) {
        return text;
    }
    while ((int)text.size() % blockSize != 0) {
        text += 'X';
    }
    return text;
}

string removePadding(string text, int originalLength) {
    if (originalLength < 0 || originalLength > (int)text.size()) {
        return text;
    }
    return text.substr(0, originalLength);
}

// perkalian per blok: C = K * P mod 26 (vektor kolom)
static string applyKey(string text, Matrix K) {
    int n = K.rows;
    string result = "";
    for (size_t i = 0; i < text.size(); i += n) {
        for (int r = 0; r < n; r++) {
            int sum = 0;
            for (int c = 0; c < n; c++) {
                sum += getElement(K, r, c) * (text[i + c] - 'A');
            }
            result += (char)('A' + mod(sum, 26));
        }
    }
    return result;
}

// mengembalikan string kosong jika kunci tidak valid atau teks kosong
string encryptHill(string plaintext, Matrix K) {
    if (!isValidHillKey(K)) {
        return "";
    }
    plaintext = normalizeText(plaintext);
    if (plaintext.empty()) {
        return "";
    }
    plaintext = addPadding(plaintext, K.rows);
    return applyKey(plaintext, K);
}

// hasil masih mengandung padding; panggil removePadding() dengan originalLength
bool decryptHill(string ciphertext, Matrix K, string &plaintext) {
    ciphertext = normalizeText(ciphertext);
    if (!isValidHillKey(K) || ciphertext.empty() || (int)ciphertext.size() % K.rows != 0) {
        return false;
    }
    Matrix inv;
    if (!inverseMatrix(K, inv, 26)) {
        return false;
    }
    plaintext = applyKey(ciphertext, inv);
    deleteMatrix(inv);
    return true;
}
