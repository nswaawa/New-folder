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
    cout << "Pemilik : " << d.getPemilik() << "\n";
    cout << "Saldo   : Rp " << d.getSaldo() << "\n";
    return 0;
}
