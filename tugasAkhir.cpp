#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

const int BATAS_RIWAYAT = 100;
const int JUMLAH_STAN = 3;


// INI DEKLARASI TIPE DATA
struct CatatanItem
{
    int nomorStan;
    string namaItem;
    long long hargaSatuan;
    int jumlahBeli;
    long long totalHargaItem;
};

struct DataStan
{
    int nomorStan;
    string namaStan;
    long long totalPemasukan;
    int totalItemTerjual;
};

// DEKLARASI FUNGSI YYY
void isiDataAwalStan(DataStan daftarStan[]);
void catatNotaBaru(DataStan daftarStan[], CatatanItem daftarRiwayat[], int &banyakCatatan);
void tampilkanSemuaRiwayat(CatatanItem daftarRiwayat[], int banyakCatatan);
void tampilkanLaporanPemasukan(DataStan daftarStan[]);

// MAIN PROGRAM BOSS
int main()
{
    // Deklarasi Variabel sama Array
    DataStan daftarStan[JUMLAH_STAN];
    CatatanItem daftarRiwayat[BATAS_RIWAYAT];
    int banyakCatatan = 0;

    isiDataAwalStan(daftarStan);

    int pilihanMenu;

    do
    {
        cout << "\nSISTEM KASIR TERPUSAT KANTIN UM\n";
        cout << "1. Input Transaksi dari Nota Kertas\n";
        cout << "2. Lihat Semua Riwayat Item Nota Masuk\n";
        cout << "3. Laporan Omzet Stan\n";
        cout << "4. Keluar Program\n";
        cout << "Pilih menu (1-4): ";
        cin >> pilihanMenu;

        switch (pilihanMenu)
        {
        case 1:
            catatNotaBaru(daftarStan, daftarRiwayat, banyakCatatan);
            break;
        case 2:
            tampilkanSemuaRiwayat(daftarRiwayat, banyakCatatan);
            break;
        case 3:
            tampilkanLaporanPemasukan(daftarStan);
            break;
        case 4:
            cout << "Menutup sistem kasir\n";
            break;
        default:
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihanMenu != 4);

    return 0;
}

void isiDataAwalStan(DataStan daftarStan[])
{
    daftarStan[0] = {1, "Stan 1 - Mama UUT", 0, 0};
    daftarStan[1] = {2, "Stan 2 - Bakso FIP", 0, 0};
    daftarStan[2] = {3, "Stan 3 - NasPad SEMERU", 0, 0};
}

void catatNotaBaru(DataStan daftarStan[], CatatanItem daftarRiwayat[], int &banyakCatatan)
{
    int nomorStanDipilih;
    char jawabanTambah;
    long long totalBelanjaNota = 0;
    long long uangTunai;

    cout << "\nINPUT DATA NOTA KERTAS\n";
    cout << "Daftar Stan Terdaftar:\n";

    for (int urutan = 0; urutan < JUMLAH_STAN; urutan++)
    {
        cout << "[" << daftarStan[urutan].nomorStan << "] " << daftarStan[urutan].namaStan << "\n";
    }

    cout << "Masukkan Nomor Stan Nota (1-" << JUMLAH_STAN << ") : ";
    cin >> nomorStanDipilih;

    if (nomorStanDipilih < 1 || nomorStanDipilih > JUMLAH_STAN)
    {
        cout << "Nomor stan tidak terdaftar!\n";
        return;
    }

    int posisiStan = nomorStanDipilih - 1;
    cout << "Mencatat nota untuk: " << daftarStan[posisiStan].namaStan << "\n";

    do
    {
        if (banyakCatatan >= BATAS_RIWAYAT)
        {
            cout << "[!] Kapasitas penyimpanan riwayat sudah penuh!\n";
            break;
        }

        string namaItem;
        long long hargaSatuan;
        int jumlahBeli;

        cout << "\nMasukkan Data Baris Nota:\n";
        cout << "Nama Item         : ";
        cin.ignore();
        getline(cin, namaItem);

        cout << "Harga Satuan (Rp) : ";
        cin >> hargaSatuan;

        cout << "Jumlah Beli       : ";
        cin >> jumlahBeli;

        if (hargaSatuan <= 0 || jumlahBeli <= 0)
        {
            cout << "Harga dan jumlah harus lebih dari 0.\n";
        }
        else
        {
            long long totalHargaItem = hargaSatuan * jumlahBeli;
            daftarStan[posisiStan].totalPemasukan += totalHargaItem;
            daftarStan[posisiStan].totalItemTerjual += jumlahBeli;
            totalBelanjaNota += totalHargaItem;

            daftarRiwayat[banyakCatatan].nomorStan = nomorStanDipilih;
            daftarRiwayat[banyakCatatan].namaItem = namaItem;
            daftarRiwayat[banyakCatatan].hargaSatuan = hargaSatuan;
            daftarRiwayat[banyakCatatan].jumlahBeli = jumlahBeli;
            daftarRiwayat[banyakCatatan].totalHargaItem = totalHargaItem;

            banyakCatatan++;

            cout << "Tercatat: [Stan " << nomorStanDipilih << "] " << namaItem
                 << " x" << jumlahBeli << " = Rp " << totalHargaItem << "\n";
        }

        cout << "Masih ada item lain di nota kertas ini? (y/n): ";
        cin >> jawabanTambah;

    } while (jawabanTambah == 'y' || jawabanTambah == 'Y');

    if (totalBelanjaNota > 0)
    {
        cout << "\nREKAP PEMBAYARAN NOTA (" << daftarStan[posisiStan].namaStan << ")\n";
        cout << "Total Tagihan : Rp " << totalBelanjaNota << "\n";

        do
        {
            cout << "Uang Tunai    : Rp ";
            cin >> uangTunai;

            if (uangTunai < totalBelanjaNota)
            {
                cout << "Uang pembayaran kurang!\n";
            }

        } while (uangTunai < totalBelanjaNota);

        cout << "Kembalian     : Rp " << (uangTunai - totalBelanjaNota) << "\n";
    }
}

void tampilkanSemuaRiwayat(CatatanItem daftarRiwayat[], int banyakCatatan)
{
    cout << "\nRIWAYAT SELURUH ITEM NOTA MASUK\n";

    if (banyakCatatan == 0)
    {
        cout << "Belum ada data nota yang diinputkan.\n";
        return;
    }

    cout << left << setw(5) << "No"
         << left << setw(9) << "Stan"
         << left << setw(28) << "Nama Item"
         << right << setw(8) << "Jumlah"
         << right << setw(18) << "Subtotal" << "\n";

    for (int urutan = 0; urutan < banyakCatatan; urutan++)
    {
        cout << left << setw(5) << (urutan + 1)
             << "Stan " << left << setw(4) << daftarRiwayat[urutan].nomorStan
             << left << setw(28) << daftarRiwayat[urutan].namaItem
             << right << setw(8) << daftarRiwayat[urutan].jumlahBeli
             << "   Rp " << right << setw(13) << daftarRiwayat[urutan].totalHargaItem << "\n";
    }
}

void tampilkanLaporanPemasukan(DataStan daftarStan[])
{
    long long totalSemuaKantin = 0;

    cout << "\nLAPORAN PEMASUKAN PER STAN\n";
    cout << left << setw(30) << "Nama Stan"
         << right << setw(20) << "Total Item (pcs)"
         << right << setw(26) << "Total Pemasukan (Rp)" << "\n";

    for (int urutan = 0; urutan < JUMLAH_STAN; urutan++)
    {
        cout << left << setw(30) << daftarStan[urutan].namaStan
             << right << setw(20) << daftarStan[urutan].totalItemTerjual
             << right << setw(26) << daftarStan[urutan].totalPemasukan << "\n";

        totalSemuaKantin += daftarStan[urutan].totalPemasukan;
    }

    cout << "----------------------------------------------------------------------------\n";
    cout << left << setw(36) << "TOTAL KESELURUHAN PEMASUKAN KANTIN" << right << setw(22)
         << "Rp" << right << setw(18) << totalSemuaKantin << "\n";
}