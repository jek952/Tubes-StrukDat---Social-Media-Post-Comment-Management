#include "sosmed.h"

void createListParent(ListParent &L) {
    L.first = nullptr;
    L.last = nullptr;
}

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

adrParent createParent(string idPost, string caption, int likes) {
    adrParent P = new elmParent;
    P->info.idPost = idPost;
    P->info.caption = caption;
    P->info.likes = likes;
    P->comments.first = nullptr;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void insertParent(ListParent &L, adrParent P){
    if (P == nullptr) {
        return;
    }

    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
};

