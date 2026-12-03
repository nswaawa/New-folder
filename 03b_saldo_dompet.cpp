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
    SaldoDompet dompet("T03", 40000, "Rian");
    dompet.prosesBayar(); // Cashback 5% = Rp2000
    return 0;
}
