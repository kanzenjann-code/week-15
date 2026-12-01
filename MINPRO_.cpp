//SATRIA KANZEN JANNATUKA 26/579562/SV/28230
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

const int MAKS_PINJAM = 2; // batas pinjaman per siswa

// struct = "paket" data untuk satu buku
struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia; // true = available, false = dipinjam
};

// struct untuk siswa, pinjaman disimpan sebagai daftar id buku
struct Siswa {
    string nomor;
    vector<string> pinjaman; // vector = array yang ukurannya bisa berubah
};

// Mencari buku berdasarkan id.
// Mengembalikan pointer ke buku, atau nullptr kalau tidak ketemu.
Buku* cariBuku(vector<Buku>& daftar, const string& id) {
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id == id) {
            return &daftar[i]; // & = alamat buku di dalam vector
        }
    }
    return nullptr;
}

void tampilkanMenu() {
    cout << "\nPilihan menu:\n";
    cout << "1. Lihat tabel ('T')\n";
    cout << "2. Lihat pinjaman saya ('S')\n";
    cout << "3. Pinjam buku ('P')\n";
    cout << "4. Kembalikan buku ('K')\n";
    cout << "5. Keluar ('L')\n";
    cout << "Your input: ";
}

// const & = hanya dibaca, tidak disalin (lebih hemat)
// Mengembalikan yang terbesar antara a dan b
size_t terbesar(size_t a, size_t b) {
    return (a > b) ? a : b;
}

void tampilkanTabel(const vector<Buku>& daftar) {
    // Lebar awal setiap kolom = panjang judul kolomnya
    size_t wId = 2;         // "ID"
    size_t wJudul = 5;      // "JUDUL"
    size_t wPengarang = 9;  // "PENGARANG"
    size_t wPenerbit = 8;   // "PENERBIT"
    size_t wTersedia = 8;   // "TERSEDIA"

    // Cari teks terpanjang di tiap kolom, lalu lebar kolom mengikutinya
    for (size_t i = 0; i < daftar.size(); i++) {
        wId = terbesar(wId, daftar[i].id.size());
        wJudul = terbesar(wJudul, daftar[i].judul.size());
        wPengarang = terbesar(wPengarang, daftar[i].pengarang.size());
        wPenerbit = terbesar(wPenerbit, daftar[i].penerbit.size());
    }

    // left + setw(n) = rata kiri dengan lebar n karakter (butuh <iomanip>)
    cout << left;
    cout << setw(wId) << "ID" << " | "
         << setw(wJudul) << "JUDUL" << " | "
         << setw(wPengarang) << "PENGARANG" << " | "
         << setw(wPenerbit) << "PENERBIT" << " | "
         << "TERSEDIA" << "\n";

    // Panjang garis = total lebar kolom + 4 pemisah " | " (3 karakter)
    size_t panjangGaris = wId + wJudul + wPengarang + wPenerbit + wTersedia + 4 * 3;
    cout << string(panjangGaris, '-') << "\n";

    for (size_t i = 0; i < daftar.size(); i++) {
        cout << setw(wId) << daftar[i].id << " | "
             << setw(wJudul) << daftar[i].judul << " | "
             << setw(wPengarang) << daftar[i].pengarang << " | "
             << setw(wPenerbit) << daftar[i].penerbit << " | "
             << daftar[i].tersedia << "\n"; // true tampil 1, false tampil 0
    }
}

void lihatPinjaman(const Siswa& s) {
    if (s.pinjaman.empty()) {
        cout << "Nomor siswa " << s.nomor << " tidak sedang meminjam buku\n";
        return;
    }
    cout << "Nomor siswa " << s.nomor << " sedang meminjam buku ";
    for (size_t i = 0; i < s.pinjaman.size(); i++) {
        if (i > 0) cout << ", ";
        cout << s.pinjaman[i];
    }
    cout << "\n";
}

// Parameter pakai & (reference) supaya perubahan ikut tersimpan di main
void pinjamBuku(vector<Buku>& daftar, Siswa& s) {
    // 1. cek kuota dulu
    if ((int)s.pinjaman.size() >= MAKS_PINJAM) {
        cout << "Anda sudah meminjam " << MAKS_PINJAM
             << " buku, tidak bisa meminjam lagi\n";
        return;
    }

    // 2. tanya id buku
    string id;
    cout << "Tulis ID buku yang akan dipinjam:\n";
    cout << "Your input: ";
    cin >> id;

    // 3. cek buku ada / tidak, tersedia / tidak
    Buku* b = cariBuku(daftar, id);
    if (b == nullptr) {
        cout << "Mohon maaf buku " << id << " tidak ada di dalam daftar\n";
    } else if (!b->tersedia) { // -> dipakai untuk mengakses isi lewat pointer
        cout << "Mohon maaf buku sedang dipinjam.\n";
    } else {
        // 4. berhasil: ubah status buku dan catat di siswa
        b->tersedia = false;
        s.pinjaman.push_back(id);
        cout << "Siswa " << s.nomor << " telah berhasil meminjam buku " << id << "\n";
    }
}

void kembalikanBuku(vector<Buku>& daftar, Siswa& s) {
    string id;
    cout << "Tulis ID buku yang akan dikembalikan:\n";
    cout << "Your input: ";
    cin >> id;

    // cari id tersebut di daftar pinjaman siswa
    int posisi = -1;
    for (size_t i = 0; i < s.pinjaman.size(); i++) {
        if (s.pinjaman[i] == id) {
            posisi = (int)i;
        }
    }

    Buku* b = cariBuku(daftar, id);
    if (posisi == -1 || b == nullptr) {
        cout << "Mohon maaf, Anda tidak sedang meminjam buku " << id << "\n";
    } else {
        s.pinjaman.erase(s.pinjaman.begin() + posisi); // hapus dari pinjaman siswa
        b->tersedia = true;                            // buku available lagi
        cout << "Siswa " << s.nomor << " telah berhasil mengembalikan buku " << id << "\n";
    }
}

int main() {
    // Data awal sesuai skenario: buku 02 & 04 dipinjam siswa 007, buku 03 dipinjam orang lain
    vector<Buku> daftar = {
        {"01", "Kosmos", "Carl Sagan", "KPG", true},
        {"02", "A Brief History of Time", "Stephen Hawking", "Gramedia Pustaka Utama", false},
        {"03", "Pale Blue Dot", "Carl Sagan", "KPG", false},
        {"04", "Astrofisika untuk Orang Sibuk", "Neil deGrasse Tyson", "Gramedia Pustaka Utama", false}
    };
    Siswa siswa;
    siswa.nomor = "007";
    siswa.pinjaman = {"02", "04"};

    cout << "Selamat datang di perpustakaan sekolah!\n";

    bool jalan = true;
    while (jalan) {
        tampilkanMenu();
        string input;
        cin >> input;

        // input valid hanya 1 huruf; toupper supaya 't' dan 'T' sama saja
        char pilihan = ' ';
        if (input.size() == 1) {
            pilihan = toupper(input[0]);
        }

        switch (pilihan) {
            case 'T': tampilkanTabel(daftar); break;
            case 'S': lihatPinjaman(siswa); break;
            case 'P': pinjamBuku(daftar, siswa); break;
            case 'K': kembalikanBuku(daftar, siswa); break;
            case 'L':
                cout << "Program ditutup\n\nTerima kasih\n";
                jalan = false;
                break;
            default:
                cout << "Input tidak ada di pilihan menu\n";
        }
    }
    return 0;
}