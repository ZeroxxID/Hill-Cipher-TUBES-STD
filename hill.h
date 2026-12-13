#ifndef HILL_H_INCLUDED
#define HILL_H_INCLUDED

#include <cstdlib>
#include <ctime>
#include <sstream>
#include <iostream>

using namespace std;

/*
--------------------------------------------------
ADDRESS
--------------------------------------------------
*/
typedef struct ElmParent *adrP;
typedef struct ElmChild *adrC;
typedef struct Element *adrE;
typedef struct Head *adrH;

/*
--------------------------------------------------
INFOTYPE
--------------------------------------------------
*/
struct User {
    int id;
    string name;
};

struct Cipher {
    int id;
    string to, key, message, ciphertext;
    int originalLength;
};

/*
--------------------------------------------------
MLL
--------------------------------------------------
*/
struct ElmChild {
    Cipher info;
    adrC next;
};

struct ListChild {
    adrC first;
};

struct ElmParent {
    User info;
    ListChild child;
    adrP next;
};

struct ListParent {
    adrP first;
};

/*
--------------------------------------------------
MATRIX
--------------------------------------------------
*/
struct Element {
    int row, col, value;
    adrE right;
    adrE down;
};

struct Head {
    int index;
    adrH next;
    adrE first;
};

struct Matrix {
    int rows, cols;
    adrH rowHead;
    adrH colHead;
};

/*
------------------------------
Parent List - User
------------------------------
*/
void createList(ListParent &L);
adrP createParent(User data);
bool insertParent(ListParent &L, adrP P);
bool deleteParent(ListParent &L, int idUser);
adrP findParent(ListParent L, int idUser);
void printParent(ListParent L);

/*
------------------------------
Child List - Cipher History
------------------------------
*/
adrC createChild(Cipher data);
bool insertChild(adrP P, adrC C);
bool deleteChild(adrP P, int idCipher);
adrC findChild(adrP P, int idCipher);
void printChild(adrP P);

/*
------------------------------
Traversal
------------------------------
*/
void printAll(ListParent L);

/*
--------------------------------------------------
Matrix Operations
--------------------------------------------------
*/
void createMatrix(Matrix &M, int rows, int cols);
bool insertElement(Matrix &M, int row, int col, int value);
int getElement(Matrix M, int row, int col);
void printMatrix(Matrix M);
void deleteMatrix(Matrix &M);
int determinant(Matrix M);
int mod(int a, int m);
int modInverse(int a, int m);
bool inverseMatrix(Matrix M, Matrix &inverse, int m);

/*
--------------------------------------------------
Hill Cipher Operations
--------------------------------------------------
*/
string normalizeText(string text);
bool buildKeyMatrix(string key, Matrix &K);
bool isValidHillKey(Matrix K);
string addPadding(string text, int blockSize);
string removePadding(string text, int originalLength);
string encryptHill(string plaintext, Matrix K);
bool decryptHill(string ciphertext, Matrix K, string &plaintext);

/*
--------------------------------------------------
Key Generation Operations
--------------------------------------------------
*/
void generateHillKey(Matrix &K, int n);
string matrixToKeyString(Matrix K);
bool selectKey(Matrix &K, string &key);

/*
--------------------------------------------------
Menu Operations
--------------------------------------------------
*/
void runMenu(ListParent &L);

#endif // HILL_H_INCLUDED
