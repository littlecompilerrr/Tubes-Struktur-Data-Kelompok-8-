#ifndef PASOKAN_H
#define PASOKAN_H

#include "supplier.h"
#include "barang.h"

struct infotypePasokan {
    string tanggalKirim;
    int jumlahKirim;
    string kondisi;
};

struct elmPasokan {
    infotypePasokan info;
    adrSupplier toSupplier;
    adrBarang toBarang;
    elmPasokan *next;
};

typedef elmPasokan* adrPasokan;

struct ListPasokan {
    adrPasokan first;
};

// Dasar & Progress 1-2 (Zaidan: c, f, l, p | Valerie: i, m, q, r)
void createListPasokan(ListPasokan &LP);
adrPasokan alokasiPasokan(adrSupplier P, adrBarang C, infotypePasokan x);
void insertPasokan(ListPasokan &LP, adrPasokan R);
void deletePasokan(ListPasokan &LP, string idSup, string kodeBrg);
void deletePasokanBySupplier(ListPasokan &LP, string idSup);
void showBarangDariSupplier(ListPasokan LP, string idSup);
int countBarangDariSupplier(ListPasokan LP, string idSup);
adrPasokan findPasokan(ListPasokan LP, string idSup, string kodeBrg);
void showSupplierDariBarang(ListPasokan LP, string kodeBrg);
int countSupplierDariBarang(ListPasokan LP, string kodeBrg);
int countBarangTanpaSupplier(ListBarang LB, ListPasokan LP);

// Progress 3 (Zaidan: n, s | Valerie: o, t)
void showSupplierBesertaBarang(ListSupplier LS, ListPasokan LP);
int countSupplierTanpaBarang(ListSupplier LS, ListPasokan LP);
void showBarangBesertaSupplier(ListBarang LB, ListPasokan LP);
void gantiBarangDariSupplier(ListPasokan &LP, ListBarang LB, string idSup, string kodeBrgLama, string kodeBrgBaru, infotypePasokan infoBaru);
void gantiSupplierDariBarang(ListPasokan &LP, ListSupplier LS, string kodeBrg, string idSupLama, string idSupBaru, infotypePasokan infoBaru);

#endif
