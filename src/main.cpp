#include "sosmed.h"

int main() {
    ListParent L;
    createListParent(L);

    // Baca angka lalu buang sisa baris agar getline berikutnya tidak kosong.
    auto readInt = [] { int n; cin >> n; if (cin.fail()) { cin.clear(); n = 0; } cin.ignore(1000, '\n'); return n; };
    auto readStr = [] { string s; getline(cin, s); return s; };

    int pilih;
    do {
        cout << "\n===== SOSIAL MEDIA: POST & KOMENTAR =====\n"
             << " 1. Tambah Postingan\n"
             << " 2. Hapus Postingan\n"
             << " 3. Cari Postingan (ID/Username)\n"
             << " 4. Tampilkan Semua Postingan\n"
             << " 5. Tambah Komentar\n"
             << " 6. Hapus Komentar\n"
             << " 7. Cari Komentar\n"
             << " 8. Tampilkan Komentar Postingan\n"
             << " 9. Tampilkan Seluruh Struktur (MLL)\n"
             << " 0. Keluar\n"
             << "Pilih menu: ";
        pilih = readInt();
        switch (pilih) {
            case 1: {
                cout << "ID Post : "; string id = readStr();
                cout << "Caption : "; string cap = readStr();
                cout << "Likes   : "; int like = readInt();
                insertParent(L, createParent(id, cap, like));
                cout << "Postingan ditambahkan.\n";
                break;
            }
            case 2: {
                cout << "ID Post yang dihapus: ";
                cout << (deleteParent(L, readStr()) ? "Postingan dihapus.\n" : "Postingan tidak ditemukan.\n");
                break;
            }
            case 3: {
                cout << "Cari berdasarkan (1) ID / (2) Username: ";
                if (readInt() == 1) {
                    cout << "ID Post yang dicari: ";
                    adrParent P = findParent(L, readStr());
                    if (P == nullptr) cout << "Postingan tidak ditemukan.\n";
                    else cout << "ID Post : " << P->info.idPost << "\nCaption : " << P->info.caption
                              << "\nLikes   : " << P->info.likes << "\n";
                } else {
                    cout << "Username yang dicari: "; string usr = readStr();
                    bool ada = false;
                    for (adrParent P = L.first; P != nullptr; P = P->next) {
                        for (adrChild C = P->comments.first; C != nullptr; C = C->next) {
                            if (C->info.username == usr) {
                                cout << "ID Post : " << P->info.idPost << "\nCaption : " << P->info.caption
                                     << "\nLikes   : " << P->info.likes << "\n------------------------------\n";
                                ada = true;
                                break; // post yg sama jangan tampil 2x kalau username muncul di beberapa komentar
                            }
                        }
                    }
                    if (!ada) cout << "Tidak ada postingan dari username tersebut.\n";
                }
                break;
            }
            case 4: printParent(L); break;
            case 5: {
                cout << "ID Post tujuan komentar: ";
                adrParent P = findParent(L, readStr());
                if (P == nullptr) { cout << "Postingan tidak ditemukan.\n"; break; }
                cout << "ID Komentar : "; string idc = readStr();
                cout << "Username    : "; string usr = readStr();
                cout << "Isi Komentar: "; string isi = readStr();
                cout << "Likes       : "; int like = readInt();
                insertChild(P, createChild(idc, usr, isi, like));
                cout << "Komentar ditambahkan.\n";
                break;
            }
            case 6: {
                cout << "ID Post: ";
                adrParent P = findParent(L, readStr());
                if (P == nullptr) { cout << "Postingan tidak ditemukan.\n"; break; }
                cout << "ID Komentar yang dihapus: ";
                cout << (deleteChild(P, readStr()) ? "Komentar dihapus.\n" : "Komentar tidak ditemukan.\n");
                break;
            }
            case 7: {
                cout << "ID Post: ";
                adrParent P = findParent(L, readStr());
                if (P == nullptr) { cout << "Postingan tidak ditemukan.\n"; break; }
                cout << "ID Komentar yang dicari: ";
                adrChild C = findChild(P, readStr());
                if (C == nullptr) cout << "Komentar tidak ditemukan.\n";
                else cout << "ID Komentar : " << C->info.idComment << "\nUsername    : " << C->info.username
                          << "\nKomentar    : " << C->info.isiKomentar << "\nLikes       : " << C->info.likes << "\n";
                break;
            }
            case 8: cout << "ID Post: "; printChild(findParent(L, readStr())); break;
            case 9: printAll(L); break;
            case 0: cout << "Keluar.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);

    clearAll(L);
    return 0;
}
