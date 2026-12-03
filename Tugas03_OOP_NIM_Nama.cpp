// Tugas03_OOP_NIM_Nama.cpp
// Nama : ......
// NIM  : ......
// Compile: g++ -std=c++17 -Wall -o Tugas03 Tugas03_OOP_NIM_Nama.cpp

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <limits>
using namespace std;

class MetodePembayaran {
protected:
    string idTransaksi;
    double nominal;
public:
    MetodePembayaran(string id, double nom)
        : idTransaksi(id), nominal(nom) {}

    virtual string getNamaMetode() const = 0;
    virtual double hitungBiayaAdmin() const = 0;
    virtual void prosesBayar() const = 0;

    double getNominal() const { return nominal; }
    virtual ~MetodePembayaran() = default;
};

class PembayaranQRIS : public MetodePembayaran {
    string merchantCode;
public:
    PembayaranQRIS(string id, double nom, string mc)
        : MetodePembayaran(id, nom), merchantCode(mc) {}

    string getNamaMetode() const override { return "QRIS"; }
    double hitungBiayaAdmin() const override { return 0.0; }

    void prosesBayar() const override {
        cout << "[QRIS] " << idTransaksi << " | Merchant " << merchantCode
             << " | Total Rp" << nominal << " (Admin Rp0)\n";
    }
};

class TransferBank : public MetodePembayaran {
    string namaBank, noVA;
public:
    TransferBank(string id, double nom, string bank, string va)
        : MetodePembayaran(id, nom), namaBank(bank), noVA(va) {}

    string getNamaMetode() const override { return "Bank " + namaBank; }
    double hitungBiayaAdmin() const override { return 2500.0; }

    void prosesBayar() const override {
        cout << "[VA " << namaBank << "] " << noVA << " | Total Rp"
             << (nominal + hitungBiayaAdmin()) << "\n";
    }
};

class SaldoDompet final : public MetodePembayaran {
    string namaPemilik;
    double persenCashback;
public:
    SaldoDompet(string id, double nom, string pemilik, double cb = 0.05)
        : MetodePembayaran(id, nom), namaPemilik(pemilik), persenCashback(cb) {}

    string getNamaMetode() const override { return "IDNPay Dompet"; }
    double hitungBiayaAdmin() const override { return 0.0; }
    double hitungCashback() const { return nominal * persenCashback; }

    void prosesBayar() const override {
        cout << "[DOMPET] " << namaPemilik << " | Bayar Rp" << nominal
             << " | Cashback Rp" << hitungCashback() << "\n";
    }
};

// ===== TANTANGAN OPEN/CLOSED PRINCIPLE =====
// Class baru ditambahkan TANPA mengubah cetakRekap() maupun class lain.
class KartuKredit : public MetodePembayaran {
    string empatDigitTerakhir;   // hanya 4 digit terakhir kartu yang disimpan
public:
    KartuKredit(string id, double nom, string digit)
        : MetodePembayaran(id, nom), empatDigitTerakhir(digit) {}

    string getNamaMetode() const override { return "Kartu Kredit"; }
    double hitungBiayaAdmin() const override { return nominal * 0.02; } // admin 2%

    void prosesBayar() const override {
        cout << "[KARTU KREDIT] " << idTransaksi << " | **** **** **** "
             << empatDigitTerakhir << " | Nominal Rp" << nominal
             << " | Admin Rp" << hitungBiayaAdmin()
             << " | Total Rp" << (nominal + hitungBiayaAdmin()) << "\n";
    }
};

// Validasi: tepat 4 karakter dan semuanya angka
bool digitValid(const string &d) {
    if (d.size() != 4) return false;
    for (char c : d)
        if (c < '0' || c > '9') return false;
    return true;
}

void cetakRekap(const vector<unique_ptr<MetodePembayaran>> &r) {
    double totalBayar = 0, totalAdmin = 0;
    cout << "\n=== REKAP KASIR IDNPAY ===\n";
    if (r.empty()) cout << "(Belum ada transaksi)\n";
    for (const auto &trx : r) {
        trx->prosesBayar();
        totalBayar += trx->getNominal();
        totalAdmin += trx->hitungBiayaAdmin();
    }
    cout << "Total Transaksi: Rp" << totalBayar
         << " | Total Admin: Rp" << totalAdmin << "\n";
}

// Membaca angka; kalau input bukan angka, minta ulang (mencegah loop tak berujung)
template <typename T>
T bacaAngka(const string &prompt) {
    T nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) return nilai;
        if (cin.eof()) exit(0);
        cout << "Input harus angka!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    vector<unique_ptr<MetodePembayaran>> riwayat;
    int pilih, urutan = 1;
    do {
        pilih = bacaAngka<int>("\n[IDNPAY] 1.QRIS 2.Bank 3.Dompet 4.Rekap 5.KartuKredit 0.Keluar: ");
        if ((pilih >= 1 && pilih <= 3) || pilih == 5) {
            double nom = bacaAngka<double>("Nominal Rp: ");
            if (nom <= 0) {
                cout << "Nominal harus lebih dari 0!\n";
                continue;
            }
            string id = "TRX0" + to_string(urutan++);
            if (pilih == 1) {
                string mc;
                cout << "Merchant: ";
                cin >> mc;
                riwayat.push_back(make_unique<PembayaranQRIS>(id, nom, mc));
            } else if (pilih == 2) {
                string bk, va;
                cout << "Bank & VA: ";
                cin >> bk >> va;
                riwayat.push_back(make_unique<TransferBank>(id, nom, bk, va));
            } else if (pilih == 5) {
                string digit;
                cout << "4 digit terakhir kartu: ";
                cin >> digit;
                while (!digitValid(digit)) {
                    cout << "Harus tepat 4 angka! Ulangi: ";
                    cin >> digit;
                }
                riwayat.push_back(make_unique<KartuKredit>(id, nom, digit));
            } else {
                string nm;
                cout << "Pemilik: ";
                cin >> nm;
                riwayat.push_back(make_unique<SaldoDompet>(id, nom, nm));
            }
            cout << "Transaksi " << id << " tersimpan.\n";
        } else if (pilih == 4) {
            cetakRekap(riwayat);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);
    cout << "Terima kasih telah menggunakan IDNPay.\n";
    return 0;
}
