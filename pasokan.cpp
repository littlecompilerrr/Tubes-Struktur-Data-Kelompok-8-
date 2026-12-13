#include "pasokan.h"

void createListPasokan(ListPasokan &LP) {
    LP.first = NULL;
}

adrPasokan alokasiPasokan(adrSupplier P, adrBarang C, infotypePasokan x) {
    adrPasokan R = new elmPasokan;
    R->info = x;
    R->toSupplier = P;
    R->toBarang = C;
    R->next = NULL;
    return R;
}

// Spesifikasi c: Insert element pasokan
void insertPasokan(ListPasokan &LP, adrPasokan R) {
    if (LP.first == NULL) {
        LP.first = R;
    } else {
        adrPasokan Q = LP.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
}

// Spesifikasi f: Delete element relation (Pasokan)
void deletePasokan(ListPasokan &LP, string idSup, string kodeBrg) {
    adrPasokan R = findPasokan(LP, idSup, kodeBrg);
    if (R != NULL) {
        if (R == LP.first) {
            LP.first = R->next;
        } else {
            adrPasokan Q = LP.first;
            while (Q->next != R) {
                Q = Q->next;
            }
            Q->next = R->next;
        }
        delete R;
    }
}

// Bantu hapus semua pasokan milik supplier sebelum supplier-nya dihapus
void deletePasokanBySupplier(ListPasokan &LP, string idSup) {
    adrPasokan R = LP.first;
    while (R != NULL) {
        adrPasokan lanjut = R->next;
        if (R->toSupplier->info.idSup == idSup) {
            deletePasokan(LP, idSup, R->toBarang->info.kodeBrg);
        }
        R = lanjut;
    }
}

// Spesifikasi l: Show data barang dari supplier tertentu
void showBarangDariSupplier(ListPasokan LP, string idSup) {
    adrPasokan R = LP.first;
    bool ketemu = false;

    cout << "=== BARANG DARI SUPPLIER " << idSup << " ===" << endl;
    while (R != NULL) {
        if (R->toSupplier->info.idSup == idSup) {
            cout << "- " << R->toBarang->info.kodeBrg << " | "
                 << R->toBarang->info.namaBrg
                 << " (Jumlah: " << R->info.jumlahKirim
                 << ", Tgl: " << R->info.tanggalKirim << ")" << endl;
            ketemu = true;
        }
        R = R->next;
    }

    if (!ketemu) {
        cout << "Belum ada barang yang dipasok." << endl;
    }
}

// Spesifikasi p: Count jumlah barang pada supplier tertentu
int countBarangDariSupplier(ListPasokan LP, string idSup) {
    adrPasokan R = LP.first;
    int jumlah = 0;

    while (R != NULL) {
        if (R->toSupplier->info.idSup == idSup) {
            jumlah++;
        }
        R = R->next;
    }

    return jumlah;
}

// Spesifikasi i: Find apakah supplier & barang berelasi
adrPasokan findPasokan(ListPasokan LP, string idSup, string kodeBrg) {
    adrPasokan R = LP.first;
    while (R != NULL) {
        if (R->toSupplier->info.idSup == idSup && R->toBarang->info.kodeBrg == kodeBrg) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

// Spesifikasi m: Show Supplier dari Barang tertentu
void showSupplierDariBarang(ListPasokan LP, string kodeBrg) {
    adrPasokan R = LP.first;

    while (R != NULL) {
        if (R->toBarang != NULL && R->toSupplier != NULL &&
            R->toBarang->info.kodeBrg == kodeBrg) {
            cout << "- " << R->toSupplier->info.idSup << " | "
                 << R->toSupplier->info.namaSup << endl;
        }
        R = R->next;
    }
}

// Spesifikasi q: Count Supplier dari Barang tertentu
int countSupplierDariBarang(ListPasokan LP, string kodeBrg) {
    int jumlah = 0;
    adrPasokan R = LP.first;

    while (R != NULL) {
        if (R->toBarang != NULL && R->toSupplier != NULL &&
            R->toBarang->info.kodeBrg == kodeBrg) {
            jumlah++;
        }
        R = R->next;
    }

    return jumlah;
}

// Spesifikasi r: Count Barang tanpa Supplier
int countBarangTanpaSupplier(ListBarang LB, ListPasokan LP) {
    int jumlah = 0;
    adrBarang C = LB.first;

    while (C != NULL) {
        adrPasokan R = LP.first;
        bool ada = false;

        while (R != NULL) {
            if (R->toBarang == C && R->toSupplier != NULL) {
                ada = true;
                break;
            }
            R = R->next;
        }

        if (ada == false) {
            jumlah++;
        }

        C = C->next;
    }

    return jumlah;
}
// bagian Zaidan & Valerie
