// BAGIAN YERLAND
// Isi: menu  (Rumah Pola) dan menu  (Batu Gunting Kertas)
#include "cutie.h" // panggil header bersama

#define LEBAR_LAYAR 113 // lebar layar konsol (dipakai untuk menengahkan tulisan)
#define X_MENU 43       // kolom awal blok pilihan menu Batu Gunting Kertas
#define X_INPUT 45      // kolom awal tulisan input Rumah Pola
#define X_PILIHAN 51    // kolom awal blok "U: Ulang / X: Exit / Pilihan"

// tengah : mencetak teks tepat di tengah layar pada baris y
static void tengah(const char *teks, int y)
{
    int x = (LEBAR_LAYAR - (int)strlen(teks)) / 2; // hitung kolom awal agar teks ada di tengah
    go(x, y);                                      // pindahkan kursor ke posisi itu
    printf("%s", teks);                            // cetak teksnya
} // akhir fungsi tengah

// ------------------------------------------------------------
// MENU 1 : RUMAH POLA
// ------------------------------------------------------------

// cetak : mencetak karakter 'bahan' sebanyak 'jumlah' kali dengan warna tertentu
static void cetak(char *warna, char bahan, int jumlah)
{
    int i;                       // penghitung perulangan
    for (i = 0; i < jumlah; i++) // ulangi sebanyak jumlah
    {
        printf("%s", warna); // pasang warna (kode warna ANSI)
        putchar(bahan);      // cetak satu karakter bahan
        Sleep(15);           // jeda supaya gambar muncul bertahap
    } // akhir for
} // akhir fungsi cetak

void rumah(void)
{
    int tinggi;      // tinggi rumah (angka dari pengguna)
    int i;           // penghitung perulangan
    int x;           // kolom awal gambar (supaya di tengah)
    int y;           // baris yang sedang digambar
    int lebarGambar; // lebar seluruh gambar (rumah + cerobong)
    char bahan;      // karakter bahan rumah (misal * atau #)
    char teks[64];   // tempat menyimpan ketikan bahan
    char pilih;      // pilihan U (ulang) atau X (keluar)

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

        // --- cerobong: persegi kecil berukuran tinggi x tinggi (warna abu-abu) ---
        for (i = 1; i <= tinggi; i++) // sebanyak tinggi baris
        {
            go(x + 10, y);                      // pindah ke posisi cerobong
            cetak("\033[1;30m", bahan, tinggi); // cetak bahan sebanyak tinggi
            y++;                                // turun satu baris
        } // akhir for

        // --- atap: segitiga hijau + blok biru muda ---
        for (i = 1; i <= tinggi; i++) // sebanyak tinggi baris
        {
            go(x + tinggi - i, y);                  // geser ke kanan supaya segitiga rata tengah
            cetak("\033[1;32m", bahan, 2 * i - 1);  // segitiga: 1, 3, 5, ... bahan (hijau)
            cetak("\033[1;36m", bahan, 3 * tinggi); // blok di sebelahnya (biru muda)
            y++;                                    // turun satu baris
        } // akhir for

        // --- badan rumah: blok kuning + blok putih (kuning supaya terlihat di latar merah muda) ---
        for (i = 0; i < tinggi; i++) // sebanyak tinggi baris
        {
            go(x, y);                               // pindah ke awal badan rumah
            cetak("\033[1;33m", bahan, 2 * tinggi); // bagian kuning
            cetak("\033[1;37m", bahan, 3 * tinggi); // bagian putih
            y++;                                    // turun satu baris
        } // akhir for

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
            pilih = tolower(getch());                                                                    // baca tombol, ubah ke huruf kecil
            if (pilih == 'u' || pilih == 'x')                                                            // kalau U atau X
                break;                                                                                   // pilihan valid, keluar dari while
            tengah("Pilihan tidak valid. Tekan U untuk mengulang atau X untuk kembali ke menu.", y + 4); // pesan salah di tengah
        } // akhir while
    } while (pilih == 'u'); // kalau U, gambar lagi dari awal

    system("cls"); // bersihkan layar sebelum kembali ke menu
} // akhir fungsi rumah

// ------------------------------------------------------------
// MENU 3 : BATU GUNTING KERTAS
// ------------------------------------------------------------
void suit(void)
{
    int pilihan;                                             // pilihan pemain (1/2/3)
    int komputer;                                            // pilihan komputer (1/2/3)
    char lagi;                                               // jawaban mau main lagi: y atau t
    char teks[20];                                           // tempat menyimpan ketikan jawaban
    char baris[40];                                          // tempat menyusun tulisan "Komputer: ..."
    const char *hasil;                                       // tulisan hasil: menang / kalah / seri
    const char *nama[4] = {"", "Batu", "Kertas", "Gunting"}; // nama pilihan; urutan 1=Batu 2=Kertas 3=Gunting

    system("color 5f"); // warna layar: latar ungu (purple), huruf putih
    srand(time(NULL));  // acak angka berdasarkan jam supaya tiap main berbeda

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
        } // akhir if keluar

        if (pilihan < 1 || pilihan > 3) // pilihan di luar 1 sampai 3
        {
            tengah("Pilihan tidak valid!", 17); // pesan kesalahan di tengah
            Sleep(1000);                        // tahan 1 detik
            lagi = 'y';                         // paksa ulang permainan
            continue;                           // lompat ke pengecekan while
        } // akhir if tidak valid

        komputer = rand() % 3 + 1;                       // komputer memilih angka acak 1 sampai 3
        sprintf(baris, "Komputer: %s!", nama[komputer]); // susun tulisan pilihan komputer
        tengah(baris, 17);                               // tampilkan pilihan komputer di tengah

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
            lagi = tolower(teks[0]);                            // ambil huruf pertama, jadikan huruf kecil
            if (lagi != 'y' && lagi != 't')                     // kalau bukan y dan bukan t
                tengah("Pilihan tidak valid!", 22);             // pesan kesalahan di tengah
        } while (lagi != 'y' && lagi != 't'); // ulangi sampai valid

        if (lagi == 't') // pemain tidak mau main lagi
        {
            tengah("Terima Kasih Telah Bermain :D", 22); // ucapan terima kasih di tengah
            Sleep(1000);                                 // tahan 1 detik
        } // akhir if
    } while (lagi == 'y'); // kalau y, main lagi
} // akhir fungsi suit