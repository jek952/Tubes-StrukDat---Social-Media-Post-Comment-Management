# Diajak Juan Strukdat

Sistem manajemen postingan & komentar media sosial dengan Multi Linked List (List to List) — C++.

**Anggota:** Juan, Dzakky, Akmal

## Struktur File

| File | Isi |
|---|---|
| `src/sosmed.h` | Struct dan prototipe fungsi |
| `src/parent.cpp` | Operasi linked list parent (postingan) |
| `src/child.cpp` | Operasi linked list child (komentar) |
| `src/fitur.cpp` | Fungsi bantu (cari, tampil, hapus) |
| `src/main.cpp` | Menu utama |

## Compile

```bash
g++ -std=c++17 src/*.cpp -o sosmed
```

## Run

```bash
./sosmed
```

## Cara Pakai

1. Jalankan `./sosmed`, lalu pilih menu dengan mengetik angka lalu Enter.
2. Isi data sesuai prompt (ID Post, Caption, Likes, dst).
3. Menu:
   - `1` tambah postingan
   - `2` lihat postingan (maju / mundur)
   - `3` hapus postingan
   - `4` tambah komentar
   - `5` lihat / hapus komentar
   - `6` pencarian (post / komentar / username)
   - `7` tampilkan semua data (MLL)
   - `8` like & statistik
   - `9` muat data contoh
   - `0` keluar

Data hanya disimpan di memori; keluar dari program berarti data hilang.
