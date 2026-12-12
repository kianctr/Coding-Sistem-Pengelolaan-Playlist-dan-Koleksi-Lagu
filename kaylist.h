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

// Element untuk masing-#include "kaylist.h"

void createListPlaylist(ListPlaylist &L) { L.first = NULL; }
void createListLagu(ListLagu &L)         { L.first = NULL; }
void createListRelasi(ListRelasi &L)     { L.first = NULL; }

adrPlaylist alokasiPlaylist(Playlist x) {
    adrPlaylist P = new elmPlaylist;
    P->info = x;
    P->next = NULL;
    return P;
}

adrLagu alokasiLagu(Lagu x) {
    adrLagu C = new elmLagu;
    C->info = x;
    C->next = NULL;
    return C;
}

adrRelasi alokasiRelasi(adrPlaylist P, adrLagu C, InfoRelasi x) {
    adrRelasi R = new elmRelasi;
    R->info = x;
    R->parent = P;
    R->child = C;
    R->next = NULL;
    return R;
}

// (a) Insert playlist sebagai element terakhir
void insertLastPlaylist(ListPlaylist &L, adrPlaylist P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrPlaylist Q = L.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = P;
    }
}

// (b) Insert lagu sebagai element terakhir
void insertLastLagu(ListLagu &L, adrLagu C) {
    if (L.first == NULL) {
        L.first = C;
    } else {
        adrLagu Q = L.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = C;
    }
}

// (c) Insert relasi: playlist & lagu harus ada, relasi tidak boleh kembar.
//     jumlahLagu pada playlist bertambah 1, urutan = jumlahLagu terbaru.
bool insertRelasi(ListRelasi &LR, ListPlaylist &LP, ListLagu &LL,
                  string idPlaylist, string idLagu, string tgl) {
    adrPlaylist P = findPlaylist(LP, idPlaylist);
    adrLagu C = findLagu(LL, idLagu);
    if (P == NULL || C == NULL) return false;
    if (findRelasi(LR, P, C) != NULL) return false;

    P->info.jumlahLagu++;
    InfoRelasi x;
    x.urutan = P->info.jumlahLagu;
    x.tglDitambah = tgl;
    adrRelasi R = alokasiRelasi(P, C, x);

    if (LR.first == NULL) {
        LR.first = R;
    } else {
        adrRelasi Q = LR.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = R;
    }
    return true;
}

// (d) Delete playlist: semua relasi yang menunjuk ke playlist ini dihapus dulu,
//     baru playlist-nya dilepas dari List Playlist. Data lagu tidak ikut terhapus.
bool deletePlaylist(ListPlaylist &LP, ListRelasi &LR, string idPlaylist) {
    adrPlaylist P = findPlaylist(LP, idPlaylist);
    if (P == NULL) return false;

    // hapus semua relasi milik playlist P dari List Relasi
    adrRelasi R = LR.first;
    adrRelasi prevR = NULL;
    while (R != NULL) {
        adrRelasi nextR = R->next;
        if (R->parent == P) {
            if (prevR == NULL) LR.first = nextR;
            else prevR->next = nextR;
            delete R;
        } else {
            prevR = R;
        }
        R = nextR;
    }

    // lepas playlist P dari List Playlist
    adrPlaylist Q = LP.first;
    adrPlaylist prevP = NULL;
    while (Q != P) {
        prevP = Q;
        Q = Q->next;
    }
    if (prevP == NULL) LP.first = P->next;
    else prevP->next = P->next;
    delete P;
    return true;
}

// (e) Delete lagu: setiap relasi yang menunjuk ke lagu ini dihapus lewat deleteRelasi,
//     sehingga jumlahLagu tiap playlist terkait ikut berkurang. Lalu lagunya dilepas dari List Lagu.
bool deleteLagu(ListLagu &LL, ListRelasi &LR, string idLagu) {
    adrLagu C = findLagu(LL, idLagu);
    if (C == NULL) return false;

    adrRelasi R = LR.first;
    while (R != NULL) {
        adrRelasi nextR = R->next; // disimpan dulu karena R bisa terhapus
        if (R->child == C) deleteRelasi(LR, R->parent, C);
        R = nextR;
    }

    // lepas lagu C dari List Lagu
    adrLagu Q = LL.first;
    adrLagu prevC = NULL;
    while (Q != C) {
        prevC = Q;
        Q = Q->next;
    }
    if (prevC == NULL) LL.first = C->next;
    else prevC->next = C->next;
    delete C;
    return true;
}

// (f) Delete relasi antara playlist P dan lagu C.
//     jumlahLagu P berkurang 1, dan urutan lagu setelahnya di playlist P digeser maju
//     supaya urutan tetap 1, 2, 3, ... tanpa lompatan.
bool deleteRelasi(ListRelasi &LR, adrPlaylist P, adrLagu C) {
    adrRelasi R = LR.first;
    adrRelasi prevR = NULL;
    while (R != NULL && !(R->parent == P && R->child == C)) {
        prevR = R;
        R = R->next;
    }
    if (R == NULL) return false;

    int urutanDihapus = R->info.urutan;
    if (prevR == NULL) LR.first = R->next;
    else prevR->next = R->next;
    delete R;

    P->info.jumlahLagu--;
    for (adrRelasi Q = LR.first; Q != NULL; Q = Q->next) {
        if (Q->parent == P && Q->info.urutan > urutanDihapus) Q->info.urutan--;
    }
    return true;
}

// (g) Find playlist berdasarkan ID
adrPlaylist findPlaylist(ListPlaylist L, string idPlaylist) {
    adrPlaylist P = L.first;
    while (P != NULL) {
        if (P->info.idPlaylist == idPlaylist) return P;
        P = P->next;
    }
    return NULL;
}

// (h) Find lagu berdasarkan ID
adrLagu findLagu(ListLagu L, string idLagu) {
    adrLagu C = L.first;
    while (C != NULL) {
        if (C->info.idLagu == idLagu) return C;
        C = C->next;
    }
    return NULL;
}

// (i) Cek apakah playlist P dan lagu C berelasi
adrRelasi findRelasi(ListRelasi LR, adrPlaylist P, adrLagu C) {
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent == P && R->child == C) return R;
        R = R->next;
    }
    return NULL;
}

// (j) Show all playlist
void showAllPlaylist(ListPlaylist L) {
    if (L.first == NULL) {
        cout << "List playlist kosong." << endl;
        return;
    }
    int no = 1;
    for (adrPlaylist P = L.first; P != NULL; P = P->next) {
        cout << no++ << ". [" << P->info.idPlaylist << "] "
             << P->info.namaPlaylist << " | mood: " << P->info.mood
             << " | jumlah lagu: " << P->info.jumlahLagu << endl;
    }
}

// (k) Show all lagu
void showAllLagu(ListLagu L) {
    if (L.first == NULL) {
        cout << "List lagu kosong." << endl;
        return;
    }
    int no = 1;
    for (adrLagu C = L.first; C != NULL; C = C->next) {
        cout << no++ << ". [" << C->info.idLagu << "] "
             << C->info.judul << " - " << C->info.penyanyi
             << " | durasi: " << C->info.durasi << " detik" << endl;
    }
}

// (l) Show lagu dari playlist P: telusuri List Relasi, tampilkan child dari relasi yang parent-nya P
void showLaguDariPlaylist(ListRelasi LR, adrPlaylist P) {
    int no = 1;
    for (adrRelasi R = LR.first; R != NULL; R = R->next) {
        if (R->parent == P) {
            cout << no++ << ". [" << R->child->info.idLagu << "] "
                 << R->child->info.judul << " - " << R->child->info.penyanyi
                 << " | durasi: " << R->child->info.durasi << " detik"
                 << " | urutan: " << R->info.urutan << endl;
        }
    }
    if (no == 1) cout << "Playlist ini belum berisi lagu." << endl;
}

// (m) Show playlist dari lagu C: telusuri List Relasi, tampilkan parent dari relasi yang child-nya C
void showPlaylistDariLagu(ListRelasi LR, adrLagu C) {
    int no = 1;
    for (adrRelasi R = LR.first; R != NULL; R = R->next) {
        if (R->child == C) {
            cout << no++ << ". [" << R->parent->info.idPlaylist << "] "
                 << R->parent->info.namaPlaylist << " | mood: " << R->parent->info.mood
                 << " | urutan di playlist: " << R->info.urutan << endl;
        }
    }
    if (no == 1) cout << "Lagu ini belum masuk ke playlist mana pun." << endl;
}

// (p) Count jumlah lagu pada playlist P: hitung relasi yang parent-nya P
int countLaguPlaylist(ListRelasi LR, adrPlaylist P) {
    int jumlah = 0;
    for (adrRelasi R = LR.first; R != NULL; R = R->next) {
        if (R->parent == P) jumlah++;
    }
    return jumlah;
}

// (q) Count jumlah playlist yang memuat lagu C: hitung relasi yang child-nya C
int countPlaylistDariLagu(ListRelasi LR, adrLagu C) {
    int jumlah = 0;
    for (adrRelasi R = LR.first; R != NULL; R = R->next) {
        if (R->child == C) jumlah++;
    }
    return jumlah;
}

// (s) Count playlist yang tidak memiliki lagu: playlist yang tidak ditunjuk relasi mana pun
int countPlaylistTanpaLagu(ListPlaylist LP, ListRelasi LR) {
    int jumlah = 0;
    for (adrPlaylist P = LP.first; P != NULL; P = P->next) {
        if (countLaguPlaylist(LR, P) == 0) jumlah++;
    }
    return jumlah;
}
