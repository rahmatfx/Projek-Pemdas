#include <iostream>
#include <string>

using namespace std;

struct Barang {
    string nama;
    int stok;
    double harga;
};

Barang daftarBarang[100];
int jumlahBarang = 0;
string namaFile = "stok_toko.txt";

void pecahString(const string &baris, string &nama, string &stok, string &harga);
void muatData();
void menu();
void tambahBarang();
void tampilBarang();
void ubahStok();
void hapusBarang();
void simpanData();
int cariBarangRekursif(Barang arr[], int index, int n, const string &nama);

// ===========================
//   FUNGSI PEMBANTU PARSING
// ===========================
void pecahString(const string &baris, string &nama, string &stok, string &harga) {
    int p1 = baris.find('|');
    int p2 = baris.find('|', p1 + 1);

    nama  = baris.substr(0, p1);
    stok  = baris.substr(p1 + 1, p2 - p1 - 1);
    harga = baris.substr(p2 + 1);
}

// ===========================
//             MAIN
// ===========================
int main() {
    muatData();
    menu();
    return 0;
}

// ===========================
//     MUAT DATA DARI FILE
// ===========================
void muatData() {
    FILE *fp = fopen(namaFile.c_str(), "r");

    if (fp == nullptr) {
        // Jika file belum ada → buat baru
        FILE *buat = fopen(namaFile.c_str(), "w");
        fclose(buat);
        return;
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fp)) {
        string baris = buffer;

        // Hapus newline
        if (!baris.empty() && baris[baris.size() - 1] == '\n')
            baris.erase(baris.size() - 1);

        string n, s, h;
        pecahString(baris, n, s, h);

        daftarBarang[jumlahBarang].nama = n;
        daftarBarang[jumlahBarang].stok = stoi(s);
        daftarBarang[jumlahBarang].harga = stod(h);
        jumlahBarang++;
    }

    fclose(fp);
}

// ===========================
//          MAIN MENU
// ===========================
void menu() {
    while (true) {
        cout << "\n===== SISTEM STOK BARANG TOKO =====\n";
        cout << "1. Tambah Barang\n";
        cout << "2. Tampilkan Barang\n";
        cout << "3. Ubah Stok Barang\n";
        cout << "4. Hapus Barang\n";
        cout << "5. Simpan Data ke File\n";
        cout << "6. Cari Barang (Rekursif)\n";
        cout << "7. Keluar\n";
        cout << "Pilih: ";

        int pilih;
        cin >> pilih;
        cin.ignore();

        switch (pilih) {
        case 1:
            tambahBarang();
            break;
        case 2:
            tampilBarang();
            break;
        case 3:
            ubahStok();
            break;
        case 4:
            hapusBarang();
            break;
        case 5:
            simpanData();
            break;
        case 6: {
            string nama;
            cout << "Masukkan nama barang: ";
            getline(cin, nama);
            int idx = cariBarangRekursif(daftarBarang, 0, jumlahBarang, nama);
            if (idx == -1) cout << "Tidak ditemukan.\n";
            else {
                cout << "Ditemukan: " << daftarBarang[idx].nama
                     << " | Stok: " << daftarBarang[idx].stok
                     << " | Harga: " << daftarBarang[idx].harga << "\n";
            }
            break;
        }
        case 7:
            cout << "Keluar program...\n";
            return;
        default:
            cout << "Pilihan tidak valid!\n";
        }
    }
}

// ===========================
//      TAMBAH BARANG
// ===========================
void tambahBarang() {
    if (jumlahBarang >= 100) {
        cout << "Penyimpanan penuh!\n";
        return;
    }

    string nama;
    int stok;
    double harga;

    cout << "Masukkan nama barang: ";
    getline(cin, nama);

    int idx = cariBarangRekursif(daftarBarang, 0, jumlahBarang, nama);
    if (idx != -1) {
        cout << "Barang sudah ada! Gunakan menu ubah stok.\n";
        return;
    }

    cout << "Masukkan stok awal: ";
    cin >> stok;
    cout << "Masukkan harga: ";
    cin >> harga;
    cin.ignore();

    daftarBarang[jumlahBarang].nama = nama;
    daftarBarang[jumlahBarang].stok = stok;
    daftarBarang[jumlahBarang].harga = harga;

    jumlahBarang++;

    cout << "Barang berhasil ditambahkan!\n";
}


// ===========================
//     TAMPILKAN BARANG
// ===========================
void tampilBarang() {
    if (jumlahBarang == 0) {
        cout << "Tidak ada data barang.\n";
        return;
    }

    cout << "\n=== DAFTAR BARANG ===\n";
    for (int i = 0; i < jumlahBarang; i++) {
        cout << i + 1 << ". "
             << daftarBarang[i].nama
             << " | Stok: " << daftarBarang[i].stok
             << " | Harga: " << daftarBarang[i].harga << "\n";
    }
    cout << endl;
}

// ===========================
//      UBAH STOK BARANG
// ===========================
void ubahStok() {
    string nama;
    cout << "Masukkan nama barang yg ingin diubah stoknya: ";
    getline(cin, nama);

    int index = cariBarangRekursif(daftarBarang, 0, jumlahBarang, nama);

    if (index == -1) {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    Barang *p = &daftarBarang[index];

    int tambah;
    cout << "Tambah berapa stok? (boleh minus): ";
    cin >> tambah;
    cin.ignore();

    p->stok += tambah;

    if (p->stok < 0) p->stok = 0;

    cout << "Stok berhasil diubah!\n";
}


// ===========================
//        HAPUS BARANG
// ===========================
void hapusBarang() {
    string nama;
    cout << "Masukkan nama barang yang ingin dihapus: ";
    getline(cin, nama);

    int index = cariBarangRekursif(daftarBarang, 0, jumlahBarang, nama);

    if (index == -1) {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    for (int i = index; i < jumlahBarang - 1; i++) {
        daftarBarang[i] = daftarBarang[i + 1];
    }

    jumlahBarang--;

    cout << "Barang berhasil dihapus!\n";
}

// ===========================
//     SIMPAN DATA KE FILE
// ===========================
void simpanData() {
    FILE *fp = fopen(namaFile.c_str(), "w");

    if (!fp) {
        cout << "Gagal membuka file!\n";
        return;
    }

    for (int i = 0; i < jumlahBarang; i++) {
        fprintf(fp, "%s|%d|%.2f\n",
                daftarBarang[i].nama.c_str(),
                daftarBarang[i].stok,
                daftarBarang[i].harga);
    }

    fclose(fp);

    cout << "\nData berhasil disimpan ke file.\n";
}


// ===========================
//    CARI BARANG (REKURSIF)
// ===========================
int cariBarangRekursif(Barang arr[], int index, int n, const string &nama) {
    if (index >= n)
        return -1; // tidak ditemukan

    if (arr[index].nama == nama)
        return index;

    return cariBarangRekursif(arr, index + 1, n, nama);
}


