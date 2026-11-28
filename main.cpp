#include <iostream>
#include "MLL.h"

// note that in the matrix, matrix FIRST parent (or index[0][0]) element CAN NOT be null,
// because we use barisSatuFirst and kolomSatuFirst instead of─
// breaking struct matrix into{ {row 1,2,.. and col 1,2,..} because─
// we don't want to limit the matrix size as long as it is valid to the needs

// for now, i don't have idea to seek a way in order to fix ^ 


// another note is that if a matrix seems not valid because there's still no node/elm─
// or is empty element when it supposed to be a x b matrix, then it assume its elm->info is 0
// so the matrix operation func not error

int main(){

    matrix kocak;
    createMatrix(kocak);
    insertP_column(kocak, allocC(1)); // else if
    insertP_column(kocak, allocC(2)); // else
    insertP_column(kocak, allocC(3));// else
    insertP_row   (kocak, allocR(4));
    insertFromRow (kocak,allocC(5),2);
    insertFromRow (kocak,allocC(6),2);

    std::cout << "\n\nsurvei membuktikkan jengjengjengjeng" << std::endl;
    printMatrix(kocak);

    std::cout << std::endl;
    // adrR q = findInRow(kocak,2);
    // adrR p = kocak.barisSatuFirst->down;
    // std::cout << p->ir << " << rowone irny" << std::endl;
    // std::cout << q->info << " ;; whtt" << std::endl;

    return 0;
}