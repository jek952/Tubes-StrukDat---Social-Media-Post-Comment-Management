#include "sosmed.h"
#include <limits>


int countComments(adrParent P) {
    if (P == nullptr) return 0;

    int jumlah = 0;
    adrChild C = P->comments.first;

    while (C != nullptr) {
        jumlah++;
        C = C->next;
    }
    return jumlah;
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

adrChild createChild(string idComment, string username,
                     string isiKomentar, int likes) {
    adrChild C = new elmChild;

    C->info.idComment = idComment;
    C->info.username = username;
    C->info.isiKomentar = isiKomentar;
    C->info.likes = likes;
    C->next = nullptr;

    return C;
}

adrChild findChild(adrParent P, string idComment) {
    if (P == nullptr) return nullptr;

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
    if (P == nullptr) return false;

    adrChild C = P->comments.first;
    adrChild prev = nullptr;

    while (C != nullptr && C->info.idComment != idComment) {
        prev = C;
        C = C->next;
    }

    if (C == nullptr) return false;

    if (prev == nullptr) {
        P->comments.first = C->next;
    } else {
        prev->next = C->next;
    }

    delete C;
    return true;
}

bool deleteParent(ListParent &L, string idPost) {
    adrParent P = L.first;

    while (P != nullptr && P->info.idPost != idPost) {
        P = P->next;
    }

    if (P == nullptr) return false;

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

    adrChild C = P->comments.first;
    while (C != nullptr) {
        adrChild hapus = C;
        C = C->next;
        delete hapus;
    }

    delete P;
    return true;
}

void printParent(ListParent L) {
    adrParent P = L.first;

    if (P == nullptr) {
        cout << "Belum ada post." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "\nID Post   : " << P->info.idPost << endl;
        cout << "Caption   : " << P->info.caption << endl;
        cout << "Likes     : " << P->info.likes << endl;
        cout << "Komentar  : " << countComments(P) << endl;
        P = P->next;
    }
}

void printParentReverse(ListParent L) {
    adrParent P = L.last;

    if (P == nullptr) {
        cout << "Belum ada post." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "\nID Post : " << P->info.idPost << endl;
        cout << "Caption : " << P->info.caption << endl;
        cout << "Likes   : " << P->info.likes << endl;
        P = P->prev;
    }
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "Post tidak ditemukan." << endl;
        return;
    }

    adrChild C = P->comments.first;

    cout << "\nKomentar untuk Post " << P->info.idPost << endl;

    if (C == nullptr) {
        cout << "Belum ada komentar." << endl;
        return;
    }

    while (C != nullptr) {
        cout << "\nID Komentar : " << C->info.idComment << endl;
        cout << "Username    : " << C->info.username << endl;
        cout << "Isi         : " << C->info.isiKomentar << endl;
        cout << "Likes       : " << C->info.likes << endl;
        C = C->next;
    }
}

void printAll(ListParent L) {
    printParent(L);

    adrParent P = L.first;
    while (P != nullptr) {
        printChild(P);
        P = P->next;
    }
}

void likePost(adrParent P) {
    if (P == nullptr) {
        cout << "Post tidak ditemukan." << endl;
        return;
    }

    P->info.likes++;
    cout << "Like post berhasil. Total likes: "
         << P->info.likes << endl;
}

void likeComment(adrChild C) {
    if (C == nullptr) {
        cout << "Komentar tidak ditemukan." << endl;
        return;
    }

    C->info.likes++;
    cout << "Like komentar berhasil. Total likes: "
         << C->info.likes << endl;
}

adrParent findMostLikedPost(ListParent L) {
    adrParent P = L.first;

    if (P == nullptr) return nullptr;

    adrParent palingBanyak = P;
    P = P->next;

    while (P != nullptr) {
        if (P->info.likes > palingBanyak->info.likes) {
            palingBanyak = P;
        }
        P = P->next;
    }

    return palingBanyak;
}

void searchCommentsByUsername(ListParent L, string username) {
    bool ketemu = false;
    adrParent P = L.first;

    while (P != nullptr) {
        adrChild C = P->comments.first;

        while (C != nullptr) {
            if (C->info.username == username) {
                cout << "\nID Post     : " << P->info.idPost << endl;
                cout << "ID Komentar : " << C->info.idComment << endl;
                cout << "Username    : " << C->info.username << endl;
                cout << "Komentar    : " << C->info.isiKomentar << endl;
                cout << "Likes       : " << C->info.likes << endl;
                ketemu = true;
            }
            C = C->next;
        }
        P = P->next;
    }

    if (!ketemu) {
        cout << "Komentar dari username tersebut tidak ditemukan." << endl;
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

    cout << "\n========== STATISTIK ==========" << endl;
    cout << "Jumlah Post          : " << jumlahPost << endl;
    cout << "Jumlah Komentar      : " << jumlahKomentar << endl;
    cout << "Total Like Post      : " << totalLikePost << endl;
    cout << "Total Like Komentar  : " << totalLikeKomentar << endl;
}


void menuFitur(ListParent &L) {
    int pilihan;
    string idPost, idComment, caption, username, isi;

    do {
        cout << "\n========== SOCIAL MEDIA POST & COMMENT ==========" << endl;
        cout << "1. Tambah Post" << endl;
        cout << "2. Tampilkan Semua Post" << endl;
        cout << "3. Cari Post" << endl;
        cout << "4. Hapus Post" << endl;
        cout << "5. Tambah Komentar" << endl;
        cout << "6. Tampilkan Komentar" << endl;
        cout << "7. Cari Komentar" << endl;
        cout << "8. Hapus Komentar" << endl;
        cout << "9. Like Post" << endl;
        cout << "10. Like Komentar" << endl;
        cout << "11. Post dengan Like Terbanyak" << endl;
        cout << "12. Cari Komentar berdasarkan Username" << endl;
        cout << "13. Tampilkan Statistik" << endl;
        cout << "14. Tampilkan Post Terbalik" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        adrParent P;
        adrChild C;

        switch (pilihan) {
        case 1:
            cout << "\n=== TAMBAH POST ===" << endl;
            cout << "ID Post : ";
            getline(cin, idPost);

            if (findParent(L, idPost) != nullptr) {
                cout << "ID Post sudah digunakan." << endl;
                break;
            }

            cout << "Caption : ";
            getline(cin, caption);

            P = createParent(idPost, caption, 0);
            insertParent(L, P);
            cout << "Post berhasil ditambahkan." << endl;
            break;

        case 2:
            printParent(L);
            break;

        case 3:
            cout << "Masukkan ID Post: ";
            getline(cin, idPost);
            P = findParent(L, idPost);

            if (P == nullptr) {
                cout << "Post tidak ditemukan." << endl;
            } else {
                cout << "\nID Post  : " << P->info.idPost << endl;
                cout << "Caption  : " << P->info.caption << endl;
                cout << "Likes    : " << P->info.likes << endl;
                cout << "Komentar : " << countComments(P) << endl;
            }
            break;

        case 4:
            cout << "Masukkan ID Post yang akan dihapus: ";
            getline(cin, idPost);

            if (deleteParent(L, idPost)) {
                cout << "Post dan seluruh komentarnya berhasil dihapus." << endl;
            } else {
                cout << "Post tidak ditemukan." << endl;
            }
            break;

        case 5:
            cout << "Masukkan ID Post tujuan: ";
            getline(cin, idPost);
            P = findParent(L, idPost);

            if (P == nullptr) {
                cout << "Post tidak ditemukan." << endl;
                break;
            }

            cout << "ID Komentar : ";
            getline(cin, idComment);

            if (findChild(P, idComment) != nullptr) {
                cout << "ID komentar sudah digunakan pada post ini." << endl;
                break;
            }

            cout << "Username    : ";
            getline(cin, username);
            cout << "Isi Komentar: ";
            getline(cin, isi);

            C = createChild(idComment, username, isi, 0);
            insertChild(P, C);
            cout << "Komentar berhasil ditambahkan." << endl;
            break;

        case 6:
            cout << "Masukkan ID Post: ";
            getline(cin, idPost);
            P = findParent(L, idPost);
            printChild(P);
            break;

        case 7:
            cout << "Masukkan ID Post: ";
            getline(cin, idPost);
            P = findParent(L, idPost);

            if (P == nullptr) {
                cout << "Post tidak ditemukan." << endl;
                break;
            }

            cout << "Masukkan ID Komentar: ";
            getline(cin, idComment);
            C = findChild(P, idComment);

            if (C == nullptr) {
                cout << "Komentar tidak ditemukan." << endl;
            } else {
                cout << "ID Komentar : " << C->info.idComment << endl;
                cout << "Username    : " << C->info.username << endl;
                cout << "Isi         : " << C->info.isiKomentar << endl;
                cout << "Likes       : " << C->info.likes << endl;
            }
            break;

        case 8:
            cout << "Masukkan ID Post: ";
            getline(cin, idPost);
            P = findParent(L, idPost);

            if (P == nullptr) {
                cout << "Post tidak ditemukan." << endl;
                break;
            }

            cout << "Masukkan ID Komentar yang dihapus: ";
            getline(cin, idComment);

            if (deleteChild(P, idComment)) {
                cout << "Komentar berhasil dihapus." << endl;
            } else {
                cout << "Komentar tidak ditemukan." << endl;
            }
            break;

        case 9:
            cout << "Masukkan ID Post: ";
            getline(cin, idPost);
            likePost(findParent(L, idPost));
            break;

        case 10:
            cout << "Masukkan ID Post: ";
            getline(cin, idPost);
            P = findParent(L, idPost);

            if (P == nullptr) {
                cout << "Post tidak ditemukan." << endl;
                break;
            }

            cout << "Masukkan ID Komentar: ";
            getline(cin, idComment);
            likeComment(findChild(P, idComment));
            break;

        case 11:
            P = findMostLikedPost(L);

            if (P == nullptr) {
                cout << "Belum ada post." << endl;
            } else {
                cout << "Post dengan like terbanyak:" << endl;
                cout << "ID Post : " << P->info.idPost << endl;
                cout << "Caption : " << P->info.caption << endl;
                cout << "Likes   : " << P->info.likes << endl;
            }
            break;

        case 12:
            cout << "Masukkan username: ";
            getline(cin, username);
            searchCommentsByUsername(L, username);
            break;

        case 13:
            showStatistics(L);
            break;

        case 14:
            printParentReverse(L);
            break;

        case 0:
            cout << "Program selesai." << endl;
            break;

        default:
            cout << "Pilihan tidak valid." << endl;
        }

    } while (pilihan != 0);
}
