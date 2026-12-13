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

    // 1. Insert Supplier & Insert Barang
    insertSupplier(LS, alokasiSupplier({"S01", "IndoJaya", 2022}));
    insertSupplier(LS, alokasiSupplier({"S02", "MitraTech", 2023}));

    insertBarang(LB, alokasiBarang({"B01", "Monitor", 1500000}));
    insertBarang(LB, alokasiBarang({"B02", "Keyboard", 350000}));
    insertBarang(LB, alokasiBarang({"B03", "Mouse", 150000})); // Sengaja tanpa supplier

    // 2. Hubungkan Relasi Pasokan
    adrSupplier S1 = findSupplier(LS, "S01");
    adrSupplier S2 = findSupplier(LS, "S02");
    adrBarang B1 = findBarang(LB, "B01");
    adrBarang B2 = findBarang(LB, "B02");

    if (S1 != NULL && B1 != NULL) {
        insertPasokan(LP, alokasiPasokan(S1, B1, {"06-12-2026", 50, "Baru"}));
    }
    if (S1 != NULL && B2 != NULL) {
        insertPasokan(LP, alokasiPasokan(S1, B2, {"07-12-2026", 30, "Baru"}));
    }
    if (S2 != NULL && B2 != NULL) {
        insertPasokan(LP, alokasiPasokan(S2, B2, {"08-12-2026", 25, "Baru"}));
    }

    // 3. Tampilkan Data Awal (Spesifikasi j & k)
    showAllSupplier(LS);
    cout << endl;
    showAllBarang(LB);
    cout << endl;

    // 4. Tes Show & Count dari sisi Supplier (Spesifikasi l & p)
    showBarangDariSupplier(LP, "S01");
    cout << "Jumlah jenis barang dari S01: " << countBarangDariSupplier(LP, "S01") << endl;
    cout << endl;

    // 5. Tes Show & Count dari sisi Barang (Spesifikasi m, q, r)
    cout << "=== SUPPLIER DARI BARANG B02 ===" << endl;
    showSupplierDariBarang(LP, "B02");
    cout << "Jumlah supplier untuk B02: " << countSupplierDariBarang(LP, "B02") << endl;
    cout << "Jumlah barang tanpa supplier: " << countBarangTanpaSupplier(LB, LP) << endl;
    cout << endl;

    // 6. Tes Delete Relasi, Delete Barang, & Delete Supplier (Spesifikasi f, e, d)
    cout << "Menghapus relasi S01 -> B01..." << endl;
    deletePasokan(LP, "S01", "B01");

    cout << "Menghapus barang B02 beserta relasinya..." << endl;
    deleteBarang(LB, LP, "B02");

    cout << "Menghapus supplier S01 beserta relasinya..." << endl;
    deletePasokanBySupplier(LP, "S01");
    deleteSupplier(LS, "S01");
    cout << endl;

    // 7. Cek Kondisi Akhir Data
    showAllSupplier(LS);
    cout << endl;
    showAllBarang(LB);

    return 0;
}
// bagian Zaidan & Valerie
