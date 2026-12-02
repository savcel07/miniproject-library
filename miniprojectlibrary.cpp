
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Struktur data buku
struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;
    string dipinjamOleh;
};

// Data awal perpustakaan
Buku daftarBuku[] = {
    {"01", "judul1", "pengarang1", "penerbit1", true, ""},
    {"02", "judul2", "pengarang2", "penerbit2", false, "007"},
    {"03", "judul3", "pengarang3", "penerbit3", false, "005"},
    {"04", "judul4", "pengarang4", "penerbit4", false, "007"}
};

const int JUMLAH_BUKU = 4;
const int MAKS_PINJAM = 2;

string idSiswa = "007";

// Mencari buku berdasarkan ID
int cariBuku(string id) {
    for (int i = 0; i < JUMLAH_BUKU; i++) {
        if (daftarBuku[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Menghitung jumlah buku yang dipinjam siswa
int jumlahPinjaman() {
    int jumlah = 0;

    for (int i = 0; i < JUMLAH_BUKU; i++) {
        if (daftarBuku[i].dipinjamOleh == idSiswa) {
            jumlah++;
        }
    }

    return jumlah;
}

// Menampilkan tabel seluruh buku

void tampilkanTabel() {

    cout << "\n";
    cout << "------------------------------------------------------------------\n";
    cout << "| "
         << left << setw(4) << "ID" << " | "
         << setw(10) << "JUDUL" << " | "
         << setw(14) << "PENGARANG" << " | "
         << setw(14) << "PENERBIT" << " | "
         << setw(9) << "TERSEDIA" << " \n";
    cout << "------------------------------------------------------------------\n";
    for (int i = 0; i < JUMLAH_BUKU; i++) {
        cout << "| "
             << left << setw(4) << daftarBuku[i].id << " | "
             << setw(10) << daftarBuku[i].judul << " | "
             << setw(14) << daftarBuku[i].pengarang << " | "
             << setw(14) << daftarBuku[i].penerbit << " | "
             << setw(9)
             << (daftarBuku[i].tersedia ? "1" : "0")
             << " \n";
    }
    cout << "------------------------------------------------------------------\n";
    cout << "Keterangan: 1 = Tersedia, 0 = Dipinjam\n";
}
// Menampilkan buku yang dipinjam siswa
void tampilkanPinjaman() {
    cout << "\nNomor siswa " << idSiswa
         << " sedang meminjam buku: ";
    if (jumlahPinjaman() == 0) {
        cout << "Belum ada buku yang dipinjam.\n";
        return;
    }
    bool pertama = true;
    for (int i = 0; i < JUMLAH_BUKU; i++) {
        if (daftarBuku[i].dipinjamOleh == idSiswa) {
            if (!pertama) {
                cout << ", ";
            }
            cout << daftarBuku[i].id;
            pertama = false;
        }
    }

    cout << endl;
}

// Proses peminjaman buku
void pinjamBuku() {

    // Memeriksa batas maksimal peminjaman
    if (jumlahPinjaman() >= MAKS_PINJAM) {
        cout << "\nAnda sudah meminjam 2 buku, "
             << "tidak bisa meminjam lagi.\n";
        return;
    }

    string id;

    cout << "\nTulis ID buku yang akan dipinjam:\n";
    cout << "Your input: ";
    cin >> id;

    int indeks = cariBuku(id);

    // Memeriksa apakah ID buku tersedia dalam daftar
    if (indeks == -1) {
        cout << "\nMohon maaf buku " << id
             << " tidak ada di dalam daftar.\n";
        return;
    }

    // Memeriksa status ketersediaan buku
    if (!daftarBuku[indeks].tersedia) {
        cout << "\nMohon maaf buku sedang dipinjam.\n";
        return;
    }

    // Mengubah status buku
    daftarBuku[indeks].tersedia = false;
    daftarBuku[indeks].dipinjamOleh = idSiswa;

    cout << "\nSiswa " << idSiswa
         << " telah berhasil meminjam buku "
         << id << endl;
}

// Proses pengembalian buku
void kembalikanBuku() {

    // Memeriksa apakah siswa memiliki pinjaman
    if (jumlahPinjaman() == 0) {
        cout << "\nAnda belum memiliki buku yang dipinjam.\n";
        return;
    }

    string id;

    cout << "\nTulis ID buku yang akan dikembalikan:\n";
    cout << "Your input: ";
    cin >> id;

    int indeks = cariBuku(id);

    // Memeriksa apakah ID buku terdaftar
    if (indeks == -1) {
        cout << "\nMohon maaf buku " << id
             << " tidak ada di dalam daftar.\n";
        return;
    }

    // Memastikan buku tersebut dipinjam oleh siswa ini
    if (daftarBuku[indeks].dipinjamOleh != idSiswa) {
        cout << "\nBuku " << id
             << " bukan merupakan pinjaman Anda.\n";
        return;
    }

    // Mengubah status buku menjadi tersedia
    daftarBuku[indeks].tersedia = true;
    daftarBuku[indeks].dipinjamOleh = "";

    cout << "\nSiswa " << idSiswa
         << " telah berhasil mengembalikan buku "
         << id << endl;
}

// Menampilkan pilihan menu
void tampilkanMenu() {
    cout << "\nPilihan menu:\n";
    cout << "1. Lihat tabel ('T')\n";
    cout << "2. Lihat pinjaman saya ('S')\n";
    cout << "3. Pinjam buku ('P')\n";
    cout << "4. Kembalikan buku ('K')\n";
    cout << "5. Keluar ('L')\n";
    cout << "Your input: ";
}

// utama 
int main() {
    char pilihan;
    cout << "Selamat datang di perpustakaan sekolah❗️\n";

    do {
        tampilkanMenu();
        cin >> pilihan;

        // Mengubah input menjadi huruf kapital
        pilihan = toupper(pilihan);

        switch (pilihan) {

            case 'T':
                tampilkanTabel();
                break;

            case 'S':
                tampilkanPinjaman();
                break;

            case 'P':
                pinjamBuku();
                break;

            case 'K':
                kembalikanBuku();
                break;

            case 'L':
                cout << "\nProgram ditutup.\n";
                cout << "Terima kasih telah menggunakan "
                     << "sistem perpustakaan!\n";
                break;

            default:
                cout << "\nInput tidak ada di pilihan menu.\n";
                break;
        }

    } while (pilihan != 'L');

    return 0;
}
