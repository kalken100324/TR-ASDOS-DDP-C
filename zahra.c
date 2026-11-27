// zahra.c  -  ZAHRA
// Isi: fungsi bantu, animasi loading, login, menu utama, main()
// Login: username = cutie , password = 000
#include "cutie.h" // panggil header bersama

// ------------------------------------------------------------
// FUNGSI BANTU (dipakai oleh semua anggota)
// ------------------------------------------------------------

// go : memindahkan kursor ke kolom x dan baris y
void go(int x, int y)
{
    COORD posisi;                                                      // COORD = tipe data posisi milik Windows
    posisi.X = x;                                                      // isi nomor kolom
    posisi.Y = y;                                                      // isi nomor baris
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posisi); // pindahkan kursor ke posisi itu
} // akhir fungsi go

// readInt : membaca angka dari keyboard
// return 1 kalau yang diketik angka, return 0 kalau bukan angka
int readInt(int *hasil)
{
    char teks[100];                      // tempat menyimpan satu baris yang diketik
    if (fgets(teks, 100, stdin) == NULL) // baca satu baris dari keyboard (NULL = gagal)
        return 0;                        // gagal baca -> dianggap tidak valid
    if (sscanf(teks, "%d", hasil) == 1)  // coba ambil angka dari teks tadi
        return 1;                        // berhasil -> valid
    return 0;                            // bukan angka -> tidak valid
} // akhir fungsi readInt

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
        teks[strcspn(teks, "\r\n")] = '\0';                          // buang tanda Enter di ujung teks
        memmove(teks, teks + strspn(teks, " \t"), strlen(teks) + 1); // buang spasi di depan teks
        if (strlen(teks) > 0)                                        // kalau teks tidak kosong
            return;                                                  // selesai, keluar dari fungsi
    } // akhir while
} // akhir fungsi readLine

// waitForEnter : menunggu pengguna menekan Enter
void waitForEnter(void)
{
    getchar(); // baca satu karakter (Enter)
} // akhir fungsi waitForEnter

// animasi : menampilkan tulisan Loading dengan titik-titik
void animasi(void)
{
    int i;                                                     // penghitung untuk perulangan
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\tLoading"); // turun beberapa baris lalu tulis Loading
    for (i = 0; i < 3; i++)                                    // ulangi 3 kali
    {
        Sleep(500);   // tunggu setengah detik
        putchar('.'); // cetak satu titik
    } // akhir for
    putchar('\n'); // pindah ke baris baru
} // akhir fungsi animasi

// bacaPassword : membaca password, yang tampil hanya tanda bintang (*)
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
        if (tombol == 13)         // 13 = tombol Enter
            break;                // selesai membaca password
        if (tombol == 8 && n > 0) // 8 = Backspace dan masih ada huruf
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
    } // akhir while
    pw[n] = '\0'; // akhiri teks password
} // akhir fungsi bacaPassword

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
    } // akhir for
    putchar(0xBB);                // cetak pojok kanan atas
    for (i = 1; i <= tinggi; i++) // sisi kiri dan kanan sebanyak tinggi
    {
        go(x, y + i);             // ke sisi kiri baris ke-i
        putchar(0xBA);            // cetak garis tegak kiri
        go(x + lebar + 1, y + i); // ke sisi kanan baris ke-i
        putchar(0xBA);            // cetak garis tegak kanan
        Sleep(30);                // jeda supaya terlihat animasi
    } // akhir for
    go(x, y + tinggi + 1);      // ke pojok kiri bawah
    putchar(0xC8);              // cetak pojok kiri bawah
    for (i = 0; i < lebar; i++) // garis bawah sepanjang lebar
    {
        putchar(0xCD); // cetak garis datar
        Sleep(5);      // jeda kecil
    } // akhir for
    putchar(0xBC); // cetak pojok kanan bawah
} // akhir fungsi gambarKotak

// ------------------------------------------------------------
// MENU UTAMA
// ------------------------------------------------------------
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
        } // akhir switch
    } // akhir while
} // akhir fungsi opsi

// ------------------------------------------------------------
// LOGIN
// ------------------------------------------------------------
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

        if (strcmp(user, "cutie") == 0 && strcmp(pass, "000") == 0) // cocokkan dengan cutie / 000
        {
            go(52, 20);               // ke posisi pesan
            printf("Login Berhasil"); // tampilkan pesan berhasil
            getch();                  // tunggu tombol apa saja
            system("cls");            // bersihkan layar
            opsi();                   // masuk ke menu utama
            return;                   // keluar dari fungsi login
        } // akhir if berhasil
        go(47, 20);                         // ke posisi pesan
        printf("Username/Password Salah."); // tampilkan pesan gagal
        getch();                            // tunggu tombol apa saja, lalu ulangi
    } // akhir while
} // akhir fungsi daftar

// ------------------------------------------------------------
// MAIN : program mulai dari sini
// ------------------------------------------------------------
int main(void)
{
    int i; // penghitung perulangan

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
    } // akhir for

    system("cls");               // bersihkan layar
    gambarKotak(40, 10, 36, 11); // gambar kotak untuk login
    daftar();                    // jalankan layar login
    return 0;                    // program selesai
} // akhir fungsi main