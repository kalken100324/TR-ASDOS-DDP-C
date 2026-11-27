// ============================================================
// cutie.h  -  HEADER BERSAMA
// Tugas Rancang Kelompok "CUTIE"
// Anggota: Kaleb, Yerland, Grace, Zahra
//
// Fungsi file ini: berisi "daftar nama fungsi" (prototype) supaya
// 4 file .c bisa saling memanggil fungsi satu sama lain.
// Di sini tidak ada logika program.
// ============================================================

#ifndef CUTIE_H // jika CUTIE_H belum pernah didefinisikan...
#define CUTIE_H // ...definisikan, supaya file ini tidak terbaca dua kali

#include <conio.h>   // getch (baca tombol tanpa Enter)
#include <ctype.h>   // tolower (ubah huruf besar jadi kecil)
#include <stdio.h>   // printf, puts, fgets, putchar
#include <stdlib.h>  // system, rand, srand, exit
#include <string.h>  // strlen, strcmp, strcpy, strcspn
#include <time.h>    // time, ctime (waktu)
#include <windows.h> // Sleep, SetConsoleCursorPosition, warna konsol

// ---------- milik KALEB (kaleb_main.c) ----------
void go(int x, int y);                 // pindahkan kursor ke kolom x, baris y
int readInt(int *hasil);               // baca angka; return 1 jika valid, 0 jika tidak
void readLine(char *teks, int ukuran); // baca satu baris teks (tidak boleh kosong)
void waitForEnter(void);               // tunggu pengguna menekan Enter
void animasi(void);                    // tampilan "Loading..."
void daftar(void);                     // layar login
void opsi(void);                       // menu utama

// ---------- milik YERLAND (yerland_rumah_suit.c) ----------
void rumah(void); // menu 1 : Rumah Pola
void suit(void);  // menu 3 : Batu Gunting Kertas

// ---------- milik GRACE (grace_bendera_author_exit.c) ----------
void bendera(void); // menu 4 : Bendera Merah Putih
void creator(void); // menu 6 : Author
void keluar(void);  // menu 7 : Exit

// ---------- milik ZAHRA (zahra_atm.c) ----------
void nasabah(void); // menu 9 : ATM gaya BCA

#endif // akhir dari #ifndef CUTIE_H

// gcc grace.c kaleb.c yerland.c zahra.c -o program.exe
// .\program.exe
