#include "hill.h"

static adrH createHeads(int n) {
    adrH first = NULL, last = NULL;
    for (int i = 0; i < n; i++) {
        adrH h = new Head;
        h->index = i;
        h->next = NULL;
        h->first = NULL;
        if (first == NULL) {
            first = h;
        } else {
            last->next = h;
        }
        last = h;
    }
    return first;
}

static adrH findHead(adrH first, int index) {
    adrH h = first;
    while (h != NULL && h->index != index) {
        h = h->next;
    }
    return h;
}

// indeks mulai dari 0
void createMatrix(Matrix &M, int rows, int cols) {
    M.rows = rows;
    M.cols = cols;
    M.rowHead = createHeads(rows);
    M.colHead = createHeads(cols);
}

// nilai 0 tidak disimpan; memasukkan 0 pada elemen yang ada akan menghapusnya
bool insertElement(Matrix &M, int row, int col, int value) {
    if (row < 0 || row >= M.rows || col < 0 || col >= M.cols) {
        return false;
    }
    adrH rh = findHead(M.rowHead, row);
    adrH ch = findHead(M.colHead, col);
    if (rh == NULL || ch == NULL) {
        return false;
    }

    adrE prevR = NULL, cur = rh->first;
    while (cur != NULL && cur->col < col) {
        prevR = cur;
        cur = cur->right;
    }

    if (cur != NULL && cur->col == col) {
        if (value != 0) {
            cur->value = value;
            return true;
        }
        if (prevR == NULL) rh->first = cur->right; else prevR->right = cur->right;
        adrE prevC = NULL, c = ch->first;
        while (c != NULL && c != cur) {
            prevC = c;
            c = c->down;
        }
        if (prevC == NULL) ch->first = cur->down; else prevC->down = cur->down;
        delete cur;
        return true;
    }

    if (value == 0) {
        return true;
    }

    adrE e = new Element;
    e->row = row;
    e->col = col;
    e->value = value;
    e->right = cur;
    if (prevR == NULL) rh->first = e; else prevR->right = e;

    adrE prevC = NULL, c = ch->first;
    while (c != NULL && c->row < row) {
        prevC = c;
        c = c->down;
    }
    e->down = c;
    if (prevC == NULL) ch->first = e; else prevC->down = e;
    return true;
}

// elemen yang tidak tersimpan (atau di luar ukuran) bernilai 0
int getElement(Matrix M, int row, int col) {
    if (row < 0 || row >= M.rows || col < 0 || col >= M.cols) {
        return 0;
    }
    adrH rh = findHead(M.rowHead, row);
    if (rh == NULL) {
        return 0;
    }
    adrE e = rh->first;
    while (e != NULL && e->col < col) {
        e = e->right;
    }
    if (e != NULL && e->col == col) {
        return e->value;
    }
    return 0;
}

void printMatrix(Matrix M) {
    if (M.rowHead == NULL || M.colHead == NULL) {
        cout << "Matriks kosong." << endl;
        return;
    }
    for (int i = 0; i < M.rows; i++) {
        cout << "[ ";
        for (int j = 0; j < M.cols; j++) {
            cout << getElement(M, i, j) << " ";
        }
        cout << "]" << endl;
    }
}

void deleteMatrix(Matrix &M) {
    adrH rh = M.rowHead;
    while (rh != NULL) {
        adrE e = rh->first;
        while (e != NULL) {
            adrE temp = e;
            e = e->right;
            delete temp;
        }
        adrH tempH = rh;
        rh = rh->next;
        delete tempH;
    }
    adrH ch = M.colHead;
    while (ch != NULL) {
        adrH tempH = ch;
        ch = ch->next;
        delete tempH;
    }
    M.rowHead = NULL;
    M.colHead = NULL;
    M.rows = 0;
    M.cols = 0;
}

// mendukung matriks persegi ordo 1, 2, dan 3
int determinant(Matrix M) {
    if (M.rows != M.cols) {
        return 0;
    }
    int a[3][3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            a[i][j] = getElement(M, i, j);

    if (M.rows == 1) {
        return a[0][0];
    }
    if (M.rows == 2) {
        return a[0][0] * a[1][1] - a[0][1] * a[1][0];
    }
    if (M.rows == 3) {
        return a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1])
             - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
             + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
    }
    return 0;
}

// hasil selalu 0 sampai m-1, juga untuk a negatif
int mod(int a, int m) {
    return ((a % m) + m) % m;
}

// -1 jika tidak punya invers
int modInverse(int a, int m) {
    a = mod(a, m);
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1;
}

// invers modulo m untuk ordo 2 dan 3; false jika tidak ada invers
bool inverseMatrix(Matrix M, Matrix &inverse, int m) {
    inverse.rows = 0;
    inverse.cols = 0;
    inverse.rowHead = NULL;
    inverse.colHead = NULL;

    int n = M.rows;
    if (M.rows != M.cols || (n != 2 && n != 3) || m < 2) {
        return false;
    }
    int invDet = modInverse(determinant(M), m);
    if (invDet == -1) {
        return false;
    }

    int a[3][3], adj[3][3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            a[i][j] = getElement(M, i, j);

    if (n == 2) {
        adj[0][0] = a[1][1];  adj[0][1] = -a[0][1];
        adj[1][0] = -a[1][0]; adj[1][1] = a[0][0];
    } else {
        int cof[3][3];
        cof[0][0] =  a[1][1] * a[2][2] - a[1][2] * a[2][1];
        cof[0][1] = -(a[1][0] * a[2][2] - a[1][2] * a[2][0]);
        cof[0][2] =  a[1][0] * a[2][1] - a[1][1] * a[2][0];
        cof[1][0] = -(a[0][1] * a[2][2] - a[0][2] * a[2][1]);
        cof[1][1] =  a[0][0] * a[2][2] - a[0][2] * a[2][0];
        cof[1][2] = -(a[0][0] * a[2][1] - a[0][1] * a[2][0]);
        cof[2][0] =  a[0][1] * a[1][2] - a[0][2] * a[1][1];
        cof[2][1] = -(a[0][0] * a[1][2] - a[0][2] * a[1][0]);
        cof[2][2] =  a[0][0] * a[1][1] - a[0][1] * a[1][0];
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                adj[i][j] = cof[j][i];
    }

    createMatrix(inverse, n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            insertElement(inverse, i, j, mod(invDet * adj[i][j], m));
    return true;
}
