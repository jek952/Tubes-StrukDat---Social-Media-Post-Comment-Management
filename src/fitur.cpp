#include "sosmed.h"


void tambahPost(ListParent &L) {
    elmParent *P = new elmParent;

    cout << endl;
    cout << "=== TAMBAH POST ===" << endl;

    cout << "ID Post    : ";
    cin >> P->id;
    cin.ignore(1000, '\n');

    cout << "Username   : ";
    getline(cin, P->username);

    cout << "Caption    : ";
    getline(cin, P->caption);

    createListChild(P->child);
    P->next = nullptr;

    insertParent(L, P);

    cout << endl;
    cout << "Post berhasil ditambahkan!" << endl;
}


void tampilSemuaPost(ListParent L) {
    elmParent *P = L.first;

    cout << "\\n=== SEMUA POST ===\\n";
    if (P == nullptr) {
        cout << "Belum ada post.\\n";
        return;
    }

    while (P != nullptr) {
        int jumlah = 0;
        elChild *C = P->child.first;

        while (C != nullptr) {
            jumlah++;
            C = C->next;
        }

        cout << "\\nID       : " << P->id;
        cout << "\\nUsername : @" << P->username;
        cout << "\\nCaption  : " << P->caption;
        cout << "\\nKomentar : " << jumlah << "\\n";

        P = P->next;
    }
}


void cariPost(ListParent L) {
    int id;
    cout << "\\nMasukkan ID post yang dicari: ";
    cin >> id;

    elmParent *P = L.first;
    while (P != nullptr && P->id != id) {
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Post tidak ditemukan.\\n";
    } else {
        cout << "\\nPost ditemukan!";
        cout << "\\nID       : " << P->id;
        cout << "\\nUsername : @" << P->username;
        cout << "\\nCaption  : " << P->caption << "\\n";
    }
}


void hapusPost(ListParent &L) {
    int id;
    cout << "\\nMasukkan ID post yang akan dihapus: ";
    cin >> id;

    elmParent *P = L.first;
    elmParent *prev = nullptr;

    while (P != nullptr && P->id != id) {
        prev = P;
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Post tidak ditemukan.\\n";
        return;
    }


    elChild *C = P->child.first;
    while (C != nullptr) {
        elChild *hapus = C;
        C = C->next;
        delete hapus;
    }


    if (prev == nullptr) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }

    if (P == L.last) {
        L.last = prev;
    }

    delete P;
    cout << "Post dan seluruh komentarnya berhasil dihapus.\\n";
}

void tambahKomentar(ListParent &L) {
    int idPost;
    cout << "\\nMasukkan ID post tujuan komentar: ";
    cin >> idPost;

    elmParent *P = L.first;
    while (P != nullptr && P->id != idPost) {
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Post tidak ditemukan.\\n";
        return;
    }

    elChild *C = new elChild;

    cout << "ID komentar : ";
    cin >> C->id;
    cin.ignore(1000, '\\n');

    cout << "Username    : ";
    getline(cin, C->username);

    cout << "Komentar    : ";
    getline(cin, C->isiKomentar);

    C->next = nullptr;
    insertChild(P, C);

    cout << "Komentar berhasil ditambahkan.\\n";
}


void tampilKomentar(ListParent L) {
    int idPost;
    cout << "\\nMasukkan ID post: ";
    cin >> idPost;

    elmParent *P = L.first;
    while (P != nullptr && P->id != idPost) {
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Post tidak ditemukan.\\n";
        return;
    }

    cout << "\\nKomentar untuk post ID " << P->id << ":\\n";
    elChild *C = P->child.first;

    if (C == nullptr) {
        cout << "Belum ada komentar.\\n";
        return;
    }

    while (C != nullptr) {
        cout << "\\nID komentar : " << C->id;
        cout << "\\nUsername    : @" << C->username;
        cout << "\\nKomentar    : " << C->isiKomentar << "\\n";
        C = C->next;
    }
}


void cariKomentar(ListParent L) {
    int idPost, idKomentar;

    cout << "\\nMasukkan ID post: ";
    cin >> idPost;
    cout << "Masukkan ID komentar: ";
    cin >> idKomentar;

    elmParent *P = L.first;
    while (P != nullptr && P->id != idPost) {
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Post tidak ditemukan.\\n";
        return;
    }

    elChild *C = P->child.first;
    while (C != nullptr && C->id != idKomentar) {
        C = C->next;
    }

    if (C == nullptr) {
        cout << "Komentar tidak ditemukan.\\n";
    } else {
        cout << "\\nKomentar ditemukan!";
        cout << "\\nID komentar : " << C->id;
        cout << "\\nUsername    : @" << C->username;
        cout << "\\nIsi         : " << C->isiKomentar << "\\n";
    }
}


void hapusKomentar(ListParent &L) {
    int idPost, idKomentar;

    cout << "\\nMasukkan ID post: ";
    cin >> idPost;
    cout << "Masukkan ID komentar yang akan dihapus: ";
    cin >> idKomentar;

    elmParent *P = L.first;
    while (P != nullptr && P->id != idPost) {
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Post tidak ditemukan.\\n";
        return;
    }

    elChild *C = P->child.first;
    elChild *prev = nullptr;

    while (C != nullptr && C->id != idKomentar) {
        prev = C;
        C = C->next;
    }

    if (C == nullptr) {
        cout << "Komentar tidak ditemukan.\\n";
        return;
    }

    if (prev == nullptr) {
        P->child.first = C->next;
    } else {
        prev->next = C->next;
    }

    if (C == P->child.last) {
        P->child.last = prev;
    }

    delete C;
    cout << "Komentar berhasil dihapus.\\n";
}

void menuFitur(ListParent &L) {
    int pilihan;

    do {
        cout << "\n========== SOCIAL MEDIA POST & COMMENT ==========";
        cout << "\n1. Tambah Post";
        cout << "\n2. Tampilkan Semua Post";
        cout << "\n3. Cari Post";
        cout << "\n4. Hapus Post";
        cout << "\n5. Tambah Komentar";
        cout << "\n6. Tampilkan Komentar";
        cout << "\n7. Cari Komentar";
        cout << "\n8. Hapus Komentar";
        cout << "\n0. Keluar";
        cout << "\nPilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: tambahPost(L); break;
            case 2: tampilSemuaPost(L); break;
            case 3: cariPost(L); break;
            case 4: hapusPost(L); break;
            case 5: tambahKomentar(L); break;
            case 6: tampilKomentar(L); break;
            case 7: cariKomentar(L); break;
            case 8: hapusKomentar(L); break;
            case 0: cout << "Program selesai.\\n"; break;
            default: cout << "Pilihan tidak valid.\\n";
        }
    } while (pilihan != 0);
}

