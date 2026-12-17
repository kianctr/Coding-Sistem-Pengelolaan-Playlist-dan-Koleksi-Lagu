#ifndef KAYLIST_H
#define KAYLIST_H

#include <iostream>
#include <string>
using namespace std;

// Data yang disimpan di tiap element (tipe bentukan). Playlist dan Lagu masing-masing punya 4 atribut
struct Playlist {
    string idPlaylist;
    string namaPlaylist;
    string mood;
    int jumlahLagu;
};

struct Lagu {
    string idLagu;
    string judul;
    string penyanyi;
    int durasi; // dalam detik
};

struct InfoRelasi {
    int urutan;          // urutan lagu di dalam playlist
    string tglDitambah;  // tanggal lagu ditambahkan ke playlist
};

// Element untuk masing-masing list. 'next' menunjuk ke element berikutnya (single linked list)
typedef struct elmPlaylist *adrPlaylist;
typedef struct elmLagu *adrLagu;
typedef struct elmRelasi *adrRelasi;

struct elmPlaylist {
    Playlist info;
    adrPlaylist next;
};

struct elmLagu {
    Lagu info;
    adrLagu next;
};

// Tipe B: elemen relasi menunjuk ke parent DAN child
struct elmRelasi {
    InfoRelasi info;
    adrPlaylist parent;
    adrLagu child;
    adrRelasi next;
};

struct ListPlaylist { adrPlaylist first; };
struct ListLagu     { adrLagu first; };
struct ListRelasi   { adrRelasi first; };

// Membuat list kosong (first diisi NULL)
void createListPlaylist(ListPlaylist &L);
void createListLagu(ListLagu &L);
void createListRelasi(ListRelasi &L);

// Membuat element baru di memori dengan isi data yang diberikan, next-nya NULL
adrPlaylist alokasiPlaylist(Playlist x);
adrLagu alokasiLagu(Lagu x);
adrRelasi alokasiRelasi(adrPlaylist P, adrLagu C, InfoRelasi x);

// Insert: memasukkan data baru ke list playlist, list lagu, atau list relasi
void insertLastPlaylist(ListPlaylist &L, adrPlaylist P);
void insertLastLagu(ListLagu &L, adrLagu C);
bool insertRelasi(ListRelasi &LR, ListPlaylist &LP, ListLagu &LL,
                  string idPlaylist, string idLagu, string tgl);

// Delete: menghapus playlist, lagu, atau relasi.
// Hasilnya true jika berhasil dihapus, false jika data tidak ditemukan
bool deletePlaylist(ListPlaylist &LP, ListRelasi &LR, string idPlaylist);
bool deleteLagu(ListLagu &LL, ListRelasi &LR, string idLagu);
bool deleteRelasi(ListRelasi &LR, adrPlaylist P, adrLagu C);

// Find: mencari playlist/lagu berdasarkan ID, dan mengecek apakah playlist & lagu berelasi.
// Hasilnya alamat element, atau NULL jika tidak ditemukan
adrPlaylist findPlaylist(ListPlaylist L, string idPlaylist);
adrLagu findLagu(ListLagu L, string idLagu);
adrRelasi findRelasi(ListRelasi LR, adrPlaylist P, adrLagu C);

// Show all: menampilkan seluruh isi list playlist dan list lagu
void showAllPlaylist(ListPlaylist L);
void showAllLagu(ListLagu L);

// Show lewat relasi: menampilkan lagu milik satu playlist, atau playlist yang memuat satu lagu
void showLaguDariPlaylist(ListRelasi LR, adrPlaylist P);
void showPlaylistDariLagu(ListRelasi LR, adrLagu C);

// Count: menghitung jumlah relasi (lagu per playlist, playlist per lagu)
// dan jumlah playlist yang belum memiliki lagu
int countLaguPlaylist(ListRelasi LR, adrPlaylist P);
int countPlaylistDariLagu(ListRelasi LR, adrLagu C);
int countPlaylistTanpaLagu(ListPlaylist LP, ListRelasi LR);

// Show lengkap (Progress 3): setiap playlist beserta lagunya, dan setiap lagu beserta playlistnya,
// lengkap dengan info relasi (urutan dan tanggal ditambahkan)
void showPlaylistBesertaLagu(ListPlaylist LP, ListRelasi LR);
void showLaguBesertaPlaylist(ListLagu LL, ListRelasi LR);

// Count: jumlah lagu yang belum masuk ke playlist mana pun
int countLaguTanpaPlaylist(ListLagu LL, ListRelasi LR);

// Edit relasi (Progress 3). Hasil: 0 = berhasil,
// 1 = relasi yang mau diubah tidak ada,
// 2 = penggantinya sama dengan yang lama, atau relasi baru itu sudah ada
int editChildRelasi(ListRelasi &LR, adrPlaylist P, adrLagu laguLama, adrLagu laguBaru);
int editParentRelasi(ListRelasi &LR, adrLagu C, adrPlaylist playlistLama, adrPlaylist playlistBaru);

#endif
