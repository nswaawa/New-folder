#include <iostream>
#include <string>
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

    // Di dalam class Induk (MetodePembayaran):
    virtual ~MetodePembayaran() {
        cout << " ~Bersihkan Induk (" << idTransaksi << ")\n";
    }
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

    // Di dalam class Anak (PembayaranQRIS):
    ~PembayaranQRIS() override {
        cout << " ~Bersihkan Anak QRIS (" << merchantCode << ")\n";
    }
};

int main() {
    cout << "1. Masuk scope kasir...\n";
    {
        unique_ptr<MetodePembayaran> trx = make_unique<PembayaranQRIS>("T99", 15000, "KOPMA");
        trx->prosesBayar();
    } // Keluar scope '}' otomatis memicu destructor (RAII): Anak dulu, lalu Induk
    cout << "2. Keluar scope: RAM otomatis bersih!\n";
    return 0;
}
