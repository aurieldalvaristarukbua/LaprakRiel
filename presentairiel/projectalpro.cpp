#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

double hitungUtangRekursif(double pokok, double* bungaTahunan, int tahunKe) {
    if (tahunKe == 0) {
        return pokok;
    }
    double utangSebelumnya = hitungUtangRekursif(pokok, bungaTahunan, tahunKe - 1);
    double bungaTahunIni = utangSebelumnya * (*(bungaTahunan + (tahunKe - 1)) / 100.0);
    return utangSebelumnya + bungaTahunIni;
}

void tampilkanDetailPeminjam(string nama, double pokok, double* bungaTahunan, int lamaTahun) {
    cout << "\n------------------------------------------------------------------------\n";
    cout << "DETAIL PINJAMAN : " << nama << " | Pokok: Rp " << fixed << setprecision(2) << pokok << endl;
    cout << "------------------------------------------------------------------------\n";
    cout << left << setw(10) << "Tahun" 
         << right << setw(15) << "Bunga (%)" 
         << right << setw(22) << "Nominal Bunga (Rp)" 
         << right << setw(25) << "Total Utang (Rp)" << endl;
    cout << "------------------------------------------------------------------------\n";

    double utangBerjalan = pokok;
    for (int i = 0; i < lamaTahun; i++) {
        double persenBunga = *(bungaTahunan + i);
        double nominalBunga = utangBerjalan * (persenBunga / 100.0);
        utangBerjalan += nominalBunga;

        cout << left << setw(10) << (i + 1)
             << right << setw(14) << fixed << setprecision(2) << persenBunga << "%"
             << right << setw(22) << fixed << setprecision(2) << nominalBunga
             << right << setw(25) << fixed << setprecision(2) << utangBerjalan << endl;
    }
}

void tampilkanRekapSemua(int jumlahPeminjam, string* nama, double* pokok, int* lamaTahun, double* totalAkhir) {
    cout << "\n=========================================================================\n";
    cout << "                   REKAPITULASI DATA SELURUH PEMINJAM                    \n";
    cout << "=========================================================================\n";
    cout << left << setw(5) << "No"
         << left << setw(20) << "Nama Peminjam"
         << right << setw(18) << "Pokok (Rp)"
         << right << setw(10) << "Tenor"
         << right << setw(20) << "Total Akhir (Rp)" << endl;
    cout << "-------------------------------------------------------------------------\n";

    double grandTotalUtang = 0;
    for (int i = 0; i < jumlahPeminjam; i++) {
        cout << left << setw(5) << (i + 1)
             << left << setw(20) << *(nama + i)
             << right << setw(18) << fixed << setprecision(2) << *(pokok + i)
             << right << setw(7) << *(lamaTahun + i) << " Thn"
             << right << setw(20) << fixed << setprecision(2) << *(totalAkhir + i) << endl;
        
        grandTotalUtang += *(totalAkhir + i);
    }
    cout << "=========================================================================\n";
    cout << "TOTAL KESELURUHAN PIUTANG : Rp " << fixed << setprecision(2) << grandTotalUtang << endl;
    cout << "=========================================================================\n";
}

int main() {
    char ulang;

    do {
        int jumlahPeminjam;
        cout << "\n=== SISTEM PENCATATAN MULTI-PINJAMAN & BUNGA TAHUNAN ===\n";
        
        do {
            cout << "Masukkan jumlah peminjam yang akan dicatat: ";
            cin >> jumlahPeminjam;
            if (jumlahPeminjam <= 0) {
                cout << "[Error] Jumlah peminjam minimal 1 orang!\n";
            }
        } while (jumlahPeminjam <= 0);

        string* daftarNama = new string[jumlahPeminjam];
        double* daftarPokok = new double[jumlahPeminjam];
        int* daftarTahun = new int[jumlahPeminjam];
        double* daftarTotalAkhir = new double[jumlahPeminjam];
        double** daftarBunga = new double*[jumlahPeminjam];

        for (int i = 0; i < jumlahPeminjam; i++) {
            cout << "\n--- Input Data Peminjam ke-" << (i + 1) << " ---\n";
            cout << "Nama Peminjam       : ";
            getline(cin >> ws, *(daftarNama + i));

            do {
                cout << "Jumlah Pinjaman (Rp): ";
                cin >> *(daftarPokok + i);
                if (*(daftarPokok + i) <= 0) cout << "[Error] Pinjaman harus > 0!\n";
            } while (*(daftarPokok + i) <= 0);

            do {
                cout << "Lama Pinjaman (Thn) : ";
                cin >> *(daftarTahun + i);
                if (*(daftarTahun + i) <= 0) cout << "[Error] Lama pinjaman minimal 1 tahun!\n";
            } while (*(daftarTahun + i) <= 0);

            *(daftarBunga + i) = new double[*(daftarTahun + i)];

            for (int j = 0; j < *(daftarTahun + i); j++) {
                do {
                    cout << "  -> Bunga Tahun ke-" << (j + 1) << " (%): ";
                    cin >> *(*(daftarBunga + i) + j);
                    if (*(*(daftarBunga + i) + j) < 0) cout << "  [Error] Bunga tidak boleh negatif!\n";
                } while (*(*(daftarBunga + i) + j) < 0);
            }

            *(daftarTotalAkhir + i) = hitungUtangRekursif(*(daftarPokok + i), *(daftarBunga + i), *(daftarTahun + i));
        }

        for (int i = 0; i < jumlahPeminjam; i++) {
            tampilkanDetailPeminjam(*(daftarNama + i), *(daftarPokok + i), *(daftarBunga + i), *(daftarTahun + i));
        }

        tampilkanRekapSemua(jumlahPeminjam, daftarNama, daftarPokok, daftarTahun, daftarTotalAkhir);

        for (int i = 0; i < jumlahPeminjam; i++) {
            delete[] *(daftarBunga + i);
        }
        delete[] daftarBunga;
        delete[] daftarNama;
        delete[] daftarPokok;
        delete[] daftarTahun;
        delete[] daftarTotalAkhir;

        cout << "\nApakah ingin mengulang program dari awal? (y/n): ";
        cin >> ulang;

    } while (ulang == 'y' || ulang == 'Y');

    cout << "\nProgram selesai. Terima kasih!\n";

    return 0;
}