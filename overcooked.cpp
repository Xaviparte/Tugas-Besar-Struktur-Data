#include "overcooked.h"

string toLowerStr(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

int nextRandom(GameState &state, int maxVal) {
    if (maxVal <= 0) {
        return 0;
    }
    state.seed = state.seed * 1103515245u + 12345u;
    return (int)(state.seed % (unsigned int)maxVal);
}

void advanceTime(GameState &state, OrderQueue &Q, int costWaktu) {
    if (costWaktu <= 0) {
        return;
    }
    state.waktuBerjalan += costWaktu;
    tickOrderTimer(Q, costWaktu, state.skor, state.orderGagal);
}

void createQueue(OrderQueue &Q) {
    Q.head = nullptr;
    Q.tail = nullptr;
    Q.count = 0;
}

bool isEmptyQueue(OrderQueue Q) {
    return Q.head == nullptr;
}

ElmOrder* allocateOrder(Order x) {
    ElmOrder* p = new ElmOrder;
    p->info = x;
    p->next = nullptr;
    return p;
}

void enqueue(OrderQueue &Q, Order x) {
    ElmOrder* p = allocateOrder(x);
    if (isEmptyQueue(Q)) {
        Q.head = p;
        Q.tail = p;
    } else {
        Q.tail->next = p;
        Q.tail = p;
    }
    Q.count++;
}

bool dequeue(OrderQueue &Q, Order &out) {
    if (isEmptyQueue(Q)) {
        return false;
    }
    ElmOrder* p = Q.head;
    out = p->info;
    Q.head = Q.head->next;
    if (Q.head == nullptr) {
        Q.tail = nullptr;
    }
    delete p;
    Q.count--;
    return true;
}

void showQueue(OrderQueue Q) {
    cout << "Daftar Antrean Pesanan:" << endl;
    if (isEmptyQueue(Q)) {
        cout << "Antrean kosong." << endl;
        return;
    }

    ElmOrder* p = Q.head;
    int no = 1;
    while (p != nullptr) {
        cout << no << ". ID " << p->info.idOrder
             << " - " << p->info.namaMenu
             << " (Sisa waktu: " << p->info.sisaWaktu
             << ", Skor: " << p->info.skorDasar << ")" << endl;
        p = p->next;
        no++;
    }
}

void tickOrderTimer(OrderQueue &Q, int costWaktu, int &skor, int &orderGagal) {
    if (costWaktu <= 0 || isEmptyQueue(Q)) {
        return;
    }

    ElmOrder* prev = nullptr;
    ElmOrder* curr = Q.head;

    while (curr != nullptr) {
        curr->info.sisaWaktu -= costWaktu;

        if (curr->info.sisaWaktu <= 0) {
            cout << "Pesanan ID " << curr->info.idOrder
                 << " (" << curr->info.namaMenu << ") kehabisan waktu. Skor berkurang 10." << endl;
            skor -= 10;
            orderGagal++;

            ElmOrder* hapus = curr;
            if (prev == nullptr) {
                Q.head = curr->next;
                curr = Q.head;
            } else {
                prev->next = curr->next;
                curr = curr->next;
            }
            if (Q.head == nullptr) {
                Q.tail = nullptr;
            } else if (hapus == Q.tail) {
                Q.tail = prev;
            }
            delete hapus;
            Q.count--;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

bool serveFrontOrder(OrderQueue &Q, string namaMenuMasakan, int costWaktu, GameState &state) {
    if (isEmptyQueue(Q)) {
        cout << "Antrean pesanan kosong." << endl;
        return false;
    }

    if (toLowerStr(Q.head->info.namaMenu) != toLowerStr(namaMenuMasakan)) {
        cout << "Pesanan terdepan adalah " << Q.head->info.namaMenu
             << ", tidak cocok dengan " << namaMenuMasakan << "." << endl;
        return false;
    }

    Order selesai;
    dequeue(Q, selesai);
    state.skor += selesai.skorDasar;
    state.orderSukses++;

    cout << "Pesanan ID " << selesai.idOrder << " (" << selesai.namaMenu
         << ") berhasil disajikan. Skor bertambah " << selesai.skorDasar << "." << endl;

    advanceTime(state, Q, costWaktu);
    return true;
}

void generateRandomOrder(OrderQueue &Q, const KitchenMLL &M, GameState &state, int &nextOrderId, int costWaktu) {
    int totalMenu = 0;
    ElmMenu* p = M.firstMenu;
    while (p != nullptr) {
        totalMenu++;
        p = p->next;
    }

    if (totalMenu == 0) {
        cout << "Belum ada menu yang tersedia." << endl;
        return;
    }

    int target = nextRandom(state, totalMenu);
    p = M.firstMenu;
    for (int i = 0; i < target; i++) {
        p = p->next;
    }

    Order baru;
    baru.idOrder = nextOrderId;
    nextOrderId++;
    baru.namaMenu = p->info.namaMenu;
    baru.sisaWaktu = 20 + nextRandom(state, 16);
    baru.skorDasar = p->info.skorMenu;

    enqueue(Q, baru);
    cout << "Pesanan baru masuk: ID " << baru.idOrder << " - " << baru.namaMenu
         << " (Sisa waktu: " << baru.sisaWaktu << ", Skor: " << baru.skorDasar << ")" << endl;

    advanceTime(state, Q, costWaktu);
}
