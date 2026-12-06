#include <iostream>
#include <limits>
#include "data.h"
#include "fitur.h"

using namespace std;

// Aldyra Siti Rachmah - Hash Table
void fitur2() {
    int id;

    cout << "\n===== PENCARIAN PAKET BERDASARKAN ID (HASH TABLE) =====\n";
    cout << "Masukkan ID Paket (201-220): ";

    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "ID harus berupa angka.\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Pencarian O(1) rata-rata menggunakan hash table.
    auto it = hashPaket.find(id);

    if (it == hashPaket.end()) {
        cout << "Paket dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    const PaketWisata& p = it->second;

    cout << "\n--- Paket Ditemukan ---\n";
    cout << "ID       : " << p.id << "\n";
    cout << "Nama     : " << p.nama << "\n";
    cout << "Kategori : " << p.kategori << "\n";
    cout << "Harga    : Rp " << p.harga << "\n";
    cout << "(Disimpan pada bucket hash ke-" << hashPaket.bucket(id)
         << " dari " << hashPaket.bucket_count() << " bucket)\n";
}
