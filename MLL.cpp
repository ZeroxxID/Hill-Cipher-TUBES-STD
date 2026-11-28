#include <iostream>
#include "MLL.h"

void createMatrix(matrix &A){
    A.kolomSatuFirst = nil;
    //(A.kolomSatu)->ir = 0; // DELETE THISSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSS
    //(A.kolomSatu)->ic = 0; // DELETE THISSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSS

    A.barisSatuFirst = nil;
    //(A.barisSatu)->ir = 0; // DELETE THISSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSS
    //(A.barisSatu)->ic = 0; // DELETE THISSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSS
}

adrC allocC(infotype x){
    adrC p = new Pcolumn;
    p->info = x;
    p->right = nil;
    p->down = nil;

    return p;
}

adrR allocR(infotype x){
    adrR p = new Prow;
    p->info = x;
    p->right = nil;
    p->down = nil;

    return p;
}

bool isEmptyRow(matrix A){
    return A.barisSatuFirst == nil;
}

bool isEmptyCol(matrix A){
    return A.kolomSatuFirst == nil;
}

void insertP_column(matrix &A, adrC p){ // somthing error here
    if (p == nil || p->right != nil || p->down != nil){
    } else if (isEmptyCol(A) && isEmptyRow(A)){
        A.barisSatuFirst = adrR(p);
        (A.barisSatuFirst)->ir = 1;
        (A.barisSatuFirst)->ic = 1;
        A.kolomSatuFirst = p;
        (A.kolomSatuFirst)->ir = 1;
        (A.kolomSatuFirst)->ic = 1;
        //std::cout << ";mpty" << std::endl;
        //std::cout << "ir baris satuF " << (A.barisSatuFirst)->ir << std::endl;
    //} else if (isEmptyCol(A)){ impossible cuz if rowFirst empty then colFirst is empty too
    //    A.kolomSatuFirst = p;
    } else {
       // std::cout << ";fill" << std::endl;
        adrC q = A.kolomSatuFirst;
        while (q->right != nil)
            q = q->right;
        q->right = p;
        p->right = nil;
        p->down = nil; // hela how ir and ic fokin work idk men
        int temp = ((q->ic));
        p->ir = q->ir;
        p->ic = temp+=1;
    }
}

void insertP_row(matrix &A, adrR p){
    if (p == nil || p->right != nil || p->down != nil){
    } else if (isEmptyCol(A) && isEmptyRow(A)){
        //std::cout << ";mptwyROWW" << std::endl;
        A.barisSatuFirst = p;
        (A.barisSatuFirst)->ir = 1;
        (A.barisSatuFirst)->ic = 1;
        A.kolomSatuFirst = adrC(p);
        (A.kolomSatuFirst)->ir = 1;
        (A.kolomSatuFirst)->ic = 1;
    } else {
        //std::cout << ";fillROW" << std::endl;
        adrR q = A.barisSatuFirst;
        while (q->down != nil)
            q = q->down;
        q->down = p;
        p->down = nil;
        p->right = nil; 
        // somthin is wrong bro with code down here
        // note* i was using p->ir = q->ir++ but error nonsense
        int temp = ((q->ir));
        p->ir = temp+=1;
        p->ic = q->ic;
    }
}
// deleting parent mean deleting child too
/*
void deleteP_column(){

}

void deleteP_row(){

}
*/
adrC findInColumn(matrix A, int indexC){
    adrC p = A.kolomSatuFirst;
    while (p->ic != indexC && p != nil)
        p = p->right;
    return p;
} // to access column x then next to findElmChild

adrR findInRow(matrix A, int indexR){
    adrR p = A.barisSatuFirst;
    while (p->ir < indexR && p != nil)
        p = p->down;
    return p;
}
/*
void printColumnOne(){

}

void printRowOne(){

}
*/
// CHILD FUNCTION
void insertFromColumn(matrix A, adrR p, int indexC){
// I.S. Parent is there
    int ctr = 1;
    adrC q = findInColumn(A,indexC);
    while (q->down != nil && ctr != q->ir){
        q = adrC(q->down);
        ctr++;
    }
    if (p != nil && p->right == nil && q != nil){
        if (q->ir < maxRow(A)){
            q->down = p;
            p->right = nil;
            p->down = nil;
            p->ir = q->ir++;
            p->ic = q->ic;
        } else {
            std::cout << "There's no parent element for Row-" << q->ir++ << std::endl;
        }
    }
}

void insertFromRow(matrix A, adrC p, int indexR){
    int ctr = 1;
    adrR q = findInRow(A,indexR);
    while (q->right != nil && ctr != q->ic){
        q = adrR(q->right);
        ctr++;
    }
    if (p != nil && p->right == nil && q != nil){
        if (q->ic < maxCol(A)){
            q->right = p;
            p->right = nil;
            p->down = nil;
            p->ir = q->ir;
            p->ic = q->ic++;
        } else {
            std::cout << "There's no parent element for Column-" << q->ic++ << std::endl;
        }
    }
}

//void deleteChild(); // must insert index <- use find func

adrC findElmChild(matrix A, int indexC, int indexR){
    adrC kolom = findInColumn(A,indexC); // buat delet bisa tu
    adrR baris = findInRow   (A,indexR);
    adrC target = adrC(baris);
    for (int i=1; i<=(kolom->ir); i++)
        target = target->right;
    return target;
} // use findCol and findRow corresponding to index

//void printColumnX();
//void printRowX();

// ELSE
int maxRow(matrix A){ // i think we dont need ts
    int ctr = 0;
    if (!isEmptyCol(A) && !isEmptyRow(A)){
        adrR p = A.barisSatuFirst;
        while (p != nil){
            ctr++;
            p = p->down;
        }
    }
    return ctr;
}

int maxCol(matrix A){
      int ctr = 0;
    if (!isEmptyCol(A) && !isEmptyRow(A)){
        adrC q = A.kolomSatuFirst;
        while (q != nil){
            ctr++;
            q = q->right;
        }
    }
    return ctr;
}

// HILL CIPHER FUNC
/*
matrix key();
matrix kali_matrix();
matrix encrypt(); // modulo operation used here
matrix decrypt();*/

void printMatrix(matrix A){
    adrC cp, read;
    int r_max = maxRow(A);
    int c_max = maxCol(A);
    cp = A.kolomSatuFirst;

    for (int i=1;i<=(c_max*2)+1;i++)
        std::cout << "-";
    std::cout << std::endl;

    for (int i=1;i<=r_max && cp!=nil;i++){
        std::cout << "|";
        read = cp;
        for (int j=1;j<=c_max && read!=nil;j++){
            std::cout << read->info << "|"; 
            read = read->right;
        }
        std::cout << std::endl;
        cp = adrC(cp->down);
    }
    
    for (int i=1;i<=(c_max*2)+1;i++)
        std::cout << "-";
    std::cout << std::endl;
}