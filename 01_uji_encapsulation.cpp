#include <iostream>
#include <string>
using namespace std;

class DompetDigital {
private:
    string pemilik, pin;
    double saldo;
public:
    DompetDigital(string p, string kodePin, double awal)
        : pemilik(p), pin(kodePin), saldo(awal > 0 ? awal : 0) {}

    double getSaldo() const { return saldo; }
    string getPemilik() const { return pemilik; }

    bool topUp(double jml) {
        if (jml <= 0) return false;
        saldo += jml;
        return true;
    }

    bool tarik(double jml, const string &inputPin) {
        if (inputPin != pin || jml <= 0 || jml > saldo) return false;
        saldo -= jml;
        return true;
    }
};

int main() {
    DompetDigital d("Rian Aditya", "1234", 100000);

    // UJI A (Uncomment baris di bawah -> Wajib Error Compiler):
    // d.saldo = -500000;

    cout << "TopUp -5000 : " << d.topUp(-5000) << "\n";          // 0 (Gagal)
    cout << "TopUp 50000 : " << d.topUp(50000) << "\n";          // 1 (Sukses)
    cout << "PIN Salah   : " << d.tarik(20000, "0000") << "\n";  // 0 (Gagal)
    cout << "Lebih Saldo : " << d.tarik(999999, "1234") << "\n"; // 0 (Gagal)
    cout << "Tarik Valid : " << d.tarik(30000, "1234") << "\n";  // 1 (Sukses)
    cout << "Saldo Akhir : Rp " << d.getSaldo() << "\n";         // 120000

    return 0;
}
