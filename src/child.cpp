#include "sosmed.h"

// K06 - Child List (SLL per parent)
// createListChild: inisialisasi list child milik suatu parent (first & last -> nullptr)
void createListChild(ListChild &L) {
    L.first = L.last = nullptr;
}

// insertChild: insert last ke SLL milik parent P saja (O(1)), parent lain tidak disentuh
void insertChild(elmParent *P, elChild *C) {
    if (P == nullptr || C == nullptr) return;
    C->next = nullptr;
    if (P->child.first == nullptr) {
        P->child.first = C;
    } else {
        P->child.last->next = C;
    }
    P->child.last = C;
}
