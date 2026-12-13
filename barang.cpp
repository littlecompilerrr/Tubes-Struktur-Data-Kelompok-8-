#include "barang.h"
#include "pasokan.h"

void createListBarang(ListBarang &LB) {
    LB.first = NULL;
}

adrBarang alokasiBarang(infotypeBarang x) {
    adrBarang C = new elmBarang;
    C->info = x;
    C->next = NULL;
    return C;
}

// Spesifikasi b: Insert element barang
void insertBarang(ListBarang &LB, adrBarang C) {
    if (LB.first == NULL) {
        LB.first = C;
    } else {
        adrBarang Q = LB.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

// Spesifikasi h: Find element barang
adrBarang findBarang(ListBarang LB, string kodeBrg) {
    adrBarang C = LB.first;
    while (C != NULL) {
        if (C->info.kodeBrg == kodeBrg) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}

// Spesifikasi k: Show all data di ListBarang
void showAllBarang(ListBarang LB) {
    adrBarang C = LB.first;
    cout << "=== DATA BARANG ===" << endl;
    while (C != NULL) {
        cout << C->info.kodeBrg << " - "
             << C->info.namaBrg
             << " (Rp" << C->info.hargaSatuan << ")" << endl;
        C = C->next;
    }
}

// Spesifikasi e: Delete Barang beserta relasinya
void deleteBarang(ListBarang &LB, ListPasokan &LP, string kodeBrg) {
    adrBarang C = findBarang(LB, kodeBrg);

    if (C == NULL) {
        cout << "Barang tidak ditemukan!" << endl;
        return;
    }

    // Hapus semua relasi Pasokan yang terhubung ke Barang ini
    adrPasokan R = LP.first;
    adrPasokan prevR = NULL;

    while (R != NULL) {
        if (R->toBarang == C) {
            adrPasokan hapus = R;

            if (prevR == NULL) {
                LP.first = R->next;
            } else {
                prevR->next = R->next;
            }

            R = R->next;
            delete hapus;
        } else {
            prevR = R;
            R = R->next;
        }
    }

    // Hapus node Barang dari ListBarang
    adrBarang Q = LB.first;
    adrBarang prevC = NULL;

    while (Q != C) {
        prevC = Q;
        Q = Q->next;
    }

    if (prevC == NULL) {
        LB.first = C->next;
    } else {
        prevC->next = C->next;
    }

    delete C;
    cout << "Barang " << kodeBrg << " berhasil dihapus!" << endl;
}
// bagian Valerie
