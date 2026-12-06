#include "sosmed.h"

void clearAll(ListParent &L) {
    adrParent P = L.first;
    while (P != nullptr) {
        adrChild Q = P->comments.first;
        while (Q != nullptr) {
            adrChild temp = Q;
            Q = Q->next;
            temp->next = nullptr; 
        }
        P->comments.first = nullptr;

        adrParent temp = P;
        P = P->next;
        temp->next = nullptr;    
        temp->prev = nullptr;
    }
    L.first = nullptr;
    L.last = nullptr;
}

