#include <conio.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define LEBAR_LAYAR 113
#define X_MENU 43
#define X_INPUT 45
#define X_PILIHAN 51

#define LATAR_MERAH 0x40
#define LATAR_PUTIH 0xF0
#define WARNA_MENU 0xB0

#define MAKS_NASABAH 100
#define BATAS_SALAH 3
#define LIMIT_TARIK 2500000
#define KELIPATAN 50000

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

struct Nasabah
{
    char nama[50];
    char pin[7];
    int saldo;
    int salahPin;
    int blokir;
    time_t waktu;
};

static struct Nasabah data[MAKS_NASABAH];
static int jumlahNasabah = 0;

void go(int x, int y);
int readInt(int *hasil);
void readLine(char *teks, int ukuran);
void waitForEnter(void);
void animasi(void);
void daftar(void);
void opsi(void);
void rumah(void);
void suit(void);
void bendera(void);
void creator(void);
void keluar(void);
void nasabah(void);

void go(int x, int y)
{
    COORD posisi;
    posisi.X = (SHORT)x;
    posisi.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posisi);
}

int readInt(int *hasil)
{
    char teks[100];
    if (fgets(teks, sizeof(teks), stdin) == NULL)
        return 0;
    if (sscanf(teks, "%d", hasil) == 1)
        return 1;
    return 0;
}

void readLine(char *teks, int ukuran)
{
    while (1)
    {
        if (fgets(teks, ukuran, stdin) == NULL)
        {
            teks[0] = '\0';
            return;
        }
        teks[strcspn(teks, "\r\n")] = '\0';
        memmove(teks, teks + strspn(teks, " \t"), strlen(teks + strspn(teks, " \t")) + 1);
        if (strlen(teks) > 0)
            return;
    }
}

void waitForEnter(void)
{
    getchar();
}

void animasi(void)
{
    int i;
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\tLoading");
    for (i = 0; i < 3; i++)
    {
        Sleep(500);
        putchar('.');
    }
    putchar('\n');
}

static void aktifkanWarnaAnsi(void)
{
    HANDLE layar = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (layar != INVALID_HANDLE_VALUE && GetConsoleMode(layar, &mode))
        SetConsoleMode(layar, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

static void bacaPassword(char *pw)
{
    int n = 0;
    int tombol;
    while (1)
    {
        tombol = getch();
        if (tombol == 0 || tombol == 224)
        {
            getch();
            continue;
        }
        if (tombol == 13)
            break;
        if (tombol == 8 && n > 0)
        {
            n--;
            printf("\b \b");
        }
        else if (tombol >= 32 && tombol <= 126 && n < 14)
        {
            pw[n] = (char)tombol;
            n++;
            printf("*");
        }
    }
    pw[n] = '\0';
}

static void gambarKotak(int x, int y, int lebar, int tinggi)
{
    int i;
    go(x, y);
    putchar(0xC9);
    for (i = 0; i < lebar; i++)
    {
        putchar(0xCD);
        Sleep(5);
    }
    putchar(0xBB);
    for (i = 1; i <= tinggi; i++)
    {
        go(x, y + i);
        putchar(0xBA);
        go(x + lebar + 1, y + i);
        putchar(0xBA);
        Sleep(30);
    }
    go(x, y + tinggi + 1);
    putchar(0xC8);
    for (i = 0; i < lebar; i++)
    {
        putchar(0xCD);
        Sleep(5);
    }
    putchar(0xBC);
}

static void tengah(const char *teks, int y)
{
    int x = (LEBAR_LAYAR - (int)strlen(teks)) / 2;
    if (x < 0)
        x = 0;
    go(x, y);
    printf("%s", teks);
}

static void cetak(const char *warna, char bahan, int banyak)
{
    int i;
    for (i = 0; i < banyak; i++)
    {
        printf("%s", warna);
        putchar(bahan);
        Sleep(15);
    }
}

void rumah(void)
{
    int tinggi;
    int i;
    int x;
    int y;
    int lebarGambar;
    char bahan;
    char teks[64];
    char pilih = 'u';

    do
    {
        system("color cf");
        system("cls");
        tengah("||                 RUMAH POLA                 ||", 3);
        tengah("+==============================================+", 4);

        do
        {
            go(X_INPUT, 6);
            printf("                                        ");
            go(X_INPUT, 6);
            printf("Tentukan Tinggi     : ");
        } while (!readInt(&tinggi) || tinggi <= 0);

        go(X_INPUT, 7);
        printf("Masukan Bahan Rumah : ");
        readLine(teks, 64);
        bahan = teks[0];

        lebarGambar = 5 * tinggi;
        if (10 + tinggi > lebarGambar)
            lebarGambar = 10 + tinggi;
        x = (LEBAR_LAYAR - lebarGambar) / 2;
        if (x < 0)
            x = 0;
        y = 9;

        for (i = 1; i <= tinggi; i++)
        {
            go(x + 10, y);
            cetak("\033[1;30m", bahan, tinggi);
            y++;
        }

        for (i = 1; i <= tinggi; i++)
        {
            go(x + tinggi - i, y);
            cetak("\033[1;32m", bahan, 2 * i - 1);
            cetak("\033[1;36m", bahan, 3 * tinggi);
            y++;
        }

        for (i = 0; i < tinggi; i++)
        {
            go(x, y);
            cetak("\033[1;33m", bahan, 2 * tinggi);
            cetak("\033[1;37m", bahan, 3 * tinggi);
            y++;
        }

        y++;
        printf("\033[1;37m");
        go(X_PILIHAN, y);
        printf("U: Ulang");
        go(X_PILIHAN, y + 1);
        printf("X: Exit");

        while (1)
        {
            go(X_PILIHAN, y + 2);
            printf("Pilihan: ");
            pilih = (char)tolower(getch());
            if (pilih == 'u' || pilih == 'x')
                break;
            tengah("Pilihan tidak valid. Tekan U untuk mengulang atau X untuk kembali ke menu.", y + 4);
        }
    } while (pilih == 'u');

    system("cls");
}

void suit(void)
{
    int pilihan;
    int komputer;
    char lagi = 'y';
    char teks[20];
    char baris[40];
    const char *hasil;
    const char *nama[4] = {"", "Batu", "Kertas", "Gunting"};

    system("color 5f");
    srand((unsigned int)time(NULL));

    do
    {
        system("cls");
        tengah("#### BATU GUNTING KERTAS #####", 8);
        go(X_MENU, 10);
        printf("1 untuk Batu");
        go(X_MENU, 11);
        printf("2 untuk Kertas");
        go(X_MENU, 12);
        printf("3 untuk Gunting");
        go(X_MENU, 13);
        printf("9 untuk keluar");
        go(X_MENU, 15);
        printf("Kamu mau pake apa? : ");

        if (!readInt(&pilihan))
            pilihan = -1;

        if (pilihan == 9)
        {
            tengah("Terima Kasih Telah Bermain :D", 17);
            Sleep(1000);
            return;
        }

        if (pilihan < 1 || pilihan > 3)
        {
            tengah("Pilihan tidak valid!", 17);
            Sleep(1000);
            lagi = 'y';
            continue;
        }

        komputer = rand() % 3 + 1;
        snprintf(baris, sizeof(baris), "Komputer: %s!", nama[komputer]);
        tengah(baris, 17);

        if (pilihan == komputer)
            hasil = "Yahh... Seri nih...";
        else if ((pilihan == 1 && komputer == 3) ||
                 (pilihan == 2 && komputer == 1) ||
                 (pilihan == 3 && komputer == 2))
            hasil = "Anda Menang...";
        else
            hasil = "Anda Kalah...";
        tengah(hasil, 18);

        do
        {
            go(X_MENU, 20);
            printf("                                        ");
            go(X_MENU, 20);
            printf("Mau main lagi? (y/t): ");
            readLine(teks, 20);
            lagi = (char)tolower((unsigned char)teks[0]);
            if (lagi != 'y' && lagi != 't')
                tengah("Pilihan tidak valid!", 22);
        } while (lagi != 'y' && lagi != 't');

        if (lagi == 't')
        {
            tengah("Terima Kasih Telah Bermain :D", 22);
            Sleep(1000);
        }
    } while (lagi == 'y');
}

static void barisWarna(int warna, int x, int y, int panjang)
{
    HANDLE layar = GetStdHandle(STD_OUTPUT_HANDLE);
    int i;
    go(x, y);
    for (i = 0; i < panjang; i++)
    {
        SetConsoleTextAttribute(layar, (WORD)warna);
        putchar(' ');
        SetConsoleTextAttribute(layar, WARNA_MENU);
        Sleep(10);
    }
}

void bendera(void)
{
    int tinggi;
    int i;
    int x;
    int y;
    char pilih = 'u';

    system("color b0");

    do
    {
        system("cls");
        tengah("================================", 3);
        tengah("|           Bendera            |", 4);
        tengah("================================", 5);
        go((LEBAR_LAYAR - 25) / 2, 7);
        printf("Masukkan tinggi bendera: ");

        if (!readInt(&tinggi) || tinggi <= 0)
        {
            tengah("Input tidak valid. Masukkan angka positif untuk tinggi bendera.", 9);
            getch();
            pilih = 'u';
            continue;
        }

        x = (LEBAR_LAYAR - tinggi * 6) / 2;
        if (x < 0)
            x = 0;

        for (i = 0; i < tinggi; i++)
            barisWarna(LATAR_MERAH, x, 9 + i, tinggi * 6);
        for (i = 0; i < tinggi; i++)
            barisWarna(LATAR_PUTIH, x, 9 + tinggi + i, tinggi * 6);

        y = 9 + tinggi * 2 + 1;
        go(X_PILIHAN, y);
        printf("U: Ulang");
        go(X_PILIHAN, y + 1);
        printf("X: Exit");

        while (1)
        {
            go(X_PILIHAN, y + 2);
            printf("Pilihan: ");
            pilih = (char)tolower(getch());
            if (pilih == 'u' || pilih == 'x')
                break;
            tengah("Pilihan tidak valid. Tekan U mengulang atau X kembali ke menu.", y + 4);
        }
    } while (pilih == 'u');

    system("cls");
}

static void ketik(const char *teks)
{
    int i;
    for (i = 0; teks[i] != '\0'; i++)
    {
        putchar(teks[i]);
        Sleep(20);
    }
}

void creator(void)
{
    const char *nama[4] = {"Kaleb", "Yerland", "Grace", "Zahra"};
    const char *nim[4] = {"(672026043)", "(672026159)", "(672026085)", "(672026102)"};
    int i;

    system("color 6f");
    ketik("\n\n\t\t\t\t_________________ THE AUTHOR _________________\n");
    ketik("\n\t\t\t\tKELOMPOK : CUTIE\n");

    for (i = 0; i < 4; i++)
    {
        ketik("\n\n\t\t\t\tNAMA \t: ");
        ketik(nama[i]);
        ketik("\n\t\t\t\tNIM \t: ");
        ketik(nim[i]);
        ketik("\n");
    }

    ketik("\n\n\t\t\t\t_________________ THE AUTHOR _________________");
    printf("\n\n\nPress Enter to Continue. . .");
    getch();
    system("cls");
}

void keluar(void)
{
    int i;

    system("color 8f");

    for (i = 46; i <= 68; i++)
    {
        go(i, 12);
        putchar(0xCD);
        Sleep(20);
    }
    for (i = 13; i <= 16; i++)
    {
        go(68, i);
        putchar(0xBA);
        Sleep(20);
    }
    for (i = 68; i >= 46; i--)
    {
        go(i, 17);
        putchar(0xCD);
        Sleep(20);
    }
    for (i = 16; i >= 13; i--)
    {
        go(46, i);
        putchar(0xBA);
        Sleep(20);
    }

    go(48, 13);
    printf("TERIMA KASIH");
    go(51, 15);
    printf("#FTIUKSW2026");

    for (i = 5; i > 0; i--)
    {
        go(47, 22);
        printf("Closing in %d seconds", i);
        Sleep(1000);
    }

    exit(0);
}

static void bacaPin(char *pin)
{
    int n = 0;
    int tombol;
    while (1)
    {
        tombol = getch();
        if (tombol == 0 || tombol == 224)
        {
            getch();
            continue;
        }
        if (tombol == 13 && n == 6)
            break;
        if (tombol == 8 && n > 0)
        {
            n--;
            printf("\b \b");
        }
        else if (tombol >= '0' && tombol <= '9' && n < 6)
        {
            pin[n] = (char)tombol;
            n++;
            printf("*");
        }
    }
    pin[n] = '\0';
    printf("\n");
}

static int cariNasabah(const char *nama)
{
    int i;
    for (i = 0; i < jumlahNasabah; i++)
        if (strcmp(data[i].nama, nama) == 0)
            return i;
    return -1;
}

static int gagal(const char *pesan)
{
    printf("\n\t\t\t\t%s\n", pesan);
    printf("\n\t\t\t\tTekan ENTER untuk kembali...");
    waitForEnter();
    return 0;
}

static int tanyaLagi(void)
{
    int pilih;
    while (1)
    {
        puts("\n\t\t\t\tTRANSAKSI ANDA TELAH SELESAI");
        puts("\t\t\t\tAPAKAH ANDA INGIN MEMILIH TRANSAKSI LAINNYA ?");
        puts("\t\t\t\t1. YA");
        puts("\t\t\t\t2. TIDAK");
        printf("\t\t\t\tPilih : ");
        if (!readInt(&pilih))
            pilih = -1;
        if (pilih == 1)
            return 1;
        if (pilih == 2)
            return 0;
        puts("\t\t\t\tPilihan tidak valid!");
    }
}

static int prosesTarik(int i, int jumlahTarik)
{
    if (jumlahTarik <= 0 || jumlahTarik % KELIPATAN != 0)
        return gagal("JUMLAH HARUS KELIPATAN Rp 50.000");
    if (jumlahTarik > LIMIT_TARIK)
        return gagal("JUMLAH MELEBIHI LIMIT PENARIKAN (MAKS Rp 2.500.000)");
    if (data[i].saldo < jumlahTarik)
        return gagal("SALDO ANDA TIDAK CUKUP");

    data[i].saldo = data[i].saldo - jumlahTarik;
    data[i].waktu = time(NULL);
    puts("\n\t\t\t\tPENARIKAN TUNAI BERHASIL");
    printf("\t\t\t\tJumlah penarikan : Rp %d\n", jumlahTarik);
    printf("\t\t\t\tSisa saldo       : Rp %d\n", data[i].saldo);
    printf("\t\t\t\tWaktu transaksi  : %s", ctime(&data[i].waktu));
    return 1;
}

static int penarikanTunai(int i)
{
    int pilih;
    int jumlahTarik;
    int nominal[5] = {100000, 300000, 500000, 1000000, 1500000};

    system("cls");
    puts("\n\n\n\n\t\t\t\t=== PENARIKAN TUNAI ===");
    puts("\t\t\t\tSILAKAN PILIH JUMLAH PENARIKAN");
    puts("\t\t\t\t1. Rp 100.000");
    puts("\t\t\t\t2. Rp 300.000");
    puts("\t\t\t\t3. Rp 500.000");
    puts("\t\t\t\t4. Rp 1.000.000");
    puts("\t\t\t\t5. Rp 1.500.000");
    puts("\t\t\t\t6. JUMLAH LAINNYA");
    puts("\t\t\t\t7. BATAL");
    printf("\n\t\t\t\tPilih : ");

    if (!readInt(&pilih))
        pilih = -1;

    if (pilih >= 1 && pilih <= 5)
        return prosesTarik(i, nominal[pilih - 1]);
    if (pilih == 6)
    {
        printf("\n\t\t\t\tMasukkan jumlah (kelipatan Rp 50.000): ");
        if (!readInt(&jumlahTarik))
            jumlahTarik = 0;
        return prosesTarik(i, jumlahTarik);
    }
    if (pilih == 7)
        return 0;
    return gagal("Pilihan tidak valid!");
}

static int informasiSaldo(int i)
{
    system("cls");
    puts("\n\n\n\n\t\t\t\t=== INFORMASI SALDO ===");
    printf("\t\t\t\tNama nasabah    : %s\n", data[i].nama);
    printf("\t\t\t\tSALDO ANDA      : Rp %d\n", data[i].saldo);
    printf("\t\t\t\tTerakhir update : %s", ctime(&data[i].waktu));
    return 1;
}

static int transfer(int i)
{
    char tujuan[50];
    int t;
    int jumlahKirim;

    system("cls");
    puts("\n\n\n\n\t\t\t\t=== TRANSFER (TRF KE REK BCA) ===");
    printf("\t\t\t\tNama rekening tujuan : ");
    readLine(tujuan, 50);

    t = cariNasabah(tujuan);
    if (t < 0)
        return gagal("REKENING TUJUAN TIDAK DITEMUKAN");
    if (t == i)
        return gagal("TIDAK DAPAT TRANSFER KE REKENING SENDIRI");

    printf("\t\t\t\tJumlah transfer      : ");
    if (!readInt(&jumlahKirim) || jumlahKirim <= 0)
        return gagal("JUMLAH TRANSFER TIDAK VALID");
    if (data[i].saldo < jumlahKirim)
        return gagal("SALDO ANDA TIDAK CUKUP");

    data[i].saldo = data[i].saldo - jumlahKirim;
    data[t].saldo = data[t].saldo + jumlahKirim;
    data[i].waktu = time(NULL);
    data[t].waktu = data[i].waktu;
    puts("\n\t\t\t\tTRANSFER BERHASIL");
    printf("\t\t\t\tKe rekening     : %s\n", data[t].nama);
    printf("\t\t\t\tJumlah transfer : Rp %d\n", jumlahKirim);
    printf("\t\t\t\tSisa saldo      : Rp %d\n", data[i].saldo);
    return 1;
}

static int transaksiLainnya(int i)
{
    int pilih;
    int setoran;

    system("cls");
    puts("\n\n\n\n\t\t\t\t=== TRANSAKSI LAINNYA ===");
    puts("\t\t\t\t1. SETOR TUNAI");
    puts("\t\t\t\t2. KEMBALI KE MENU UTAMA");
    printf("\n\t\t\t\tPilih : ");

    if (!readInt(&pilih))
        pilih = -1;

    if (pilih == 1)
    {
        printf("\n\t\t\t\tMasukkan jumlah setoran : ");
        if (!readInt(&setoran) || setoran <= 0)
            return gagal("JUMLAH SETORAN TIDAK VALID");
        data[i].saldo = data[i].saldo + setoran;
        data[i].waktu = time(NULL);
        puts("\n\t\t\t\tSETOR TUNAI BERHASIL");
        printf("\t\t\t\tSaldo sekarang : Rp %d\n", data[i].saldo);
        return 1;
    }
    if (pilih == 2)
        return 0;
    return gagal("Pilihan tidak valid!");
}

static void menuNasabah(int i)
{
    int pilih;
    int selesai;

    while (1)
    {
        system("color e0");
        system("cls");
        puts("\n\n\n\n\t\t\t\t=== ATM BCA ===");
        printf("\t\t\t\tSelamat datang, %s\n", data[i].nama);
        puts("\t\t\t\tSILAKAN PILIH TRANSAKSI ANDA\n");
        puts("\t\t\t\t1. PENARIKAN TUNAI");
        puts("\t\t\t\t2. INFORMASI SALDO");
        puts("\t\t\t\t3. TRANSFER");
        puts("\t\t\t\t4. TRANSAKSI LAINNYA");
        puts("\t\t\t\t5. SELESAI (KELUARKAN KARTU)");
        printf("\n\t\t\t\tPilih : ");

        if (!readInt(&pilih))
            pilih = -1;

        selesai = 0;
        if (pilih == 1)
            selesai = penarikanTunai(i);
        else if (pilih == 2)
            selesai = informasiSaldo(i);
        else if (pilih == 3)
            selesai = transfer(i);
        else if (pilih == 4)
            selesai = transaksiLainnya(i);
        else if (pilih == 5)
        {
            system("cls");
            puts("\n\n\n\n\t\t\t\tSILAKAN AMBIL KARTU ANDA");
            puts("\t\t\t\tTERIMA KASIH");
            printf("\n\t\t\t\tTekan ENTER untuk lanjut...");
            waitForEnter();
            return;
        }
        else
            gagal("Pilihan tidak valid!");

        if (selesai == 1 && tanyaLagi() == 0)
        {
            system("cls");
            puts("\n\n\n\n\t\t\t\tSILAKAN AMBIL KARTU ANDA");
            puts("\t\t\t\tTERIMA KASIH");
            printf("\n\t\t\t\tTekan ENTER untuk lanjut...");
            waitForEnter();
            return;
        }
    }
}

static void bukaRekening(void)
{
    struct Nasabah baru;

    system("color e0");
    system("cls");
    puts("\n\n\n\n\t\t\t\t=== BUKA REKENING BARU ===");

    if (jumlahNasabah >= MAKS_NASABAH)
    {
        gagal("Data nasabah penuh!");
        return;
    }

    printf("\t\t\t\tMasukkan nama nasabah    : ");
    readLine(baru.nama, 50);

    if (cariNasabah(baru.nama) >= 0)
    {
        gagal("Nama nasabah sudah terdaftar!");
        return;
    }

    printf("\t\t\t\tBuat PIN (6 digit angka) : ");
    bacaPin(baru.pin);

    do
    {
        printf("\t\t\t\tMasukkan saldo awal      : ");
    } while (!readInt(&baru.saldo) || baru.saldo < 0);

    baru.salahPin = 0;
    baru.blokir = 0;
    baru.waktu = time(NULL);
    data[jumlahNasabah] = baru;
    jumlahNasabah++;

    printf("\n\t\t\t\tRekening atas nama '%s' berhasil dibuat!\n", baru.nama);
    printf("\n\t\t\t\tTekan ENTER untuk kembali ke menu...");
    waitForEnter();
}

static void lihatSemua(void)
{
    int i;

    system("color 3f");
    system("cls");
    puts("\n\n\n\n\t\t\t\t=== DAFTAR NASABAH ===");

    if (jumlahNasabah == 0)
        puts("\t\t\t\tBelum ada nasabah.");
    else
    {
        puts("\t\t\t________________________________________________________");
        puts("\t\t\t| No | Nama Nasabah         | Saldo          | Status  |");
        puts("\t\t\t````````````````````````````````````````````````````````");
        for (i = 0; i < jumlahNasabah; i++)
            printf("\t\t\t| %-2d | %-20s | Rp%-12d | %-7s |\n",
                   i + 1, data[i].nama, data[i].saldo,
                   data[i].blokir ? "BLOKIR" : "AKTIF");
        puts("\t\t\t________________________________________________________");
    }

    printf("\n\t\t\t\tTekan ENTER untuk kembali ke menu...");
    waitForEnter();
}

static void masukkanKartu(void)
{
    char nama[50];
    char pin[7];
    int i;

    system("color e0");
    system("cls");
    puts("\n\n\n\n\t\t\t\t=== ATM BCA ===");
    puts("\t\t\t\tSILAKAN MASUKKAN KARTU ATM ANDA");
    printf("\t\t\t\tNama pemilik kartu   : ");
    readLine(nama, 50);

    i = cariNasabah(nama);
    if (i >= 0 && data[i].blokir == 1)
    {
        gagal("KARTU ANDA DIBLOKIR, SILAKAN HUBUNGI BANK");
        return;
    }

    printf("\t\t\t\tMasukkan 6 digit PIN : ");
    bacaPin(pin);

    if (i >= 0 && strcmp(data[i].pin, pin) == 0)
    {
        data[i].salahPin = 0;
        menuNasabah(i);
        return;
    }

    if (i >= 0)
    {
        data[i].salahPin++;
        if (data[i].salahPin >= BATAS_SALAH)
        {
            data[i].blokir = 1;
            gagal("PIN SALAH 3 KALI, KARTU ANDA DIBLOKIR");
        }
        else
        {
            printf("\n\t\t\t\tPIN SALAH, KESEMPATAN TERSISA : %d\n", BATAS_SALAH - data[i].salahPin);
            printf("\n\t\t\t\tTekan ENTER untuk kembali...");
            waitForEnter();
        }
    }
    else
        gagal("Nama atau PIN salah!");
}

static void tutupRekening(void)
{
    char nama[50];
    char pin[7];
    int i, j;

    system("color 4f");
    system("cls");
    puts("\n\n\n\n\t\t\t\t=== TUTUP REKENING ===");
    printf("\t\t\t\tMasukkan nama        : ");
    readLine(nama, 50);
    printf("\t\t\t\tMasukkan 6 digit PIN : ");
    bacaPin(pin);

    i = cariNasabah(nama);
    if (i < 0 || data[i].blokir == 1 || strcmp(data[i].pin, pin) != 0)
    {
        gagal("Nama atau PIN salah, atau kartu diblokir! Rekening tidak ditutup.");
        return;
    }

    for (j = i; j < jumlahNasabah - 1; j++)
        data[j] = data[j + 1];
    jumlahNasabah--;

    printf("\n\t\t\t\tRekening '%s' berhasil ditutup!\n", nama);
    printf("\n\t\t\t\tTekan ENTER untuk kembali...");
    waitForEnter();
}

void nasabah(void)
{
    int pilih;

    while (1)
    {
        system("cls");
        system("color e0");
        puts("\n\n\n\n\n\n\n\n\n");
        puts("\t\t\t\t\t|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|");
        puts("\t\t\t\t\t|                        ATM BCA                      |");
        puts("\t\t\t\t\t|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|");
        puts("\t\t\t\t\t|               1. BUKA REKENING BARU                 |");
        puts("\t\t\t\t\t|               2. MASUKAN KARTU ATM                  |");
        puts("\t\t\t\t\t|               3. LIHAT NASABAH                      |");
        puts("\t\t\t\t\t|               4. TUTUP REKENING                     |");
        puts("\t\t\t\t\t|               5. EXIT                               |");
        puts("\t\t\t\t\t|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|");
        printf("\n\t\t\t\t\tPilih menu: ");

        if (!readInt(&pilih))
            pilih = -1;

        if (pilih == 1)
            bukaRekening();
        else if (pilih == 2)
            masukkanKartu();
        else if (pilih == 3)
            lihatSemua();
        else if (pilih == 4)
            tutupRekening();
        else if (pilih == 5)
        {
            system("cls");
            puts("\n\n\n\n\t\t\t\tTerima kasih telah menggunakan ATM!");
            return;
        }
        else
            gagal("Pilihan tidak valid!");
    }
}

void opsi(void)
{
    int pilihan;

    while (1)
    {
        system("color e0");
        system("cls");
        puts("\n\n\n\n\n\n\n\n\n");
        puts("\t\t\t\t\t|---------------------------|-------------------------|");
        puts("\t\t\t\t\t|                    KELOMPOK CUTIE                   |");
        puts("\t\t\t\t\t|---------------------------|-------------------------|");
        puts("\t\t\t\t\t|               WHICH ONE TO CHOOSE:                  |");
        puts("\t\t\t\t\t|               1. ATM                                |");
        puts("\t\t\t\t\t|               2. BATU GUNTING KERTAS                |");
        puts("\t\t\t\t\t|               3. BENDERA                            |");
        puts("\t\t\t\t\t|               4. AUTHOR                             |");
        puts("\t\t\t\t\t|               5. RUMAH POLA                         |");
        puts("\t\t\t\t\t|               6. EXIT                               |");
        puts("\t\t\t\t\t|---------------------------|-------------------------|");
        printf("\t\t\t\t\tPilihan : ");

        if (!readInt(&pilihan))
            pilihan = -1;

        switch (pilihan)
        {
        case 1:
            system("cls");
            animasi();
            system("cls");
            nasabah();
            break;
        case 2:
            system("cls");
            animasi();
            system("cls");
            suit();
            break;
        case 3:
            system("cls");
            animasi();
            system("cls");
            bendera();
            break;
        case 4:
            system("cls");
            animasi();
            system("cls");
            creator();
            break;
        case 5:
            system("cls");
            animasi();
            system("cls");
            rumah();
            break;
        case 6:
            system("cls");
            keluar();
            break;
        default:
            puts("Pilihan tidak tersedia.");
            Sleep(1000);
            break;
        }
    }
}

void daftar(void)
{
    char user[50];
    char pass[50];

    while (1)
    {
        system("color e0");
        go(41, 16);
        printf("                                   ");
        go(41, 17);
        printf("                                   ");
        go(41, 20);
        printf("                                   ");

        go(51, 16);
        printf("USERNAME : ");
        readLine(user, 50);

        go(51, 17);
        printf("PASSWORD : ");
        bacaPassword(pass);

        if (strcmp(user, "cutie") == 0 && strcmp(pass, "000") == 0)
        {
            go(52, 20);
            printf("Login Berhasil");
            getch();
            system("cls");
            opsi();
            return;
        }
        go(47, 20);
        printf("Username/Password Salah.");
        getch();
    }
}

int main(void)
{
    int i;

    aktifkanWarnaAnsi();

    system("color 2f");
    go(36, 7);
    printf("SELAMAT DATANG DI TR KELOMPOK CUTIEE");

    gambarKotak(29, 11, 51, 1);

    for (i = 0; i <= 50; i++)
    {
        Sleep(35);
        go(49, 9);
        printf("Loading : %d %%", i * 2);
        go(30 + i, 12);
        putchar(0xDB);
    }

    system("cls");
    gambarKotak(40, 10, 36, 11);
    daftar();
    return 0;
}