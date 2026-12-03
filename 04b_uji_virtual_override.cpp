#include <iostream>
#include <memory>
using namespace std;

class Induk {
public:
    void cetakLabel() const { cout << "[INDUK] Umum\n"; }
    virtual void cetakDinamis() const { cout << "[INDUK] Dinamis\n"; }
    virtual ~Induk() = default;
};

class AnakQRIS : public Induk {
public:
    void cetakLabel() const { cout << "[ANAK] QRIS\n"; }
    void cetakDinamis() const override { cout << "[ANAK] QRIS\n"; }
};

int main() {
    unique_ptr<Induk> ptr = make_unique<AnakQRIS>();
    ptr->cetakLabel();      // Static binding (memanggil Induk)
    ptr->cetakDinamis();    // Dynamic dispatch (memanggil AnakQRIS)
    return 0;
}
