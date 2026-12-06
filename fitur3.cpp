#include <iostream>
#include <iomanip>
#include <limits>
#include <cctype>
#include "data.h"
#include "fitur.h"
using namespace std;

static string hurufKecilFitur3(string teks) {
    for (size_t i = 0; i < teks.size(); i++) {
        teks[i] = tolower(teks[i]);
    }
    return teks;
}

// Fungsi untuk menampilkan hasil pencarian.
static void tampilkanHasilFitur3(const vector<PaketWisata>& hasil) {
    if (hasil.empty()) {
        cout << "\nPaket wisata tidak ditemukan.\n";
        return;
    }

    cout << "\nPaket ditemukan (" << hasil.size() << "):\n";
    cout << left << setw(6) << "ID"
         << setw(43) << "Nama Paket"
         << setw(13) << "Kategori"
         << "Harga\n";
    cout << string(78, '-') << '\n';

    for (const auto& p : hasil) {
        cout << left << setw(6) << p.id
             << setw(43) << p.nama
             << setw(13) << p.kategori
             << "Rp " << p.harga << '\n';
    }
}

// Irayani Kalilah Harahap - Searching
// Memakai Linear Search: cek data satu per satu dari awal sampai akhir.
void fitur3() {
    int pilihan;
    vector<PaketWisata> hasil;

    cout << "\n========== SEARCHING PAKET WISATA ==========\n";
    cout << "1. Cari berdasarkan nama destinasi/paket\n";
    cout << "2. Cari berdasarkan rentang harga\n";
    cout << "Pilih metode pencarian: ";

    // Kalau yang diketik bukan angka, berhenti.
    if (!(cin >> pilihan)) {
        cout << "Input tidak valid.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (pilihan == 1) {
        // Cari berdasarkan nama.
        string kataKunci;
        cout << "Masukkan nama destinasi atau kata kunci: ";
        getline(cin >> ws, kataKunci);

        if (kataKunci.empty()) {
            cout << "Kata kunci tidak boleh kosong.\n";
            return;
        }

        string kunci = hurufKecilFitur3(kataKunci);

        for (const auto& p : dataPaket) {
            if (hurufKecilFitur3(p.nama).find(kunci) != string::npos) {
                hasil.push_back(p);
            }
        }
    } else if (pilihan == 2) {
        // Cari berdasarkan rentang harga.
        int hargaMinimum, hargaMaksimum;

        cout << "Masukkan harga minimum (Rp): ";
        if (!(cin >> hargaMinimum)) {
            cout << "Input harga tidak valid.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cout << "Masukkan harga maksimum (Rp): ";
        if (!(cin >> hargaMaksimum)) {
            cout << "Input harga tidak valid.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (hargaMinimum < 0 || hargaMaksimum < hargaMinimum) {
            cout << "Rentang harga tidak valid.\n";
            return;
        }

        for (const auto& p : dataPaket) {
            if (p.harga >= hargaMinimum && p.harga <= hargaMaksimum) {
                hasil.push_back(p);
            }
        }
    } else {
        cout << "Pilihan pencarian tidak tersedia.\n";
        return;
    }

    tampilkanHasilFitur3(hasil);
}
