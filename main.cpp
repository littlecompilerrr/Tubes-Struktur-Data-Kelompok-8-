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

    // Data awal supaya demo tidak mulai dari kosong
    insertSupplier(LS, alokasiSupplier({"S01", "IndoJaya", 2022}));
    insertSupplier(LS, alokasiSupplier({"S02", "MitraTech", 2023}));
    insertSupplier(LS, alokasiSupplier({"S03", "NusaKarya", 2024}));
    insertBarang(LB, alokasiBarang({"B01", "Monitor", 1500000}));
    insertBarang(LB, alokasiBarang({"B02", "Keyboard", 350000}));
    insertBarang(LB, alokasiBarang({"B03", "Mouse", 150000}));
    insertPasokan(LP, alokasiPasokan(findSupplier(LS, "S01"), findBarang(LB, "B01"), {"06-12-2026", 50, "Baru"}));
    insertPasokan(LP, alokasiPasokan(findSupplier(LS, "S01"), findBarang(LB, "B02"), {"07-12-2026", 30, "Baru"}));
    insertPasokan(LP, alokasiPasokan(findSupplier(LS, "S02"), findBarang(LB, "B02"), {"08-12-2026", 25, "Baru"}));

    int pilih, sub;
    string idSup, kodeBrg, baru;
    infotypeSupplier s;
    infotypeBarang b;
    infotypePasokan info;
    adrSupplier S;
    adrBarang B;
    adrPasokan R;

    do {
        cout << "\n================ MENU SUPPLIER & BARANG ================\n"
             << "1.  Tambah Supplier (a)        11. Tampil Semua Barang (k)\n"
             << "2.  Tambah Barang (b)          12. Barang dari Supplier (l)\n"
             << "3.  Tambah Pasokan (c)         13. Supplier dari Barang (m)\n"
             << "4.  Hapus Supplier (d)         14. Supplier + Barang & Info (n)\n"
             << "5.  Hapus Barang (e)           15. Barang + Supplier & Info (o)\n"
             << "6.  Hapus Pasokan (f)          16. Hitung Barang/Supplier (p)\n"
             << "7.  Cari Supplier (g)          17. Hitung Supplier/Barang (q)\n"
             << "8.  Cari Barang (h)            18. Barang Tanpa Supplier (r)\n"
             << "9.  Cari Relasi (findPasokan)  19. Supplier Tanpa Barang (s)\n"
             << "10. Tampil Semua Supplier (j)  20. Edit Relasi Pasokan (t)\n"
             << "0.  Keluar\nPilih menu: ";
        cin >> pilih;
        cout << endl;

        switch (pilih) {
            case 1:
                cout << "ID Supplier  : "; cin >> s.idSup;
                if (findSupplier(LS, s.idSup) != NULL) { cout << "ID sudah ada!\n"; break; }
                cout << "Nama Supplier: "; getline(cin >> ws, s.namaSup);
                cout << "Tahun Gabung : "; cin >> s.tahunGabung;
                insertSupplier(LS, alokasiSupplier(s));
                cout << "Supplier ditambahkan!\n";
                break;
            case 2:
                cout << "Kode Barang : "; cin >> b.kodeBrg;
                if (findBarang(LB, b.kodeBrg) != NULL) { cout << "Kode sudah ada!\n"; break; }
                cout << "Nama Barang : "; getline(cin >> ws, b.namaBrg);
                cout << "Harga Satuan: "; cin >> b.hargaSatuan;
                insertBarang(LB, alokasiBarang(b));
                cout << "Barang ditambahkan!\n";
                break;
            case 3:
                cout << "ID Supplier: "; cin >> idSup;
                cout << "Kode Barang: "; cin >> kodeBrg;
                S = findSupplier(LS, idSup); B = findBarang(LB, kodeBrg);
                if (S == NULL || B == NULL || findPasokan(LP, idSup, kodeBrg) != NULL) {
                    cout << "Data tidak ditemukan atau relasi sudah ada!\n"; break;
                }
                cout << "Tgl Kirim: "; getline(cin >> ws, info.tanggalKirim);
                cout << "Jumlah   : "; cin >> info.jumlahKirim;
                cout << "Kondisi  : "; getline(cin >> ws, info.kondisi);
                insertPasokan(LP, alokasiPasokan(S, B, info));
                cout << "Relasi ditambahkan!\n";
                break;
            case 4:
                cout << "ID Supplier: "; cin >> idSup;
                if (findSupplier(LS, idSup) != NULL) {
                    deletePasokanBySupplier(LP, idSup); deleteSupplier(LS, idSup);
                    cout << "Supplier dihapus!\n";
                } else cout << "Tidak ditemukan!\n";
                break;
            case 5:
                cout << "Kode Barang: "; cin >> kodeBrg;
                if (findBarang(LB, kodeBrg) != NULL) deleteBarang(LB, LP, kodeBrg);
                else cout << "Tidak ditemukan!\n";
                break;
            case 6:
                cout << "ID Supplier: "; cin >> idSup;
                cout << "Kode Barang: "; cin >> kodeBrg;
                if (findPasokan(LP, idSup, kodeBrg) != NULL) {
                    deletePasokan(LP, idSup, kodeBrg); cout << "Relasi dihapus!\n";
                } else cout << "Tidak ditemukan!\n";
                break;
            case 7:
                cout << "ID Supplier: "; cin >> idSup;
                S = findSupplier(LS, idSup);
                if (S != NULL) cout << S->info.idSup << " - " << S->info.namaSup << " (" << S->info.tahunGabung << ")\n";
                else cout << "Tidak ditemukan!\n";
                break;
            case 8:
                cout << "Kode Barang: "; cin >> kodeBrg;
                B = findBarang(LB, kodeBrg);
                if (B != NULL) cout << B->info.kodeBrg << " - " << B->info.namaBrg << " (Rp" << B->info.hargaSatuan << ")\n";
                else cout << "Tidak ditemukan!\n";
                break;
            case 9:
                cout << "ID Supplier: "; cin >> idSup;
                cout << "Kode Barang: "; cin >> kodeBrg;
                R = findPasokan(LP, idSup, kodeBrg);
                if (R != NULL) cout << R->toSupplier->info.idSup << " -> " << R->toBarang->info.kodeBrg
                                    << " (Tgl: " << R->info.tanggalKirim << ", Jml: " << R->info.jumlahKirim
                                    << ", Kondisi: " << R->info.kondisi << ")\n";
                else cout << "Relasi tidak ditemukan!\n";
                break;
            case 10: showAllSupplier(LS); break;
            case 11: showAllBarang(LB); break;
            case 12: cout << "ID Supplier: "; cin >> idSup; showBarangDariSupplier(LP, idSup); break;
            case 13:
                cout << "Kode Barang: "; cin >> kodeBrg;
                if (countSupplierDariBarang(LP, kodeBrg) > 0) showSupplierDariBarang(LP, kodeBrg);
                else cout << "Belum ada supplier.\n";
                break;
            case 14: showSupplierBesertaBarang(LS, LP); break;
            case 15: showBarangBesertaSupplier(LB, LP); break;
            case 16: cout << "ID Supplier: "; cin >> idSup; cout << "Jumlah: " << countBarangDariSupplier(LP, idSup) << endl; break;
            case 17: cout << "Kode Barang: "; cin >> kodeBrg; cout << "Jumlah: " << countSupplierDariBarang(LP, kodeBrg) << endl; break;
            case 18: cout << "Barang tanpa supplier: " << countBarangTanpaSupplier(LB, LP) << endl; break;
            case 19: cout << "Supplier tanpa barang: " << countSupplierTanpaBarang(LS, LP) << endl; break;
            case 20:
                cout << "1. Ganti barang  2. Ganti supplier | Pilih: "; cin >> sub;
                if (sub != 1 && sub != 2) { cout << "Pilihan tidak valid!\n"; break; }
                cout << "ID Supplier: "; cin >> idSup;
                cout << "Kode Barang: "; cin >> kodeBrg;
                cout << (sub == 1 ? "Kode Barang Baru: " : "ID Supplier Baru: "); cin >> baru;
                cout << "Tgl Kirim Baru: "; getline(cin >> ws, info.tanggalKirim);
                cout << "Jumlah Baru   : "; cin >> info.jumlahKirim;
                cout << "Kondisi Baru  : "; getline(cin >> ws, info.kondisi);
                if (sub == 1) gantiBarangDariSupplier(LP, LB, idSup, kodeBrg, baru, info);
                else gantiSupplierDariBarang(LP, LS, kodeBrg, idSup, baru, info);
                break;
            case 0: cout << "Program selesai.\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);

    return 0;
}
