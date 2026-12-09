#include "sosmed.h" // Mengimpor definisi struct (elmParent, elmChild, ListChild) dan prototipe fungsi

// insertChild: menambahkan node komentar C di akhir SLL komentar milik parent P (insert last)
void insertChild(adrParent P, adrChild C) {
    if (P == nullptr || C == nullptr) return; // Pengaman: hentikan jika post P atau komentar C null
    C->next = nullptr;                        // Pastikan C menjadi node terakhir (next = nullptr)
    if (P->comments.first == nullptr) {       // Jika list komentar pada post P masih kosong
        P->comments.first = C;                // Jadikan C sebagai komentar pertama (first)
    } else {                                  // Jika list komentar pada post P sudah terisi
        adrChild Q = P->comments.first;       // Mulai penelusuran dari komentar pertama
        while (Q->next != nullptr) {          // Maju terus sampai menemukan node paling akhir
            Q = Q->next;                      // Geser pointer bantu Q ke node berikutnya
        }
        Q->next = C;                          // Sambungkan node terakhir ke komentar baru C
    }
}