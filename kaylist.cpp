#include "kaylist.h"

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
