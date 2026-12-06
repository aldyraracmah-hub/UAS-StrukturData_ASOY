#include <iostream>
#include <iomanip>
#include <limits>
#include "data.h"
#include "fitur.h"

using namespace std;

// Menampilkan daftar paket dalam bentuk tabel.
static void tampilkanPaketFitur1(const vector<PaketWisata>& data) {
    cout << "\n" << left
         << setw(6) << "ID"
         << setw(43) << "Nama Paket"
         << setw(13) << "Kategori"
         << "Harga\n";
    cout << string(78, '-') << '\n';

    for (const auto& p : data) {
        cout << left
             << setw(6) << p.id
             << setw(43) << p.nama
             << setw(13) << p.kategori
             << "Rp " << p.harga << '\n';
    }
}

// Menentukan apakah data a harus berada setelah data b sesuai pilihan sorting.
static bool perluTukarFitur1(const PaketWisata& a, const PaketWisata& b, int pilihan) {
    switch (pilihan) {
        case 1:
            // Kategori A-Z, jika kategori sama urutkan harga termurah.
            if (a.kategori != b.kategori) return a.kategori > b.kategori;
            return a.harga > b.harga;
        case 2:
            return a.harga > b.harga; // Harga termurah
        case 3:
            return a.harga < b.harga; // Harga termahal
    }
    return false;
}

// Irayani Kalilah Harahap - Sorting
// Menggunakan Bubble Sort agar proses sorting terlihat sesuai materi Struktur Data.
void fitur1() {
    // Salin dataPaket ke vector agar data asli tidak berubah.
    vector<PaketWisata> data = dataPaket;
    int pilihan;

    cout << "\n========== SORTING PAKET WISATA ==========\n";
    cout << "1. Berdasarkan kategori (A-Z), lalu harga termurah\n";
    cout << "2. Berdasarkan harga termurah\n";
    cout << "3. Berdasarkan harga termahal\n";
    cout << "Pilih metode sorting: ";

    if (!(cin >> pilihan)) {
        cout << "Input tidak valid.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (pilihan < 1 || pilihan > 3) {
        cout << "Pilihan sorting tidak tersedia.\n";
        return;
    }

    // Bubble Sort: elemen terbesar (menurut aturan urutan) bergeser ke belakang tiap putaran.
    for (size_t i = 0; i < data.size(); ++i) {
        for (size_t j = 0; j + 1 < data.size() - i; ++j) {
            if (perluTukarFitur1(data[j], data[j + 1], pilihan)) {
                PaketWisata sementara = data[j];
                data[j] = data[j + 1];
                data[j + 1] = sementara;
            }
        }
    }

    cout << "\nHasil sorting:\n";
    tampilkanPaketFitur1(data);
}
