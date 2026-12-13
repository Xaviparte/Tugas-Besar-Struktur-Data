# Overcooked Console Simulator
Aplikasi simulasi dapur berbasis console dalam bahasa C++ yang mereplikasi mekanik dasar game Overcooked. Seluruh struktur data dibuat manual menggunakan pointer dan memori dinamis tanpa memakai container siap pakai dari pustaka standar seperti queue, stack, vector, maupun string.

# Anggota Kelompok
## Zasqia Alfiqriah (103052500011)

## Syifa Rahim (103052500082)

## Michael Xavier Parthenios Bakowatun (103052500094)

# Fitur Program
Inisialisasi dan reset sesi dapur: menyiapkan data awal bahan, menu, relasi resep, piring bersih dan kotor, pesanan awal, serta status permainan.

Dashboard dapur: menampilkan waktu berjalan, skor, jumlah pesanan sukses dan gagal, tumpukan piring bersih serta kotor dari posisi paling atas, dan daftar antrean pesanan aktif beserta sisa waktunya.

Pesanan acak dan pengaturan waktu: menambahkan pesanan baru secara acak dari menu yang ada dengan batas waktu tunggu tertentu. Setiap aksi berwaktu mengurangi sisa waktu pesanan, dan pesanan yang habis waktunya akan mengurangi skor 10 poin, menambah jumlah pesanan gagal, lalu dihapus dari antrean.

Masak dan sajikan pesanan terdepan: mengecek kesesuaian nama menu dengan pesanan paling depan, kecukupan stok bahan, dan ketersediaan piring bersih, lalu mengurangi stok bahan, memindahkan piring bersih ke tumpukan kotor, dan menyelesaikan pesanan.

Cuci piring kotor: memindahkan piring dari tumpukan kotor ke tumpukan bersih secara LIFO, mengubah statusnya menjadi bersih, dan memajukan waktu.

Manajemen resep dan stok bahan: melihat daftar resep beserta komposisinya, melihat stok bahan, melihat menu yang siap dimasak, menambah bahan atau menu baru, menambah stok bahan, mengatur relasi bahan pada menu, serta menghapus menu atau bahan.

Leaderboard: menyimpan dan menampilkan peringkat pemain secara berurutan dari skor tertinggi (serta jumlah pesanan sukses jika skor sama), lengkap dengan opsi memulai shift baru.

# Struktur Data
Order Queue (FIFO): singly linked list dengan head, tail, dan count untuk mengatur antrean pesanan agar dilayani sesuai urutan masuk sebelum waktunya habis.

Plate Stack (LIFO): dua stack terpisah untuk piring bersih dan piring kotor dengan top dan count karena piring diambil dan ditumpuk dari bagian paling atas.

Recipe & Ingredient (Multi Linked List): relasi many-to-many antara menu dan bahan baku melalui node relasi yang menyimpan pointer ke bahan dan jumlah kebutuhan tiap bahan.

Leaderboard (Singly Linked List terurut): menyimpan rekap skor pemain secara terurut menurun agar hasil permainan langsung masuk ke posisi peringkat yang sesuai.

Game State & Helper: menyimpan status sesi permainan serta fungsi bantu manipulasi array char[] (copyStr dan isEqual) dan pembangkit angka acak berbasis seed.

# Berkas Proyek
overcooked.cbp : file proyek Code::Blocks

overcooked.h : deklarasi struct, ADT, dan prototipe fungsi/prosedur

overcooked.cpp : implementasi fungsi dan prosedur struktur data serta logika permainan

main.cpp : menu utama di console dan alur jalannya program

# Cara Menjalankan Program
Buka file overcooked.cbp menggunakan Code::Blocks.

Pastikan overcooked.h, overcooked.cpp, dan main.cpp berada di dalam proyek yang sama.

Tekan Build and Run (F9) untuk mengompilasi dan menjalankan program.

Catatan: saat memasukkan nama bahan, nama menu, atau nama pemain di console, ketik tanpa spasi karena pembacaan input menggunakan cin >>.
