#include "hill.h"

int main() {
    srand((unsigned)time(0));
    ListParent L;
    createList(L);
    runMenu(L);
    return 0;
}
