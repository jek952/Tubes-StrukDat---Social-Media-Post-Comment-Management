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

// =====================================================
// MENU FITUR PROGRAM
// =====================================================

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
