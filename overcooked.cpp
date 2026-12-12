#include "overcooked.h"

char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + 32;
    }
    return c;
}

void copyStr(char dest[], const char src[], int maxLen) {
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

bool isEqualIgnoreCase(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (toLowerChar(a[i]) != toLowerChar(b[i])) {
            return false;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

bool isEmptyStr(const char s[]) {
    return s[0] == '\0';
}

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
    p->info = x;
    p->next = nullptr;
    return p;
}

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
        cout << "Antrean kosong." << endl;
        return;
    }

    elmorder* p = q.head;
    int no = 1;
    while (p != nullptr) {
        cout << no << ". ID " << p->info.idorder
             << " - " << p->info.namamenu
             << " (Sisa waktu: " << p->info.sisawaktu
             << " dtk, Skor: " << p->info.skordasar << ")" << endl;
        p = p->next;
        no++;
    }
}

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
            } else {
                prev->next = curr->next;
                curr = curr->next;
            }
            if (q.head == nullptr) {
                q.tail = nullptr;
            } else if (hapus == q.tail) {
                q.tail = prev;
            }
            delete hapus;
            q.count--;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

bool serveFrontorder(orderqueue &q, const char namamenumasakan[], int costwaktu, gamestate &state) {
    if (isEmptyqueue(q)) {
        cout << "Antrean pesanan kosong." << endl;
        return false;
    }

    if (!isEqualIgnoreCase(q.head->info.namamenu, namamenumasakan)) {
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
        cout << "Belum ada menu yang tersedia." << endl;
        return;
    }

    int target = nextrandom(state, totalmenu);
    p = m.firstmenu;
    for (int i = 0; i < target; i++) {
        p = p->next;
    }

    order baru;
    baru.idorder = nextorderid;
    nextorderid++;
    copyStr(baru.namamenu, p->info.namamenu, 50);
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

void showstack(platestack s, const char label[]) {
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
        copyStr(p.status, "Bersih", 20);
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
    copyStr(p.status, "Kotor", 20);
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

elmmenu* searchMenubyid(kitchenmll m, const char idmenu[]) {
    elmmenu* p = m.firstmenu;
    while (p != nullptr) {
        if (isEqualIgnoreCase(p->info.idmenu, idmenu)) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

elmmenu* searchMenubyname(kitchenmll m, const char namamenu[]) {
    elmmenu* p = m.firstmenu;
    while (p != nullptr) {
        if (isEqualIgnoreCase(p->info.namamenu, namamenu)) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

elmingredient* searchIngredientbyid(kitchenmll m, const char idbahan[]) {
    elmingredient* p = m.firstingredient;
    while (p != nullptr) {
        if (isEqualIgnoreCase(p->info.idbahan, idbahan)) {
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

bool connectMenuingredient(kitchenmll &m, const char idmenu[], const char idbahan[], int qty) {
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

bool restockingredient(kitchenmll &m, const char idbahan[], int tambahstok) {
    elmingredient* ing = searchIngredientbyid(m, idbahan);
    if (ing == nullptr || tambahstok <= 0) {
        return false;
    }
    ing->info.stok += tambahstok;
    return true;
}

bool deletemenu(kitchenmll &m, const char idmenu[]) {
    elmmenu* curr = m.firstmenu;
    elmmenu* prev = nullptr;

    while (curr != nullptr && !isEqualIgnoreCase(curr->info.idmenu, idmenu)) {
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

bool deleteingredient(kitchenmll &m, const char idbahan[]) {
    elmingredient* curring = m.firstingredient;
    elmingredient* preving = nullptr;

    while (curring != nullptr && !isEqualIgnoreCase(curring->info.idbahan, idbahan)) {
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

bool canCookmenu(kitchenmll m, const char namamenu[]) {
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

bool consumeingredients(kitchenmll &m, const char namamenu[], int costwaktu, orderqueue &q, gamestate &state) {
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

void recordGametoleaderboard(leaderboardlist &l, const char namapemain[], const gamestate &state) {
    leaderboardentry entry;
    copyStr(entry.namapemain, namapemain, 50);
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
}
