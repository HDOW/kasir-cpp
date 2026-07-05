#include <iostream>     //Utuk input-output (cin, cout)
#include <map>          //Untuk menyimpan menu dan pesanan dalam bentuk pasangan key-value
#include <string>       //Untuk menggunakan string (teks)
#include <cctype>       //Untuk fungsi manipulasi karakter (toupper, isalpha, isdigit)
using namespace std;

// Struktur untuk menyimpan nama dan harga menu
struct Menu {
    string nama;
    int harga;
};

// Fungsi menampilkan daftar pesanan
void tampilkanPesanan(const map<char, int>& pesanan, const map<char, Menu>& menu) {
    cout << "\n--- Daftar Pesanan ---\n";
    int total = 0;
    if (pesanan.empty()) {
        cout << "Belum ada pesanan.\n";
    } else {
        for (auto& p : pesanan) {
            char kode = p.first;                                    //ambil kode menu (misal 'A')       
            int jumlah = p.second;                                  //ambil jumlah pesanan
            auto item = menu.at(kode);                              //ambil data menu dari daftar
            int subtotal = jumlah * item.harga;                     //hitung harga subtotal
            cout << kode << " -> " << item.nama << " x" << jumlah 
                 << " : Rp " << subtotal << "\n";
            total += subtotal;                                      //tambahkan ke total belanja
        }
        cout << "-----------------------\n";
        cout << "Total sementara: Rp " << total << "\n";
    }
}

int main() {
    // Daftar menu
    map<char, Menu> menu = {
        {'A', {"Nasi Goreng", 15000}},
        {'B', {"Mie Goreng", 12000}},
        {'C', {"Ayam Geprek", 18000}},
        {'D', {"Es Teh", 5000}},
        {'E', {"Jus Jeruk", 8000}},
        {'F', {"Kopi Hitam", 7000}}
    };

    // Menyimpan pesanan pelanggan
    map<char, int> pesanan;

    cout << "=== Program Kasir Kantin E11 UNNES ===\n";
    cout << "Cara penggunaan:\n";
    cout << " - Tambah pesanan: A2 (kode menu + jumlah)\n";
    cout << " - Hapus pesanan: HAPUS A\n";
    cout << " - Selesai: OK\n";

    string input;
while (true) {
    cout << "\nMasukkan perintah: ";
    getline(cin, input); // baca 1 baris penuh

    // Jika perintah = OK
    if (input == "OK" || input == "ok" || input == "Ok") {
        break;
    }
    // Jika perintah = HAPUS
    else if (input.rfind("HAPUS", 0) == 0 || input.rfind("hapus", 0) == 0) {
        if (input.size() > 6 && isalpha(input[6])) {
            char kode = toupper(input[6]);          //ambil kode menu
            if (pesanan.count(kode)) {              //cek apakah ada di dalam pesanan
                pesanan.erase(kode);                //hapus pesanan dengan kode tersebut
                cout << "Pesanan kode " << kode << " dihapus.\n";
            } else {
                cout << "Tidak ada pesanan dengan kode " << kode << ".\n";
            }
        } else {
            cout << "Format salah! Gunakan: HAPUS <kode>\n";
        }
    }
    // Tambah pesanan
    else if (isalpha(input[0])) {
        char kode = toupper(input[0]);
        int jumlah = 1; // default 1 porsi
        if (input.size() > 1) {
            if (isdigit(input[1])) {
                jumlah = stoi(input.substr(1));
            } else {
                cout << "Format salah! Gunakan: <kode><jumlah>\n";
                continue;
            }
        }
        if (menu.count(kode)) {
            pesanan[kode] += jumlah;
            cout << "Pesanan " << menu[kode].nama << " x" << jumlah << " ditambahkan.\n";
        } else {
            cout << "Menu yang Anda pilih tidak tersedia! Silahkan pilih menu yang lain!\n";
        }
    }
    else {
        cout << "Maaf kode menu tidak sesuai!\n";
    }

    // Tampilkan pesanan setelah setiap aksi
    tampilkanPesanan(pesanan, menu);
}

    // Tampilkan struk akhir
    cout << "\n=== STRUK PEMBELIAN ===\n";
    tampilkanPesanan(pesanan, menu);
    cout << "Terima kasih sudah berbelanja di Kantin E11 UNNES!\n";

    return 0;
}
