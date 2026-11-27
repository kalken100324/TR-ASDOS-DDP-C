//  BAGIAN KALEB
// Isi: menu (ATM) dengan alur menu seperti ATM BCA
// Alur:
//   1. Menu awal  : Buka Rekening / Masukkan Kartu / Lihat Nasabah / Tutup Rekening / Keluar
//   2. Masukkan Kartu -> isi nama + PIN 6 digit (salah 3 kali = kartu diblokir)
//   3. Menu BCA   : Penarikan Tunai / Informasi Saldo / Transfer / Transaksi Lainnya
//   4. Setelah transaksi ditanya: "Ingin memilih transaksi lainnya?"
#include "cutie.h" // panggil header bersama

#define MAKS_NASABAH 100    // jumlah nasabah paling banyak
#define BATAS_SALAH 3       // salah PIN 3 kali -> kartu diblokir
#define LIMIT_TARIK 2500000 // batas tarik tunai sekali transaksi
#define KELIPATAN 50000     // jumlah tarik harus kelipatan angka ini

// struct = "paket data". Satu paket Nasabah berisi semua data milik satu orang
struct Nasabah
{
    char nama[50]; // nama pemilik rekening
    char pin[7];   // PIN 6 digit (+1 tempat untuk tanda akhir teks)
    int saldo;     // saldo rekening
    int salahPin;  // berapa kali salah PIN
    int blokir;    // 1 = kartu diblokir, 0 = kartu aktif
    time_t waktu;  // waktu transaksi terakhir
};

static struct Nasabah data[MAKS_NASABAH]; // daftar semua nasabah (seperti tabel)
static int jumlah = 0;                    // jumlah nasabah yang sudah terdaftar

// ------------------------------------------------------------
// FUNGSI BANTU
// ------------------------------------------------------------

// bacaPin : membaca PIN tepat 6 digit angka, tampil bintang (*)
static void bacaPin(char *pin)
{
    int n = 0;  // n = jumlah digit yang sudah diketik
    int tombol; // menyimpan kode tombol yang ditekan
    while (1)   // ulangi sampai PIN lengkap dan Enter ditekan
    {
        tombol = getch();           // baca satu tombol tanpa menampilkannya
        if (tombol == 13 && n == 6) // 13 = Enter, dan digit sudah 6
            break;                  // PIN selesai
        if (tombol == 8 && n > 0)   // 8 = Backspace dan masih ada digit
        {
            n--;             // kurangi jumlah digit
            printf("\b \b"); // hapus satu bintang di layar
        }
        else if (tombol >= '0' && tombol <= '9' && n < 6) // tombol angka dan belum 6 digit
        {
            pin[n] = (char)tombol; // simpan digit
            n++;                   // tambah jumlah digit
            printf("*");           // tampilkan bintang
        }
    } // akhir while
    pin[n] = '\0'; // akhiri teks PIN
    printf("\n");  // pindah baris
} // akhir fungsi bacaPin

// cariNasabah : mencari nasabah berdasarkan nama; return nomor urutnya, atau -1 jika tidak ada
static int cariNasabah(const char *nama)
{
    int i;                                   // penghitung perulangan
    for (i = 0; i < jumlah; i++)             // cek satu per satu nasabah
        if (strcmp(data[i].nama, nama) == 0) // kalau namanya sama
            return i;                        // kembalikan nomor urutnya
    return -1;                               // tidak ditemukan
} // akhir fungsi cariNasabah

// gagal : menampilkan pesan gagal, menunggu Enter, lalu return 0
static int gagal(const char *pesan)
{
    printf("\n\t\t\t\t%s\n", pesan);                  // tampilkan pesan kesalahan
    printf("\n\t\t\t\tTekan ENTER untuk kembali..."); // petunjuk
    waitForEnter();                                   // tunggu pengguna menekan Enter
    return 0;                                         // 0 artinya transaksi tidak berhasil
} // akhir fungsi gagal

// tanyaLagi : seperti ATM BCA, tanya apakah mau transaksi lainnya; return 1 = ya, 0 = tidak
static int tanyaLagi(void)
{
    int pilih; // jawaban pengguna
    while (1)  // ulangi sampai jawaban 1 atau 2
    {
        puts("\n\t\t\t\tTRANSAKSI ANDA TELAH SELESAI");                // info transaksi selesai
        puts("\t\t\t\tAPAKAH ANDA INGIN MEMILIH TRANSAKSI LAINNYA ?"); // pertanyaan
        puts("\t\t\t\t1. YA");                                         // pilihan ya
        puts("\t\t\t\t2. TIDAK");                                      // pilihan tidak
        printf("\t\t\t\tPilih : ");                                    // minta jawaban
        if (!readInt(&pilih))                                          // kalau bukan angka
            pilih = -1;                                                // anggap tidak valid
        if (pilih == 1)                                                // jawab 1 (YA)
            return 1;                                                  // lanjut transaksi lain
        if (pilih == 2)                                                // jawab 2 (TIDAK)
            return 0;                                                  // selesai
        puts("\t\t\t\tPilihan tidak valid!");                          // pesan kesalahan
    } // akhir while
} // akhir fungsi tanyaLagi

// ------------------------------------------------------------
// TRANSAKSI NASABAH (i = nomor urut nasabah yang sedang login)
// ------------------------------------------------------------

// prosesTarik : memproses penarikan; return 1 jika berhasil, 0 jika gagal
static int prosesTarik(int i, int jumlahTarik)
{
    if (jumlahTarik <= 0 || jumlahTarik % KELIPATAN != 0)                    // harus positif dan kelipatan 50.000
        return gagal("JUMLAH HARUS KELIPATAN Rp 50.000");                    // tampilkan pesan gagal
    if (jumlahTarik > LIMIT_TARIK)                                           // melebihi batas tarik
        return gagal("JUMLAH MELEBIHI LIMIT PENARIKAN (MAKS Rp 2.500.000)"); // pesan gagal
    if (data[i].saldo < jumlahTarik)                                         // saldo kurang
        return gagal("SALDO ANDA TIDAK CUKUP");                              // pesan gagal

    data[i].saldo = data[i].saldo - jumlahTarik;                    // kurangi saldo
    data[i].waktu = time(NULL);                                     // catat waktu transaksi
    puts("\n\t\t\t\tPENARIKAN TUNAI BERHASIL");                     // pesan berhasil
    printf("\t\t\t\tJumlah penarikan : Rp %d\n", jumlahTarik);      // jumlah yang ditarik
    printf("\t\t\t\tSisa saldo       : Rp %d\n", data[i].saldo);    // saldo sekarang
    printf("\t\t\t\tWaktu transaksi  : %s", ctime(&data[i].waktu)); // waktu transaksi
    return 1;                                                       // 1 artinya transaksi berhasil
} // akhir fungsi prosesTarik

// penarikanTunai : menu PENARIKAN TUNAI
static int penarikanTunai(int i)
{
    int pilih;                                                   // pilihan nominal
    int jumlahTarik;                                             // jumlah untuk "Jumlah Lainnya"
    int nominal[5] = {100000, 300000, 500000, 1000000, 1500000}; // nominal pilihan cepat

    system("cls");                                   // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== PENARIKAN TUNAI ==="); // judul
    puts("\t\t\t\tSILAKAN PILIH JUMLAH PENARIKAN");  // petunjuk
    puts("\t\t\t\t1. Rp 100.000");                   // pilihan 1
    puts("\t\t\t\t2. Rp 300.000");                   // pilihan 2
    puts("\t\t\t\t3. Rp 500.000");                   // pilihan 3
    puts("\t\t\t\t4. Rp 1.000.000");                 // pilihan 4
    puts("\t\t\t\t5. Rp 1.500.000");                 // pilihan 5
    puts("\t\t\t\t6. JUMLAH LAINNYA");               // pilihan 6
    puts("\t\t\t\t7. BATAL");                        // pilihan 7
    printf("\n\t\t\t\tPilih : ");                    // minta pilihan

    if (!readInt(&pilih)) // kalau bukan angka
        pilih = -1;       // anggap tidak valid

    if (pilih >= 1 && pilih <= 5)                  // memilih nominal cepat
        return prosesTarik(i, nominal[pilih - 1]); // proses sesuai nominal (urutan array mulai 0)
    if (pilih == 6)                                // memilih jumlah lainnya
    {
        printf("\n\t\t\t\tMasukkan jumlah (kelipatan Rp 50.000): "); // minta jumlah
        if (!readInt(&jumlahTarik))                                  // kalau bukan angka
            jumlahTarik = 0;                                         // anggap 0 (akan ditolak)
        return prosesTarik(i, jumlahTarik);                          // proses penarikan
    }
    if (pilih == 7)                       // memilih batal
        return 0;                         // kembali tanpa transaksi
    return gagal("Pilihan tidak valid!"); // pilihan lain tidak valid
} // akhir fungsi penarikanTunai

// informasiSaldo : menampilkan saldo
static int informasiSaldo(int i)
{
    system("cls");                                                 // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== INFORMASI SALDO ===");               // judul
    printf("\t\t\t\tNama nasabah    : %s\n", data[i].nama);        // nama pemilik
    printf("\t\t\t\tSALDO ANDA      : Rp %d\n", data[i].saldo);    // saldo
    printf("\t\t\t\tTerakhir update : %s", ctime(&data[i].waktu)); // waktu terakhir
    return 1;                                                      // 1 artinya selesai
} // akhir fungsi informasiSaldo

// transfer : mengirim uang ke nasabah lain
static int transfer(int i)
{
    char tujuan[50]; // nama penerima
    int t;           // nomor urut penerima
    int jumlahKirim; // jumlah yang dikirim

    system("cls");                                             // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== TRANSFER (TRF KE REK BCA) ==="); // judul
    printf("\t\t\t\tNama rekening tujuan : ");                 // minta nama penerima
    readLine(tujuan, 50);                                      // baca nama penerima

    t = cariNasabah(tujuan);                                      // cari penerima di daftar
    if (t < 0)                                                    // tidak ketemu
        return gagal("REKENING TUJUAN TIDAK DITEMUKAN");          // pesan gagal
    if (t == i)                                                   // penerima = diri sendiri
        return gagal("TIDAK DAPAT TRANSFER KE REKENING SENDIRI"); // pesan gagal

    printf("\t\t\t\tJumlah transfer      : ");       // minta jumlah
    if (!readInt(&jumlahKirim) || jumlahKirim <= 0)  // bukan angka atau tidak positif
        return gagal("JUMLAH TRANSFER TIDAK VALID"); // pesan gagal
    if (data[i].saldo < jumlahKirim)                 // saldo kurang
        return gagal("SALDO ANDA TIDAK CUKUP");      // pesan gagal

    data[i].saldo = data[i].saldo - jumlahKirim;                // saldo pengirim berkurang
    data[t].saldo = data[t].saldo + jumlahKirim;                // saldo penerima bertambah
    data[i].waktu = time(NULL);                                 // catat waktu untuk pengirim
    data[t].waktu = data[i].waktu;                              // waktu yang sama untuk penerima
    puts("\n\t\t\t\tTRANSFER BERHASIL");                        // pesan berhasil
    printf("\t\t\t\tKe rekening     : %s\n", data[t].nama);     // nama penerima
    printf("\t\t\t\tJumlah transfer : Rp %d\n", jumlahKirim);   // jumlah dikirim
    printf("\t\t\t\tSisa saldo      : Rp %d\n", data[i].saldo); // sisa saldo
    return 1;                                                   // 1 artinya berhasil
} // akhir fungsi transfer

// transaksiLainnya : menu TRANSAKSI LAINNYA (berisi Setor Tunai)
static int transaksiLainnya(int i)
{
    int pilih;   // pilihan menu
    int setoran; // jumlah setoran

    system("cls");                                     // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== TRANSAKSI LAINNYA ==="); // judul
    puts("\t\t\t\t1. SETOR TUNAI");                    // pilihan 1
    puts("\t\t\t\t2. KEMBALI KE MENU UTAMA");          // pilihan 2
    printf("\n\t\t\t\tPilih : ");                      // minta pilihan

    if (!readInt(&pilih)) // kalau bukan angka
        pilih = -1;       // anggap tidak valid

    if (pilih == 1) // memilih setor tunai
    {
        printf("\n\t\t\t\tMasukkan jumlah setoran : ");            // minta jumlah
        if (!readInt(&setoran) || setoran <= 0)                    // bukan angka atau tidak positif
            return gagal("JUMLAH SETORAN TIDAK VALID");            // pesan gagal
        data[i].saldo = data[i].saldo + setoran;                   // tambah saldo
        data[i].waktu = time(NULL);                                // catat waktu
        puts("\n\t\t\t\tSETOR TUNAI BERHASIL");                    // pesan berhasil
        printf("\t\t\t\tSaldo sekarang : Rp %d\n", data[i].saldo); // saldo baru
        return 1;                                                  // 1 artinya berhasil
    } // akhir if setor
    if (pilih == 2)                       // memilih kembali
        return 0;                         // kembali tanpa transaksi
    return gagal("Pilihan tidak valid!"); // pilihan lain tidak valid
} // akhir fungsi transaksiLainnya

// menuNasabah : menu utama setelah PIN benar (tampilan mirip ATM BCA)
static void menuNasabah(int i)
{
    int pilih;   // pilihan menu
    int selesai; // 1 jika ada transaksi yang selesai

    while (1) // menu terus muncul sampai nasabah selesai
    {
        system("color e0");                                   // warna layar: latar cream (kuning muda), huruf hitam
        system("cls");                                        // bersihkan layar
        puts("\n\n\n\n\t\t\t\t=== ATM BCA ===");              // judul
        printf("\t\t\t\tSelamat datang, %s\n", data[i].nama); // sapaan
        puts("\t\t\t\tSILAKAN PILIH TRANSAKSI ANDA\n");       // petunjuk
        puts("\t\t\t\t1. PENARIKAN TUNAI");                   // menu 1
        puts("\t\t\t\t2. INFORMASI SALDO");                   // menu 2
        puts("\t\t\t\t3. TRANSFER");                          // menu 3
        puts("\t\t\t\t4. TRANSAKSI LAINNYA");                 // menu 4
        puts("\t\t\t\t5. SELESAI (KELUARKAN KARTU)");         // menu 5
        printf("\n\t\t\t\tPilih : ");                         // minta pilihan

        if (!readInt(&pilih)) // kalau bukan angka
            pilih = -1;       // anggap tidak valid

        selesai = 0;                       // awalnya belum ada transaksi selesai
        if (pilih == 1)                    // penarikan tunai
            selesai = penarikanTunai(i);   // jalankan penarikan
        else if (pilih == 2)               // informasi saldo
            selesai = informasiSaldo(i);   // tampilkan saldo
        else if (pilih == 3)               // transfer
            selesai = transfer(i);         // jalankan transfer
        else if (pilih == 4)               // transaksi lainnya
            selesai = transaksiLainnya(i); // jalankan menu lainnya
        else if (pilih == 5)               // selesai
        {
            system("cls");                                    // bersihkan layar
            puts("\n\n\n\n\t\t\t\tSILAKAN AMBIL KARTU ANDA"); // pesan
            puts("\t\t\t\tTERIMA KASIH");                     // pesan
            printf("\n\t\t\t\tTekan ENTER untuk lanjut...");  // petunjuk
            waitForEnter();                                   // tunggu Enter
            return;                                           // kembali ke menu awal ATM
        } // akhir else if 5
        else                               // pilihan lain
            gagal("Pilihan tidak valid!"); // pesan kesalahan

        if (selesai == 1 && tanyaLagi() == 0) // ada transaksi selesai dan nasabah tidak mau lagi
        {
            system("cls");                                    // bersihkan layar
            puts("\n\n\n\n\t\t\t\tSILAKAN AMBIL KARTU ANDA"); // pesan
            puts("\t\t\t\tTERIMA KASIH");                     // pesan
            printf("\n\t\t\t\tTekan ENTER untuk lanjut...");  // petunjuk
            waitForEnter();                                   // tunggu Enter
            return;                                           // kembali ke menu awal ATM
        } // akhir if
    } // akhir while
} // akhir fungsi menuNasabah

// ------------------------------------------------------------
// MENU AWAL ATM
// ------------------------------------------------------------

// bukaRekening : mendaftarkan nasabah baru
static void bukaRekening(void)
{
    struct Nasabah baru; // data sementara untuk nasabah baru

    system("color e0");                                 // warna layar: latar cream (kuning muda), huruf hitam
    system("cls");                                      // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== BUKA REKENING BARU ==="); // judul

    if (jumlah >= MAKS_NASABAH) // data sudah penuh
    {
        gagal("Data nasabah penuh!"); // pesan gagal
        return;                       // kembali ke menu awal
    } // akhir if penuh

    printf("\t\t\t\tMasukkan nama nasabah    : "); // minta nama
    readLine(baru.nama, 50);                       // baca nama

    if (cariNasabah(baru.nama) >= 0) // nama sudah dipakai
    {
        gagal("Nama nasabah sudah terdaftar!"); // pesan gagal
        return;                                 // kembali ke menu awal
    } // akhir if nama sama

    printf("\t\t\t\tBuat PIN (6 digit angka) : "); // minta PIN
    bacaPin(baru.pin);                             // baca PIN (tampil bintang)

    do // minta saldo awal sampai valid
    {
        printf("\t\t\t\tMasukkan saldo awal      : "); // minta saldo
    } while (!readInt(&baru.saldo) || baru.saldo < 0); // ulangi jika bukan angka atau negatif

    baru.salahPin = 0;       // belum pernah salah PIN
    baru.blokir = 0;         // kartu aktif
    baru.waktu = time(NULL); // catat waktu pembuatan rekening
    data[jumlah] = baru;     // simpan ke daftar nasabah
    jumlah++;                // jumlah nasabah bertambah satu

    printf("\n\t\t\t\tRekening atas nama '%s' berhasil dibuat!\n", baru.nama); // pesan berhasil
    printf("\n\t\t\t\tTekan ENTER untuk kembali ke menu...");                  // petunjuk
    waitForEnter();                                                            // tunggu Enter
} // akhir fungsi bukaRekening

// lihatSemua : menampilkan semua nasabah (untuk admin)
static void lihatSemua(void)
{
    int i; // penghitung perulangan

    system("color 3f");
    system("cls");                                  // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== DAFTAR NASABAH ==="); // judul

    if (jumlah == 0)                        // belum ada nasabah
        puts("\t\t\t\tBelum ada nasabah."); // pesan kosong
    else                                    // kalau sudah ada nasabah
    {
        puts("\t\t\t________________________________________________________"); // garis tabel
        puts("\t\t\t| No | Nama Nasabah         | Saldo          | Status  |"); // judul kolom
        puts("\t\t\t````````````````````````````````````````````````````````"); // garis tabel
        for (i = 0; i < jumlah; i++)                                            // cetak satu baris per nasabah
            printf("\t\t\t| %-2d | %-20s | Rp%-12d | %-7s |\n",                 // format satu baris tabel
                   i + 1, data[i].nama, data[i].saldo,                          // nomor, nama, saldo
                   data[i].blokir ? "BLOKIR" : "AKTIF");                        // status kartu
        puts("\t\t\t________________________________________________________"); // garis tabel
    } // akhir else

    printf("\n\t\t\t\tTekan ENTER untuk kembali ke menu..."); // petunjuk
    waitForEnter();                                           // tunggu Enter
} // akhir fungsi lihatSemua

// masukkanKartu : login nasabah dengan nama dan PIN
static void masukkanKartu(void)
{
    char nama[50]; // nama yang diketik
    char pin[7];   // PIN yang diketik
    int i;         // nomor urut nasabah

    system("color e0");                              // warna layar: latar cream (kuning muda), huruf hitam
    system("cls");                                   // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== ATM BCA ===");         // judul
    puts("\t\t\t\tSILAKAN MASUKKAN KARTU ATM ANDA"); // petunjuk
    printf("\t\t\t\tNama pemilik kartu   : ");       // minta nama
    readLine(nama, 50);                              // baca nama

    i = cariNasabah(nama);             // cari nasabah
    if (i >= 0 && data[i].blokir == 1) // nasabah ada tetapi kartunya diblokir
    {
        gagal("KARTU ANDA DIBLOKIR, SILAKAN HUBUNGI BANK"); // pesan gagal
        return;                                             // kembali ke menu awal
    } // akhir if blokir

    printf("\t\t\t\tMasukkan 6 digit PIN : "); // minta PIN
    bacaPin(pin);                              // baca PIN (tampil bintang)

    if (i >= 0 && strcmp(data[i].pin, pin) == 0) // nasabah ada dan PIN cocok
    {
        data[i].salahPin = 0; // reset hitungan salah PIN
        menuNasabah(i);       // masuk ke menu ATM BCA
        return;               // setelah selesai, kembali
    } // akhir if PIN benar

    if (i >= 0) // nasabah ada tetapi PIN salah
    {
        data[i].salahPin++;                  // tambah hitungan salah PIN
        if (data[i].salahPin >= BATAS_SALAH) // sudah salah 3 kali
        {
            data[i].blokir = 1;                             // blokir kartu
            gagal("PIN SALAH 3 KALI, KARTU ANDA DIBLOKIR"); // pesan gagal
        } // akhir if blokir
        else // belum 3 kali
        {
            printf("\n\t\t\t\tPIN SALAH, KESEMPATAN TERSISA : %d\n", BATAS_SALAH - data[i].salahPin); // sisa kesempatan
            printf("\n\t\t\t\tTekan ENTER untuk kembali...");                                         // petunjuk
            waitForEnter();                                                                           // tunggu Enter
        } // akhir else
    } // akhir if PIN salah
    else                               // nama tidak terdaftar
        gagal("Nama atau PIN salah!"); // pesan gagal
} // akhir fungsi masukkanKartu

// tutupRekening : menghapus rekening nasabah
static void tutupRekening(void)
{
    char nama[50]; // nama yang diketik
    char pin[7];   // PIN yang diketik
    int i, j;      // penghitung perulangan

    system("color 4f");                             // warna layar: latar merah, huruf putih
    system("cls");                                  // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== TUTUP REKENING ==="); // judul
    printf("\t\t\t\tMasukkan nama        : ");      // minta nama
    readLine(nama, 50);                             // baca nama
    printf("\t\t\t\tMasukkan 6 digit PIN : ");      // minta PIN
    bacaPin(pin);                                   // baca PIN (tampil bintang)

    i = cariNasabah(nama);                                             // cari nasabah
    if (i < 0 || data[i].blokir == 1 || strcmp(data[i].pin, pin) != 0) // tidak ada / diblokir / PIN salah
    {
        gagal("Nama atau PIN salah, atau kartu diblokir! Rekening tidak ditutup."); // pesan gagal
        return;                                                                     // kembali ke menu awal
    } // akhir if gagal

    for (j = i; j < jumlah - 1; j++) // geser data di belakangnya satu tempat ke depan
        data[j] = data[j + 1];       // timpa data nasabah yang dihapus
    jumlah--;                        // jumlah nasabah berkurang satu

    printf("\n\t\t\t\tRekening '%s' berhasil ditutup!\n", nama); // pesan berhasil
    printf("\n\t\t\t\tTekan ENTER untuk kembali...");            // petunjuk
    waitForEnter();                                              // tunggu Enter
} // akhir fungsi tutupRekening

// ------------------------------------------------------------
// MENU 9 : ATM (fungsi yang dipanggil dari menu utama)
// ------------------------------------------------------------
void nasabah(void)
{
    int pilih; // pilihan menu

    while (1) // menu terus muncul sampai memilih Keluar
    {
        system("cls");      // bersihkan layar
        system("color e0"); // warna layar: latar cream (kuning muda), huruf hitam
        puts("\n\n\n\n\n\n\n\n\n");
        puts("\t\t\t\t\t|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|"); // garis atas kotak menu
        puts("\t\t\t\t\t|                        ATM BCA                      |"); // judul menu
        puts("\t\t\t\t\t|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|"); // garis pemisah
        puts("\t\t\t\t\t|               1. BUKA REKENING BARU                 |"); // menu 1
        puts("\t\t\t\t\t|               2. MASUKAN KARTU ATM                  |"); // menu 2
        puts("\t\t\t\t\t|               3. LIHAT NASABAH                      |"); // menu 3
        puts("\t\t\t\t\t|               4. TUTUP REKENING                     |"); // menu 4
        puts("\t\t\t\t\t|               5. EXIT                               |"); // menu 5
        puts("\t\t\t\t\t|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|"); // garis bawah kotak menu
        printf("\n\t\t\t\t\tPilih menu: ");                                        // minta pilihan

        if (!readInt(&pilih)) // kalau bukan angka
            pilih = -1;       // anggap tidak valid

        if (pilih == 1)      // buka rekening
            bukaRekening();  // jalankan
        else if (pilih == 2) // masukkan kartu
            masukkanKartu(); // jalankan
        else if (pilih == 3) // lihat nasabah
            lihatSemua();    // jalankan
        else if (pilih == 4) // tutup rekening
            tutupRekening(); // jalankan
        else if (pilih == 5) // keluar
        {
            system("cls");                                               // bersihkan layar
            puts("\n\n\n\n\t\t\t\tTerima kasih telah menggunakan ATM!"); // ucapan terima kasih
            return;                                                      // kembali ke menu utama program
        } // akhir else if 5
        else                               // pilihan lain
            gagal("Pilihan tidak valid!"); // pesan kesalahan
    } // akhir while
} // akhir fungsi nasabah