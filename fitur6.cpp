#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
#include "data.h"
#include "fitur.h"

using namespace std;

// Yehezkiel Saragih - Shortest Path
void fitur6() {

    const int INF = numeric_limits<int>::max();

    int tujuan;

    cout << "\n====================================\n";
    cout << "       FITUR 6 - SHORTEST PATH\n";
    cout << "====================================\n";

    cout << "Titik awal   : " << TITIK_AWAL << endl;
    cout << "Tarif per km : Rp" << TARIF_PER_KM << endl;

    cout << "\nMasukkan titik tujuan (0-9): ";
    cin >> tujuan;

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

    vector<int> jarak(JUMLAH_TITIK, INF);

    vector<int> sebelumnya(JUMLAH_TITIK, -1);

    vector<bool> dikunjungi(JUMLAH_TITIK, false);

    jarak[TITIK_AWAL] = 0;

    

    for (int i = 0; i < JUMLAH_TITIK; i++) {

        int u = -1;
        int minimum = INF;

    
        for (int j = 0; j < JUMLAH_TITIK; j++) {

            if (!dikunjungi[j] && jarak[j] < minimum) {
                minimum = jarak[j];
                u = j;
            }
        }

        if (u == -1) {
            break;
        }

        dikunjungi[u] = true;

        if (u == tujuan) {
            break;
        }

        for (int v = 0; v < JUMLAH_TITIK; v++) {

            if (graf[u][v] > 0 && !dikunjungi[v]) {

                int jarakBaru = jarak[u] + graf[u][v];

                if (jarakBaru < jarak[v]) {

                    jarak[v] = jarakBaru;

                    sebelumnya[v] = u;
                }
            }
        }
    }



    if (jarak[tujuan] == INF) {
        cout << "\nTidak ada rute menuju titik "
             << tujuan << "!\n";
        return;
    }


    vector<int> rute;

    int titik = tujuan;

    while (titik != -1) {
        rute.push_back(titik);
        titik = sebelumnya[titik];
    }

    reverse(rute.begin(), rute.end());


    long long biaya = 1LL * jarak[tujuan] * TARIF_PER_KM;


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
