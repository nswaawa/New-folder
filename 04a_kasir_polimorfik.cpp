#include <iostream>
#include <string>
#include <vector>
#include <memory>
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

int main() {
    vector<unique_ptr<MetodePembayaran>> riwayat;
    riwayat.push_back(make_unique<PembayaranQRIS>("T01", 25000, "KANTIN"));
    riwayat.push_back(make_unique<TransferBank>("T02", 150000, "BSI", "8801"));
    riwayat.push_back(make_unique<SaldoDompet>("T03", 40000, "Rian"));

    double totalBayar = 0, totalAdmin = 0;
    cout << "=== REKAP KASIR IDNPAY ===\n";
    for (const auto &trx : riwayat) {
        trx->prosesBayar();
        totalBayar += trx->getNominal();
        totalAdmin += trx->hitungBiayaAdmin();
    }
    cout << "Total Transaksi: Rp" << totalBayar
         << " | Total Admin: Rp" << totalAdmin << "\n";
    return 0;
}
