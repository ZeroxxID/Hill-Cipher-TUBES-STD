#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#define nil nullptr

#include <iostream>

using namespace std;

typedef int infotype;
typedef struct Pcolumn *adrC;
typedef struct Prow *adrR;
// TRY SLL FIRST

struct Pcolumn {
    infotype info;
    adrC right; // next column
    adrR down; // next row
    int ir,ic;
};

struct Prow {
    infotype info;
    adrC right; // next column
    adrR down; // next row
    int ir,ic;
};

struct key {
    adrC kolomSatu;
    adrR barisSatu;
};

struct matrix {
    adrC kolomSatuFirst;
    adrR barisSatuFirst;
};

void createMatrix(matrix &A);
adrC allocC(infotype x);
adrR allocR(infotype x);
bool isEmptyRow(matrix A);
bool isEmptyCol(matrix A);

// PARENT FUNCTION
void insertP_column(matrix &A, adrC p);
void insertP_row(matrix &A, adrR p);
//void deleteP_column();
//void deleteP_row();
adrC findInColumn(matrix A, int indexC); // to access column x then next to findElmChild
adrR findInRow(matrix A, int indexR);
//void printColumnOne();
//void printRowOne();

// CHILD FUNCTION
void insertFromColumn(matrix A, adrR p, int indexC);
void insertFromRow   (matrix A, adrC p, int indexR);
//void deleteChild(); // must insert index <- use find func
adrC findElmChild(matrix A, int indexC, int indexR); // use findCol and findRow corresponding to index
//void printColumnX();
//void printRowX();

// ELSE idk need or not
int maxCol(matrix A); // validate if p x q matrix is valid for (insert)
int maxRow(matrix A);

// HILL CIPHER FUNC
/*
matrix key();
matrix kali_matrix();
matrix encrypt(); // modulo operation used here
matrix decrypt();*/

void printMatrix(matrix A);

#endif // MLL_H_INCLUDED
