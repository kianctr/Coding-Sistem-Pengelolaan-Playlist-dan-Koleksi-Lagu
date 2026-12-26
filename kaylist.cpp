#include "kaylist.h"

void createListPlaylist(ListPlaylist &L) { L.first = NULL; }
void createListLagu(ListLagu &L)         { L.first = NULL; }
void createListRelasi(ListRelasi &L)     { L.first = NULL; }

// Fungsi bantu: kurangi 1 urutan semua relasi milik playlist P yang urutannya lebih besar
// dari urutanDihapus, supaya urutan tetap 1, 2, 3, ... tanpa lompatan
static void geserUrutan(ListRelasi LR, adrPlaylist P, int urutanDihapus) {
    for (adrRelasi Q = LR.first; Q != NULL; Q = Q->next) {
        if (Q->parent == P && Q->info.urutan > urutanDihapus) Q->info.urutan--;
    }
}

// Fungsi bantu: pindahkan element relasi R ke akhir List Relasi
static void pindahKeAkhir(ListRelasi &LR, adrRelasi R) {
    if (R->next == NULL) return; // sudah di akhir
    if (LR.first == R) {
        LR.first = R->next;
    } else {
        adrRelasi Q = LR.first;
        while (Q->next != R) Q = Q->next;
        Q->next = R->next;
    }
    adrRelasi last = LR.first;
    while (last->next != NULL) last = last->next;
    last->next = R;
    R->next = NULL;
}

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
    if (P != NULL && C != NULL) {              // P dan C ada?
        if (findRelasi(LR, P, C) == NULL) {    // relasi baru?
            P->info.jumlahLagu++;
            InfoRelasi x;
            x.urutan = P->info.jumlahLagu;
            x.tglDitambah = tgl;
            adrRelasi R = alokasiRelasi(P, C, x);

            if (LR.first == NULL) {            // LR kosong?
                LR.first = R;
            } else {
                adrRelasi Q = LR.first;
                while (Q->next != NULL) Q = Q->next;
                Q->next = R;
            }
            return true;
        }
    }
    return false;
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
    while (R != NULL) {                              // R ada?
        if (R->parent == P && R->child == C) {       // R relasi (P, C)?
            int urutanDihapus = R->info.urutan;
            if (R == LR.first) {                     // R di awal list?
                LR.first = R->next;
            } else {
                prevR->next = R->next;
            }
            delete R;

            P->info.jumlahLagu--;
            geserUrutan(LR, P, urutanDihapus);
            return true;
        }
        prevR = R;
        R = R->next;
    }
    return false;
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

// (n) Show setiap playlist beserta lagu yang berelasi, lengkap dengan info relasi
void showPlaylistBesertaLagu(ListPlaylist LP, ListRelasi LR) {
    if (LP.first == NULL) {
        cout << "List playlist kosong." << endl;
        return;
    }
    for (adrPlaylist P = LP.first; P != NULL; P = P->next) {
        cout << "[" << P->info.idPlaylist << "] " << P->info.namaPlaylist
             << " | mood: " << P->info.mood
             << " | jumlah lagu: " << P->info.jumlahLagu << endl;
        int no = 0;
        for (adrRelasi R = LR.first; R != NULL; R = R->next) {
            if (R->parent == P) {
                no++;
                cout << "    - [" << R->child->info.idLagu << "] "
                     << R->child->info.judul << " - " << R->child->info.penyanyi
                     << " | " << R->child->info.durasi << " detik"
                     << " | urutan: " << R->info.urutan
                     << " | ditambahkan: " << R->info.tglDitambah << endl;
            }
        }
        if (no == 0) cout << "    (belum ada lagu)" << endl;
    }
}

// (o) Show setiap lagu beserta playlist yang berelasi, lengkap dengan info relasi
void showLaguBesertaPlaylist(ListLagu LL, ListRelasi LR) {
    if (LL.first == NULL) {
        cout << "List lagu kosong." << endl;
        return;
    }
    for (adrLagu C = LL.first; C != NULL; C = C->next) {
        cout << "[" << C->info.idLagu << "] " << C->info.judul << " - "
             << C->info.penyanyi << " | durasi: " << C->info.durasi << " detik" << endl;
        int no = 0;
        for (adrRelasi R = LR.first; R != NULL; R = R->next) {
            if (R->child == C) {
                no++;
                cout << "    - [" << R->parent->info.idPlaylist << "] "
                     << R->parent->info.namaPlaylist
                     << " | mood: " << R->parent->info.mood
                     << " | urutan: " << R->info.urutan
                     << " | ditambahkan: " << R->info.tglDitambah << endl;
            }
        }
        if (no == 0) cout << "    (belum masuk playlist mana pun)" << endl;
    }
}

// (r) Count lagu yang tidak memiliki playlist: lagu yang tidak ditunjuk relasi mana pun
int countLaguTanpaPlaylist(ListLagu LL, ListRelasi LR) {
    int jumlah = 0;
    for (adrLagu C = LL.first; C != NULL; C = C->next) {
        if (countPlaylistDariLagu(LR, C) == 0) jumlah++;
    }
    return jumlah;
}

// (t, bagian 1) Ganti lagu (child) pada relasi playlist P.
//     Hanya pointer child yang diubah. Urutan dan tanggal tetap, lagu baru menempati "slot" yang sama.
int editChildRelasi(ListRelasi &LR, adrPlaylist P, adrLagu laguLama, adrLagu laguBaru) {
    adrRelasi R = findRelasi(LR, P, laguLama);
    if (R == NULL) return 1;
    if (laguBaru == laguLama || findRelasi(LR, P, laguBaru) != NULL) return 2;
    R->child = laguBaru;
    return 0;
}

// (t, bagian 2) Ganti playlist (parent) pada relasi lagu C.
//     jumlahLagu playlist lama berkurang dan urutan setelahnya digeser, jumlahLagu playlist baru
//     bertambah, urutan lagu di playlist baru = jumlahLagu barunya, lalu relasi dipindah ke akhir
//     List Relasi supaya urutan penelusuran sama dengan urutan lagu di playlist baru.
int editParentRelasi(ListRelasi &LR, adrLagu C, adrPlaylist playlistLama, adrPlaylist playlistBaru) {
    adrRelasi R = findRelasi(LR, playlistLama, C);
    if (R != NULL) {                                  // R ada?
        if (playlistBaru != playlistLama && findRelasi(LR, playlistBaru, C) == NULL) { // pengganti valid?
            int urutanLama = R->info.urutan;
            playlistLama->info.jumlahLagu--;
            geserUrutan(LR, playlistLama, urutanLama);

            R->parent = playlistBaru;
            playlistBaru->info.jumlahLagu++;
            R->info.urutan = playlistBaru->info.jumlahLagu;
            pindahKeAkhir(LR, R);
            return 0;
        }
        return 2;
    }
    return 1;
}
