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

    while (true) {
        cout << "KAYLIST (Playlist & Lagu)" << endl;
        cout << "_________________________" << endl;
        cout << " " << endl;
        cout << "1. Tambah playlist" << endl;
        cout << "2. Tambah lagu" << endl;
        cout << "3. Tambah lagu ke playlist" << endl;
        cout << "4. Cari playlist" << endl;
        cout << "5. Cari lagu" << endl;
        cout << "6. Cek lagu di playlist" << endl;
        cout << "7. Lihat semua playlist" << endl;
        cout << "8. Lihat semua lagu" << endl;
        cout << "9. Hapus playlist" << endl;
        cout << "10. Hapus lagu" << endl;
        cout << "11. Hapus lagu dari playlist" << endl;
        cout << "12. Lihat lagu di playlist" << endl;
        cout << "13. Lihat playlist dari lagu" << endl;
        cout << "14. Hitung lagu di playlist" << endl;
        cout << "15. Hitung playlist dari lagu" << endl;
        cout << "16. Hitung playlist kosong" << endl;
        cout << "17. Lihat playlist + lagu" << endl;
        cout << "18. Lihat lagu + playlist" << endl;
        cout << "19. Hitung lagu tanpa playlist" << endl;
        cout << "20. Ganti lagu" << endl;
        cout << "21. Pindah playlist" << endl;
        cout << "0. Keluar" << endl;
        cout << " " << endl;
        int pilih = bacaAngka("Pilih");
        if (pilih == 0) break; // pilihan = 0? selesai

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
        } else if (pilih == 17) {
            showPlaylistBesertaLagu(LP, LR);
        } else if (pilih == 18) {
            showLaguBesertaPlaylist(LL, LR);
        } else if (pilih == 19) {
            cout << "Jumlah lagu yang tidak memiliki playlist: "
                 << countLaguTanpaPlaylist(LL, LR) << endl;
        } else if (pilih == 20) {
            adrPlaylist P = findPlaylist(LP, bacaTeks("ID playlist"));
            adrLagu laguLama = findLagu(LL, bacaTeks("ID lagu lama"));
            adrLagu laguBaru = findLagu(LL, bacaTeks("ID lagu pengganti"));
            if (P == NULL)
                cout << "Playlist tidak ditemukan." << endl;
            else if (laguLama == NULL)
                cout << "Lagu lama tidak ditemukan." << endl;
            else if (laguBaru == NULL)
                cout << "Lagu pengganti tidak ditemukan." << endl;
            else {
                int hasil = editChildRelasi(LR, P, laguLama, laguBaru);
                if (hasil == 0)
                    cout << "Relasi berhasil diubah: " << laguLama->info.judul << " diganti "
                         << laguBaru->info.judul << " di playlist " << P->info.namaPlaylist << "." << endl;
                else if (hasil == 1)
                    cout << "Gagal: lagu lama tidak ada di playlist tersebut." << endl;
                else
                    cout << "Gagal: lagu pengganti sama dengan lagu lama atau sudah ada di playlist tersebut." << endl;
            }
        } else if (pilih == 21) {
            adrLagu C = findLagu(LL, bacaTeks("ID lagu"));
            adrPlaylist pLama = findPlaylist(LP, bacaTeks("ID playlist lama"));
            adrPlaylist pBaru = findPlaylist(LP, bacaTeks("ID playlist pengganti"));
            if (C == NULL)
                cout << "Lagu tidak ditemukan." << endl;
            else if (pLama == NULL)
                cout << "Playlist lama tidak ditemukan." << endl;
            else if (pBaru == NULL)
                cout << "Playlist pengganti tidak ditemukan." << endl;
            else {
                int hasil = editParentRelasi(LR, C, pLama, pBaru);
                if (hasil == 0)
                    cout << "Relasi berhasil diubah: lagu " << C->info.judul << " dipindah dari playlist "
                         << pLama->info.namaPlaylist << " ke playlist " << pBaru->info.namaPlaylist << "." << endl;
                else if (hasil == 1)
                    cout << "Gagal: lagu tersebut tidak ada di playlist lama." << endl;
                else
                    cout << "Gagal: playlist pengganti sama dengan playlist lama atau sudah memuat lagu tersebut." << endl;
            }
        } else {
            cout << "Menu tidak valid." << endl;
        }
    }
    cout << "Terima kasih!" << endl;
    return 0;
}
