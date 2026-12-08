# Nusantara Tour & Travel

Proyek UAS Praktikum Struktur Data (Soal Versi B)

## Nama Kelompok

ASOY

## Anggota Kelompok

| No. | Nama | NIM | Pembagian Tugas |
| --- | --- | --- | --- |
| 1 | Yehezkiel Saragih | 251401060 | Fitur 6 - Shortest Path |
| 2 | Aldyra Siti Rachmah | 251401063 | Fitur 2 - Hash Table dan Fitur 4 - Booking |
| 3 | Putri Fadilah Sari Pohan | 251401081 | Fitur 7 - Minimum Spanning Tree |
| 4 | Naomi Virginia Lubis | 251401084 | Fitur 5 - BFS dan DFS |
| 5 | Irayani Kalilah Harahap | 251401135 | Fitur 1 - Sorting dan Fitur 3 - Searching |

## Deskripsi Program

Nusantara Tour & Travel merupakan aplikasi berbasis terminal yang dikembangkan menggunakan C++ untuk membantu wisatawan dan admin dalam mencari paket wisata, menyusun rencana perjalanan, melakukan pemesanan, menghitung biaya transportasi, serta merencanakan jalur shuttle bus antardestinasi.

Program menggunakan 20 data paket wisata dengan kategori Alam, Kuliner, Sejarah, dan Hiburan. Jaringan lokasi direpresentasikan dalam graf berbobot yang terdiri dari 10 titik, dengan titik 0 sebagai Bandara/Terminal Pusat dan tarif transportasi sebesar Rp3.500 per kilometer.

## Fitur Program

1. Pengurutan paket wisata berdasarkan kategori dan harga (Sorting).
2. Pencarian paket wisata berdasarkan ID paket (Hash Table).
3. Pencarian paket wisata berdasarkan nama destinasi atau kisaran harga (Searching).
4. Manajemen keranjang booking dan riwayat pemesanan (Array dan Hash).
5. Simulasi rekomendasi urutan kunjungan wisata (BFS dan DFS).
6. Perhitungan rute terpendek dan biaya transportasi (Shortest Path).
7. Perencanaan jalur shuttle bus wisata (Minimum Spanning Tree).

## Cara Menjalankan Program

Kompilasi menggunakan compiler g++ yang mendukung C++17:

`g++ -std=c++17 main.cpp fitur1.cpp fitur2.cpp fitur3.cpp fitur4.cpp fitur5.cpp fitur6.cpp fitur7.cpp -o travel.exe`

Kemudian jalankan:

`.\travel.exe`

## Video Presentasi

Link YouTube: (https://youtu.be/qdc7Sm0I5nw?si=cyJYOgVEb3WmhIk6)
