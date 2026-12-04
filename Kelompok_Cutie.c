// ============================================================
// cutie_catatan.c  -  PROGRAM CUTIE + CATATAN BELAJAR
// Isi program sama dengan cutie.c, hanya ditambah catatan
// di setiap bagian supaya mudah dipahami saat presentasi.
// Cara compile: gcc cutie_catatan.c -o program.exe
// Login program: username = cutie , password = 000
// ============================================================

// ---------- #include = memanggil "kotak peralatan" siap pakai ----------
#include <conio.h>   // getch()  : baca satu tombol tanpa perlu Enter
#include <ctype.h>   // tolower(): ubah huruf besar jadi huruf kecil
#include <stdio.h>   // printf, puts, fgets, putchar : tampil & baca teks
#include <stdlib.h>  // system, rand, srand, exit : perintah sistem & acak
#include <string.h>  // strlen, strcmp, strcspn, memmove : olah teks
#include <time.h>    // time, ctime : ambil & tampilkan waktu
#include <windows.h> // Sleep, warna konsol, pindah kursor (khusus Windows)

// ---------- #define = memberi nama pada angka tetap ----------
// Kalau mau ubah angka, cukup ubah di sini, tidak perlu cari satu-satu.
#define LEBAR_LAYAR 113 // lebar layar konsol, dipakai untuk menengahkan tulisan
#define X_MENU 43       // kolom awal pilihan menu Batu Gunting Kertas
#define X_INPUT 45      // kolom awal tulisan input Rumah Pola
#define X_PILIHAN 51    // kolom awal blok "U: Ulang / X: Exit / Pilihan"

// Kode warna konsol Windows: angka pertama = warna latar, angka kedua = warna huruf
#define LATAR_MERAH 0x40 // latar merah, huruf hitam
#define LATAR_PUTIH 0xF0 // latar putih terang, huruf hitam
#define WARNA_MENU 0xB0  // latar biru muda (aqua), huruf hitam

// Aturan ATM
#define MAKS_NASABAH 100    // jumlah nasabah paling banyak yang bisa disimpan
#define BATAS_SALAH 3       // salah PIN 3 kali -> kartu diblokir
#define LIMIT_TARIK 2500000 // batas tarik tunai sekali transaksi
#define KELIPATAN 50000     // jumlah tarik harus kelipatan angka ini

// Jaga-jaga: kalau kompiler belum mengenal nama ini, kita definisikan sendiri
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004 // kode untuk mengaktifkan warna ANSI
#endif

// ---------- struct = "paket data" ----------
// Satu paket Nasabah berisi semua data milik satu orang.
struct Nasabah
{
    char nama[50]; // nama pemilik rekening
    char pin[7];   // PIN 6 digit (+1 tempat untuk tanda akhir teks '\0')
    int saldo;     // jumlah uang di rekening
    int salahPin;  // berapa kali salah memasukkan PIN
    int blokir;    // 1 = kartu diblokir, 0 = kartu aktif
    time_t waktu;  // waktu transaksi terakhir
};

static struct Nasabah data[MAKS_NASABAH]; // "tabel" tempat menyimpan semua nasabah
static int jumlahNasabah = 0;             // sudah berapa nasabah yang terdaftar

// ---------- PROTOTYPE = daftar nama fungsi ----------
// Memberi tahu kompiler bahwa fungsi-fungsi ini ada (ditulis lengkap di bawah),
// jadi boleh dipanggil lebih dulu walaupun tulisannya ada di bagian bawah file.
void go(int x, int y);                 // pindahkan kursor ke kolom x, baris y
int readInt(int *hasil);               // baca angka; 1 = valid, 0 = tidak valid
void readLine(char *teks, int ukuran); // baca satu baris teks (tidak boleh kosong)
void waitForEnter(void);               // tunggu pengguna menekan Enter
void animasi(void);                    // tampilan "Loading..."
void daftar(void);                     // layar login
void opsi(void);                       // menu utama
void rumah(void);                      // menu Rumah Pola
void suit(void);                       // menu Batu Gunting Kertas
void bendera(void);                    // menu Bendera
void creator(void);                    // menu Author
void keluar(void);                     // menu Exit
void nasabah(void);                    // menu ATM

// ############################################################
// BAGIAN ZAHRA : FUNGSI BANTU (dipakai oleh semua anggota)
// ############################################################

// go : memindahkan kursor ke kolom x dan baris y
// Dengan ini tulisan bisa ditaruh di posisi mana saja di layar.
void go(int x, int y)
{
    COORD posisi;                                                      // COORD = tipe data posisi milik Windows
    posisi.X = (SHORT)x;                                               // isi nomor kolom
    posisi.Y = (SHORT)y;                                               // isi nomor baris
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posisi); // pindahkan kursor ke posisi itu
}

// readInt : membaca angka dari keyboard dengan aman
// Mengembalikan 1 kalau yang diketik angka, 0 kalau bukan angka.
int readInt(int *hasil)
{
    char teks[100];                               // tempat menyimpan satu baris yang diketik
    if (fgets(teks, sizeof(teks), stdin) == NULL) // baca satu baris (NULL = gagal baca)
        return 0;                                 // gagal baca -> dianggap tidak valid
    if (sscanf(teks, "%d", hasil) == 1)           // coba ambil angka dari teks tadi
        return 1;                                 // berhasil -> valid
    return 0;                                     // bukan angka -> tidak valid
}

// readLine : membaca satu baris teks, dan mengulang kalau kosong
void readLine(char *teks, int ukuran)
{
    while (1) // ulangi terus sampai teks ada isinya
    {
        if (fgets(teks, ukuran, stdin) == NULL) // baca satu baris dari keyboard
        {
            teks[0] = '\0'; // kalau gagal, kosongkan teks
            return;         // keluar dari fungsi
        }
        teks[strcspn(teks, "\r\n")] = '\0'; // buang tanda Enter di ujung teks
        // buang spasi/tab di depan teks: geser seluruh teks ke kiri
        memmove(teks, teks + strspn(teks, " \t"), strlen(teks + strspn(teks, " \t")) + 1);
        if (strlen(teks) > 0) // kalau teks tidak kosong
            return;           // selesai, keluar dari fungsi
    }
}

// waitForEnter : menunggu pengguna menekan Enter
void waitForEnter(void)
{
    getchar(); // baca satu karakter (yaitu Enter)
}

// animasi : menampilkan tulisan Loading dengan titik-titik
void animasi(void)
{
    int i;                                                     // penghitung perulangan
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\tLoading"); // turun beberapa baris, lalu tulis Loading
    for (i = 0; i < 3; i++)                                    // ulangi 3 kali
    {
        Sleep(500);   // tunggu setengah detik (500 milidetik)
        putchar('.'); // cetak satu titik
    }
    putchar('\n'); // pindah ke baris baru
}

// aktifkanWarnaAnsi : supaya kode warna seperti "\033[1;32m" benar-benar jadi warna
static void aktifkanWarnaAnsi(void)
{
    HANDLE layar = GetStdHandle(STD_OUTPUT_HANDLE);                       // "pegangan" ke layar konsol
    DWORD mode = 0;                                                       // menyimpan pengaturan konsol saat ini
    if (layar != INVALID_HANDLE_VALUE && GetConsoleMode(layar, &mode))    // kalau konsol bisa dibaca
        SetConsoleMode(layar, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING); // nyalakan fitur warna
}

// bacaPassword : membaca password, yang tampil di layar hanya bintang (*)
static void bacaPassword(char *pw)
{
    int n = 0;  // n = jumlah huruf yang sudah diketik
    int tombol; // menyimpan kode tombol yang ditekan
    while (1)   // ulangi sampai Enter ditekan
    {
        tombol = getch();                 // baca satu tombol tanpa menampilkannya
        if (tombol == 0 || tombol == 224) // tombol khusus (panah, F1, dll)
        {
            getch();  // buang kode lanjutannya
            continue; // kembali membaca tombol berikutnya
        }
        if (tombol == 13)         // 13 = kode tombol Enter
            break;                // selesai membaca password
        if (tombol == 8 && n > 0) // 8 = Backspace, dan masih ada huruf
        {
            n--;             // kurangi jumlah huruf
            printf("\b \b"); // hapus satu bintang di layar
        }
        else if (tombol >= 32 && tombol <= 126 && n < 14) // huruf biasa dan belum penuh
        {
            pw[n] = (char)tombol; // simpan huruf ke dalam password
            n++;                  // tambah jumlah huruf
            printf("*");          // tampilkan bintang
        }
    }
    pw[n] = '\0'; // akhiri teks password dengan tanda akhir teks
}

// gambarKotak : menggambar bingkai (kotak) di layar secara beranimasi
// x,y = pojok kiri atas | lebar,tinggi = ukuran bagian dalam kotak
static void gambarKotak(int x, int y, int lebar, int tinggi)
{
    int i;                      // penghitung perulangan
    go(x, y);                   // ke pojok kiri atas
    putchar(0xC9);              // cetak pojok kiri atas
    for (i = 0; i < lebar; i++) // garis atas sepanjang lebar
    {
        putchar(0xCD); // cetak garis datar
        Sleep(5);      // jeda kecil supaya terlihat animasi
    }
    putchar(0xBB);                // cetak pojok kanan atas
    for (i = 1; i <= tinggi; i++) // sisi kiri dan kanan sebanyak tinggi
    {
        go(x, y + i);             // ke sisi kiri baris ke-i
        putchar(0xBA);            // cetak garis tegak kiri
        go(x + lebar + 1, y + i); // ke sisi kanan baris ke-i
        putchar(0xBA);            // cetak garis tegak kanan
        Sleep(30);                // jeda supaya terlihat animasi
    }
    go(x, y + tinggi + 1);      // ke pojok kiri bawah
    putchar(0xC8);              // cetak pojok kiri bawah
    for (i = 0; i < lebar; i++) // garis bawah sepanjang lebar
    {
        putchar(0xCD); // cetak garis datar
        Sleep(5);      // jeda kecil
    }
    putchar(0xBC); // cetak pojok kanan bawah
}

// tengah : mencetak teks tepat di tengah layar pada baris y
// Rumus: kolom awal = (lebar layar - panjang teks) / 2
static void tengah(const char *teks, int y)
{
    int x = (LEBAR_LAYAR - (int)strlen(teks)) / 2; // hitung kolom awal agar teks ada di tengah
    if (x < 0)                                     // kalau teks lebih panjang dari layar
        x = 0;                                     // mulai dari kolom paling kiri
    go(x, y);                                      // pindahkan kursor ke posisi itu
    printf("%s", teks);                            // cetak teksnya
}

// ############################################################
// BAGIAN YERLAND : RUMAH POLA dan BATU GUNTING KERTAS
// ############################################################

// cetak : mencetak karakter 'bahan' sebanyak 'banyak' kali dengan warna tertentu
static void cetak(const char *warna, char bahan, int banyak)
{
    int i;                       // penghitung perulangan
    for (i = 0; i < banyak; i++) // ulangi sebanyak banyak
    {
        printf("%s", warna); // pasang warna (kode warna ANSI)
        putchar(bahan);      // cetak satu karakter bahan
        Sleep(15);           // jeda supaya gambar muncul bertahap
    }
}

// ------------------------------------------------------------
// MENU 5 : RUMAH POLA
// ------------------------------------------------------------
void rumah(void)
{
    int tinggi;       // tinggi rumah (angka dari pengguna)
    int i;            // penghitung perulangan
    int x;            // kolom awal gambar (supaya di tengah)
    int y;            // baris yang sedang digambar
    int lebarGambar;  // lebar seluruh gambar (rumah + cerobong)
    char bahan;       // karakter bahan rumah (misal * atau #)
    char teks[64];    // tempat menyimpan ketikan bahan
    char pilih = 'u'; // pilihan U (ulang) atau X (keluar)

    do // ulangi seluruh gambar selama pilih = 'u'
    {
        system("color cf");                                            // warna layar: latar merah muda, huruf putih
        system("cls");                                                 // bersihkan layar
        tengah("||                 RUMAH POLA                 ||", 3); // judul di tengah
        tengah("+==============================================+", 4); // garis di tengah

        do // minta tinggi sampai angkanya benar
        {
            go(X_INPUT, 6);                                     // ke baris input tinggi
            printf("                                        "); // hapus tulisan lama
            go(X_INPUT, 6);                                     // kembali ke awal baris
            printf("Tentukan Tinggi     : ");                   // tulis pertanyaan
        } while (!readInt(&tinggi) || tinggi <= 0); // ulangi jika bukan angka atau tidak positif

        go(X_INPUT, 7);                   // ke baris input bahan
        printf("Masukan Bahan Rumah : "); // tulis pertanyaan bahan
        readLine(teks, 64);               // baca bahan (tidak boleh kosong)
        bahan = teks[0];                  // ambil karakter pertama sebagai bahan

        // hitung posisi supaya seluruh gambar berada di tengah layar
        lebarGambar = 5 * tinggi;            // lebar rumah = 5 x tinggi
        if (10 + tinggi > lebarGambar)       // cerobong berjarak 10 kolom dari kiri rumah
            lebarGambar = 10 + tinggi;       // pakai lebar yang paling besar
        x = (LEBAR_LAYAR - lebarGambar) / 2; // kolom awal gambar agar di tengah
        if (x < 0)                           // kalau gambar lebih lebar dari layar
            x = 0;                           // mulai dari kolom paling kiri
        y = 9;                               // gambar dimulai dari baris 9

        // --- CEROBONG: persegi kecil tinggi x tinggi (abu-abu) ---
        for (i = 1; i <= tinggi; i++) // sebanyak tinggi baris
        {
            go(x + 10, y);                      // pindah ke posisi cerobong
            cetak("\033[1;30m", bahan, tinggi); // cetak bahan sebanyak tinggi
            y++;                                // turun satu baris
        }

        // --- ATAP: segitiga hijau + blok biru muda ---
        for (i = 1; i <= tinggi; i++) // sebanyak tinggi baris
        {
            go(x + tinggi - i, y);                  // geser ke kanan supaya segitiga rata tengah
            cetak("\033[1;32m", bahan, 2 * i - 1);  // segitiga: 1, 3, 5, ... bahan (hijau)
            cetak("\033[1;36m", bahan, 3 * tinggi); // blok di sebelahnya (biru muda)
            y++;                                    // turun satu baris
        }

        // --- BADAN RUMAH: blok kuning + blok putih ---
        for (i = 0; i < tinggi; i++) // sebanyak tinggi baris
        {
            go(x, y);                               // pindah ke awal badan rumah
            cetak("\033[1;33m", bahan, 2 * tinggi); // bagian kuning
            cetak("\033[1;37m", bahan, 3 * tinggi); // bagian putih
            y++;                                    // turun satu baris
        }

        y++;                  // beri satu baris kosong di bawah gambar
        printf("\033[1;37m"); // kembalikan warna huruf jadi putih
        go(X_PILIHAN, y);     // ke posisi pilihan ulang
        printf("U: Ulang");   // pilihan ulang
        go(X_PILIHAN, y + 1); // ke posisi pilihan keluar
        printf("X: Exit");    // pilihan keluar

        while (1) // minta pilihan sampai valid
        {
            go(X_PILIHAN, y + 2);                                                                        // ke posisi pertanyaan pilihan
            printf("Pilihan: ");                                                                         // tulis pertanyaan
            pilih = (char)tolower(getch());                                                              // baca tombol, ubah ke huruf kecil
            if (pilih == 'u' || pilih == 'x')                                                            // kalau U atau X
                break;                                                                                   // pilihan valid, keluar dari while
            tengah("Pilihan tidak valid. Tekan U untuk mengulang atau X untuk kembali ke menu.", y + 4); // pesan salah di tengah
        }
    } while (pilih == 'u'); // kalau U, gambar lagi dari awal

    system("cls"); // bersihkan layar sebelum kembali ke menu
}

// ------------------------------------------------------------
// MENU 2 : BATU GUNTING KERTAS
// ------------------------------------------------------------
void suit(void)
{
    int pilihan;                                             // pilihan pemain (1/2/3)
    int komputer;                                            // pilihan komputer (1/2/3)
    char lagi = 'y';                                         // jawaban mau main lagi: y atau t
    char teks[20];                                           // tempat menyimpan ketikan jawaban
    char baris[40];                                          // tempat menyusun tulisan "Komputer: ..."
    const char *hasil;                                       // tulisan hasil: menang / kalah / seri
    const char *nama[4] = {"", "Batu", "Kertas", "Gunting"}; // nama pilihan; 1=Batu 2=Kertas 3=Gunting (isi pertama sengaja kosong)

    system("color 5f");              // warna layar: latar ungu, huruf putih
    srand((unsigned int)time(NULL)); // acak angka berdasarkan jam supaya tiap main berbeda

    do // ulangi permainan selama pemain mau main lagi
    {
        system("cls");                               // bersihkan layar
        tengah("#### BATU GUNTING KERTAS #####", 8); // judul game di tengah
        go(X_MENU, 10);                              // ke baris pilihan 1
        printf("1 untuk Batu");                      // petunjuk pilihan 1
        go(X_MENU, 11);                              // ke baris pilihan 2
        printf("2 untuk Kertas");                    // petunjuk pilihan 2
        go(X_MENU, 12);                              // ke baris pilihan 3
        printf("3 untuk Gunting");                   // petunjuk pilihan 3
        go(X_MENU, 13);                              // ke baris keluar
        printf("9 untuk keluar");                    // petunjuk keluar
        go(X_MENU, 15);                              // ke baris pertanyaan
        printf("Kamu mau pake apa? : ");             // minta pilihan pemain

        if (!readInt(&pilihan)) // kalau yang diketik bukan angka
            pilihan = -1;       // anggap pilihan tidak valid

        if (pilihan == 9) // pemain memilih keluar
        {
            tengah("Terima Kasih Telah Bermain :D", 17); // ucapan terima kasih di tengah
            Sleep(1000);                                 // tahan 1 detik supaya terbaca
            return;                                      // kembali ke menu utama
        }

        if (pilihan < 1 || pilihan > 3) // pilihan di luar 1 sampai 3
        {
            tengah("Pilihan tidak valid!", 17); // pesan kesalahan di tengah
            Sleep(1000);                        // tahan 1 detik
            lagi = 'y';                         // paksa ulang permainan
            continue;                           // lompat ke pengecekan while
        }

        komputer = rand() % 3 + 1;                                       // komputer memilih angka acak 1 sampai 3
        snprintf(baris, sizeof(baris), "Komputer: %s!", nama[komputer]); // susun tulisan pilihan komputer
        tengah(baris, 17);                                               // tampilkan pilihan komputer di tengah

        if (pilihan == komputer)                    // pilihan sama
            hasil = "Yahh... Seri nih...";          // hasil seri
        else if ((pilihan == 1 && komputer == 3) || // batu menang lawan gunting
                 (pilihan == 2 && komputer == 1) || // kertas menang lawan batu
                 (pilihan == 3 && komputer == 2))   // gunting menang lawan kertas
            hasil = "Anda Menang...";               // pemain menang
        else                                        // selain itu
            hasil = "Anda Kalah...";                // pemain kalah
        tengah(hasil, 18);                          // tampilkan hasil di tengah

        do // tanya main lagi sampai jawabannya y atau t
        {
            go(X_MENU, 20);                                     // ke baris pertanyaan main lagi
            printf("                                        "); // hapus tulisan lama
            go(X_MENU, 20);                                     // kembali ke awal baris
            printf("Mau main lagi? (y/t): ");                   // tulis pertanyaan
            readLine(teks, 20);                                 // baca jawaban
            lagi = (char)tolower((unsigned char)teks[0]);       // ambil huruf pertama, jadikan huruf kecil
            if (lagi != 'y' && lagi != 't')                     // kalau bukan y dan bukan t
                tengah("Pilihan tidak valid!", 22);             // pesan kesalahan di tengah
        } while (lagi != 'y' && lagi != 't'); // ulangi sampai valid

        if (lagi == 't') // pemain tidak mau main lagi
        {
            tengah("Terima Kasih Telah Bermain :D", 22); // ucapan terima kasih di tengah
            Sleep(1000);                                 // tahan 1 detik
        }
    } while (lagi == 'y'); // kalau y, main lagi
}

// ############################################################
// BAGIAN GRACE : BENDERA, AUTHOR, EXIT
// ############################################################

// ------------------------------------------------------------
// MENU 3 : BENDERA MERAH PUTIH
// ------------------------------------------------------------

// barisWarna : mencetak satu baris bendera mulai dari kolom x, baris y
static void barisWarna(int warna, int x, int y, int panjang)
{
    HANDLE layar = GetStdHandle(STD_OUTPUT_HANDLE); // "pegangan" ke layar konsol
    int i;                                          // penghitung perulangan
    go(x, y);                                       // pindah ke awal baris bendera
    for (i = 0; i < panjang; i++)                   // sebanyak panjang baris
    {
        SetConsoleTextAttribute(layar, (WORD)warna); // ganti warna latar jadi merah / putih
        putchar(' ');                                // cetak spasi (spasi dengan latar berwarna tampak seperti kotak warna)
        SetConsoleTextAttribute(layar, WARNA_MENU);  // kembalikan warna ke warna layar (biru muda)
        Sleep(10);                                   // jeda supaya bendera muncul bertahap
    }
}

void bendera(void)
{
    int tinggi;       // tinggi tiap warna (jumlah baris)
    int i;            // penghitung perulangan
    int x;            // kolom awal bendera (supaya di tengah)
    int y;            // baris untuk tulisan di bawah bendera
    char pilih = 'u'; // pilihan U (ulang) atau X (keluar)

    system("color b0"); // warna layar: latar biru muda, huruf hitam

    do // ulangi selama pilih = 'u'
    {
        system("cls");                                 // bersihkan layar
        tengah("================================", 3); // garis judul di tengah
        tengah("|           Bendera            |", 4); // judul di tengah
        tengah("================================", 5); // garis judul di tengah
        go((LEBAR_LAYAR - 25) / 2, 7);                 // posisi pertanyaan (25 = panjang tulisannya)
        printf("Masukkan tinggi bendera: ");           // minta tinggi bendera

        if (!readInt(&tinggi) || tinggi <= 0) // kalau bukan angka atau tidak positif
        {
            tengah("Input tidak valid. Masukkan angka positif untuk tinggi bendera.", 9); // pesan salah di tengah
            getch();                                                                      // tunggu tombol apa saja
            pilih = 'u';                                                                  // paksa ulang dari awal
            continue;                                                                     // lompat ke pengecekan while
        }

        // lebar bendera = 6 x tinggi supaya bentuknya mendekati 2 : 3 seperti bendera asli
        x = (LEBAR_LAYAR - tinggi * 6) / 2; // hitung kolom awal agar bendera di tengah
        if (x < 0)                          // kalau bendera lebih lebar dari layar
            x = 0;                          // mulai dari kolom paling kiri

        for (i = 0; i < tinggi; i++)                                // bagian atas sebanyak tinggi baris
            barisWarna(LATAR_MERAH, x, 9 + i, tinggi * 6);          // cetak satu baris MERAH
        for (i = 0; i < tinggi; i++)                                // bagian bawah sebanyak tinggi baris
            barisWarna(LATAR_PUTIH, x, 9 + tinggi + i, tinggi * 6); // cetak satu baris PUTIH

        y = 9 + tinggi * 2 + 1; // baris tepat di bawah bendera (+1 baris kosong)
        go(X_PILIHAN, y);       // ke posisi pilihan ulang
        printf("U: Ulang");     // pilihan ulang
        go(X_PILIHAN, y + 1);   // ke posisi pilihan keluar
        printf("X: Exit");      // pilihan keluar

        while (1) // minta pilihan sampai valid
        {
            go(X_PILIHAN, y + 2);                                                            // ke posisi pertanyaan pilihan
            printf("Pilihan: ");                                                             // tulis pertanyaan
            pilih = (char)tolower(getch());                                                  // baca tombol, ubah ke huruf kecil
            if (pilih == 'u' || pilih == 'x')                                                // kalau U atau X
                break;                                                                       // pilihan valid, keluar dari while
            tengah("Pilihan tidak valid. Tekan U mengulang atau X kembali ke menu.", y + 4); // pesan salah di tengah
        }
    } while (pilih == 'u'); // kalau U, gambar lagi

    system("cls"); // bersihkan layar sebelum kembali ke menu
}

// ------------------------------------------------------------
// MENU 4 : AUTHOR
// ------------------------------------------------------------

// ketik : menampilkan teks huruf demi huruf (efek mengetik)
static void ketik(const char *teks)
{
    int i;                            // penghitung perulangan
    for (i = 0; teks[i] != '\0'; i++) // dari huruf pertama sampai tanda akhir teks
    {
        putchar(teks[i]); // cetak satu huruf
        Sleep(20);        // jeda sebentar
    }
}

void creator(void)
{
    const char *nama[4] = {"Kaleb", "Yerland", "Grace", "Zahra"};                      // nama anggota kelompok
    const char *nim[4] = {"(672026043)", "(672026159)", "(672026085)", "(672026102)"}; // NIM kelompok (urutannya sama dengan nama)
    int i;                                                                             // penghitung perulangan

    system("color 6f");                                                    // warna layar: latar kuning, huruf putih
    ketik("\n\n\t\t\t\t_________________ THE AUTHOR _________________\n"); // judul atas
    ketik("\n\t\t\t\tKELOMPOK : CUTIE\n");                                 // nama kelompok

    for (i = 0; i < 4; i++) // untuk tiap anggota (4 orang)
    {
        ketik("\n\n\t\t\t\tNAMA \t: "); // tulisan NAMA
        ketik(nama[i]);                 // tulis nama anggota ke-i
        ketik("\n\t\t\t\tNIM \t: ");    // tulisan NIM
        ketik(nim[i]);                  // tulis NIM anggota ke-i
        ketik("\n");                    // pindah baris
    }

    ketik("\n\n\t\t\t\t_________________ THE AUTHOR _________________"); // judul bawah
    printf("\n\n\nPress Enter to Continue. . .");                        // petunjuk untuk melanjutkan
    getch();                                                             // tunggu tombol apa saja
    system("cls");                                                       // bersihkan layar
}

// ------------------------------------------------------------
// MENU 6 : EXIT
// ------------------------------------------------------------
void keluar(void)
{
    int i; // penghitung perulangan

    system("color 8f"); // warna layar: latar abu-abu, huruf putih

    for (i = 46; i <= 68; i++) // garis atas dari kolom 46 sampai 68
    {
        go(i, 12);     // ke baris atas
        putchar(0xCD); // cetak garis datar
        Sleep(20);     // jeda supaya beranimasi
    }
    for (i = 13; i <= 16; i++) // sisi kanan baris 13 sampai 16
    {
        go(68, i);     // ke sisi kanan
        putchar(0xBA); // cetak garis tegak
        Sleep(20);     // jeda supaya beranimasi
    }
    for (i = 68; i >= 46; i--) // garis bawah dari kolom 68 mundur ke 46
    {
        go(i, 17);     // ke baris bawah
        putchar(0xCD); // cetak garis datar
        Sleep(20);     // jeda supaya beranimasi
    }
    for (i = 16; i >= 13; i--) // sisi kiri dari baris 16 naik ke 13
    {
        go(46, i);     // ke sisi kiri
        putchar(0xBA); // cetak garis tegak
        Sleep(20);     // jeda supaya beranimasi
    }

    go(48, 13);             // posisi tulisan pertama
    printf("TERIMA KASIH KAK"); // tulisan ucapan terima kasih
    go(51, 15);             // posisi tulisan kedua
    printf("#TR-DDP 2026"); // tulisan hashtag

    for (i = 5; i > 0; i--) // hitung mundur dari 5 sampai 1
    {
        go(47, 22);                         // posisi tulisan hitung mundur
        printf("Closing in %d seconds", i); // tampilkan sisa detik
        Sleep(1000);                        // tunggu 1 detik
    }

    exit(0); // tutup seluruh program (0 = selesai tanpa error)
}

// ############################################################
// BAGIAN KALEB : ATM (alur menu seperti ATM BCA)
// Alur:
//   1. Menu awal : Buka Rekening / Masukkan Kartu / Lihat Nasabah / Tutup Rekening / Exit
//   2. Masukkan Kartu -> isi nama + PIN 6 digit (salah 3 kali = kartu diblokir)
//   3. Menu BCA : Penarikan Tunai / Informasi Saldo / Transfer / Transaksi Lainnya
//   4. Setelah transaksi ditanya: "Ingin memilih transaksi lainnya?"
// ############################################################

// ------------------------------------------------------------
// FUNGSI BANTU ATM
// ------------------------------------------------------------

// bacaPin : membaca PIN tepat 6 digit angka, tampil bintang (*)
static void bacaPin(char *pin)
{
    int n = 0;  // n = jumlah digit yang sudah diketik
    int tombol; // menyimpan kode tombol yang ditekan
    while (1)   // ulangi sampai PIN lengkap dan Enter ditekan
    {
        tombol = getch();                 // baca satu tombol tanpa menampilkannya
        if (tombol == 0 || tombol == 224) // tombol khusus (panah, F1, dll)
        {
            getch();  // buang kode lanjutannya
            continue; // baca tombol berikutnya
        }
        if (tombol == 13 && n == 6) // 13 = Enter, dan digit sudah 6
            break;                  // PIN selesai
        if (tombol == 8 && n > 0)   // 8 = Backspace dan masih ada digit
        {
            n--;             // kurangi jumlah digit
            printf("\b \b"); // hapus satu bintang di layar
        }
        else if (tombol >= '0' && tombol <= '9' && n < 6) // hanya tombol angka, dan belum 6 digit
        {
            pin[n] = (char)tombol; // simpan digit
            n++;                   // tambah jumlah digit
            printf("*");           // tampilkan bintang
        }
    }
    pin[n] = '\0'; // akhiri teks PIN
    printf("\n");  // pindah baris
}

// cariNasabah : mencari nasabah berdasarkan nama
// Mengembalikan nomor urutnya, atau -1 jika tidak ada
static int cariNasabah(const char *nama)
{
    int i;                                   // penghitung perulangan
    for (i = 0; i < jumlahNasabah; i++)      // cek satu per satu nasabah
        if (strcmp(data[i].nama, nama) == 0) // strcmp = 0 artinya kedua teks sama persis
            return i;                        // kembalikan nomor urutnya
    return -1;                               // tidak ditemukan
}

// gagal : menampilkan pesan gagal, menunggu Enter, lalu mengembalikan 0
static int gagal(const char *pesan)
{
    printf("\n\t\t\t\t%s\n", pesan);                  // tampilkan pesan kesalahan
    printf("\n\t\t\t\tTekan ENTER untuk kembali..."); // petunjuk
    waitForEnter();                                   // tunggu pengguna menekan Enter
    return 0;                                         // 0 artinya transaksi tidak berhasil
}

// tanyaLagi : seperti ATM BCA, tanya apakah mau transaksi lainnya (1 = ya, 0 = tidak)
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
    }
}

// ------------------------------------------------------------
// TRANSAKSI NASABAH (i = nomor urut nasabah yang sedang login)
// Semua fungsi mengembalikan 1 kalau berhasil, 0 kalau gagal/batal
// ------------------------------------------------------------

// prosesTarik : memproses penarikan tunai
static int prosesTarik(int i, int jumlahTarik)
{
    if (jumlahTarik <= 0 || jumlahTarik % KELIPATAN != 0)                    // harus positif dan kelipatan 50.000 (% = sisa bagi)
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
    printf("\t\t\t\tWaktu transaksi  : %s", ctime(&data[i].waktu)); // waktu transaksi (ctime mengubah waktu jadi teks)
    return 1;                                                       // 1 artinya transaksi berhasil
}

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
        return prosesTarik(i, nominal[pilih - 1]); // array mulai dari 0, jadi pilihan 1 = nominal[0]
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
}

// informasiSaldo : menampilkan saldo
static int informasiSaldo(int i)
{
    system("cls");                                                 // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== INFORMASI SALDO ===");               // judul
    printf("\t\t\t\tNama nasabah    : %s\n", data[i].nama);        // nama pemilik
    printf("\t\t\t\tSALDO ANDA      : Rp %d\n", data[i].saldo);    // saldo
    printf("\t\t\t\tTerakhir update : %s", ctime(&data[i].waktu)); // waktu terakhir
    return 1;                                                      // 1 artinya selesai
}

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
}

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
    }
    if (pilih == 2)                       // memilih kembali
        return 0;                         // kembali tanpa transaksi
    return gagal("Pilihan tidak valid!"); // pilihan lain tidak valid
}

// menuNasabah : menu utama setelah PIN benar (tampilan mirip ATM BCA)
static void menuNasabah(int i)
{
    int pilih;   // pilihan menu
    int selesai; // 1 jika ada transaksi yang berhasil selesai

    while (1) // menu terus muncul sampai nasabah selesai
    {
        system("color e0");                                   // warna layar: latar cream, huruf hitam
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
        }
        else                               // pilihan lain
            gagal("Pilihan tidak valid!"); // pesan kesalahan

        if (selesai == 1 && tanyaLagi() == 0) // transaksi berhasil dan nasabah tidak mau lagi
        {
            system("cls");                                    // bersihkan layar
            puts("\n\n\n\n\t\t\t\tSILAKAN AMBIL KARTU ANDA"); // pesan
            puts("\t\t\t\tTERIMA KASIH");                     // pesan
            printf("\n\t\t\t\tTekan ENTER untuk lanjut...");  // petunjuk
            waitForEnter();                                   // tunggu Enter
            return;                                           // kembali ke menu awal ATM
        }
    }
}

// ------------------------------------------------------------
// MENU AWAL ATM
// ------------------------------------------------------------

// bukaRekening : mendaftarkan nasabah baru
static void bukaRekening(void)
{
    struct Nasabah baru; // data sementara untuk nasabah baru

    system("color e0");                                 // warna layar: latar cream, huruf hitam
    system("cls");                                      // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== BUKA REKENING BARU ==="); // judul

    if (jumlahNasabah >= MAKS_NASABAH) // data sudah penuh
    {
        gagal("Data nasabah penuh!"); // pesan gagal
        return;                       // kembali ke menu awal
    }

    printf("\t\t\t\tMasukkan nama nasabah    : "); // minta nama
    readLine(baru.nama, 50);                       // baca nama

    if (cariNasabah(baru.nama) >= 0) // nama sudah dipakai
    {
        gagal("Nama nasabah sudah terdaftar!"); // pesan gagal
        return;                                 // kembali ke menu awal
    }

    printf("\t\t\t\tBuat PIN (6 digit angka) : "); // minta PIN
    bacaPin(baru.pin);                             // baca PIN (tampil bintang)

    do // minta saldo awal sampai valid
    {
        printf("\t\t\t\tMasukkan saldo awal      : "); // minta saldo
    } while (!readInt(&baru.saldo) || baru.saldo < 0); // ulangi jika bukan angka atau negatif

    baru.salahPin = 0;          // belum pernah salah PIN
    baru.blokir = 0;            // kartu aktif
    baru.waktu = time(NULL);    // catat waktu pembuatan rekening
    data[jumlahNasabah] = baru; // simpan ke daftar nasabah
    jumlahNasabah++;            // jumlah nasabah bertambah satu

    printf("\n\t\t\t\tRekening atas nama '%s' berhasil dibuat!\n", baru.nama); // pesan berhasil
    printf("\n\t\t\t\tTekan ENTER untuk kembali ke menu...");                  // petunjuk
    waitForEnter();                                                            // tunggu Enter
}

// lihatSemua : menampilkan semua nasabah (untuk admin)
static void lihatSemua(void)
{
    int i; // penghitung perulangan

    system("color 3f");                             // warna layar: latar biru kehijauan, huruf putih
    system("cls");                                  // bersihkan layar
    puts("\n\n\n\n\t\t\t\t=== DAFTAR NASABAH ==="); // judul

    if (jumlahNasabah == 0)                 // belum ada nasabah
        puts("\t\t\t\tBelum ada nasabah."); // pesan kosong
    else                                    // kalau sudah ada nasabah
    {
        puts("\t\t\t________________________________________________________"); // garis tabel
        puts("\t\t\t| No | Nama Nasabah         | Saldo          | Status  |"); // judul kolom
        puts("\t\t\t````````````````````````````````````````````````````````"); // garis tabel
        for (i = 0; i < jumlahNasabah; i++)                                     // cetak satu baris per nasabah
            printf("\t\t\t| %-2d | %-20s | Rp%-12d | %-7s |\n",                 // %-20s = teks rata kiri selebar 20 supaya kolom rapi
                   i + 1, data[i].nama, data[i].saldo,                          // nomor, nama, saldo
                   data[i].blokir ? "BLOKIR" : "AKTIF");                        // status: kalau blokir=1 tulis BLOKIR, selain itu AKTIF
        puts("\t\t\t________________________________________________________"); // garis tabel
    }

    printf("\n\t\t\t\tTekan ENTER untuk kembali ke menu..."); // petunjuk
    waitForEnter();                                           // tunggu Enter
}

// masukkanKartu : login nasabah dengan nama dan PIN
static void masukkanKartu(void)
{
    char nama[50]; // nama yang diketik
    char pin[7];   // PIN yang diketik
    int i;         // nomor urut nasabah

    system("color e0");                              // warna layar: latar cream, huruf hitam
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
    }

    printf("\t\t\t\tMasukkan 6 digit PIN : "); // minta PIN
    bacaPin(pin);                              // baca PIN (tampil bintang)

    if (i >= 0 && strcmp(data[i].pin, pin) == 0) // nasabah ada dan PIN cocok
    {
        data[i].salahPin = 0; // reset hitungan salah PIN
        menuNasabah(i);       // masuk ke menu ATM BCA
        return;               // setelah selesai, kembali
    }

    if (i >= 0) // nasabah ada tetapi PIN salah
    {
        data[i].salahPin++;                  // tambah hitungan salah PIN
        if (data[i].salahPin >= BATAS_SALAH) // sudah salah 3 kali
        {
            data[i].blokir = 1;                             // blokir kartu
            gagal("PIN SALAH 3 KALI, KARTU ANDA DIBLOKIR"); // pesan gagal
        }
        else // belum 3 kali
        {
            printf("\n\t\t\t\tPIN SALAH, KESEMPATAN TERSISA : %d\n", BATAS_SALAH - data[i].salahPin); // sisa kesempatan
            printf("\n\t\t\t\tTekan ENTER untuk kembali...");                                         // petunjuk
            waitForEnter();                                                                           // tunggu Enter
        }
    }
    else                               // nama tidak terdaftar
        gagal("Nama atau PIN salah!"); // pesan gagal
}

// tutupRekening : menghapus rekening nasabah
static void tutupRekening(void)
{
    char nama[50]; // nama yang diketik
    char pin[7];   // PIN yang diketik
    int i, j;      // i = nomor urut nasabah, j = penghitung perulangan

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
    }

    for (j = i; j < jumlahNasabah - 1; j++) // geser data di belakangnya satu tempat ke depan (seperti antrean maju)
        data[j] = data[j + 1];              // timpa data nasabah yang dihapus
    jumlahNasabah--;                        // jumlah nasabah berkurang satu

    printf("\n\t\t\t\tRekening '%s' berhasil ditutup!\n", nama); // pesan berhasil
    printf("\n\t\t\t\tTekan ENTER untuk kembali...");            // petunjuk
    waitForEnter();                                              // tunggu Enter
}

// ------------------------------------------------------------
// MENU 1 : ATM (fungsi yang dipanggil dari menu utama)
// ------------------------------------------------------------
void nasabah(void)
{
    int pilih; // pilihan menu

    while (1) // menu terus muncul sampai memilih Exit
    {
        system("cls");      // bersihkan layar
        system("color e0"); // warna layar: latar cream, huruf hitam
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
        }
        else                               // pilihan lain
            gagal("Pilihan tidak valid!"); // pesan kesalahan
    }
}

// ############################################################
// BAGIAN ZAHRA : MENU UTAMA, LOGIN, MAIN
// ############################################################

// opsi : menu utama
void opsi(void)
{
    int pilihan; // menyimpan nomor menu yang dipilih

    while (1) // menu terus muncul sampai program ditutup
    {
        system("color e0");                                                        // warna layar: latar kuning, huruf hitam
        system("cls");                                                             // bersihkan layar
        puts("\n\n\n\n\n\n\n\n\n");                                                // beri jarak dari atas layar
        puts("\t\t\t\t\t|---------------------------|-------------------------|"); // garis atas kotak menu
        puts("\t\t\t\t\t|                    KELOMPOK CUTIE                   |"); // judul menu
        puts("\t\t\t\t\t|---------------------------|-------------------------|"); // garis pemisah
        puts("\t\t\t\t\t|               WHICH ONE TO CHOOSE:                  |"); // tulisan Menu
        puts("\t\t\t\t\t|               1. ATM                                |"); // menu 1
        puts("\t\t\t\t\t|               2. BATU GUNTING KERTAS                |"); // menu 2
        puts("\t\t\t\t\t|               3. BENDERA                            |"); // menu 3
        puts("\t\t\t\t\t|               4. AUTHOR                             |"); // menu 4
        puts("\t\t\t\t\t|               5. RUMAH POLA                         |"); // menu 5
        puts("\t\t\t\t\t|               6. EXIT                               |"); // menu 6
        puts("\t\t\t\t\t|---------------------------|-------------------------|"); // garis bawah kotak menu
        printf("\t\t\t\t\tPilihan : ");                                            // minta pengguna memilih menu

        if (!readInt(&pilihan)) // baca angka; kalau bukan angka...
            pilihan = -1;       // ...anggap pilihan tidak valid

        switch (pilihan) // jalankan sesuai nomor menu
        {
        case 1:                              // menu 1 = ATM
            system("cls");                   // bersihkan layar
            animasi();                       // tampilkan Loading...
            system("cls");                   // bersihkan layar lagi
            nasabah();                       // jalankan program ATM
            break;                           // selesai case 1
        case 2:                              // menu 2 = Batu Gunting Kertas
            system("cls");                   // bersihkan layar
            animasi();                       // tampilkan Loading...
            system("cls");                   // bersihkan layar lagi
            suit();                          // jalankan program Batu Gunting Kertas
            break;                           // selesai case 2
        case 3:                              // menu 3 = Bendera
            system("cls");                   // bersihkan layar
            animasi();                       // tampilkan Loading...
            system("cls");                   // bersihkan layar lagi
            bendera();                       // jalankan program Bendera
            break;                           // selesai case 3
        case 4:                              // menu 4 = Author
            system("cls");                   // bersihkan layar
            animasi();                       // tampilkan Loading...
            system("cls");                   // bersihkan layar lagi
            creator();                       // tampilkan data pembuat program
            break;                           // selesai case 4
        case 5:                              // menu 5 = Rumah Pola
            system("cls");                   // bersihkan layar
            animasi();                       // tampilkan Loading...
            system("cls");                   // bersihkan layar lagi
            rumah();                         // jalankan program Rumah Pola
            break;                           // selesai case 5
        case 6:                              // menu 6 = Exit
            system("cls");                   // bersihkan layar
            keluar();                        // tampilan keluar lalu program berhenti
            break;                           // selesai case 6
        default:                             // nomor selain di atas
            puts("Pilihan tidak tersedia."); // pesan kesalahan
            Sleep(1000);                     // tahan 1 detik supaya terbaca
            break;                           // selesai
        }
    }
}

// daftar : layar login (username = cutie, password = 000)
void daftar(void)
{
    char user[50]; // tempat menyimpan username yang diketik
    char pass[50]; // tempat menyimpan password yang diketik

    while (1) // ulangi sampai login berhasil
    {
        system("color e0");                            // warna layar: latar kuning, huruf hitam
        go(41, 16);                                    // ke baris username
        printf("                                   "); // hapus tulisan lama
        go(41, 17);                                    // ke baris password
        printf("                                   "); // hapus tulisan lama
        go(41, 20);                                    // ke baris pesan
        printf("                                   "); // hapus pesan lama

        go(51, 16);            // posisi tulisan USERNAME
        printf("USERNAME : "); // minta username
        readLine(user, 50);    // baca username

        go(51, 17);            // posisi tulisan PASSWORD
        printf("PASSWORD : "); // minta password
        bacaPassword(pass);    // baca password (tampil bintang)

        if (strcmp(user, "cutie") == 0 && strcmp(pass, "000") == 0) // username DAN password harus benar
        {
            go(52, 20);               // ke posisi pesan
            printf("Login Berhasil"); // tampilkan pesan berhasil
            getch();                  // tunggu tombol apa saja
            system("cls");            // bersihkan layar
            opsi();                   // masuk ke menu utama
            return;                   // keluar dari fungsi login
        }
        go(47, 20);                         // ke posisi pesan
        printf("Username/Password Salah."); // tampilkan pesan gagal
        getch();                            // tunggu tombol apa saja, lalu ulangi
    }
}

// ------------------------------------------------------------
// MAIN : program mulai dari sini
// ------------------------------------------------------------
int main(void)
{
    int i; // penghitung perulangan

    aktifkanWarnaAnsi(); // nyalakan fitur warna (dipakai menu Rumah Pola)

    system("color 2f");                             // warna layar: hijau, huruf putih
    go(36, 7);                                      // posisi judul
    printf("SELAMAT DATANG DI TR KELOMPOK CUTIEE"); // tulis judul sambutan

    gambarKotak(29, 11, 51, 1); // gambar bingkai untuk bar loading

    for (i = 0; i <= 50; i++) // bar loading bergerak 51 langkah
    {
        Sleep(35);                        // jeda tiap langkah
        go(49, 9);                        // posisi tulisan persen
        printf("Loading : %d %%", i * 2); // tampilkan persen (0 sampai 100)
        go(30 + i, 12);                   // posisi kotak bar berikutnya
        putchar(0xDB);                    // cetak satu blok penuh
    }

    system("cls");               // bersihkan layar
    gambarKotak(40, 10, 36, 11); // gambar kotak untuk login
    daftar();                    // jalankan layar login
    return 0;                    // program selesai (0 = tanpa error)
}