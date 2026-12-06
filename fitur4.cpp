#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include "data.h"
#include "fitur.h"

using namespace std;

// Aldyra Siti Rachmah - Booking dan Riwayat

struct Booking {
    string idBooking;
    string namaPemesan;
    vector<int> daftarIdPaket;
    int totalHarga;
};

// Itinerary (keranjang) disimpan sebagai array dinamis berisi ID paket.
static vector<int> itinerary;

// Riwayat pemesanan: hash table dengan key ID Booking.
static unordered_map<string, Booking> riwayat;
static int counterBooking = 0;

static int bacaAngka() {
    int x;
    if (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

static int hitungTotal(const vector<int>& daftar) {
    int total = 0;
    for (int id : daftar) {
        auto it = hashPaket.find(id);
        if (it != hashPaket.end()) total += it->second.harga;
    }
    return total;
}

static void tambahItinerary() {
    cout << "Masukkan ID Paket yang ingin ditambahkan: ";
    int id = bacaAngka();

    auto it = hashPaket.find(id);
    if (it == hashPaket.end()) {
        cout << "Paket tidak ditemukan.\n";
        return;
    }
    if (find(itinerary.begin(), itinerary.end(), id) != itinerary.end()) {
        cout << "Paket sudah ada di itinerary.\n";
        return;
    }

    itinerary.push_back(id);
    cout << "Berhasil menambahkan: " << it->second.nama << "\n";
}

static void hapusItinerary() {
    if (itinerary.empty()) {
        cout << "Itinerary masih kosong.\n";
        return;
    }

    cout << "Masukkan ID Paket yang ingin dihapus: ";
    int id = bacaAngka();

    auto pos = find(itinerary.begin(), itinerary.end(), id);
    if (pos == itinerary.end()) {
        cout << "Paket tidak ada di itinerary.\n";
        return;
    }

    itinerary.erase(pos);
    cout << "Paket ID " << id << " dihapus dari itinerary.\n";
}

static void lihatItinerary() {
    cout << "\n===== ITINERARY PERJALANAN =====\n";
    if (itinerary.empty()) {
        cout << "(kosong)\n";
        return;
    }

    for (size_t i = 0; i < itinerary.size(); i++) {
        const PaketWisata& p = hashPaket.at(itinerary[i]);
        cout << i + 1 << ". [" << p.id << "] " << p.nama
             << " (" << p.kategori << ") - Rp " << p.harga << "\n";
    }
    cout << "Total: Rp " << hitungTotal(itinerary) << "\n";
}

static void checkout() {
    if (itinerary.empty()) {
        cout << "Itinerary kosong, tidak bisa checkout.\n";
        return;
    }

    lihatItinerary();

    Booking b;
    cout << "\nNama pemesan: ";
    getline(cin, b.namaPemesan);
    if (b.namaPemesan.empty()) {
        cout << "Nama pemesan tidak boleh kosong.\n";
        return;
    }

    cout << "Konfirmasi pemesanan? (y/n): ";
    string jawab;
    getline(cin, jawab);
    if (jawab != "y" && jawab != "Y") {
        cout << "Checkout dibatalkan.\n";
        return;
    }

    counterBooking++;
    string nomor = to_string(counterBooking);
    b.idBooking = "BK" + string(3 - min<size_t>(3, nomor.size()), '0') + nomor;
    b.daftarIdPaket = itinerary;
    b.totalHarga = hitungTotal(itinerary);

    riwayat[b.idBooking] = b;
    itinerary.clear();

    cout << "\nPemesanan berhasil! ID Booking Anda: " << b.idBooking << "\n";
}

static void lihatDetailRiwayat() {
    cout << "Masukkan ID Booking (contoh: BK001): ";
    string id;
    getline(cin, id);
    transform(id.begin(), id.end(), id.begin(), ::toupper);

    auto it = riwayat.find(id);
    if (it == riwayat.end()) {
        cout << "Riwayat dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    const Booking& b = it->second;
    cout << "\n===== DETAIL RIWAYAT PEMESANAN =====\n";
    cout << "ID Booking : " << b.idBooking << "\n";
    cout << "Pemesan    : " << b.namaPemesan << "\n";
    cout << "Paket dipesan:\n";
    for (size_t i = 0; i < b.daftarIdPaket.size(); i++) {
        const PaketWisata& p = hashPaket.at(b.daftarIdPaket[i]);
        cout << "  " << i + 1 << ". [" << p.id << "] " << p.nama
             << " - Rp " << p.harga << "\n";
    }
    cout << "Total      : Rp " << b.totalHarga << "\n";
}

static void lihatSemuaRiwayat() {
    cout << "\n===== SEMUA RIWAYAT PEMESANAN =====\n";
    if (riwayat.empty()) {
        cout << "(belum ada riwayat)\n";
        return;
    }

    // Diurutkan berdasarkan ID Booking agar rapi.
    vector<string> kunci;
    for (const auto& kv : riwayat) kunci.push_back(kv.first);
    sort(kunci.begin(), kunci.end());

    for (const string& k : kunci) {
        const Booking& b = riwayat[k];
        cout << b.idBooking << " | " << b.namaPemesan << " | "
             << b.daftarIdPaket.size() << " paket | Rp " << b.totalHarga << "\n";
    }
}

void fitur4() {
    int pilih;
    do {
        cout << "\n===== BOOKING DAN RIWAYAT PEMESANAN =====\n";
        cout << "1. Tambah paket ke itinerary\n";
        cout << "2. Hapus paket dari itinerary\n";
        cout << "3. Lihat itinerary\n";
        cout << "4. Checkout\n";
        cout << "5. Lihat detail riwayat (ID Booking)\n";
        cout << "6. Lihat semua riwayat\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";
        pilih = bacaAngka();

        switch (pilih) {
            case 1: tambahItinerary(); break;
            case 2: hapusItinerary(); break;
            case 3: lihatItinerary(); break;
            case 4: checkout(); break;
            case 5: lihatDetailRiwayat(); break;
            case 6: lihatSemuaRiwayat(); break;
            case 0: break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
}
