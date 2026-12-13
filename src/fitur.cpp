#include "sosmed.h"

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
    if (L.first == nullptr) {
        cout << "Belum ada postingan.\n";
        return;
    }

    bool ditemukan = false;
    adrParent P = L.first;

    cout << "\n===== HASIL PENCARIAN KOMENTAR @" << username << " =====\n";
    while (P != nullptr) {
        adrChild C = P->comments.first;
        while (C != nullptr) {
            if (C->info.username == username) {
                cout << "Postingan   : " << P->info.idPost << " (" << P->info.caption << ")\n";
                cout << "ID Komentar : " << C->info.idComment << endl;
                cout << "Isi         : " << C->info.isiKomentar << endl;
                cout << "Likes       : " << C->info.likes << endl;
                cout << "-------------------------------------------------\n";
                ditemukan = true;
            }
            C = C->next;
        }
        P = P->next;
    }

    if (!ditemukan) {
        cout << "Komentar dari username @" << username << " tidak ditemukan.\n";
    }
}

void showStatistics(ListParent L) {
    int jumlahPost = 0;
    int jumlahKomentar = 0;
    int totalLikePost = 0;
    int totalLikeKomentar = 0;
    int postTanpaKomentar = 0;

    adrParent P = L.first;
    while (P != nullptr) {
        jumlahPost++;
        totalLikePost += P->info.likes;

        if (P->comments.first == nullptr) {
            postTanpaKomentar++;
        }

        adrChild C = P->comments.first;
        while (C != nullptr) {
            jumlahKomentar++;
            totalLikeKomentar += C->info.likes;
            C = C->next;
        }
        P = P->next;
    }

    cout << "\n============ STATISTIK SOSIAL MEDIA =============\n";
    cout << "Jumlah Postingan       : " << jumlahPost << endl;
    cout << "Post Tanpa Komentar    : " << postTanpaKomentar << endl;
    cout << "Jumlah Komentar        : " << jumlahKomentar << endl;
    cout << "Total Like Postingan   : " << totalLikePost << endl;
    cout << "Total Like Komentar    : " << totalLikeKomentar << endl;

    adrParent populer = findMostLikedPost(L);
    if (populer != nullptr) {
        cout << "-------------------------------------------------\n";
        cout << "Postingan Terpopuler   : " << populer->info.idPost
             << " (" << populer->info.likes << " likes)\n";
        cout << "Caption                : " << populer->info.caption << endl;
    }
    cout << "=================================================\n";
}