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
            adrChild tempC = Q;
            Q = Q->next;
            delete tempC;
        }
        P->comments.first = nullptr;

        adrParent tempP = P;
        P = P->next;
        delete tempP;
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

void insertParent(ListParent &L, adrParent P) {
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
}

adrParent findParent(ListParent L, string idPost) {
    adrParent P = L.first;
    while (P != nullptr) {
        if (P->info.idPost == idPost) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

bool deleteParent(ListParent &L, string idPost) {
    adrParent curr = findParent(L, idPost);
    if (curr == nullptr) {
        return false;
    }

    // Hapus semua komentar milik postingan ini dulu
    adrChild Q = curr->comments.first;
    while (Q != nullptr) {
        adrChild tempC = Q;
        Q = Q->next;
        delete tempC;
    }
    curr->comments.first = nullptr;

    // 4 kasus hapus DLL: tunggal, awal, akhir, tengah
    if (curr == L.first && curr == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (curr == L.first) {
        L.first = curr->next;
        L.first->prev = nullptr;
    } else if (curr == L.last) {
        L.last = curr->prev;
        L.last->next = nullptr;
    } else {
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
    }

    curr->next = nullptr;
    curr->prev = nullptr;
    delete curr;
    return true;
}

void printParent(ListParent L) {
    if (L.first == nullptr) {
        cout << "Belum ada postingan.\n";
        return;
    }

    cout << "\n===== DAFTAR POSTINGAN (TERLAMA -> TERBARU) =====\n";
    adrParent P = L.first;
    while (P != nullptr) {
        cout << "ID Post         : " << P->info.idPost << endl;
        cout << "Caption         : " << P->info.caption << endl;
        cout << "Likes           : " << P->info.likes << endl;
        cout << "Jumlah Komentar : " << countComments(P) << endl;
        cout << "-------------------------------------------------\n";
        P = P->next;
    }
}

void printParentReverse(ListParent L) {
    if (L.last == nullptr) {
        cout << "Belum ada postingan.\n";
        return;
    }

    cout << "\n===== DAFTAR POSTINGAN (TERBARU -> TERLAMA) =====\n";
    adrParent P = L.last;
    while (P != nullptr) {
        cout << "ID Post         : " << P->info.idPost << endl;
        cout << "Caption         : " << P->info.caption << endl;
        cout << "Likes           : " << P->info.likes << endl;
        cout << "Jumlah Komentar : " << countComments(P) << endl;
        cout << "-------------------------------------------------\n";
        P = P->prev;
    }
}