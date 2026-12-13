#include "sosmed.h"

adrChild createChild(string idComment, string username, string isiKomentar, int likes) {
    adrChild C = new elmChild;
    C->info.idComment = idComment;
    C->info.username = username;
    C->info.isiKomentar = isiKomentar;
    C->info.likes = likes;
    C->next = nullptr;
    return C;
}

void insertChild(adrParent P, adrChild C) {
    if (P == nullptr || C == nullptr) {
        return;
    }

    C->next = nullptr;
    if (P->comments.first == nullptr) {
        P->comments.first = C;
    } else {
        adrChild Q = P->comments.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

adrChild findChild(adrParent P, string idComment) {
    if (P == nullptr) {
        return nullptr;
    }

    adrChild C = P->comments.first;
    while (C != nullptr) {
        if (C->info.idComment == idComment) {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

bool deleteChild(adrParent P, string idComment) {
    if (P == nullptr || P->comments.first == nullptr) {
        return false;
    }

    adrChild C = P->comments.first;
    adrChild prec = nullptr;

    while (C != nullptr && C->info.idComment != idComment) {
        prec = C;
        C = C->next;
    }

    if (C == nullptr) {
        return false;
    }

    if (prec == nullptr) {
        P->comments.first = C->next;
    } else {
        prec->next = C->next;
    }

    C->next = nullptr;
    delete C;
    return true;
}

int countComments(adrParent P) {
    if (P == nullptr) {
        return 0;
    }

    int jumlah = 0;
    adrChild C = P->comments.first;
    while (C != nullptr) {
        jumlah++;
        C = C->next;
    }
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

    adrChild C = P->comments.first;
    while (C != nullptr) {
        cout << "  - [" << C->info.idComment << "] @" << C->info.username
             << " (Likes: " << C->info.likes << ")\n";
        cout << "    \"" << C->info.isiKomentar << "\"\n";
        C = C->next;
    }
}

void printAll(ListParent L) {
    if (L.first == nullptr) {
        cout << "Belum ada postingan.\n";
        return;
    }

    cout << "\n========= SELURUH DATA POST & KOMENTAR ==========\n";
    adrParent P = L.first;
    while (P != nullptr) {
        cout << "ID Post : " << P->info.idPost << endl;
        cout << "Caption : " << P->info.caption << endl;
        cout << "Likes   : " << P->info.likes << endl;
        cout << "Komentar (" << countComments(P) << "):\n";
        printChild(P);
        cout << "=================================================\n";
        P = P->next;
    }
}

void likePost(adrParent P) {
    if (P != nullptr) {
        P->info.likes++;
    }
}

void likeComment(adrChild C) {
    if (C != nullptr) {
        C->info.likes++;
    }
}