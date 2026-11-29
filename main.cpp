#include "overcooked.h"

int main() {
    GameState state;
    state.waktuBerjalan = 0;
    state.skor = 0;
    state.orderSukses = 0;
    state.orderGagal = 0;
    state.seed = 12345u;

    OrderQueue Q;
    createQueue(Q);

    int nextId = 1;
    int pilih = -1;

    while (pilih != 0) {
        cout << "Menu Uji Order Queue" << endl;
        cout << "1. Tambah pesanan baru (enqueue)" << endl;
        cout << "2. Sajikan pesanan terdepan (serveFrontOrder)" << endl;
        cout << "3. Majukan waktu / kurangi sisa waktu (advanceTime)" << endl;
        cout << "4. Tampilkan antrean (showQueue)" << endl;
        cout << "5. Tampilkan status skor dan waktu" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilih;

        if (pilih == 1) {
            Order baru;
            baru.idOrder = nextId;
            nextId++;

            cout << "Nama menu: ";
            cin.ignore();
            getline(cin, baru.namaMenu);

            cout << "Sisa waktu: ";
            cin >> baru.sisaWaktu;

            cout << "Skor dasar: ";
            cin >> baru.skorDasar;

            enqueue(Q, baru);
            cout << "Pesanan ID " << baru.idOrder << " masuk ke belakang antrean." << endl;
        } else if (pilih == 2) {
            string menuMasakan;
            int cost;

            cout << "Nama menu yang disajikan: ";
            cin.ignore();
            getline(cin, menuMasakan);

            cout << "Cost waktu penyajian: ";
            cin >> cost;

            serveFrontOrder(Q, menuMasakan, cost, state);
        } else if (pilih == 3) {
            int cost;
            cout << "Berapa satuan waktu yang dilewatkan: ";
            cin >> cost;

            advanceTime(state, Q, cost);
        } else if (pilih == 4) {
            showQueue(Q);
        } else if (pilih == 5) {
            cout << "Waktu berjalan: " << state.waktuBerjalan << endl;
            cout << "Skor saat ini: " << state.skor << endl;
            cout << "Order sukses: " << state.orderSukses << endl;
            cout << "Order gagal: " << state.orderGagal << endl;
        } else if (pilih == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    return 0;
}
