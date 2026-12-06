#include <iostream>
#include <limits>
#include "fitur.h"

using namespace std;

int main() {
    int pilihan;

    while (true) {
        cout << "\n========================================\n";
        cout << "        NUSANTARA TOUR & TRAVEL\n";
        cout << "========================================\n";
        cout << "1. Urutkan Paket Wisata\n";
        cout << "2. Cari Paket Berdasarkan ID\n";
        cout << "3. Cari Paket Berdasarkan Nama / Harga\n";
        cout << "4. Booking dan Riwayat Pemesanan\n";
        cout << "5. Rekomendasi Urutan Kunjungan\n";
        cout << "6. Rute Terpendek dan Biaya Transportasi\n";
        cout << "7. Perencanaan Jalur Shuttle Bus\n";
        cout << "0. Keluar\n";
        cout << "========================================\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            if (cin.eof()) break;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Masukkan angka yang valid.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1: fitur1(); break;
            case 2: fitur2(); break;
            case 3: fitur3(); break;
            case 4: fitur4(); break;
            case 5: fitur5(); break;
            case 6: fitur6(); break;
            case 7: fitur7(); break;
            case 0:
                cout << "Terima kasih telah menggunakan Nusantara Tour & Travel.\n";
                return 0;
            default:
                cout << "Pilihan tidak tersedia.\n";
        }
    }

    return 0;
}