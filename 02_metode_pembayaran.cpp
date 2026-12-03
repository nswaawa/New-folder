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

    // Pure Virtual Functions (= 0) - Kontrak wajib bagi class turunan
    virtual string getNamaMetode() const = 0;
    virtual double hitungBiayaAdmin() const = 0;
    virtual void prosesBayar() const = 0;

    double getNominal() const { return nominal; }

    // Virtual destructor wajib pada base class polimorfik
    virtual ~MetodePembayaran() = default;
};

int main() {
    // MetodePembayaran m("T00", 1000); // ERROR: abstract class tidak bisa dibuat objeknya
    cout << "Class abstrak MetodePembayaran berhasil di-compile.\n";
    cout << "Objeknya tidak bisa dibuat langsung; harus lewat class turunan.\n";
    return 0;
}
