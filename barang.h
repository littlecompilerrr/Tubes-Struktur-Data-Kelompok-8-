#ifndef BARANG_H
#define BARANG_H

#include <iostream>
#include <string>
using namespace std;

// Data Barang (Child)
struct infotypeBarang {
    string kodeBrg;
    string namaBrg;
    int hargaSatuan;
};

// Node Barang
struct elmBarang {
    infotypeBarang info;
    elmBarang *next;
};

typedef elmBarang* adrBarang;

// List Barang
struct ListBarang {
    adrBarang first;
};

void createListBarang(ListBarang &LB);
adrBarang alokasiBarang(infotypeBarang x);
void insertBarang(ListBarang &LB, adrBarang C);
adrBarang findBarang(ListBarang LB, string kodeBrg);
void showAllBarang(ListBarang LB);

// Spesifikasi e: Delete Barang
struct ListPasokan;
void deleteBarang(ListBarang &LB, ListPasokan &LP, string kodeBrg);

#endif
// bagian Valerie
