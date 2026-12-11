#include "overcooked.h"

<<<<<<< HEAD
string toLowerstr(string s) {
=======
string toLowerStr(string s) {
>>>>>>> 9d6c82e70c80b0d794e7d73022e7ced098a72494
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

<<<<<<< HEAD
// LCG sederhana untuk random angka tanpa library tambahan
int nextrandom(gamestate &state, int maxval) {
    if (maxval <= 0) {
        return 0;
    }
    state.seed = state.seed * 1103515245u + 12345u;
    return (int)(state.seed % (unsigned int)maxval);
}

void advancetime(gamestate &state, orderqueue &q, int costwaktu) {
    if (costwaktu <= 0) {
        return;
    }
    state.waktuberjalan += costwaktu;
    tickOrdertimer(q, costwaktu, state.skor, state.ordergagal);
}

void createqueue(orderqueue &q) {
    q.head = nullptr;
    q.tail = nullptr;
    q.count = 0;
}

bool isEmptyqueue(orderqueue q) {
    return q.head == nullptr;
}

elmorder* allocateorder(order x) {
    elmorder* p = new elmorder;
=======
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
>>>>>>> 9d6c82e70c80b0d794e7d73022e7ced098a72494
    p->info = x;
    p->next = nullptr;
    return p;
}

<<<<<<< HEAD
void enqueue(orderqueue &q, order x) {
    elmorder* p = allocateorder(x);
    if (isEmptyqueue(q)) {
        q.head = p;
        q.tail = p;
    } else {
        q.tail->next = p;
        q.tail = p;
    }
    q.count++;
}

bool dequeue(orderqueue &q, order &out) {
    if (isEmptyqueue(q)) {
        return false;
    }
    elmorder* p = q.head;
    out = p->info;
    q.head = q.head->next;
    if (q.head == nullptr) {
        q.tail = nullptr;
    }
    delete p;
    q.count--;
    return true;
}

void showqueue(orderqueue q) {
    cout << "Daftar Antrean Pesanan:" << endl;
    if (isEmptyqueue(q)) {
=======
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
>>>>>>> 9d6c82e70c80b0d794e7d73022e7ced098a72494
        cout << "Antrean kosong." << endl;
        return;
    }

<<<<<<< HEAD
    elmorder* p = q.head;
    int no = 1;
    while (p != nullptr) {
        cout << no << ". ID " << p->info.idorder
             << " - " << p->info.namamenu
             << " (Sisa waktu: " << p->info.sisawaktu
             << " dtk, Skor: " << p->info.skordasar << ")" << endl;
=======
    ElmOrder* p = Q.head;
    int no = 1;
    while (p != nullptr) {
        cout << no << ". ID " << p->info.idOrder
             << " - " << p->info.namaMenu
             << " (Sisa waktu: " << p->info.sisaWaktu
             << ", Skor: " << p->info.skorDasar << ")" << endl;
>>>>>>> 9d6c82e70c80b0d794e7d73022e7ced098a72494
        p = p->next;
        no++;
    }
}

<<<<<<< HEAD
void tickOrdertimer(orderqueue &q, int costwaktu, int &skor, int &ordergagal) {
    if (costwaktu <= 0 || isEmptyqueue(q)) {
        return;
    }

    elmorder* prev = nullptr;
    elmorder* curr = q.head;

    while (curr != nullptr) {
        curr->info.sisawaktu -= costwaktu;

        if (curr->info.sisawaktu <= 0) {
            cout << "Pesanan ID " << curr->info.idorder
                 << " (" << curr->info.namamenu << ") kehabisan waktu. Skor berkurang 10." << endl;
            skor -= 10;
            ordergagal++;

            // Hapus node expired dan sambung ulang pointer antrean
            elmorder* hapus = curr;
            if (prev == nullptr) {
                q.head = curr->next;
                curr = q.head;
=======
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
>>>>>>> 9d6c82e70c80b0d794e7d73022e7ced098a72494
            } else {
                prev->next = curr->next;
                curr = curr->next;
            }
<<<<<<< HEAD
            if (q.head == nullptr) {
                q.tail = nullptr;
            } else if (hapus == q.tail) {
                q.tail = prev;
            }
            delete hapus;
            q.count--;
=======
            if (Q.head == nullptr) {
                Q.tail = nullptr;
            } else if (hapus == Q.tail) {
                Q.tail = prev;
            }
            delete hapus;
            Q.count--;
>>>>>>> 9d6c82e70c80b0d794e7d73022e7ced098a72494
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

<<<<<<< HEAD
bool serveFrontorder(orderqueue &q, string namamenumasakan, int costwaktu, gamestate &state) {
    if (isEmptyqueue(q)) {
=======
bool serveFrontOrder(OrderQueue &Q, string namaMenuMasakan, int costWaktu, GameState &state) {
    if (isEmptyQueue(Q)) {
>>>>>>> 9d6c82e70c80b0d794e7d73022e7ced098a72494
        cout << "Antrean pesanan kosong." << endl;
        return false;
    }

<<<<<<< HEAD
    if (toLowerstr(q.head->info.namamenu) != toLowerstr(namamenumasakan)) {
        cout << "Pesanan terdepan adalah " << q.head->info.namamenu
             << ", tidak cocok dengan " << namamenumasakan << "." << endl;
        return false;
    }

    order selesai;
    dequeue(q, selesai);
    state.skor += selesai.skordasar;
    state.ordersukses++;

    cout << "Pesanan ID " << selesai.idorder << " (" << selesai.namamenu
         << ") berhasil disajikan. Skor bertambah " << selesai.skordasar << "." << endl;

    advancetime(state, q, costwaktu);
    return true;
}

void generateRandomorder(orderqueue &q, const kitchenmll &m, gamestate &state, int &nextorderid, int costwaktu) {
    int totalmenu = 0;
    elmmenu* p = m.firstmenu;
    while (p != nullptr) {
        totalmenu++;
        p = p->next;
    }

    if (totalmenu == 0) {
=======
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
>>>>>>> 9d6c82e70c80b0d794e7d73022e7ced098a72494
        cout << "Belum ada menu yang tersedia." << endl;
        return;
    }

<<<<<<< HEAD
    int target = nextrandom(state, totalmenu);
    p = m.firstmenu;
=======
    int target = nextRandom(state, totalMenu);
    p = M.firstMenu;
>>>>>>> 9d6c82e70c80b0d794e7d73022e7ced098a72494
    for (int i = 0; i < target; i++) {
        p = p->next;
    }

<<<<<<< HEAD
    order baru;
    baru.idorder = nextorderid;
    nextorderid++;
    baru.namamenu = p->info.namamenu;
    baru.sisawaktu = 25 + nextrandom(state, 16);
    baru.skordasar = p->info.skormenu;

    enqueue(q, baru);
    cout << "Pesanan baru masuk: ID " << baru.idorder << " - " << baru.namamenu
         << " (Sisa waktu: " << baru.sisawaktu << " dtk, Skor: " << baru.skordasar << ")" << endl;

    advancetime(state, q, costwaktu);
}

void createstack(platestack &s) {
    s.top = nullptr;
    s.count = 0;
}

bool isEmptystack(platestack s) {
    return s.top == nullptr;
}

elmplate* allocateplate(plate x) {
    elmplate* p = new elmplate;
    p->info = x;
    p->next = nullptr;
    return p;
}

void push(platestack &s, plate x) {
    elmplate* p = allocateplate(x);
    p->next = s.top;
    s.top = p;
    s.count++;
}

bool pop(platestack &s, plate &out) {
    if (isEmptystack(s)) {
        return false;
    }
    elmplate* p = s.top;
    out = p->info;
    s.top = p->next;
    delete p;
    s.count--;
    return true;
}

bool peektop(platestack s, plate &out) {
    if (isEmptystack(s)) {
        return false;
    }
    out = s.top->info;
    return true;
}

void showstack(platestack s, string label) {
    cout << label << " (Total: " << s.count << "): ";
    if (isEmptystack(s)) {
        cout << "Kosong" << endl;
        return;
    }
    cout << "TOP -> ";
    elmplate* p = s.top;
    while (p != nullptr) {
        cout << "[P" << p->info.idplate << ":" << p->info.status << "]";
        if (p->next != nullptr) {
            cout << " -> ";
        }
        p = p->next;
    }
    cout << endl;
}

int washplates(platestack &dirtystack, platestack &cleanstack, int jumlah, int costwaktu, orderqueue &q, gamestate &state) {
    int washed = 0;
    while (washed < jumlah && !isEmptystack(dirtystack)) {
        plate p;
        pop(dirtystack, p);
        p.status = "Bersih";
        push(cleanstack, p);
        washed++;
    }
    if (washed > 0 && costwaktu > 0) {
        advancetime(state, q, washed * costwaktu);
    }
    return washed;
}

bool usePlateforserving(platestack &cleanstack, platestack &dirtystack, int &usedplateid, int costwaktu, orderqueue &q, gamestate &state) {
    if (isEmptystack(cleanstack)) {
        return false;
    }
    plate p;
    pop(cleanstack, p);
    usedplateid = p.idplate;
    p.status = "Kotor";
    push(dirtystack, p);
    advancetime(state, q, costwaktu);
    return true;
}

void createmll(kitchenmll &m) {
    m.firstmenu = nullptr;
    m.firstingredient = nullptr;
}

elmmenu* allocatemenu(menu x) {
    elmmenu* p = new elmmenu;
    p->info = x;
    p->firstrelasi = nullptr;
    p->next = nullptr;
    return p;
}

elmingredient* allocateingredient(ingredient x) {
    elmingredient* p = new elmingredient;
    p->info = x;
    p->next = nullptr;
    return p;
}

elmrelasi* allocaterelasi(elmingredient* ptrbahan, int qty) {
    elmrelasi* r = new elmrelasi;
    r->ptrbahan = ptrbahan;
    r->qtybutuh = qty;
    r->next = nullptr;
    return r;
}

elmmenu* searchMenubyid(kitchenmll m, string idmenu) {
    elmmenu* p = m.firstmenu;
    string target = toLowerstr(idmenu);
    while (p != nullptr) {
        if (toLowerstr(p->info.idmenu) == target) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

elmmenu* searchMenubyname(kitchenmll m, string namamenu) {
    elmmenu* p = m.firstmenu;
    string target = toLowerstr(namamenu);
    while (p != nullptr) {
        if (toLowerstr(p->info.namamenu) == target) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

elmingredient* searchIngredientbyid(kitchenmll m, string idbahan) {
    elmingredient* p = m.firstingredient;
    string target = toLowerstr(idbahan);
    while (p != nullptr) {
        if (toLowerstr(p->info.idbahan) == target) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

bool insertmenu(kitchenmll &m, menu x) {
    if (searchMenubyid(m, x.idmenu) != nullptr || searchMenubyname(m, x.namamenu) != nullptr) {
        return false;
    }
    elmmenu* p = allocatemenu(x);
    if (m.firstmenu == nullptr) {
        m.firstmenu = p;
    } else {
        elmmenu* last = m.firstmenu;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = p;
    }
    return true;
}

bool insertingredient(kitchenmll &m, ingredient x) {
    if (searchIngredientbyid(m, x.idbahan) != nullptr) {
        return false;
    }
    elmingredient* p = allocateingredient(x);
    if (m.firstingredient == nullptr) {
        m.firstingredient = p;
    } else {
        elmingredient* last = m.firstingredient;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = p;
    }
    return true;
}

bool connectMenuingredient(kitchenmll &m, string idmenu, string idbahan, int qty) {
    elmmenu* mn = searchMenubyid(m, idmenu);
    elmingredient* ing = searchIngredientbyid(m, idbahan);
    if (mn == nullptr || ing == nullptr || qty <= 0) {
        return false;
    }

    elmrelasi* r = mn->firstrelasi;
    while (r != nullptr) {
        if (r->ptrbahan == ing) {
            r->qtybutuh = qty;
            return true;
        }
        r = r->next;
    }

    elmrelasi* baru = allocaterelasi(ing, qty);
    if (mn->firstrelasi == nullptr) {
        mn->firstrelasi = baru;
    } else {
        elmrelasi* last = mn->firstrelasi;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = baru;
    }
    return true;
}

bool restockingredient(kitchenmll &m, string idbahan, int tambahstok) {
    elmingredient* ing = searchIngredientbyid(m, idbahan);
    if (ing == nullptr || tambahstok <= 0) {
        return false;
    }
    ing->info.stok += tambahstok;
    return true;
}

bool deletemenu(kitchenmll &m, string idmenu) {
    elmmenu* curr = m.firstmenu;
    elmmenu* prev = nullptr;
    string target = toLowerstr(idmenu);

    while (curr != nullptr && toLowerstr(curr->info.idmenu) != target) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        return false;
    }

    elmrelasi* r = curr->firstrelasi;
    while (r != nullptr) {
        elmrelasi* delr = r;
        r = r->next;
        delete delr;
    }

    if (prev == nullptr) {
        m.firstmenu = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    return true;
}

bool deleteingredient(kitchenmll &m, string idbahan) {
    elmingredient* curring = m.firstingredient;
    elmingredient* preving = nullptr;
    string target = toLowerstr(idbahan);

    while (curring != nullptr && toLowerstr(curring->info.idbahan) != target) {
        preving = curring;
        curring = curring->next;
    }
    if (curring == nullptr) {
        return false;
    }

    // Putus semua relasi di tiap menu yang menunjuk ke bahan ini
    elmmenu* mn = m.firstmenu;
    while (mn != nullptr) {
        elmrelasi* r = mn->firstrelasi;
        elmrelasi* prevr = nullptr;
        while (r != nullptr) {
            if (r->ptrbahan == curring) {
                elmrelasi* delr = r;
                if (prevr == nullptr) {
                    mn->firstrelasi = r->next;
                } else {
                    prevr->next = r->next;
                }
                r = r->next;
                delete delr;
            } else {
                prevr = r;
                r = r->next;
            }
        }
        mn = mn->next;
    }

    if (preving == nullptr) {
        m.firstingredient = curring->next;
    } else {
        preving->next = curring->next;
    }
    delete curring;
    return true;
}

void showAllingredients(kitchenmll m) {
    cout << "\nStok Bahan Dapur:" << endl;
    if (m.firstingredient == nullptr) {
        cout << "Belum ada data bahan." << endl;
        return;
    }
    elmingredient* p = m.firstingredient;
    while (p != nullptr) {
        cout << "- [" << p->info.idbahan << "] " << p->info.namabahan
             << " | Stok: " << p->info.stok << endl;
        p = p->next;
    }
}

void showAllrecipes(kitchenmll m) {
    cout << "\nDaftar Resep & Komposisi:" << endl;
    if (m.firstmenu == nullptr) {
        cout << "Belum ada menu terdaftar." << endl;
        return;
    }
    elmmenu* mn = m.firstmenu;
    while (mn != nullptr) {
        cout << "- [" << mn->info.idmenu << "] " << mn->info.namamenu
             << " (Masak: " << mn->info.durasimasak << " dtk, Skor: " << mn->info.skormenu << ")" << endl;
        elmrelasi* r = mn->firstrelasi;
        if (r == nullptr) {
            cout << "  Belum ada komposisi bahan." << endl;
        } else {
            while (r != nullptr) {
                cout << "  * " << r->ptrbahan->info.namabahan
                     << " x" << r->qtybutuh
                     << " (Stok: " << r->ptrbahan->info.stok << ")" << endl;
                r = r->next;
            }
        }
        mn = mn->next;
    }
}

bool canCookmenu(kitchenmll m, string namamenu) {
    elmmenu* mn = searchMenubyname(m, namamenu);
    if (mn == nullptr || mn->firstrelasi == nullptr) {
        return false;
    }

    elmrelasi* r = mn->firstrelasi;
    while (r != nullptr) {
        if (r->ptrbahan->info.stok < r->qtybutuh) {
            return false;
        }
        r = r->next;
    }
    return true;
}

bool consumeingredients(kitchenmll &m, string namamenu, int costwaktu, orderqueue &q, gamestate &state) {
    if (!canCookmenu(m, namamenu)) {
        return false;
    }

    elmmenu* mn = searchMenubyname(m, namamenu);
    elmrelasi* r = mn->firstrelasi;
    while (r != nullptr) {
        r->ptrbahan->info.stok -= r->qtybutuh;
        r = r->next;
    }

    advancetime(state, q, costwaktu);
    return true;
}

void showCookablemenus(kitchenmll m) {
    cout << "\nMenu yang Bisa Dimasak (Stok Cukup):" << endl;
    elmmenu* mn = m.firstmenu;
    int count = 0;
    while (mn != nullptr) {
        if (canCookmenu(m, mn->info.namamenu)) {
            cout << "- [" << mn->info.idmenu << "] " << mn->info.namamenu
                 << " (Durasi: " << mn->info.durasimasak << " dtk)" << endl;
            count++;
        }
        mn = mn->next;
    }
    if (count == 0) {
        cout << "Tidak ada menu yang bisa dimasak, restock bahan dulu." << endl;
    }
}

void createleaderboard(leaderboardlist &l) {
    l.head = nullptr;
    l.count = 0;
}

elmleaderboard* allocateleaderboard(leaderboardentry x) {
    elmleaderboard* p = new elmleaderboard;
    p->info = x;
    p->next = nullptr;
    return p;
}

void insertSortedleaderboard(leaderboardlist &l, leaderboardentry x) {
    elmleaderboard* baru = allocateleaderboard(x);

    if (l.head == nullptr ||
        x.skorakhir > l.head->info.skorakhir ||
        (x.skorakhir == l.head->info.skorakhir && x.ordersukses > l.head->info.ordersukses)) {
        baru->next = l.head;
        l.head = baru;
    } else {
        elmleaderboard* curr = l.head;
        while (curr->next != nullptr &&
              (curr->next->info.skorakhir > x.skorakhir ||
              (curr->next->info.skorakhir == x.skorakhir && curr->next->info.ordersukses >= x.ordersukses))) {
            curr = curr->next;
        }
        baru->next = curr->next;
        curr->next = baru;
    }
    l.count++;
}

void recordGametoleaderboard(leaderboardlist &l, string namapemain, const gamestate &state) {
    leaderboardentry entry;
    entry.namapemain = namapemain;
    entry.skorakhir = state.skor;
    entry.ordersukses = state.ordersukses;
    entry.ordergagal = state.ordergagal;
    insertSortedleaderboard(l, entry);
}

void showleaderboard(leaderboardlist l) {
    cout << "\n--- PAPAN PERINGKAT ---" << endl;
    if (l.head == nullptr) {
        cout << "Belum ada catatan skor pemain." << endl;
        return;
    }

    elmleaderboard* p = l.head;
    int rank = 1;
    while (p != nullptr) {
        cout << rank << ". " << p->info.namapemain
             << " | Skor: " << p->info.skorakhir
             << " | Sukses: " << p->info.ordersukses
             << " | Gagal: " << p->info.ordergagal << endl;
        p = p->next;
        rank++;
    }
}

void initDefaultkitchen(kitchenmll &m, orderqueue &q, platestack &cleans, platestack &dirtys, gamestate &state, int &nextorderid) {
    // Kosongkan data lama kalau dipanggil untuk reset shift baru
    while (!isEmptyqueue(q)) {
        order tmpo;
        dequeue(q, tmpo);
    }
    while (!isEmptystack(cleans)) {
        plate tmpp;
        pop(cleans, tmpp);
    }
    while (!isEmptystack(dirtys)) {
        plate tmpp;
        pop(dirtys, tmpp);
    }
    while (m.firstmenu != nullptr) {
        deletemenu(m, m.firstmenu->info.idmenu);
    }
    while (m.firstingredient != nullptr) {
        deleteingredient(m, m.firstingredient->info.idbahan);
    }

    createmll(m);
    createqueue(q);
    createstack(cleans);
    createstack(dirtys);

    state.waktuberjalan = 0;
    state.skor = 0;
    state.ordersukses = 0;
    state.ordergagal = 0;
    if (state.seed == 0) {
        state.seed = 20261211u;
    }
    nextorderid = 101;

    insertingredient(m, {"B01", "Roti Burger", 5});
    insertingredient(m, {"B02", "Daging Patty", 4});
    insertingredient(m, {"B03", "Selada", 6});
    insertingredient(m, {"B04", "Tomat", 5});
    insertingredient(m, {"B05", "Keju", 3});

    insertmenu(m, {"M01", "Classic Burger", 8, 50});
    insertmenu(m, {"M02", "Cheese Burger", 10, 70});
    insertmenu(m, {"M03", "Fresh Salad", 5, 35});

    connectMenuingredient(m, "M01", "B01", 1);
    connectMenuingredient(m, "M01", "B02", 1);
    connectMenuingredient(m, "M01", "B03", 1);

    connectMenuingredient(m, "M02", "B01", 1);
    connectMenuingredient(m, "M02", "B02", 1);
    connectMenuingredient(m, "M02", "B04", 1);
    connectMenuingredient(m, "M02", "B05", 1);

    connectMenuingredient(m, "M03", "B03", 2);
    connectMenuingredient(m, "M03", "B04", 2);

    push(cleans, {1, "Bersih"});
    push(cleans, {2, "Bersih"});
    push(cleans, {3, "Bersih"});
    push(cleans, {4, "Bersih"});
    push(dirtys, {5, "Kotor"});

    enqueue(q, {nextorderid++, "Classic Burger", 35, 50});
    enqueue(q, {nextorderid++, "Fresh Salad", 40, 35});
=======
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
>>>>>>> 9d6c82e70c80b0d794e7d73022e7ced098a72494
}
