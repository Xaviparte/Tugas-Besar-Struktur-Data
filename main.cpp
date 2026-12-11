#include "overcooked.h"

int inputint(string prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            cin.ignore(10000, '\n');
            return val;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input tidak valid, masukkan angka." << endl;
    }
}

string inputline(string prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

void showdashboard(orderqueue q, platestack cleans, platestack dirtys, gamestate state) {
    cout << "\n==========================================" << endl;
    cout << "       OVERCOOKED CONSOLE SIMULATOR       " << endl;
    cout << "==========================================" << endl;
    cout << "Waktu: " << state.waktuberjalan << " dtk"
         << " | Skor: " << state.skor
         << " | Sukses: " << state.ordersukses
         << " | Gagal: " << state.ordergagal << endl;
    showstack(cleans, "Piring Bersih");
    showstack(dirtys, "Piring Kotor ");
    cout << "------------------------------------------" << endl;
    showqueue(q);
    cout << "==========================================" << endl;
}

void menuResepdanbahan(kitchenmll &m) {
    int pil = -1;
    while (pil != 0) {
        cout << "\n--- Manajemen Resep & Bahan ---" << endl;
        cout << "1. Lihat Semua Resep & Komposisi" << endl;
        cout << "2. Lihat Stok Bahan" << endl;
        cout << "3. Lihat Menu yang Siap Dimasak" << endl;
        cout << "4. Tambah Bahan Baru" << endl;
        cout << "5. Restock Bahan" << endl;
        cout << "6. Tambah Menu Baru" << endl;
        cout << "7. Atur Komposisi Bahan pada Menu" << endl;
        cout << "8. Hapus Menu" << endl;
        cout << "9. Hapus Bahan" << endl;
        cout << "0. Kembali" << endl;
        pil = inputint("Pilihan: ");

        if (pil == 1) {
            showAllrecipes(m);
        } else if (pil == 2) {
            showAllingredients(m);
        } else if (pil == 3) {
            showCookablemenus(m);
        } else if (pil == 4) {
            ingredient ing;
            ing.idbahan = inputline("ID Bahan (cth B06): ");
            ing.namabahan = inputline("Nama Bahan: ");
            ing.stok = inputint("Stok Awal: ");
            if (ing.stok < 0) ing.stok = 0;
            if (insertingredient(m, ing)) {
                cout << "Bahan berhasil ditambahkan." << endl;
            } else {
                cout << "Gagal, ID Bahan sudah terdaftar." << endl;
            }
        } else if (pil == 5) {
            showAllingredients(m);
            string id = inputline("Masukkan ID Bahan untuk restock: ");
            int jml = inputint("Jumlah tambahan stok: ");
            if (restockingredient(m, id, jml)) {
                cout << "Stok berhasil ditambahkan." << endl;
            } else {
                cout << "Gagal, ID Bahan tidak ditemukan atau jumlah <= 0." << endl;
            }
        } else if (pil == 6) {
            menu menubaru;
            menubaru.idmenu = inputline("ID Menu (cth M04): ");
            menubaru.namamenu = inputline("Nama Menu: ");
            menubaru.durasimasak = inputint("Durasi Masak (detik): ");
            menubaru.skormenu = inputint("Skor Dasar Menu: ");
            if (menubaru.durasimasak <= 0) menubaru.durasimasak = 5;
            if (menubaru.skormenu <= 0) menubaru.skormenu = 30;
            if (insertmenu(m, menubaru)) {
                cout << "Menu berhasil ditambahkan. Atur komposisi bahannya di menu 7." << endl;
            } else {
                cout << "Gagal, ID atau Nama Menu sudah terdaftar." << endl;
            }
        } else if (pil == 7) {
            showAllrecipes(m);
            showAllingredients(m);
            string idm = inputline("ID Menu: ");
            string idb = inputline("ID Bahan: ");
            int qty = inputint("Jumlah bahan yang dibutuhkan: ");
            if (connectMenuingredient(m, idm, idb, qty)) {
                cout << "Relasi menu dan bahan berhasil disimpan." << endl;
            } else {
                cout << "Gagal, pastikan ID Menu dan ID Bahan valid serta qty > 0." << endl;
            }
        } else if (pil == 8) {
            showAllrecipes(m);
            string idm = inputline("ID Menu yang akan dihapus: ");
            if (deletemenu(m, idm)) {
                cout << "Menu beserta relasinya berhasil dihapus." << endl;
            } else {
                cout << "Menu tidak ditemukan." << endl;
            }
        } else if (pil == 9) {
            showAllingredients(m);
            string idb = inputline("ID Bahan yang akan dihapus: ");
            if (deleteingredient(m, idb)) {
                cout << "Bahan beserta seluruh relasinya berhasil dihapus." << endl;
            } else {
                cout << "Bahan tidak ditemukan." << endl;
            }
        }
    }
}

int main() {
    kitchenmll kitchen;
    orderqueue orderq;
    platestack cleanplates, dirtyplates;
    leaderboardlist leaderboard;
    gamestate state;

    createmll(kitchen);
    createqueue(orderq);
    createstack(cleanplates);
    createstack(dirtyplates);
    createleaderboard(leaderboard);
    state.seed = 20261211u;

    int nextorderid = 101;
    initDefaultkitchen(kitchen, orderq, cleanplates, dirtyplates, state, nextorderid);

    int pilihan = -1;
    while (pilihan != 0) {
        showdashboard(orderq, cleanplates, dirtyplates, state);
        cout << "1. Terima Pesanan Baru (Random Order)" << endl;
        cout << "2. Masak & Sajikan Pesanan Terdepan" << endl;
        cout << "3. Cuci Piring Kotor" << endl;
        cout << "4. Manajemen Resep & Stok Bahan" << endl;
        cout << "5. Tunggu / Lewati Waktu 5 Detik" << endl;
        cout << "6. Lihat Leaderboard" << endl;
        cout << "7. Akhiri Shift & Simpan Skor ke Leaderboard" << endl;
        cout << "0. Keluar" << endl;
        pilihan = inputint("Pilihan: ");

        if (pilihan == 1) {
            generateRandomorder(orderq, kitchen, state, nextorderid, 2);
        } else if (pilihan == 2) {
            if (isEmptyqueue(orderq)) {
                cout << "Tidak ada pesanan di antrean." << endl;
                continue;
            }
            if (isEmptystack(cleanplates)) {
                cout << "Piring bersih habis, cuci piring kotor dulu di menu 3." << endl;
                continue;
            }

            cout << "Pesanan terdepan saat ini: " << orderq.head->info.namamenu << endl;
            showCookablemenus(kitchen);
            string nama = inputline("Masukkan nama menu yang akan dimasak: ");
            elmmenu* mn = searchMenubyname(kitchen, nama);

            if (mn == nullptr) {
                cout << "Menu tidak ditemukan di daftar resep." << endl;
                continue;
            }
            if (toLowerstr(orderq.head->info.namamenu) != toLowerstr(mn->info.namamenu)) {
                cout << "Pesanan terdepan adalah " << orderq.head->info.namamenu
                     << ", selesaikan sesuai urutan antrean." << endl;
                continue;
            }
            if (!canCookmenu(kitchen, mn->info.namamenu)) {
                cout << "Bahan tidak cukup untuk memasak " << mn->info.namamenu << "." << endl;
                continue;
            }

            // Urutan proses: potong stok -> pakai piring bersih -> sajikan order terdepan
            consumeingredients(kitchen, mn->info.namamenu, mn->info.durasimasak, orderq, state);

            int idpiring = -1;
            usePlateforserving(cleanplates, dirtyplates, idpiring, 1, orderq, state);
            cout << "Piring P" << idpiring << " dipakai menyajikan lalu masuk ke tumpukan kotor." << endl;

            if (!serveFrontorder(orderq, mn->info.namamenu, 1, state)) {
                cout << "Pesanan keburu habis waktu saat proses memasak." << endl;
            }
        } else if (pilihan == 3) {
            if (isEmptystack(dirtyplates)) {
                cout << "Tidak ada piring kotor untuk dicuci." << endl;
                continue;
            }
            int jml = inputint("Mau cuci berapa piring? (3 dtk/piring): ");
            if (jml <= 0) {
                cout << "Jumlah harus lebih dari 0." << endl;
                continue;
            }
            int hasil = washplates(dirtyplates, cleanplates, jml, 3, orderq, state);
            cout << hasil << " piring selesai dicuci (waktu berjalan " << hasil * 3 << " dtk)." << endl;
        } else if (pilihan == 4) {
            menuResepdanbahan(kitchen);
        } else if (pilihan == 5) {
            cout << "Waktu berjalan 5 detik..." << endl;
            advancetime(state, orderq, 5);
        } else if (pilihan == 6) {
            showleaderboard(leaderboard);
        } else if (pilihan == 7) {
            string namapemain = inputline("Masukkan nama pemain untuk Leaderboard: ");
            if (namapemain == "") namapemain = "Chef Anonim";
            recordGametoleaderboard(leaderboard, namapemain, state);
            cout << "Skor berhasil disimpan." << endl;
            showleaderboard(leaderboard);

            int ulang = inputint("Mulai shift dapur baru? (1 = Ya, 0 = Tetap di sesi ini): ");
            if (ulang == 1) {
                initDefaultkitchen(kitchen, orderq, cleanplates, dirtyplates, state, nextorderid);
                cout << "Dapur telah direset untuk shift baru." << endl;
            }
        }
    }

    cout << "\nSimulasi selesai. Skor terakhir: " << state.skor << endl;
    return 0;
}
