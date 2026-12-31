#include "sosmed.h"

adrChild createChild(string idComment, string username, string isiKomentar, int likes) {
    return new elmChild{{idComment, username, isiKomentar, likes}, nullptr};
}

void insertChild(adrParent P, adrChild C) {
    if (P == nullptr || C == nullptr) return;
    C->next = nullptr;
    if (P->comments.first == nullptr) {
        P->comments.first = C;
    } else {
        adrChild Q = P->comments.first;
        while (Q->next != nullptr) Q = Q->next;
        Q->next = C;
    }
}

adrChild findChild(adrParent P, string idComment) {
    if (P == nullptr) return nullptr;
    for (adrChild C = P->comments.first; C != nullptr; C = C->next)
        if (C->info.idComment == idComment) return C;
    return nullptr;
}

bool deleteChild(adrParent P, string idComment) {
    if (P == nullptr) return false;

    adrChild C = P->comments.first, prec = nullptr;
    while (C != nullptr && C->info.idComment != idComment) {
        prec = C;
        C = C->next;
    }
    if (C == nullptr) return false;

    if (prec == nullptr) P->comments.first = C->next;
    else prec->next = C->next;
    delete C;
    return true;
}

int countComments(adrParent P) {
    int jumlah = 0;
    if (P != nullptr)
        for (adrChild C = P->comments.first; C != nullptr; C = C->next) jumlah++;
    return jumlah;
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "Postingan tidak ditemukan.\n";
        return;
    }
    if (P->comments.first == nullptr) {
        cout << "  (Belum ada komentar pada postingan ini)\n";
        return;
    }
    for (adrChild C = P->comments.first; C != nullptr; C = C->next) {
        cout << "  - [" << C->info.idComment << "] @" << C->info.username
             << " (Likes: " << C->info.likes << ")\n";
        cout << "    \"" << C->info.isiKomentar << "\"\n";
    }
}

void printAll(ListParent L) {
    if (L.first == nullptr) {
        cout << "Belum ada postingan.\n";
        return;
    }
    cout << "\n========= SELURUH DATA POST & KOMENTAR ==========\n";
    for (adrParent P = L.first; P != nullptr; P = P->next) {
        cout << "ID Post : " << P->info.idPost << endl;
        cout << "Caption : " << P->info.caption << endl;
        cout << "Likes   : " << P->info.likes << endl;
        cout << "Komentar (" << countComments(P) << "):\n";
        printChild(P);
        cout << "=================================================\n";
    }
}

void likePost(adrParent P) {
    if (P != nullptr) P->info.likes++;
}

void likeComment(adrChild C) {
    if (C != nullptr) C->info.likes++;
}
