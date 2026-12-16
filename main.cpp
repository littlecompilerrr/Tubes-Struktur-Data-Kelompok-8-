#include <iostream>
#include "supplier.h"
#include "barang.h"
#include "pasokan.h"

using namespace std;

int main() {
    ListSupplier LS;
    ListBarang LB;
    ListPasokan LP;

    createListSupplier(LS);
    createListBarang(LB);
    createListPasokan(LP);

    // 1. Insert Supplier & Barang (a, b)
    insertSupplier(LS, alokasiSupplier({"S01", "IndoJaya", 2022}));
    insertSupplier(LS, alokasiSupplier({"S02", "MitraTech", 2023}));
    insertSupplier(LS, alokasiSupplier({"S03", "NusaKarya", 2024}));

    insertBarang(LB, alokasiBarang({"B01", "Monitor", 1500000}));
    insertBarang(LB, alokasiBarang({"B02", "Keyboard", 350000}));
    insertBarang(LB, alokasiBarang({"B03", "Mouse", 150000}));

    // 2. Insert Relasi Pasokan (c, g, h)
    adrSupplier S1 = findSupplier(LS, "S01");
    adrSupplier S2 = findSupplier(LS, "S02");
    adrBarang B1 = findBarang(LB, "B01");
    adrBarang B2 = findBarang(LB, "B02");

    if (S1 != NULL && B1 != NULL) insertPasokan(LP, alokasiPasokan(S1, B1, {"06-12-2026", 50, "Baru"}));
    if (S1 != NULL && B2 != NULL) insertPasokan(LP, alokasiPasokan(S1, B2, {"07-12-2026", 30, "Baru"}));
    if (S2 != NULL && B2 != NULL) insertPasokan(LP, alokasiPasokan(S2, B2, {"08-12-2026", 25, "Baru"}));

    // 3. Show All (j, k)
    showAllSupplier(LS);
    cout << endl;
    showAllBarang(LB);
    cout << endl;

    // 4. Show & Count Sisi Supplier (l, p, s)
    showBarangDariSupplier(LP, "S01");
    cout << "Jumlah barang dari S01: " << countBarangDariSupplier(LP, "S01") << endl;
    cout << "Jumlah supplier tanpa barang: " << countSupplierTanpaBarang(LS, LP) << endl << endl;

    // 5. Show & Count Sisi Barang (m, q, r)
    cout << "=== SUPPLIER DARI BARANG B02 ===" << endl;
    showSupplierDariBarang(LP, "B02");
    cout << "Jumlah supplier untuk B02: " << countSupplierDariBarang(LP, "B02") << endl;
    cout << "Jumlah barang tanpa supplier: " << countBarangTanpaSupplier(LB, LP) << endl << endl;

    // 6. Show Lengkap Semua Relasi (n, o)
    showSupplierBesertaBarang(LS, LP);
    cout << endl;
    showBarangBesertaSupplier(LB, LP);
    cout << endl;

    // 7. Edit Relasi (i, t)
    cout << "=== EDIT RELASI PASOKAN ===" << endl;
    gantiBarangDariSupplier(LP, LB, "S02", "B02", "B03", {"10-12-2026", 40, "Baru"});
    gantiSupplierDariBarang(LP, LS, "B03", "S02", "S03", {"11-12-2026", 35, "Baru"});
    cout << endl;

    // 8. Delete Relasi, Barang, Supplier (f, e, d)
    deletePasokan(LP, "S01", "B01");
    deleteBarang(LB, LP, "B02");
    deletePasokanBySupplier(LP, "S01");
    deleteSupplier(LS, "S01");

    // 9. Cek Hasil Akhir
    showAllSupplier(LS);
    cout << endl;
    showAllBarang(LB);

    return 0;
}
