#include "kaylist.h"

string bacaTeks(string label) {
    string s;
    cout << label << ": ";
    getline(cin, s);
    return s;
}

int bacaAngka(string label) {
    string s = bacaTeks(label);
    try { return stoi(s); } catch (...) { return -1; }
}

int main() {
    ListPlaylist LP;
    ListLagu LL;
    ListRelasi LR;
    createListPlaylist(LP);
    createListLagu(LL);
    createListRelasi(LR);

    int pilih = -1;
    while (pilih != 0) {
        cout << "KAYLIST (Playlist & Lagu)" << endl;
        cout << "_________________________" << endl;
        cout << " " << endl;
        cout << "1. Insert playlist" << endl;
        cout << "2. Insert lagu" << endl;
        cout << "3. Insert relasi (tambah lagu ke playlist)" << endl;
        cout << "4. Find playlist" << endl;
        cout << "5. Find lagu" << endl;
        cout << "6. Cek relasi playlist & lagu" << endl;
        cout << "7. Show all playlist" << endl;
        cout << "8. Show all lagu" << endl;
        cout << "9. Delete playlist" << endl;
        cout << "10. Delete lagu" << endl;
        cout << "11. Delete relasi (hapus lagu dari playlist)" << endl;
        cout << "12. Show lagu dari playlist tertentu" << endl;
        cout << "13. Show playlist dari lagu tertentu" << endl;
        cout << "14. Count jumlah lagu pada playlist" << endl;
        cout << "15. Count jumlah playlist yang memuat lagu" << endl;
        cout << "16. Count playlist yang tidak memiliki lagu" << endl;
        cout << "0. Keluar" << endl;
        cout << " " << endl;
        pilih = bacaAngka("Pilih");

        if (pilih == 1) {
            Playlist x;
            x.idPlaylist = bacaTeks("ID playlist");
            if (findPlaylist(LP, x.idPlaylist) != NULL) {
                cout << "ID playlist sudah dipakai." << endl;
                continue;
            }
            x.namaPlaylist = bacaTeks("Nama playlist");
            x.mood = bacaTeks("Mood");
            x.jumlahLagu = 0;
            insertLastPlaylist(LP, alokasiPlaylist(x));
            cout << "Playlist berhasil ditambahkan." << endl;
        } else if (pilih == 2) {
            Lagu x;
            x.idLagu = bacaTeks("ID lagu");
            if (findLagu(LL, x.idLagu) != NULL) {
                cout << "ID lagu sudah dipakai." << endl;
                continue;
            }
            x.judul = bacaTeks("Judul");
            x.penyanyi = bacaTeks("Penyanyi");
            x.durasi = bacaAngka("Durasi (detik)");
            if (x.durasi <= 0) {
                cout << "Durasi harus berupa angka lebih dari 0." << endl;
                continue;
            }
            insertLastLagu(LL, alokasiLagu(x));
            cout << "Lagu berhasil ditambahkan." << endl;
        } else if (pilih == 3) {
            string idP = bacaTeks("ID playlist");
            string idL = bacaTeks("ID lagu");
            string tgl = bacaTeks("Tanggal ditambahkan");
            if (insertRelasi(LR, LP, LL, idP, idL, tgl))
                cout << "Relasi berhasil ditambahkan." << endl;
            else
                cout << "Gagal: ID tidak ditemukan atau relasi sudah ada." << endl;
        } else if (pilih == 4) {
            adrPlaylist P = findPlaylist(LP, bacaTeks("ID playlist"));
            if (P != NULL)
                cout << "Ditemukan: " << P->info.namaPlaylist << " | mood: "
                     << P->info.mood << " | jumlah lagu: " << P->info.jumlahLagu << endl;
            else
                cout << "Playlist tidak ditemukan." << endl;
        } else if (pilih == 5) {
            adrLagu C = findLagu(LL, bacaTeks("ID lagu"));
            if (C != NULL)
                cout << "Ditemukan: " << C->info.judul << " - " << C->info.penyanyi
                     << " | " << C->info.durasi << " detik" << endl;
            else
                cout << "Lagu tidak ditemukan." << endl;
        } else if (pilih == 6) {
            adrPlaylist P = findPlaylist(LP, bacaTeks("ID playlist"));
            adrLagu C = findLagu(LL, bacaTeks("ID lagu"));
            if (P == NULL || C == NULL)
                cout << "Playlist atau lagu tidak ditemukan." << endl;
            else if (findRelasi(LR, P, C) != NULL)
                cout << "Berelasi: lagu ada di playlist tersebut." << endl;
            else
                cout << "Tidak berelasi." << endl;
        } else if (pilih == 7) {
            showAllPlaylist(LP);
        } else if (pilih == 8) {
            showAllLagu(LL);
        } else if (pilih == 9) {
            string id = bacaTeks("ID playlist");
            if (deletePlaylist(LP, LR, id))
                cout << "Playlist dan semua relasinya berhasil dihapus." << endl;
            else
                cout << "Playlist tidak ditemukan." << endl;
        } else if (pilih == 10) {
            string id = bacaTeks("ID lagu");
            if (deleteLagu(LL, LR, id))
                cout << "Lagu dan semua relasinya berhasil dihapus." << endl;
            else
                cout << "Lagu tidak ditemukan." << endl;
        } else if (pilih == 11) {
            adrPlaylist P = findPlaylist(LP, bacaTeks("ID playlist"));
            adrLagu C = findLagu(LL, bacaTeks("ID lagu"));
            if (P == NULL || C == NULL)
                cout << "Playlist atau lagu tidak ditemukan." << endl;
            else if (deleteRelasi(LR, P, C))
                cout << "Relasi berhasil dihapus." << endl;
            else
                cout << "Tidak ada relasi antara playlist dan lagu tersebut." << endl;
        } else if (pilih == 12) {
            adrPlaylist P = findPlaylist(LP, bacaTeks("ID playlist"));
            if (P == NULL) {
                cout << "Playlist tidak ditemukan." << endl;
            } else {
                cout << "Lagu pada playlist " << P->info.namaPlaylist << ":" << endl;
                showLaguDariPlaylist(LR, P);
            }
        } else if (pilih == 13) {
            adrLagu C = findLagu(LL, bacaTeks("ID lagu"));
            if (C == NULL) {
                cout << "Lagu tidak ditemukan." << endl;
            } else {
                cout << "Playlist yang memuat lagu " << C->info.judul << ":" << endl;
                showPlaylistDariLagu(LR, C);
            }
        } else if (pilih == 14) {
            adrPlaylist P = findPlaylist(LP, bacaTeks("ID playlist"));
            if (P == NULL)
                cout << "Playlist tidak ditemukan." << endl;
            else
                cout << "Jumlah lagu pada playlist " << P->info.namaPlaylist << ": "
                     << countLaguPlaylist(LR, P) << endl;
        } else if (pilih == 15) {
            adrLagu C = findLagu(LL, bacaTeks("ID lagu"));
            if (C == NULL)
                cout << "Lagu tidak ditemukan." << endl;
            else
                cout << "Lagu " << C->info.judul << " ada di "
                     << countPlaylistDariLagu(LR, C) << " playlist." << endl;
        } else if (pilih == 16) {
            cout << "Jumlah playlist yang tidak memiliki lagu: "
                 << countPlaylistTanpaLagu(LP, LR) << endl;
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
    }
    cout << "Terima kasih!" << endl;
    return 0;
}
