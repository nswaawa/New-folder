#include <iostream>
#include <string>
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

int main() {
    PembayaranQRIS qris("T01", 25000, "KANTIN");
    TransferBank bank("T02", 150000, "BSI", "8801");

    qris.prosesBayar();
    bank.prosesBayar();
    return 0;
}
