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

// Spesifikasi c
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

// Spesifikasi f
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

// Spesifikasi l
void showBarangDariSupplier(ListPasokan LP, string idSup) {
    adrPasokan R = LP.first;
    bool ketemu = false;
    cout << "=== BARANG DARI SUPPLIER " << idSup << " ===" << endl;
    while (R != NULL) {
        if (R->toSupplier->info.idSup == idSup) {
            cout << "- " << R->toBarang->info.kodeBrg << " | " << R->toBarang->info.namaBrg
                 << " (Jumlah: " << R->info.jumlahKirim << ", Tgl: " << R->info.tanggalKirim << ")" << endl;
            ketemu = true;
        }
        R = R->next;
    }
    if (!ketemu) cout << "Belum ada barang yang dipasok." << endl;
}

// Spesifikasi p
int countBarangDariSupplier(ListPasokan LP, string idSup) {
    int jumlah = 0;
    adrPasokan R = LP.first;
    while (R != NULL) {
        if (R->toSupplier->info.idSup == idSup) jumlah++;
        R = R->next;
    }
    return jumlah;
}

// Spesifikasi i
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

// Spesifikasi m
void showSupplierDariBarang(ListPasokan LP, string kodeBrg) {
    adrPasokan R = LP.first;
    while (R != NULL) {
        if (R->toBarang->info.kodeBrg == kodeBrg) {
            cout << "- " << R->toSupplier->info.idSup << " | " << R->toSupplier->info.namaSup << endl;
        }
        R = R->next;
    }
}

// Spesifikasi q
int countSupplierDariBarang(ListPasokan LP, string kodeBrg) {
    int jumlah = 0;
    adrPasokan R = LP.first;
    while (R != NULL) {
        if (R->toBarang->info.kodeBrg == kodeBrg) jumlah++;
        R = R->next;
    }
    return jumlah;
}

// Spesifikasi r
int countBarangTanpaSupplier(ListBarang LB, ListPasokan LP) {
    int jumlah = 0;
    adrBarang C = LB.first;
    while (C != NULL) {
        adrPasokan R = LP.first;
        bool ada = false;
        while (R != NULL) {
            if (R->toBarang == C) {
                ada = true;
                break;
            }
            R = R->next;
        }
        if (!ada) jumlah++;
        C = C->next;
    }
    return jumlah;
}

// Spesifikasi n (Zaidan)
void showSupplierBesertaBarang(ListSupplier LS, ListPasokan LP) {
    adrSupplier P = LS.first;
    cout << "=== DATA SUPPLIER BESERTA BARANG ===" << endl;
    while (P != NULL) {
        cout << P->info.idSup << " - " << P->info.namaSup << ":" << endl;
        adrPasokan R = LP.first;
        bool ketemu = false;
        while (R != NULL) {
            if (R->toSupplier == P) {
                cout << "  - " << R->toBarang->info.kodeBrg << " | " << R->toBarang->info.namaBrg
                     << " (Tgl: " << R->info.tanggalKirim << ", Jml: " << R->info.jumlahKirim
                     << ", Kondisi: " << R->info.kondisi << ")" << endl;
                ketemu = true;
            }
            R = R->next;
        }
        if (!ketemu) cout << "  (Belum memasok barang)" << endl;
        P = P->next;
    }
}

// Spesifikasi s (Zaidan)
int countSupplierTanpaBarang(ListSupplier LS, ListPasokan LP) {
    int jumlah = 0;
    adrSupplier P = LS.first;
    while (P != NULL) {
        adrPasokan R = LP.first;
        bool ada = false;
        while (R != NULL) {
            if (R->toSupplier == P) {
                ada = true;
                break;
            }
            R = R->next;
        }
        if (!ada) jumlah++;
        P = P->next;
    }
    return jumlah;
}

// Spesifikasi o (Valerie)
void showBarangBesertaSupplier(ListBarang LB, ListPasokan LP) {
    adrBarang C = LB.first;
    cout << "=== DATA BARANG BESERTA SUPPLIER ===" << endl;
    while (C != NULL) {
        cout << C->info.kodeBrg << " - " << C->info.namaBrg << ":" << endl;
        adrPasokan R = LP.first;
        bool ketemu = false;
        while (R != NULL) {
            if (R->toBarang == C) {
                cout << "  - " << R->toSupplier->info.idSup << " | " << R->toSupplier->info.namaSup
                     << " (Tgl: " << R->info.tanggalKirim << ", Jml: " << R->info.jumlahKirim
                     << ", Kondisi: " << R->info.kondisi << ")" << endl;
                ketemu = true;
            }
            R = R->next;
        }
        if (!ketemu) cout << "  (Belum memiliki supplier)" << endl;
        C = C->next;
    }
}

// Spesifikasi t (Valerie)
void gantiBarangDariSupplier(ListPasokan &LP, ListBarang LB, string idSup, string kodeBrgLama, string kodeBrgBaru, infotypePasokan infoBaru) {
    adrPasokan R = findPasokan(LP, idSup, kodeBrgLama);
    adrBarang CBaru = findBarang(LB, kodeBrgBaru);
    if (R != NULL && CBaru != NULL) {
        R->toBarang = CBaru;
        R->info = infoBaru;
        cout << "Berhasil ubah barang " << idSup << ": " << kodeBrgLama << " -> " << kodeBrgBaru << endl;
    } else {
        cout << "Relasi atau barang baru tidak ditemukan." << endl;
    }
}

void gantiSupplierDariBarang(ListPasokan &LP, ListSupplier LS, string kodeBrg, string idSupLama, string idSupBaru, infotypePasokan infoBaru) {
    adrPasokan R = findPasokan(LP, idSupLama, kodeBrg);
    adrSupplier PBaru = findSupplier(LS, idSupBaru);
    if (R != NULL && PBaru != NULL) {
        R->toSupplier = PBaru;
        R->info = infoBaru;
        cout << "Berhasil ubah supplier " << kodeBrg << ": " << idSupLama << " -> " << idSupBaru << endl;
    } else {
        cout << "Relasi atau supplier baru tidak ditemukan." << endl;
    }
}
