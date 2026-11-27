// BAGIAN GRACE
// Isi: menu 4 (Bendera Merah Putih), menu 6 (Author), menu 7 (Exit)
#include "cutie.h" // panggil header bersama

// kode warna konsol Windows: angka pertama = warna latar, angka kedua = warna huruf
#define LATAR_MERAH 0x40 // latar merah, huruf hitam
#define LATAR_PUTIH 0xF0 // latar putih terang, huruf hitam
#define WARNA_MENU 0xB0  // latar biru muda (aqua), huruf hitam
#define LEBAR_LAYAR 113  // lebar layar konsol (dipakai untuk menengahkan tulisan)
#define X_PILIHAN 51     // kolom awal blok "U: Ulang / X: Exit / Pilihan"

// ------------------------------------------------------------
// MENU 4 : BENDERA MERAH PUTIH
// ------------------------------------------------------------

// tengah : mencetak teks tepat di tengah layar pada baris y
static void tengah(const char *teks, int y)
{
    int x = (LEBAR_LAYAR - (int)strlen(teks)) / 2; // hitung kolom awal agar teks ada di tengah
    go(x, y);                                      // pindahkan kursor ke posisi itu
    printf("%s", teks);                            // cetak teksnya
} // akhir fungsi tengah

// barisWarna : mencetak satu baris bendera mulai dari kolom x, baris y
static void barisWarna(int warna, int x, int y, int panjang)
{
    HANDLE layar = GetStdHandle(STD_OUTPUT_HANDLE); // "pegangan" ke layar konsol
    int i;                                          // penghitung perulangan
    go(x, y);                                       // pindah ke awal baris bendera
    for (i = 0; i < panjang; i++)                   // sebanyak panjang baris
    {
        SetConsoleTextAttribute(layar, warna);      // ganti warna latar jadi merah / putih
        putchar(' ');                               // cetak spasi (spasi tampil sebagai kotak warna)
        SetConsoleTextAttribute(layar, WARNA_MENU); // kembalikan warna ke warna layar (biru muda)
        Sleep(10);                                  // jeda supaya bendera muncul bertahap
    } // akhir for
} // akhir fungsi barisWarna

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
        } // akhir if tidak valid

        // lebar bendera = 6 x tinggi supaya bentuknya 2 : 3 seperti bendera asli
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
            pilih = tolower(getch());                                                        // baca tombol, ubah ke huruf kecil
            if (pilih == 'u' || pilih == 'x')                                                // kalau U atau X
                break;                                                                       // pilihan valid, keluar dari while
            tengah("Pilihan tidak valid. Tekan U mengulang atau X kembali ke menu.", y + 4); // pesan salah di tengah
        } // akhir while
    } while (pilih == 'u'); // kalau U, gambar lagi

    system("cls"); // bersihkan layar sebelum kembali ke menu
} // akhir fungsi bendera

// ------------------------------------------------------------
// MENU 6 : AUTHOR
// ------------------------------------------------------------

// ketik : menampilkan teks huruf demi huruf (efek mengetik)
static void ketik(const char *teks)
{
    int i;                            // penghitung perulangan
    for (i = 0; teks[i] != '\0'; i++) // dari huruf pertama sampai akhir teks
    {
        putchar(teks[i]); // cetak satu huruf
        Sleep(20);        // jeda sebentar
    } // akhir for
} // akhir fungsi ketik

void creator(void)
{
    const char *nama[4] = {"Kaleb", "Yerland", "Grace", "Zahra"};                      // nama anggota kelompok
    const char *nim[4] = {"(672026043)", "(672026159)", "(672026085)", "(672026102)"}; //  NIM kelompok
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
    } // akhir for

    ketik("\n\n\t\t\t\t_________________ THE AUTHOR _________________"); // judul bawah
    printf("\n\n\nPress Enter to Continue. . .");                        // petunjuk untuk melanjutkan
    getch();                                                             // tunggu tombol apa saja
    system("cls");                                                       // bersihkan layar
} // akhir fungsi creator

// ------------------------------------------------------------
// MENU 7 : EXIT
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
    } // akhir for
    for (i = 13; i <= 16; i++) // sisi kanan baris 13 sampai 16
    {
        go(68, i);     // ke sisi kanan
        putchar(0xBA); // cetak garis tegak
        Sleep(20);     // jeda supaya beranimasi
    } // akhir for
    for (i = 68; i >= 46; i--) // garis bawah dari kolom 68 mundur ke 46
    {
        go(i, 17);     // ke baris bawah
        putchar(0xCD); // cetak garis datar
        Sleep(20);     // jeda supaya beranimasi
    } // akhir for
    for (i = 16; i >= 13; i--) // sisi kiri dari baris 16 naik ke 13
    {
        go(46, i);     // ke sisi kiri
        putchar(0xBA); // cetak garis tegak
        Sleep(20);     // jeda supaya beranimasi
    } // akhir for

    go(48, 13);             // posisi tulisan pertama
    printf("TERIMA KASIH"); // tulisan ucapan terima kasih
    go(51, 15);             // posisi tulisan kedua
    printf("#FTIUKSW2026"); // tulisan hashtag

    for (i = 5; i > 0; i--) // hitung mundur dari 5 sampai 1
    {
        go(47, 22);                         // posisi tulisan hitung mundur
        printf("Closing in %d seconds", i); // tampilkan sisa detik
        Sleep(1000);                        // tunggu 1 detik
    } // akhir for

    exit(0); // tutup program
} // akhir fungsi keluar