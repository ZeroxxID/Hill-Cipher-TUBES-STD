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
    while (p->ic != indexC && p->right != nil)
        p = p->right;
    return p;
} // to access column x then next to findElmChild

adrR findInRow(matrix A, int indexR){
    adrR p = A.barisSatuFirst;
    while (p->ir != indexR && p->down != nil)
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
    int ctr=2,ir2;
    bool insertBetween = false;
    if (indexC <= maxCol(A)){
        adrC q = findInColumn(A,indexC);
        while (q->down != nil && ctr == q->down->ir){
            q = adrC(q->down);
            ctr++;
        }
        
        if (q->down != nil && (q->down)->ir != ctr)
            	insertBetween = true;
        ir2 = q->ir;
        adrR c = findInRow(A,(ir2+=1)); // to connect added element from row
        while (c->right != nil){
            c = adrR(c->right);
        }
    
        if (p != nil && p->right == nil && q != nil){
            if (q->ir < maxRow(A)){
                //if (insertBetween == true){
                //	p->down = q->down;
                //} else {
                	p->down = nil;
                //}
                q->down = p;
                p->right = nil;
                int temp = ((q->ir));// using q->ir++ doesnt add p->ir, it incr the q->ir instead
                p->ir = temp+=1;  // and it has to be +=1 , cannot temp++; idk why
                p->ic = q->ic;
                
                //if (ctr == indexC)
                c->right = adrC(p); // konek 
                //else // WOI KALAU TENGAHNYA 0 HARUS DIAKALIN LAGI <- udah
                    std::cout << p->ir << p->ic << std::endl;
            } else {
                int temp = q->ir;
                std::cout << "There's no parent element for Row-" << (temp+=1) << std::endl;
            }
        }
    }
}

void insertFromRow(matrix A, adrC p, int indexR){
    int ctr,ic2 = 2;
    bool insertBetween = false;
    //g perlu harusny karna udh di limit maxRow so cannot be at maxCol
    // BIKIN IF DI MAIN UNTUK LIMITASI INDEXR < MAXROW
    if (indexR <= maxRow(A)){
        adrR q = findInRow(A,indexR); // // // // // // / // LAST PROGRESS
        while (q->right != nil && ctr == q->right->ic){
            q = adrR(q->right);
            ctr++;
        }
        if (q->right != nil && q->right->ic != ctr)
            	insertBetween = true;
        ic2 = q->ic;
        adrC c = findInColumn(A,(ic2+=1)); // to connect added element from row
        while (c->down != nil){
            c = adrC(c->down);
        }
        if (p != nil && p->right == nil && q != nil){
            if (q->ic < maxCol(A)){
                if (insertBetween == true){
                	p->right = q->right;
                	std::cout << p->right->info;
                } else {
                	p->right = nil;
                }
                q->right = p;
                p->down = nil;
                p->ir = q->ir;
                int temp = (q->ic);
                p->ic = temp+=1; // yup (using q->ic++) was problematic too
                
                c->down = adrR(p); // konekin elemen yg atasny
            } else { // too far
                int temp = q->ic;
                std::cout << "There's no parent element for Column-" << (temp+=1) << std::endl;
            }
        }
    } else {
        std::cout << "There's no parent element for Row-" << indexR << std::endl;
    }
}

//void deleteChild(); // must insert index <- use find func

adrC findElmChild(matrix A, int indexC, int indexR, adrC &target){
    adrC kolom = findInColumn(A,indexC); // buat delet bisa tu
    adrR baris = findInRow   (A,indexR);
    target = adrC(baris);
    for (int i=1; i<indexC && target!=nil; i++)
        target = target->right;
} // use findCol and findRow corresponding to index

adrR findElmChild(matrix A, int indexC, int indexR, adrR &target){
    adrC kolom = findInColumn(A,indexC); // buat delet bisa tu
    adrR baris = findInRow   (A,indexR);
    target = baris;
    for (int i=1; i<indexC && target!=nil; i++)
        target = adrR(target->right);
}

//void printColumnX();
//void printRowX();

// ELSE
int maxRow(matrix A){ // count max row index from row parrent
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
        for (int j=1;j<=c_max;j++){
            if (read==nil || read->ic!=j){
                std::cout << "0|";
            } else {
                std::cout << read->info << "|"; 
                read = read->right;
            }
        }
        std::cout << std::endl;
        cp = adrC(cp->down);
    }
    
    for (int i=1;i<=(c_max*2)+1;i++)
        std::cout << "-";
    std::cout << std::endl;
}