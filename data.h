#ifndef DATA_H
#define DATA_H

#include <string>
#include <vector>
#include <unordered_map>

struct PaketWisata {
    int id;
    std::string nama;
    std::string kategori;
    int harga;
};

inline const std::vector<PaketWisata> dataPaket = {
    {201, "Trekking Air Terjun Sipiso-piso", "Alam", 150000},
    {202, "Camping Bukit Holbung", "Alam", 200000},
    {203, "Snorkeling Pulau Weh", "Alam", 350000},
    {204, "Sunrise Gunung Sibayak", "Alam", 175000},
    {205, "Wisata Danau Toba & Samosir", "Alam", 250000},
    {206, "Tur Kuliner Malam Merdeka Walk", "Kuliner", 120000},
    {207, "Wisata Kopi Tradisional Sidikalang", "Kuliner", 95000},
    {208, "Food Tour Durian & Seafood", "Kuliner", 180000},
    {209, "Kelas Masak Masakan Tradisional", "Kuliner", 220000},
    {210, "Jajanan Pasar Lama Heritage", "Kuliner", 85000},
    {211, "Tur Istana Maimun & Masjid Raya", "Sejarah", 75000},
    {212, "Kunjungan Museum Negeri", "Sejarah", 50000},
    {213, "Wisata Rumah Tjong A Fie", "Sejarah", 65000},
    {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
    {215, "Eksplorasi Benteng & Gedung Tua", "Sejarah", 90000},
    {216, "Tiket Terusan Mikie Funland", "Hiburan", 135000},
    {217, "Wahana Air Waterpark", "Hiburan", 100000},
    {218, "Konser Musik & Festival Budaya", "Hiburan", 275000},
    {219, "Taman Hiburan Malam & Bianglala", "Hiburan", 80000},
    {220, "Wahana Outbound & Flying Fox", "Hiburan", 160000}
};

// Hash table berdasarkan ID paket, digunakan oleh fitur 2 dan 4.
inline const std::unordered_map<int, PaketWisata> hashPaket = [] {
    std::unordered_map<int, PaketWisata> tabel;

    for (const auto& paket : dataPaket) {
        tabel.emplace(paket.id, paket);
    }

    return tabel;
}();

inline constexpr int JUMLAH_TITIK = 10;
inline constexpr int TITIK_AWAL = 0;
inline constexpr int TARIF_PER_KM = 3500;

// Graf tidak berarah. Bobot dalam km, 0 berarti tidak ada sisi.
inline constexpr int graf[JUMLAH_TITIK][JUMLAH_TITIK] = {
    // 0  1  2  3  4  5  6  7  8  9
    {  0, 5, 3, 0, 7, 0, 0, 0, 0, 0 }, // 0
    {  5, 0, 0, 4, 0, 6, 0, 0, 0, 0 }, // 1
    {  3, 0, 0, 0, 2, 0, 9, 0, 0, 0 }, // 2
    {  0, 4, 0, 0, 0, 3, 0, 8, 0, 0 }, // 3
    {  7, 0, 2, 0, 0, 0, 5, 0, 6, 0 }, // 4
    {  0, 6, 0, 3, 0, 0, 0, 4, 0, 7 }, // 5
    {  0, 0, 9, 0, 5, 0, 0, 0, 3, 0 }, // 6
    {  0, 0, 0, 8, 0, 4, 0, 0, 0, 2 }, // 7
    {  0, 0, 0, 0, 6, 0, 3, 0, 0, 5 }, // 8
    {  0, 0, 0, 0, 0, 7, 0, 2, 5, 0 }  // 9
};

#endif