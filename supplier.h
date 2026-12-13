#ifndef SUPPLIER_H
#define SUPPLIER_H

#include <iostream>
#include <string>
using namespace std;

// Data Supplier (Parent)
struct infotypeSupplier {
    string idSup;
    string namaSup;
    int tahunGabung;
};

// Node Supplier
struct elmSupplier {
    infotypeSupplier info;
    elmSupplier *next;
};

typedef elmSupplier* adrSupplier;

// List Supplier
struct ListSupplier {
    adrSupplier first;
};

void createListSupplier(ListSupplier &LS);
adrSupplier alokasiSupplier(infotypeSupplier x);
void insertSupplier(ListSupplier &LS, adrSupplier P);
void deleteSupplier(ListSupplier &LS, string idSup);
adrSupplier findSupplier(ListSupplier LS, string idSup);
void showAllSupplier(ListSupplier LS);

#endif
// bagian Zaidan
