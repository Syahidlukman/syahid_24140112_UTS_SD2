#include <iostream>
#include <string>
#include <vector>
#include <algorithm> 
#include <stdexcept> 
#include <algorithm> 

using namespace std;

struct Pesanan {
    string namaHewan;
    string menuPesanan;
    int waktuDatang;
    int statusVIP; 
};

class AntrianPesanan {
private:
    Pesanan* data;
    int kapasitas;
    int depan;
    int belakang;
    int ukuran;

    void resize(int kapasitasBaru) {
        kapasitasBaru = max(kapasitasBaru, max(1, ukuran));

        Pesanan* temp = new Pesanan[kapasitasBaru];
        for (int i = 0; i < ukuran; i++) {
            temp[i] = data[(depan + i) % kapasitas];
        }
        delete[] data;
        data = temp;
        kapasitas = kapasitasBaru;
        depan = 0;
        belakang = (ukuran == 0) ? -1 : (ukuran - 1);
    }

public:
    AntrianPesanan(int kapasitasAwal = 2) {
        kapasitas = max(1, kapasitasAwal);
        data = new Pesanan[kapasitas];
        depan = 0;
        belakang = -1;
        ukuran = 0;
    }

    ~AntrianPesanan() {
        delete[] data;
    }

    bool isEmpty() const {
        return ukuran == 0;
    }

    int size() const {
        return ukuran;
    }

    void enqueue(const Pesanan& pesanan) {
        if (ukuran == kapasitas) {
            resize(kapasitas * 2);
        }
        belakang = (belakang + 1) % kapasitas;
        data[belakang] = pesanan;
        ukuran++;
    }

    Pesanan dequeue() {
        if (isEmpty()) {
            throw runtime_error("Antrian kosong!");
        }
        Pesanan hasil = data[depan];
        depan = (depan + 1) % kapasitas;
        ukuran--;
       
        if (ukuran > 0 && ukuran <= kapasitas / 4 && kapasitas > 1) {
            resize(max(kapasitas / 2, 1));
        } else if (ukuran == 0) {
            depan = 0;
            belakang = -1;
        }
        return hasil;
    }

    vector<Pesanan> getAll() const {
        vector<Pesanan> result;
        for (int i = 0; i < ukuran; i++) {
            result.push_back(data[(depan + i) % kapasitas]);
        }
        return result;
    }
};

int main() {
    int n;
    cout << "Masukkan jumlah pesanan: ";
    if (!(cin >> n) || n < 0) {
        cerr << "Input jumlah pesanan tidak valid.\n";
        return 1;
    }
    cin.ignore();

    AntrianPesanan antrian;

    for (int i = 0; i < n; i++) {
        Pesanan p;
        cout << "Pesanan " << i + 1 << endl;
        cout << "Nama hewan: ";
        getline(cin, p.namaHewan);
        cout << "Menu pesanan: ";
        getline(cin, p.menuPesanan);
        p.waktuDatang = i; 
        cout << "Status VIP (1 biasa, 2 VIP): ";
        while (!(cin >> p.statusVIP) || (p.statusVIP != 1 && p.statusVIP != 2)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Masukkan 1 untuk biasa atau 2 untuk VIP: ";
        }
        cin.ignore();
        antrian.enqueue(p);
    }

    vector<Pesanan> daftarPesanan = antrian.getAll();

    sort(daftarPesanan.begin(), daftarPesanan.end(), [](const Pesanan& a, const Pesanan& b) {
        if (a.statusVIP != b.statusVIP) {
            return a.statusVIP > b.statusVIP; 
        }
        return a.waktuDatang < b.waktuDatang;
    });

    cout << "\nDaftar pelayanan pesanan: \n";
    int nomor = 1;
    for (const Pesanan& p : daftarPesanan) {
        cout << nomor++ << ". " << p.namaHewan << " - " << p.menuPesanan;
        if (p.statusVIP == 2) cout << " (VIP)";
        cout << endl;
    }

    return 0;
}
