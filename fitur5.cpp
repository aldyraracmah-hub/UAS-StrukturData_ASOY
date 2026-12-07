#include <iostream>
#include <iomanip>

#include <queue>
#include <string>
#include <vector>
#include "data.h"
#include "fitur.h"

using namespace std;

// Naomi Virginia Lubis - BFS dan DFS

// Nama titik untuk tampilan. Titik 0 adalah Bandara/Terminal Pusat.
static string namaTitikFitur5(int titik) {
    if (titik == TITIK_AWAL) return "Titik 0 (Bandara/Terminal Pusat)";
    return "Titik " + to_string(titik);
}

// Mencetak daftar urutan kunjungan, misal: 0 -> 1 -> 2
static void cetakUrutanFitur5(const vector<int>& urutan) {
    for (size_t i = 0; i < urutan.size(); i++) {
        cout << urutan[i];
        if (i + 1 < urutan.size()) cout << " -> ";
    }
    cout << '\n';
}

// Menampilkan daftar tetangga setiap titik (adjacency list) dari matriks graf.
static void tampilkanTetanggaFitur5() {
    cout << "\nDaftar tetangga tiap titik (dari graf, bobot dalam km):\n";
    for (int u = 0; u < JUMLAH_TITIK; u++) {
        cout << "  Titik " << u << " : ";
        bool ada = false;
        for (int v = 0; v < JUMLAH_TITIK; v++) {
            if (graf[u][v] > 0) {
                if (ada) cout << ", ";
                cout << v << " (" << graf[u][v] << " km)";
                ada = true;
            }
        }
        if (!ada) cout << "-";
        cout << '\n';
    }
}

// BFS: memakai QUEUE (antrean) dan array visited.
// Titik dikunjungi level demi level (titik terdekat dulu).
// Tetangga selalu diperiksa dari nomor titik terkecil.
static vector<int> jalankanBFSFitur5(int awal) {
    vector<int> urutan;
    vector<bool> visited(JUMLAH_TITIK, false);
    vector<int> level(JUMLAH_TITIK, -1);
    vector<int> induk(JUMLAH_TITIK, -1);
    queue<int> antrean;

    visited[awal] = true;
    level[awal] = 0;
    antrean.push(awal);

    cout << "\n Proses BFS (Queue) \n";

    while (!antrean.empty()) {
        int u = antrean.front();
        antrean.pop();
        urutan.push_back(u);

        cout << "Ambil titik " << u << " dari queue (level " << level[u] << ")";

        string baru;
        for (int v = 0; v < JUMLAH_TITIK; v++) {
            if (graf[u][v] > 0 && !visited[v]) {
                visited[v] = true;
                level[v] = level[u] + 1;
                induk[v] = u;
                antrean.push(v);
                if (!baru.empty()) baru += ", ";
                baru += to_string(v);
            }
        }

        if (baru.empty()) cout << ", tidak ada tetangga baru\n";
        else cout << ", masuk queue: " << baru << '\n';
    }

    cout << "\nUrutan kunjungan BFS : ";
    cetakUrutanFitur5(urutan);

    cout << "\nRincian level BFS (jumlah sisi dari titik awal):\n";
    cout << left << setw(10) << "Urutan" << setw(10) << "Titik"
         << setw(10) << "Level" << "Datang dari\n";
    cout << string(42, '-') << '\n';
    for (size_t i = 0; i < urutan.size(); i++) {
        int t = urutan[i];
        cout << left << setw(10) << (i + 1) << setw(10) << t << setw(10) << level[t];
        if (induk[t] == -1) cout << "(titik awal)\n";
        else cout << induk[t] << " (" << graf[induk[t]][t] << " km)\n";
    }

    return urutan;
}

// DFS: memakai REKURSI (call stack) dan array visited.
// Menelusuri satu jalur sedalam mungkin, lalu backtrack.
// Tetangga selalu diperiksa dari nomor titik terkecil.
static void dfsRekursifFitur5(int u, vector<bool>& visited, vector<int>& urutan, int kedalaman) {
    visited[u] = true;
    urutan.push_back(u);

    cout << string(kedalaman * 2, ' ') << "Kunjungi titik " << u
         << " (kedalaman " << kedalaman << ")\n";

    bool adaBercabang = false;
    for (int v = 0; v < JUMLAH_TITIK; v++) {
        if (graf[u][v] > 0 && !visited[v]) {
            adaBercabang = true;
            cout << string(kedalaman * 2, ' ') << "  lanjut ke titik " << v
                 << " (" << graf[u][v] << " km)\n";
            dfsRekursifFitur5(v, visited, urutan, kedalaman + 1);
        }
    }

    if (!adaBercabang) {
        cout << string(kedalaman * 2, ' ') << "  titik " << u
             << " buntu, backtrack\n";
    } else {
        cout << string(kedalaman * 2, ' ') << "  selesai di titik " << u
             << ", backtrack\n";
    }
}

static vector<int> jalankanDFSFitur5(int awal) {
    vector<int> urutan;
    vector<bool> visited(JUMLAH_TITIK, false);

    cout << "\n Proses DFS (Rekursi) \n";
    dfsRekursifFitur5(awal, visited, urutan, 0);

    cout << "\nUrutan kunjungan DFS : ";
    cetakUrutanFitur5(urutan);

    return urutan;
}

void fitur5() {
    cout << "\n REKOMENDASI URUTAN KUNJUNGAN WISATA (BFS & DFS) \n";
    cout << "Graf terdiri dari " << JUMLAH_TITIK
         << " titik lokasi wisata (titik 0 = Bandara/Terminal Pusat).\n";

    tampilkanTetanggaFitur5();

    // Penelusuran selalu dimulai dari Titik 0.
    int awal = TITIK_AWAL;

    cout << "\nTitik awal perjalanan : " << namaTitikFitur5(awal) << '\n';
    cout << "Aturan: tetangga diperiksa dari nomor titik terkecil.\n";

    vector<int> hasilBFS = jalankanBFSFitur5(awal);
    vector<int> hasilDFS = jalankanDFSFitur5(awal);

    cout << "\n RINGKASAN REKOMENDASI \n";
    cout << "BFS (menjelajah dari yang terdekat dulu):\n  ";
    cetakUrutanFitur5(hasilBFS);
    cout << "DFS (menelusuri satu jalur sampai habis dulu):\n  ";
    cetakUrutanFitur5(hasilDFS);

    cout << "\nJumlah titik terkunjungi BFS : " << hasilBFS.size() << " dari " << JUMLAH_TITIK << '\n';
    cout << "Jumlah titik terkunjungi DFS : " << hasilDFS.size() << " dari " << JUMLAH_TITIK << '\n';

    if (hasilBFS == hasilDFS) {
        cout << "Urutan BFS dan DFS sama pada titik awal ini.\n";
    } else {
        cout << "Urutan BFS dan DFS berbeda: BFS cocok untuk mengunjungi lokasi sekitar\n"
                "titik awal lebih dulu, DFS cocok untuk satu rute panjang tanpa kembali.\n";
    }
}
