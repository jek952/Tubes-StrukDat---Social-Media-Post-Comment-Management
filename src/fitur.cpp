#include "sosmed.h"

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

void printParent(ListParent L) {
    if (L.first == nullptr) {
        cout << "Belum ada postingan.\n";
        return;
    }

    adrParent P = L.first;
    while (P != nullptr) {
        cout << "ID Post : " << P->info.idPost << endl;
        cout << "Caption : " << P->info.caption << endl;
        cout << "Likes   : " << P->info.likes << endl;
        cout << "Jumlah komentar: " << countComments(P) << endl;
        cout << "------------------------------\n";
        P = P->next;
    }
}

void printParentReverse(ListParent L) {
    if (L.last == nullptr) {
        cout << "Belum ada postingan.\n";
        return;
    }

    adrParent P = L.last;
    while (P != nullptr) {
        cout << "ID Post : " << P->info.idPost << endl;
        cout << "Caption : " << P->info.caption << endl;
        cout << "Likes   : " << P->info.likes << endl;
        cout << "Jumlah komentar: " << countComments(P) << endl;
        cout << "------------------------------\n";
        P = P->prev;
    }
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "Postingan tidak ditemukan.\n";
        return;
    }

    if (P->comments.first == nullptr) {
        cout << "Belum ada komentar pada postingan ini.\n";
        return;
    }

    adrChild C = P->comments.first;
    while (C != nullptr) {
        cout << "ID Komentar : " << C->info.idComment << endl;
        cout << "Username    : " << C->info.username << endl;
        cout << "Komentar    : " << C->info.isiKomentar << endl;
        cout << "Likes       : " << C->info.likes << endl;
        cout << "------------------------------\n";
        C = C->next;
    }
}

void printAll(ListParent L) {
    if (L.first == nullptr) {
        cout << "Belum ada postingan.\n";
        return;
    }

    adrParent P = L.first;
    while (P != nullptr) {
        cout << "ID Post : " << P->info.idPost << endl;
        cout << "Caption : " << P->info.caption << endl;
        cout << "Likes   : " << P->info.likes << endl;
        cout << "Komentar:\n";
        printChild(P);
        cout << "==============================\n";
        P = P->next;
    }
}

bool deleteParent(ListParent &L, string idPost) {
    adrParent P = findParent(L, idPost);
    if (P == nullptr) {
        return false;
    }

    adrChild C = P->comments.first;
    while (C != nullptr) {
        adrChild temp = C;
        C = C->next;
        delete temp;
    }
    P->comments.first = nullptr;

    if (P->prev != nullptr) {
        P->prev->next = P->next;
    } else {
        L.first = P->next;
    }

    if (P->next != nullptr) {
        P->next->prev = P->prev;
    } else {
        L.last = P->prev;
    }

    delete P;
    return true;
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

adrParent findMostLikedPost(ListParent L) {
    if (L.first == nullptr) {
        return nullptr;
    }

    adrParent palingBanyak = L.first;
    adrParent P = L.first->next;

    while (P != nullptr) {
        if (P->info.likes > palingBanyak->info.likes) {
            palingBanyak = P;
        }
        P = P->next;
    }
    return palingBanyak;
}

void searchCommentsByUsername(ListParent L, string username) {
    bool ditemukan = false;
    adrParent P = L.first;

    while (P != nullptr) {
        adrChild C = P->comments.first;
        while (C != nullptr) {
            if (C->info.username == username) {
                cout << "ID Post     : " << P->info.idPost << endl;
                cout << "ID Komentar : " << C->info.idComment << endl;
                cout << "Username    : " << C->info.username << endl;
                cout << "Komentar    : " << C->info.isiKomentar << endl;
                cout << "Likes       : " << C->info.likes << endl;
                cout << "------------------------------\n";
                ditemukan = true;
            }
            C = C->next;
        }
        P = P->next;
    }

    if (!ditemukan) {
        cout << "Komentar dari username tersebut tidak ditemukan.\n";
    }
}

void showStatistics(ListParent L) {
    int jumlahPost = 0;
    int jumlahKomentar = 0;
    int totalLikePost = 0;
    int totalLikeKomentar = 0;

    adrParent P = L.first;
    while (P != nullptr) {
        jumlahPost++;
        totalLikePost += P->info.likes;

        adrChild C = P->comments.first;
        while (C != nullptr) {
            jumlahKomentar++;
            totalLikeKomentar += C->info.likes;
            C = C->next;
        }
        P = P->next;
    }

    cout << "===== STATISTIK SOSIAL MEDIA =====\n";
    cout << "Jumlah postingan       : " << jumlahPost << endl;
    cout << "Jumlah komentar        : " << jumlahKomentar << endl;
    cout << "Total like postingan   : " << totalLikePost << endl;
    cout << "Total like komentar    : " << totalLikeKomentar << endl;
}
