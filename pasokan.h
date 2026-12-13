#ifndef PASOKAN_H
#define PASOKAN_H

#include "supplier.h"
#include "barang.h"

// Data Pasokan (Relasi)
struct infotypePasokan {
    string tanggalKirim;
    int jumlahKirim;
    string kondisi;
};

// Node Pasokan
struct elmPasokan {
    infotypePasokan info;
    adrSupplier toSupplier;
    adrBarang toBarang;
    elmPasokan *next;
};

typedef elmPasokan* adrPasokan;

// List Pasokan
struct ListPasokan {
    adrPasokan first;
};

// Fungsi Dasar Pasokan
void createListPasokan(ListPasokan &LP);
adrPasokan alokasiPasokan(adrSupplier P, adrBarang C, infotypePasokan x);

// Spesifikasi c, f, l, p
void insertPasokan(ListPasokan &LP, adrPasokan R);
void deletePasokan(ListPasokan &LP, string idSup, string kodeBrg);
void deletePasokanBySupplier(ListPasokan &LP, string idSup);
void showBarangDariSupplier(ListPasokan LP, string idSup);
int countBarangDariSupplier(ListPasokan LP, string idSup);

// Spesifikasi i, m, q, r
adrPasokan findPasokan(ListPasokan LP, string idSup, string kodeBrg);
void showSupplierDariBarang(ListPasokan LP, string kodeBrg);
int countSupplierDariBarang(ListPasokan LP, string kodeBrg);
int countBarangTanpaSupplier(ListBarang LB, ListPasokan LP);

#endif
// bagian Zaidan & Valerie
