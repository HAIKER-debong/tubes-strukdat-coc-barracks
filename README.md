

\# Clash of Clans - Barracks \& Army Camp Simulator



Simulasi berbasis konsol (CLI) yang mereplikasi mekanik \*Troop Training \& Barracks Progression\* dari game \*\*Clash of Clans\*\*. Proyek ini dibuat menggunakan bahasa \*\*C++\*\* untuk memenuhi Tugas Besar mata kuliah \*\*Struktur Data\*\*.



\## Identitas

\- \*\*Nama:\*\* Haikal Fahrezi Adrian Tochari

\- \*\*NIM:\*\* 103042500045

\- \*\*Program Studi:\*\* S1 Informatika PJJ - Telkom University

\- \*\*Mata Kuliah:\*\* Struktur Data



\## Konsep \& Struktur Data yang Digunakan

1\. \*\*Binary Tree (Nonlinier) — `BarracksTechTree`\*\*

&#x20;  Menyimpan hierarki pembukaan pasukan berdasarkan level \*Barracks\* (\*Barbarian\* -> \*Archer\* / \*Giant\* -> \*Wizard\* / \*Dragon\*), lengkap dengan validasi status \*LOCKED/UNLOCKED\*.

2\. \*\*Queue (Linier, FIFO) — `TrainingQueue`\*\*

&#x20;  Mengelola antrean pelatihan pasukan dengan prinsip \*First-In, First-Out\*. Pasukan yang dimasukkan lebih awal akan diproses terlebih dahulu.

3\. \*\*Singly Linked List (Linier) — `ArmyCamp`\*\*

&#x20;  Menyimpan daftar pasukan yang telah selesai dilatih beserta perhitungan total \*housing space\* terhadap kapasitas maksimal \*Army Camp\*.



\## Fitur Utama

\- \*\*Lihat Pohon Pasukan:\*\* Traversal \*Tree\* untuk menampilkan hierarki pasukan, syarat level \*Barracks\*, biaya \*Elixir\*, waktu latih, dan status buka/kunci.

\- \*\*Latih Pasukan:\*\* Validasi \*unlocked\*, kecukupan \*Elixir\*, dan kapasitas \*Army Camp\* sebelum \*enqueue\* ke antrean pelatihan.

\- \*\*Timer Real-Time \& Fast-Forward:\*\* Waktu pelatihan berkurang otomatis mengikuti waktu nyata (`<ctime>`), sekaligus dilengkapi opsi \*\*Majukan Waktu Simulasi\*\* untuk pengujian cepat.

\- \*\*Upgrade Level Barracks:\*\* Membuka cabang pasukan baru pada \*Tree\* sesuai level \*Barracks\*.

\- \*\*Batalkan Antrean Terakhir:\*\* Membatalkan pesanan terakhir di antrean dan mengembalikan \*Elixir\*.



\## Struktur File

\- `barracks.h` — Definisi ADT/struct dan deklarasi fungsi/prosedur.

\- `barracks.cpp` — Implementasi primitif Tree, Queue, Army Camp, dan logika mekanik \*Clash of Clans\*.

\- `main.cpp` — Antarmuka menu interaktif console dan integrasi simulasi.



\## Cara Menjalankan

\### Menggunakan Code::Blocks

1\. Buka file project `tubes-strukdat-coc-barracks.cbp`.

2\. Tekan \*\*`F9`\*\* (\*Build and Run\*).



\### Menggunakan Compiler GCC/G++ (Terminal)

```bash

g++ main.cpp barracks.cpp -o coc\_barracks

./coc\_barracks

