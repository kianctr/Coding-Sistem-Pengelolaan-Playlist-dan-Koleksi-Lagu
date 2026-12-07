#include "kaylist.h"

string bacaTeks(string label) {
    string s;
    cout << label << ": ";
    getline(cin, s);
    return s;
}

int bacaAngka(string label) {
    string s = bacaTeks(label);
    try { return stoi(s); } catch (...) { return 0; }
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
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
    }
    cout << "Terima kasih!" << endl;
    return 0;
}
