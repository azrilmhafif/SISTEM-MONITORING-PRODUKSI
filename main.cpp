#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <algorithm>
#include <cctype>
using namespace std;

const int JUMLAH_AWAL = 7;
const int MAX_PRODUK = JUMLAH_AWAL;
const int MAX_CATATAN = 500;

struct Produk {
    string kode, nama;
    int target;
    double hpp, harga;
    bool aktif;
};

struct Catatan {
    int id, hari, hasil, cacat;
    string kode;
    double jam;
};

struct Ringkasan {
    int hasil = 0, cacat = 0, hari = 0;
    double jam = 0.0;
};

Produk produk[MAX_PRODUK];
Catatan catatan[MAX_CATATAN];
int nProduk = 0, nCatatan = 0, idBerikutnya = 1;

string hurufBesar(string s) {
    for (char &c : s) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    return s;
}

string potong(const string &s, size_t lebar) {
    if (s.size() <= lebar) return s;
    return lebar <= 2 ? s.substr(0, lebar) : s.substr(0, lebar - 2) + "..";
}

string rupiah(double n, bool plus = false) {
    ostringstream out;
    if (n < 0) out << "-Rp" << fixed << setprecision(0) << (-n);
    else if (plus && n > 0) out << "+Rp" << fixed << setprecision(0) << n;
    else out << "Rp" << fixed << setprecision(0) << n;
    return out.str();
}

string desimal(double n, int koma = 1) {
    ostringstream out;
    out << fixed << setprecision(koma) << n;
    return out.str();
}

void garisTabel(const int lebar[], int kolom) {
    cout << "+";
    for (int i = 0; i < kolom; i++) cout << string(lebar[i] + 2, '-') << "+";
    cout << "\n";
}

void judulBagian(const string &judul, int lebarTotal) {
    int spasi = max(0, (lebarTotal - static_cast<int>(judul.size())) / 2);
    cout << "\n" << string(lebarTotal, '=') << "\n"
         << string(spasi, ' ') << judul << "\n"
         << string(lebarTotal, '=') << "\n";
}

int mintaBulat(const string &pesan, int minVal = 0) {
    int x;
    while (true) {
        cout << pesan;
        if (cin >> x && x >= minVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Masukkan angka bulat minimal " << minVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double mintaDesimal(const string &pesan, double minVal = 0.0) {
    double x;
    while (true) {
        cout << pesan;
        if (cin >> x && x >= minVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Masukkan angka minimal " << minVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string mintaTeks(const string &pesan) {
    string s;
    do {
        cout << pesan;
        getline(cin, s);
        if (s.empty()) cout << "Teks tidak boleh kosong.\n";
    } while (s.empty());
    return s;
}

int mintaCacat(int hasil) {
    int cacat = mintaBulat("Jumlah cacat (meter): ", 0);
    while (cacat > hasil) {
        cacat = mintaBulat("Cacat tidak boleh lebih dari hasil (" + to_string(hasil) + "), ulangi: ", 0);
    }
    return cacat;
}

void isiDataAwal() {
    Produk awal[JUMLAH_AWAL] = {
        {"BTK01", "Batik Tulis Mega Mendung",   20, 145000, 210000, true},
        {"BTK02", "Batik Parang Rusak Klasik",  18, 160000, 225000, true},
        {"BTK03", "Batik Kawung Sekar Jagad",   22, 130000, 185000, true},
        {"BTK04", "Batik Truntum Solo",         15, 155000, 215000, true},
        {"BTK05", "Batik Pekalongan Jlamprang", 25, 110000, 155000, true},
        {"BTK06", "Batik Lasem Naga Merah",     14, 175000, 240000, true},
        {"BTK07", "Batik Madura Sekar Jagad",   16, 150000, 195000, true}
    };
    nProduk = JUMLAH_AWAL;
    for (int i = 0; i < nProduk; i++) produk[i] = awal[i];

    Catatan awalCatatan[5] = {
        {1, 1, 22, 0, "BTK01", 8.0}, {2, 2, 20, 1, "BTK01", 8.0},
        {3, 1, 15, 1, "BTK02", 8.0}, {4, 2, 14, 1, "BTK02", 7.5}, {5, 3, 16, 0, "BTK02", 8.0}
    };
    nCatatan = 5;
    idBerikutnya = 6;
    for (int i = 0; i < nCatatan; i++) catatan[i] = awalCatatan[i];
}

int cariProduk(const string &kode) {
    string k = hurufBesar(kode);
    for (int i = 0; i < nProduk; i++) {
        if (produk[i].aktif && hurufBesar(produk[i].kode) == k) return i;
    }
    return -1;
}

int cariCatatan(const string &kode, int hari) {
    string k = hurufBesar(kode);
    for (int i = 0; i < nCatatan; i++) {
        if (hurufBesar(catatan[i].kode) == k && catatan[i].hari == hari) return i;
    }
    return -1;
}

Ringkasan hitungRingkasan(const string &kode) {
    Ringkasan r;
    for (int i = 0; i < nCatatan; i++) {
        if (catatan[i].kode == kode) {
            r.hasil += catatan[i].hasil;
            r.cacat += catatan[i].cacat;
            r.jam += catatan[i].jam;
            r.hari++;
        }
    }
    return r;
}

double rasioCacat(int hasil, int cacat) { return hasil <= 0 ? 0.0 : (100.0 * cacat) / hasil; }
string hitungGrade(int hasil, int cacat) {
    if (hasil <= 0) return "C";
    double r = rasioCacat(hasil, cacat);
    return r <= 2.0 ? "A" : (r <= 5.0 ? "B" : "C");
}
double persenTarget(int hasil, int target) { return target <= 0 ? 0.0 : (100.0 * hasil) / target; }
string statusTarget(int hasil, int target) {
    if (target <= 0) return "Di bawah target";
    double p = persenTarget(hasil, target);
    return p >= 100.0 ? "Tercapai" : (p >= 80.0 ? "Hampir" : "Di bawah target");
}
double nilaiBersih(int hasil, int cacat, double harga) { return (hasil - cacat) * harga; }
double produktivitas(int hasil, int cacat, double jam) { return jam <= 0.0 ? 0.0 : (hasil - cacat) / jam; }
string ketUntungRugi(int hasil, double labaRugi) {
    if (hasil == 0) return "Belum ada data";
    if (labaRugi > 0) return "Untung (" + rupiah(labaRugi, true) + ")";
    if (labaRugi < 0) return "Rugi (" + rupiah(labaRugi, true) + ")";
    return "Impas (Rp0)";
}

bool simpanKeFile(bool tampilInfo = true) {
    ofstream fp("produk.txt"), fc("catatan.txt");
    if (!fp || !fc) {
        if (tampilInfo) cout << "Gagal membuka file.\n";
        return false;
    }
    fp << nProduk << "\n";
    for (int i = 0; i < nProduk; i++) {
        fp << produk[i].kode << "\n" << produk[i].nama << "\n"
           << produk[i].target << " " << produk[i].hpp << " " << produk[i].harga << " " << produk[i].aktif << "\n";
    }
    fc << nCatatan << " " << idBerikutnya << "\n";
    for (int i = 0; i < nCatatan; i++) {
        fc << catatan[i].id << " " << catatan[i].kode << "\n"
           << catatan[i].hari << " " << catatan[i].hasil << " " << catatan[i].cacat << " " << catatan[i].jam << "\n";
    }
    if (tampilInfo) cout << "Data tersimpan ke produk.txt dan catatan.txt.\n";
    return true;
}

bool bacaDariFile(bool tampilInfo = true) {
    ifstream fp("produk.txt"), fc("catatan.txt");
    if (!fp || !fc) {
        if (tampilInfo) cout << "File data belum ada.\n";
        return false;
    }
    int jp = 0;
    if (!(fp >> jp) || jp < 0 || jp > MAX_PRODUK) return false;
    fp.ignore(numeric_limits<streamsize>::max(), '\n');

    Produk tp[MAX_PRODUK];
    int aktifInt = 1;
    for (int i = 0; i < jp; i++) {
        if (!getline(fp, tp[i].kode) || !getline(fp, tp[i].nama) ||
            !(fp >> tp[i].target >> tp[i].hpp >> tp[i].harga >> aktifInt)) return false;
        tp[i].aktif = (aktifInt == 1);
        fp.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int jc = 0, idNext = 1;
    if (!(fc >> jc >> idNext) || jc < 0 || jc > MAX_CATATAN) return false;
    fc.ignore(numeric_limits<streamsize>::max(), '\n');

    Catatan tc[MAX_CATATAN];
    for (int i = 0; i < jc; i++) {
        if (!(fc >> tc[i].id)) return false;
        fc.ignore(1, ' ');
        if (!getline(fc, tc[i].kode) ||
            !(fc >> tc[i].hari >> tc[i].hasil >> tc[i].cacat >> tc[i].jam)) return false;
        fc.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    nProduk = jp;
    idBerikutnya = idNext;
    nCatatan = jc;
    for (int i = 0; i < nProduk; i++) produk[i] = tp[i];
    for (int i = 0; i < nCatatan; i++) catatan[i] = tc[i];
    if (tampilInfo) cout << "Data berhasil dibaca (" << nProduk << " produk, " << nCatatan << " catatan).\n";
    return true;
}

void tampilProduk() {
    judulBagian("DATA KAIN BATIK AKTIF", 87);
    const int lebar[] = {7, 28, 8, 15, 15};
    garisTabel(lebar, 5);
    cout << "| " << left << setw(lebar[0]) << "Kode"
         << " | " << left << setw(lebar[1]) << "Nama Kain Batik"
         << " | " << right << setw(lebar[2]) << "Target"
         << " | " << right << setw(lebar[3]) << "HPP/Meter"
         << " | " << right << setw(lebar[4]) << "Harga/Meter" << " |\n";
    garisTabel(lebar, 5);

    int ada = 0;
    for (int i = 0; i < nProduk; i++) if (produk[i].aktif) {
        ada++;
        cout << "| " << left << setw(lebar[0]) << potong(produk[i].kode, lebar[0])
             << " | " << left << setw(lebar[1]) << potong(produk[i].nama, lebar[1])
             << " | " << right << setw(lebar[2]) << produk[i].target
             << " | " << right << setw(lebar[3]) << rupiah(produk[i].hpp)
             << " | " << right << setw(lebar[4]) << rupiah(produk[i].harga) << " |\n";
    }
    if (!ada) cout << "| " << left << setw(83) << "Belum ada produk aktif." << " |\n";
    garisTabel(lebar, 5);
}

void menuProduk() {
    int pilih;
    do {
        tampilProduk();
        cout << "\n--- DATA PRODUK ---\n"
             << "1. Ubah target, HPP & harga per meter\n"
             << "2. Hapus produk\n"
             << "0. Kembali\n";
        pilih = mintaBulat("Pilihan: ");
        if (pilih == 1 || pilih == 2) {
            int idx = cariProduk(mintaTeks("Kode produk: "));
            if (idx < 0) { cout << "Produk aktif tidak ditemukan.\n"; continue; }
            if (pilih == 1) {
                cout << "Mengubah: " << produk[idx].nama << "\n";
                produk[idx].target = mintaBulat("Target harian baru (m): ", 1);
                produk[idx].hpp = mintaDesimal("HPP per meter baru: ", 0);
                produk[idx].harga = mintaDesimal("Harga per meter baru: ", 0);
                simpanKeFile(false);
            } else if (mintaBulat("Hapus produk " + produk[idx].kode + "? (1=Ya, 0=Tidak): ") == 1) {
                produk[idx].aktif = false;
                simpanKeFile(false);
            }
        }
    } while (pilih != 0);
}

void tampilCatatan() {
    judulBagian("RIWAYAT CATATAN PRODUKSI", 83);
    const int lebar[] = {5, 8, 6, 10, 8, 8, 10, 7};
    garisTabel(lebar, 8);
    cout << "| " << right << setw(lebar[0]) << "ID"
         << " | " << left << setw(lebar[1]) << "Kode"
         << " | " << right << setw(lebar[2]) << "Hari"
         << " | " << right << setw(lebar[3]) << "Hasil (m)"
         << " | " << right << setw(lebar[4]) << "Cacat"
         << " | " << right << setw(lebar[5]) << "Jam"
         << " | " << right << setw(lebar[6]) << "Rasio Cct"
         << " | " << left << setw(lebar[7]) << "Grade" << " |\n";
    garisTabel(lebar, 8);

    for (int i = 0; i < nCatatan; i++) {
        cout << "| " << right << setw(lebar[0]) << catatan[i].id
             << " | " << left << setw(lebar[1]) << catatan[i].kode
             << " | " << right << setw(lebar[2]) << catatan[i].hari
             << " | " << right << setw(lebar[3]) << catatan[i].hasil
             << " | " << right << setw(lebar[4]) << catatan[i].cacat
             << " | " << right << setw(lebar[5]) << desimal(catatan[i].jam)
             << " | " << right << setw(lebar[6]) << (desimal(rasioCacat(catatan[i].hasil, catatan[i].cacat)) + "%")
             << " | " << left << setw(lebar[7]) << hitungGrade(catatan[i].hasil, catatan[i].cacat) << " |\n";
    }
    if (nCatatan == 0) cout << "| " << left << setw(79) << "Belum ada catatan produksi." << " |\n";
    garisTabel(lebar, 8);
}

void menuCatatan() {
    int pilih;
    do {
        cout << "\n--- CATATAN PRODUKSI ---\n"
             << "1. Tambah catatan\n"
             << "2. Tampilkan catatan\n"
             << "3. Ubah catatan\n"
             << "4. Hapus catatan\n"
             << "0. Kembali\n";
        pilih = mintaBulat("Pilihan: ");
        if (pilih == 1) {
            int jumlah = mintaBulat("Jumlah catatan: ", 1);
            for (int k = 0; k < jumlah && nCatatan < MAX_CATATAN; k++) {
                string kode = hurufBesar(mintaTeks("Kode produk: "));
                if (cariProduk(kode) < 0) { cout << "Produk tidak aktif atau tidak ada.\n"; continue; }
                int hari = mintaBulat("Hari ke-: ", 1);
                if (cariCatatan(kode, hari) >= 0) { cout << "Catatan hari ini sudah ada.\n"; continue; }
                int hasil = mintaBulat("Hasil (m): ", 0), cacat = mintaCacat(hasil);
                double jam = mintaDesimal("Jam kerja: ", 0.1);
                catatan[nCatatan++] = {idBerikutnya++, hari, hasil, cacat, kode, jam};
                simpanKeFile(false);
            }
        } else if (pilih == 2) {
            tampilCatatan();
        } else if (pilih == 3 || pilih == 4) {
            int idx = cariCatatan(mintaTeks("Kode produk: "), mintaBulat("Hari catatan: ", 1));
            if (idx < 0) { cout << "Catatan tidak ditemukan.\n"; continue; }
            if (pilih == 3) {
                catatan[idx].hasil = mintaBulat("Hasil baru (m): ", 0);
                catatan[idx].cacat = mintaCacat(catatan[idx].hasil);
                catatan[idx].jam = mintaDesimal("Jam kerja baru: ", 0.1);
            } else {
                for (int j = idx; j < nCatatan - 1; j++) catatan[j] = catatan[j + 1];
                nCatatan--;
            }
            simpanKeFile(false);
        }
    } while (pilih != 0);
}

bool kurang3HariBerturut(const string &kode, int target) {
    Catatan d[MAX_CATATAN];
    int b = 0;
    for (int i = 0; i < nCatatan; i++) if (catatan[i].kode == kode) d[b++] = catatan[i];
    for (int i = 0; i < b - 1; i++)
        for (int j = 0; j < b - 1 - i; j++)
            if (d[j].hari > d[j + 1].hari) swap(d[j], d[j + 1]);

    int berturut = 0;
    for (int i = 0; i < b; i++) {
        if (d[i].hasil < target) {
            berturut = (i > 0 && d[i].hari == d[i - 1].hari + 1) ? berturut + 1 : 1;
            if (berturut >= 3) return true;
        } else berturut = 0;
    }
    return false;
}

void menuCariFilter() {
    int pilih;
    do {
        cout << "\n--- CARI & FILTER ---\n"
             << "1. Cari kode atau nama\n"
             << "2. Filter Grade (A/B/C)\n"
             << "3. Filter di bawah target 3 hari berturut-turut\n"
             << "0. Kembali\n";
        pilih = mintaBulat("Pilihan: ");
        if (pilih == 1) {
            string cari = hurufBesar(mintaTeks("Kata kunci kode/nama: "));
            for (int i = 0; i < nProduk; i++) {
                if (!produk[i].aktif) continue;
                if (hurufBesar(produk[i].kode).find(cari) != string::npos ||
                    hurufBesar(produk[i].nama).find(cari) != string::npos) {
                    cout << "- " << produk[i].kode << " | " << produk[i].nama
                         << " | Target: " << produk[i].target << " m | Harga: " << rupiah(produk[i].harga) << "\n";
                }
            }
        } else if (pilih == 2) {
            string g = hurufBesar(mintaTeks("Grade (A/B/C): "));
            for (int i = 0; i < nCatatan; i++) if (hitungGrade(catatan[i].hasil, catatan[i].cacat) == g) {
                cout << "ID " << catatan[i].id << " | " << catatan[i].kode << " | Hari " << catatan[i].hari
                     << " | Hasil " << catatan[i].hasil << " m | Rasio " << desimal(rasioCacat(catatan[i].hasil, catatan[i].cacat)) << "%\n";
            }
        } else if (pilih == 3) {
            for (int i = 0; i < nProduk; i++) if (produk[i].aktif && kurang3HariBerturut(produk[i].kode, produk[i].target)) {
                cout << "[PERINGATAN] " << produk[i].kode << " - " << produk[i].nama << " (< " << produk[i].target << " m/hari)\n";
            }
        }
    } while (pilih != 0);
}

void analisisSeluruhProduk() {
    judulBagian("ANALISIS SELURUH PRODUK (BAGIAN 1: TARGET, NILAI & UNTUNG/RUGI)", 148);
    const int l1[] = {7, 23, 13, 9, 15, 13, 14, 23};
    garisTabel(l1, 8);
    cout << "| " << left << setw(l1[0]) << "Kode"
         << " | " << left << setw(l1[1]) << "Nama Batik"
         << " | " << right << setw(l1[2]) << "Hasil/Target"
         << " | " << right << setw(l1[3]) << "%Target"
         << " | " << left << setw(l1[4]) << "Status Target"
         << " | " << right << setw(l1[5]) << "Bersih/Cacat"
         << " | " << right << setw(l1[6]) << "Nilai Bersih"
         << " | " << left << setw(l1[7]) << "Untung / Rugi" << " |\n";
    garisTabel(l1, 8);

    for (int i = 0; i < nProduk; i++) if (produk[i].aktif) {
        Ringkasan r = hitungRingkasan(produk[i].kode);
        int targetTotal = r.hari * produk[i].target;
        double nb = nilaiBersih(r.hasil, r.cacat, produk[i].harga);
        double laba = nb - (r.hasil * produk[i].hpp);
        string ht = to_string(r.hasil) + "/" + to_string(targetTotal) + "m";
        string bc = to_string(r.hasil - r.cacat) + "/" + to_string(r.cacat) + "m";

        cout << "| " << left << setw(l1[0]) << produk[i].kode
             << " | " << left << setw(l1[1]) << potong(produk[i].nama, l1[1])
             << " | " << right << setw(l1[2]) << ht
             << " | " << right << setw(l1[3]) << (desimal(persenTarget(r.hasil, targetTotal)) + "%")
             << " | " << left << setw(l1[4]) << (r.hari ? statusTarget(r.hasil, targetTotal) : "Belum ada")
             << " | " << right << setw(l1[5]) << bc
             << " | " << right << setw(l1[6]) << rupiah(nb)
             << " | " << left << setw(l1[7]) << potong(ketUntungRugi(r.hasil, laba), l1[7]) << " |\n";
    }
    garisTabel(l1, 8);

    judulBagian("ANALISIS SELURUH PRODUK (BAGIAN 2: PRODUKTIVITAS & GRADE)", 68);
    const int l2[] = {7, 24, 21, 7};
    garisTabel(l2, 4);
    cout << "| " << left << setw(l2[0]) << "Kode"
         << " | " << left << setw(l2[1]) << "Nama Batik"
         << " | " << right << setw(l2[2]) << "Produktivitas"
         << " | " << left << setw(l2[3]) << "Grade" << " |\n";
    garisTabel(l2, 4);

    for (int i = 0; i < nProduk; i++) if (produk[i].aktif) {
        Ringkasan r = hitungRingkasan(produk[i].kode);
        string prodStr = desimal(produktivitas(r.hasil, r.cacat, r.jam), 2) + " m/j (" + desimal(r.jam) + "j)";
        cout << "| " << left << setw(l2[0]) << produk[i].kode
             << " | " << left << setw(l2[1]) << potong(produk[i].nama, l2[1])
             << " | " << right << setw(l2[2]) << prodStr
             << " | " << left << setw(l2[3]) << hitungGrade(r.hasil, r.cacat) << " |\n";
    }
    garisTabel(l2, 4);
}

void tampilPeringkat() {
    struct Item { string kode, nama, ket; int bersih; double nb; };
    Item d[MAX_PRODUK];
    int b = 0;
    for (int i = 0; i < nProduk; i++) if (produk[i].aktif) {
        Ringkasan r = hitungRingkasan(produk[i].kode);
        string ket = kurang3HariBerturut(produk[i].kode, produk[i].target) ? "Peringatan: < Target 3H berturut" : "-";
        d[b++] = {produk[i].kode, produk[i].nama, ket, r.hasil - r.cacat, nilaiBersih(r.hasil, r.cacat, produk[i].harga)};
    }
    for (int i = 0; i < b - 1; i++)
        for (int j = 0; j < b - 1 - i; j++)
            if (d[j].bersih < d[j + 1].bersih || (d[j].bersih == d[j + 1].bersih && d[j].nb < d[j + 1].nb))
                swap(d[j], d[j + 1]);

    judulBagian("PERINGKAT PRODUK (HASIL BERSIH)", 106);
    const int lebar[] = {5, 7, 26, 11, 16, 31};
    garisTabel(lebar, 6);
    cout << "| " << right << setw(lebar[0]) << "Rank"
         << " | " << left << setw(lebar[1]) << "Kode"
         << " | " << left << setw(lebar[2]) << "Nama Batik"
         << " | " << right << setw(lebar[3]) << "Bersih"
         << " | " << right << setw(lebar[4]) << "Nilai Bersih"
         << " | " << left << setw(lebar[5]) << "Keterangan" << " |\n";
    garisTabel(lebar, 6);

    for (int i = 0; i < b; i++) {
        cout << "| " << right << setw(lebar[0]) << (i + 1)
             << " | " << left << setw(lebar[1]) << d[i].kode
             << " | " << left << setw(lebar[2]) << potong(d[i].nama, lebar[2])
             << " | " << right << setw(lebar[3]) << d[i].bersih
             << " | " << right << setw(lebar[4]) << rupiah(d[i].nb)
             << " | " << left << setw(lebar[5]) << d[i].ket << " |\n";
    }
    garisTabel(lebar, 6);
}

void menuFile() {
    int pilih;
    do {
        cout << "\n--- FILE DATA ---\n"
             << "1. Simpan data\n"
             << "2. Baca ulang data\n"
             << "3. Reset ke data awal\n"
             << "0. Kembali\n";
        pilih = mintaBulat("Pilihan: ");
        if (pilih == 1) simpanKeFile(true);
        else if (pilih == 2) bacaDariFile(true);
        else if (pilih == 3 && mintaBulat("Reset ke data awal? (1=Ya, 0=Tidak): ") == 1) {
            isiDataAwal();
            simpanKeFile(true);
        }
    } while (pilih != 0);
}

int main() {
    if (!bacaDariFile(false)) {
        isiDataAwal();
        simpanKeFile(false);
    }

    int menu;
    do {
        cout << "\n=== PROTRACK - KAIN BATIK NUSANTARA ===\n"
             << "1. Data produk\n"
             << "2. Catatan produksi\n"
             << "3. Cari & filter\n"
             << "4. Analisis produksi\n"
             << "5. Peringkat produksi\n"
             << "6. Simpan / baca file\n"
             << "0. Keluar\n";
        menu = mintaBulat("Pilih menu: ");

        switch (menu) {
            case 1: menuProduk(); break;
            case 2: menuCatatan(); break;
            case 3: menuCariFilter(); break;
            case 4: analisisSeluruhProduk(); break;
            case 5: tampilPeringkat(); break;
            case 6: menuFile(); break;
            case 0: simpanKeFile(true); cout << "Terima kasih.\n"; break;
            default: cout << "Pilihan menu tidak valid.\n";
        }
    } while (menu != 0);

    return 0;
}
