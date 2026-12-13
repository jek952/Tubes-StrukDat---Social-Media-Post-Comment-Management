#include "sosmed.h"

int bacaAngka() {
    int n;
    cin >> n;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    cin.ignore(1000, '\n');
    return n;
}

string bacaTeks() {
    string teks;
    getline(cin, teks);
    return teks;
}

void jedaLayar() {
    cout << "\nTekan Enter untuk kembali ke menu...";
    string dummy;
    getline(cin, dummy);
}

void tampilkanMenu() {
    cout << "\n=================================================\n";
    cout << "      SOCIAL MEDIA POST & COMMENT MANAGEMENT     \n";
    cout << "=================================================\n";
    cout << "  1. Tambah Postingan\n";
    cout << "  2. Tampilkan Postingan (Terlama -> Terbaru)\n";
    cout << "  3. Tampilkan Postingan (Terbaru -> Terlama)\n";
    cout << "  4. Cari Postingan (berdasarkan ID)\n";
    cout << "  5. Hapus Postingan\n";
    cout << "  6. Tambah Komentar pada Postingan\n";
    cout << "  7. Tampilkan Komentar pada Postingan\n";
    cout << "  8. Cari Komentar (berdasarkan ID)\n";
    cout << "  9. Hapus Komentar dari Postingan\n";
    cout << " 10. Tampilkan Seluruh Struktur (printAll)\n";
    cout << " 11. Like Postingan / Komentar\n";
    cout << " 12. Cari Komentar berdasarkan Username\n";
    cout << " 13. Statistik & Postingan Terpopuler\n";
    cout << " 14. Muat Data Contoh (4 Post, 6 Komentar)\n";
    cout << "  0. Keluar\n";
    cout << "=================================================\n";
    cout << "Pilih menu [0-14]: ";
}

void muatDataContoh(ListParent &L) {
    clearAll(L);

    adrParent p1 = createParent("P01", "Belajar Struktur Data MLL hari ini!", 45);
    adrParent p2 = createParent("P02", "Suasana sore di kampus sambil ngopi", 120);
    adrParent p3 = createParent("P03", "Rekomendasi buku C++ buat pemula?", 30);
    adrParent p4 = createParent("P04", "Update progres tugas besar kelompok", 15);

    insertParent(L, p1);
    insertParent(L, p2);
    insertParent(L, p3);
    insertParent(L, p4);

    insertChild(p1, createChild("C01", "juan", "Semangat gas terus!", 10));
    insertChild(p1, createChild("C02", "dzakky", "Bagian DLL lumayan menantang nih", 8));
    insertChild(p1, createChild("C03", "akmal", "Jangan lupa cek pointer prev ya", 12));

    insertChild(p2, createChild("C04", "akmal", "Enak banget tuh kopinya", 5));
    insertChild(p2, createChild("C05", "juan", "Ikut dong besok", 7));

    insertChild(p3, createChild("C06", "dzakky", "Coba baca C++ Primer", 14));
}

int main() {
    ListParent L;
    createListParent(L);

    int pilih;
    do {
        tampilkanMenu();
        pilih = bacaAngka();

        switch (pilih) {
            case 1: {
                cout << "\n--- Tambah Postingan ---\n";
                cout << "ID Post : ";
                string id = bacaTeks();
                if (id == "") {
                    cout << "ID Post tidak boleh kosong.\n";
                    break;
                }
                if (findParent(L, id) != nullptr) {
                    cout << "ID Post '" << id << "' sudah terdaftar.\n";
                    break;
                }
                cout << "Caption : ";
                string cap = bacaTeks();
                cout << "Likes   : ";
                int like = bacaAngka();
                if (like < 0) {
                    cout << "Jumlah likes tidak valid (diatur ke 0).\n";
                    like = 0;
                }
                insertParent(L, createParent(id, cap, like));
                cout << "Postingan berhasil ditambahkan.\n";
                break;
            }
            case 2:
                printParent(L);
                break;
            case 3:
                printParentReverse(L);
                break;
            case 4: {
                cout << "\n--- Cari Postingan ---\n";
                cout << "ID Post yang dicari: ";
                string id = bacaTeks();
                adrParent P = findParent(L, id);
                if (P == nullptr) {
                    cout << "Postingan tidak ditemukan.\n";
                } else {
                    cout << "-------------------------------------------------\n";
                    cout << "ID Post         : " << P->info.idPost << endl;
                    cout << "Caption         : " << P->info.caption << endl;
                    cout << "Likes           : " << P->info.likes << endl;
                    cout << "Jumlah Komentar : " << countComments(P) << endl;
                    cout << "-------------------------------------------------\n";
                }
                break;
            }
            case 5: {
                cout << "\n--- Hapus Postingan ---\n";
                cout << "ID Post yang dihapus: ";
                string id = bacaTeks();
                if (deleteParent(L, id)) {
                    cout << "Postingan beserta seluruh komentarnya berhasil dihapus.\n";
                } else {
                    cout << "Postingan tidak ditemukan.\n";
                }
                break;
            }
            case 6: {
                cout << "\n--- Tambah Komentar ---\n";
                cout << "ID Post tujuan: ";
                string idPost = bacaTeks();
                adrParent P = findParent(L, idPost);
                if (P == nullptr) {
                    cout << "Postingan tidak ditemukan.\n";
                    break;
                }
                cout << "ID Komentar  : ";
                string idc = bacaTeks();
                if (idc == "") {
                    cout << "ID Komentar tidak boleh kosong.\n";
                    break;
                }
                if (findChild(P, idc) != nullptr) {
                    cout << "ID Komentar '" << idc << "' sudah ada pada postingan ini.\n";
                    break;
                }
                cout << "Username     : ";
                string usr = bacaTeks();
                cout << "Isi Komentar : ";
                string isi = bacaTeks();
                cout << "Likes        : ";
                int like = bacaAngka();
                if (like < 0) {
                    cout << "Jumlah likes tidak valid (diatur ke 0).\n";
                    like = 0;
                }
                insertChild(P, createChild(idc, usr, isi, like));
                cout << "Komentar berhasil ditambahkan.\n";
                break;
            }
            case 7: {
                cout << "\n--- Tampilkan Komentar Postingan ---\n";
                cout << "ID Post: ";
                string idPost = bacaTeks();
                adrParent P = findParent(L, idPost);
                if (P == nullptr) {
                    cout << "Postingan tidak ditemukan.\n";
                } else {
                    cout << "Komentar pada [" << P->info.idPost << "] " << P->info.caption << ":\n";
                    printChild(P);
                }
                break;
            }
            case 8: {
                cout << "\n--- Cari Komentar ---\n";
                cout << "ID Post: ";
                string idPost = bacaTeks();
                adrParent P = findParent(L, idPost);
                if (P == nullptr) {
                    cout << "Postingan tidak ditemukan.\n";
                    break;
                }
                cout << "ID Komentar yang dicari: ";
                string idc = bacaTeks();
                adrChild C = findChild(P, idc);
                if (C == nullptr) {
                    cout << "Komentar tidak ditemukan.\n";
                } else {
                    cout << "-------------------------------------------------\n";
                    cout << "ID Komentar : " << C->info.idComment << endl;
                    cout << "Username    : @" << C->info.username << endl;
                    cout << "Komentar    : " << C->info.isiKomentar << endl;
                    cout << "Likes       : " << C->info.likes << endl;
                    cout << "-------------------------------------------------\n";
                }
                break;
            }
            case 9: {
                cout << "\n--- Hapus Komentar ---\n";
                cout << "ID Post: ";
                string idPost = bacaTeks();
                adrParent P = findParent(L, idPost);
                if (P == nullptr) {
                    cout << "Postingan tidak ditemukan.\n";
                    break;
                }
                cout << "ID Komentar yang dihapus: ";
                string idc = bacaTeks();
                if (deleteChild(P, idc)) {
                    cout << "Komentar berhasil dihapus.\n";
                } else {
                    cout << "Komentar tidak ditemukan.\n";
                }
                break;
            }
            case 10:
                printAll(L);
                break;
            case 11: {
                cout << "\n--- Tambah Like ---\n";
                cout << "1. Like Postingan\n";
                cout << "2. Like Komentar\n";
                cout << "Pilih [1-2]: ";
                int sub = bacaAngka();
                if (sub == 1) {
                    cout << "ID Post: ";
                    adrParent P = findParent(L, bacaTeks());
                    if (P == nullptr) {
                        cout << "Postingan tidak ditemukan.\n";
                    } else {
                        likePost(P);
                        cout << "Like ditambahkan! Total likes " << P->info.idPost
                             << ": " << P->info.likes << endl;
                    }
                } else if (sub == 2) {
                    cout << "ID Post: ";
                    adrParent P = findParent(L, bacaTeks());
                    if (P == nullptr) {
                        cout << "Postingan tidak ditemukan.\n";
                        break;
                    }
                    cout << "ID Komentar: ";
                    adrChild C = findChild(P, bacaTeks());
                    if (C == nullptr) {
                        cout << "Komentar tidak ditemukan.\n";
                    } else {
                        likeComment(C);
                        cout << "Like ditambahkan! Total likes " << C->info.idComment
                             << ": " << C->info.likes << endl;
                    }
                } else {
                    cout << "Pilihan tidak valid.\n";
                }
                break;
            }
            case 12: {
                cout << "\n--- Cari Komentar berdasarkan Username ---\n";
                cout << "Username: ";
                string usr = bacaTeks();
                searchCommentsByUsername(L, usr);
                break;
            }
            case 13:
                showStatistics(L);
                break;
            case 14:
                muatDataContoh(L);
                cout << "Data contoh berhasil dimuat (4 postingan, 6 komentar).\n";
                break;
            case 0:
                cout << "Program selesai. Terima kasih!\n";
                break;
            default:
                cout << "Pilihan tidak valid. Masukkan angka 0 sampai 14.\n";
        }

        if (pilih != 0) {
            jedaLayar();
        }
    } while (pilih != 0);

    clearAll(L);
    return 0;
}