#include "supplier.h"

void createListSupplier(ListSupplier &LS) {
    LS.first = NULL;
}

adrSupplier alokasiSupplier(infotypeSupplier x) {
    adrSupplier P = new elmSupplier;
    P->info = x;
    P->next = NULL;
    return P;
}

// Spesifikasi a: Insert element supplier
void insertSupplier(ListSupplier &LS, adrSupplier P) {
    if (LS.first == NULL) {
        LS.first = P;
    } else {
        adrSupplier Q = LS.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

// Spesifikasi d: Delete element supplier
void deleteSupplier(ListSupplier &LS, string idSup) {
    adrSupplier P = findSupplier(LS, idSup);
    if (P != NULL) {
        if (P == LS.first) {
            LS.first = P->next;
        } else {
            adrSupplier Q = LS.first;
            while (Q->next != P) {
                Q = Q->next;
            }
            Q->next = P->next;
        }
        delete P;
    }
}

// Spesifikasi g: Find element supplier
adrSupplier findSupplier(ListSupplier LS, string idSup) {
    adrSupplier P = LS.first;
    while (P != NULL) {
        if (P->info.idSup == idSup) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// Spesifikasi j: Show all data di ListSupplier
void showAllSupplier(ListSupplier LS) {
    adrSupplier P = LS.first;
    cout << "=== DATA SUPPLIER ===" << endl;
    while (P != NULL) {
        cout << P->info.idSup << " - "
             << P->info.namaSup
             << " (Mitra sejak " << P->info.tahunGabung << ")" << endl;
        P = P->next;
    }
}
// bagian Zaidan
