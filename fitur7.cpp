#include <iostream>
#include <climits>
#include "data.h"
#include "fitur.h"

using namespace std;

void fitur7() {
    int jarak[JUMLAH_TITIK];
    int parent[JUMLAH_TITIK];
    bool visited[JUMLAH_TITIK] = {};
    int totalJarak = 0;

    // Inisialisasi setiap titik sebelum membentuk MST.
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        jarak[i] = INT_MAX;
        parent[i] = -1;
    }

    jarak[TITIK_AWAL] = 0;

    // Algoritma Prim
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        int u = -1;
        int minimum = INT_MAX;

        // Pilih titik yang belum dikunjungi dengan bobot terkecil.
        for (int v = 0; v < JUMLAH_TITIK; v++) {
            if (!visited[v] && jarak[v] < minimum) {
                minimum = jarak[v];
                u = v;
            }
        }

        if (u == -1) {
            cout << "Graf tidak terhubung. MST tidak dapat dibentuk.\n";
            return;
        }

        visited[u] = true;

        // Perbarui bobot dan parent titik yang terhubung.
        for (int v = 0; v < JUMLAH_TITIK; v++) {
            if (graf[u][v] > 0 && !visited[v] && graf[u][v] < jarak[v]) {
                jarak[v] = graf[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "\n========================================\n";
    cout << "   PERENCANAAN JALUR SHUTTLE BUS WISATA\n";
    cout << "========================================\n";
    cout << "Algoritma : Prim (Minimum Spanning Tree)\n";
    cout << "\nJalur terpilih :\n";

    for (int v = 0; v < JUMLAH_TITIK; v++) {
        if (parent[v] != -1) {
            cout << "Titik " << parent[v] << " - Titik " << v
                 << " : " << jarak[v] << " km\n";
            totalJarak += jarak[v];
        }
    }

    cout << "----------------------------------------\n";
    cout << "Jumlah titik     : " << JUMLAH_TITIK << '\n';
    cout << "Jumlah jalur     : " << JUMLAH_TITIK - 1 << '\n';
    cout << "Total jarak MST  : " << totalJarak << " km\n";
    cout << "Seluruh titik wisata berhasil terhubung.\n";
    cout << "========================================\n";
}
