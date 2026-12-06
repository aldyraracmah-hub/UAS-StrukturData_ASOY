#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
#include "data.h"
#include "fitur.h"

using namespace std;

// Yehezkiel Saragih - Shortest Path
void fitur6() {

    // Nilai tak hingga
    const int INF = numeric_limits<int>::max();

    int tujuan;

    cout << "\n====================================\n";
    cout << "       FITUR 6 - SHORTEST PATH\n";
    cout << "====================================\n";

    cout << "Titik awal   : " << TITIK_AWAL << endl;
    cout << "Tarif per km : Rp" << TARIF_PER_KM << endl;

    // Minta pengguna memilih titik tujuan
    cout << "\nMasukkan titik tujuan (0-9): ";
    cin >> tujuan;

    // Validasi input
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus berupa angka!\n";
        return;
    }

    if (tujuan < 0 || tujuan >= JUMLAH_TITIK) {
        cout << "Titik tujuan tidak valid!\n";
        return;
    }

    // Menyimpan jarak terpendek setiap titik
    vector<int> jarak(JUMLAH_TITIK, INF);

    // Menyimpan titik sebelumnya untuk membentuk rute
    vector<int> sebelumnya(JUMLAH_TITIK, -1);

    // Menandai titik yang sudah dikunjungi
    vector<bool> dikunjungi(JUMLAH_TITIK, false);

    // Jarak dari titik awal ke dirinya sendiri adalah 0
    jarak[TITIK_AWAL] = 0;

    // ================================
    // ALGORITMA DIJKSTRA
    // ================================

    for (int i = 0; i < JUMLAH_TITIK; i++) {

        int u = -1;
        int minimum = INF;

        // Mencari titik dengan jarak terkecil
        // yang belum dikunjungi
        for (int j = 0; j < JUMLAH_TITIK; j++) {

            if (!dikunjungi[j] && jarak[j] < minimum) {
                minimum = jarak[j];
                u = j;
            }
        }

        // Jika tidak ada titik yang dapat dijangkau
        if (u == -1) {
            break;
        }

        // Tandai titik sudah dikunjungi
        dikunjungi[u] = true;

        // Jika tujuan sudah ditemukan, hentikan
        if (u == tujuan) {
            break;
        }

        // Periksa semua tetangga dari titik u
        for (int v = 0; v < JUMLAH_TITIK; v++) {

            // Periksa apakah terdapat jalur
            if (graf[u][v] > 0 && !dikunjungi[v]) {

                // Hitung jarak baru
                int jarakBaru = jarak[u] + graf[u][v];

                // Jika jarak baru lebih pendek
                if (jarakBaru < jarak[v]) {

                    jarak[v] = jarakBaru;

                    // Simpan titik sebelumnya
                    sebelumnya[v] = u;
                }
            }
        }
    }

    // ================================
    // CEK HASIL PENCARIAN
    // ================================

    if (jarak[tujuan] == INF) {
        cout << "\nTidak ada rute menuju titik "
             << tujuan << "!\n";
        return;
    }

    // ================================
    // MEMBENTUK RUTE TERPENDEK
    // ================================

    vector<int> rute;

    int titik = tujuan;

    while (titik != -1) {
        rute.push_back(titik);
        titik = sebelumnya[titik];
    }

    // Balik urutan agar dimulai dari titik awal
    reverse(rute.begin(), rute.end());

    // ================================
    // MENGHITUNG BIAYA TRANSPORTASI
    // ================================

    long long biaya = 1LL * jarak[tujuan] * TARIF_PER_KM;

    // ================================
    // MENAMPILKAN HASIL
    // ================================

    cout << "\n========== HASIL SHORTEST PATH ==========\n";

    cout << "Titik awal      : " << TITIK_AWAL << endl;
    cout << "Titik tujuan    : " << tujuan << endl;

    cout << "Rute terpendek  : ";

    for (int i = 0; i < (int)rute.size(); i++) {

        cout << rute[i];

        if (i < (int)rute.size() - 1) {
            cout << " -> ";
        }
    }

    cout << "\nTotal jarak     : " << jarak[tujuan] << " km";

    cout << "\nTarif per km    : Rp" << TARIF_PER_KM;

    cout << "\nBiaya transport : Rp" << biaya << endl;

    cout << "=========================================\n";
}
