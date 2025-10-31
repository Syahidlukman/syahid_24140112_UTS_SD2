#include <iostream>
#include <string>

using namespace std;

struct Node {
    string namaBarang;
    int harga;
    int jumlah;
    Node* next;
};

class KeranjangBelanja {
private:
    Node* head;

public:
    KeranjangBelanja() : head(nullptr) {}

    ~KeranjangBelanja() {
        Node* current = head;
        while (current) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    void tambahDepan(const string& nama, int harga, int jumlah) {
        Node* baru = new Node{nama, harga, jumlah, head};
        head = baru;
    }

    void tambahBelakang(const string& nama, int harga, int jumlah) {
        Node* baru = new Node{nama, harga, jumlah, nullptr};
        if (!head) {
            head = baru;
            return;
        }
        Node* current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = baru;
    }

    void tambahSetelah(const string& namaSetelah, const string& nama, int harga, int jumlah) {
        Node* current = head;
        while (current && current->namaBarang != namaSetelah) {
            current = current->next;
        }
        if (current) {
            Node* baru = new Node{nama, harga, jumlah, current->next};
            current->next = baru;
        } else {
            cout << "Barang '" << namaSetelah << "' tidak ditemukan.\n";
        }
    }

    void hapusBarang(const string& nama) {
        if (!head) return;
        if (head->namaBarang == nama) {
            Node* toDelete = head;
            head = head->next;
            delete toDelete;
            cout << "Barang '" << nama << "' dihapus dari keranjang.\n";
            return;
        }
        Node* current = head;
        while (current->next && current->next->namaBarang != nama) {
            current = current->next;
        }
        if (current->next && current->next->namaBarang == nama) {
            Node* toDelete = current->next;
            current->next = toDelete->next;
            delete toDelete;
            cout << "Barang '" << nama << "' dihapus dari keranjang.\n";
        } else {
            cout << "Barang '" << nama << "' tidak ditemukan di keranjang.\n";
        }
    }

    void tampilkanKeranjang() {
        if (!head) {
            cout << "Keranjang belanja kosong.\n";
            return;
        }
        Node* current = head;
        int totalBarang = 0;
        int totalHarga = 0;
        while (current) {
            cout << current->namaBarang << " - Rp" << current->harga << " x" << current->jumlah << endl;
            totalBarang += current->jumlah;
            totalHarga += current->harga * current->jumlah;
            current = current->next;
        }
        cout << "Total barang " << totalBarang << endl;
        cout << "Total harga Rp" << totalHarga << endl;
    }
};

int main() {
    KeranjangBelanja keranjang;

    int jumlahAwal;
    cout << "Masukkan jumlah barang awal: ";
    cin >> jumlahAwal;
    cin.ignore();

    for (int i = 0; i < jumlahAwal; i++) {
        string nama;
        int harga, jumlah;
        cout << "Barang " << (i + 1) << endl;
        cout << "Nama: ";
        getline(cin, nama);
        cout << "Harga: ";
        cin >> harga;
        cout << "Jumlah: ";
        cin >> jumlah;
        cin.ignore();

        keranjang.tambahBelakang(nama, harga, jumlah);
    }

    char pilihan;
    cout << "Apakah ingin menghapus barang? (y/n): ";
    cin >> pilihan;
    cin.ignore();

    if (pilihan == 'y' || pilihan == 'Y') {
        string namaHapus;
        cout << "Masukkan nama barang yang ingin dihapus: ";
        getline(cin, namaHapus);
    }

    keranjang.tampilkanKeranjang();

    return 0;
}
