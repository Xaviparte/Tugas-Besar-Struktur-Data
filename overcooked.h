#ifndef OVERCOOKED_H
#define OVERCOOKED_H

#include <iostream>
#include <string>

using namespace std;

// Status Game & Waktu
struct GameState {
    int waktuBerjalan;
    int skor;
    int orderSukses;
    int orderGagal;
    unsigned int seed;
};

string toLowerStr(string s); // Samakan huruf kecil
int nextRandom(GameState &state, int maxVal); // Angka acak
void advanceTime(GameState &state, struct OrderQueue &Q, int costWaktu); // Majukan waktu & update queue

// 1. order queue (FIFO)
struct Order {
    int idOrder;
    string namaMenu;
    int sisaWaktu;
    int skorDasar;
};

struct ElmOrder {
    Order info;
    ElmOrder* next;
};

struct OrderQueue {
    ElmOrder* head;
    ElmOrder* tail;
    int count;
};

// queue primitif
void createQueue(OrderQueue &Q);
bool isEmptyQueue(OrderQueue Q);
ElmOrder* allocateOrder(Order x);
void enqueue(OrderQueue &Q, Order x);
bool dequeue(OrderQueue &Q, Order &out);
void showQueue(OrderQueue Q);

// subprogram tambahan queue
void tickOrderTimer(OrderQueue &Q, int costWaktu, int &skor, int &orderGagal); // Kurangi waktu & hapus yang expired
bool serveFrontOrder(OrderQueue &Q, string namaMenuMasakan, int costWaktu, GameState &state); // Sajikan order terdepan jika cocok
void generateRandomOrder(OrderQueue &Q, const struct KitchenMLL &M, GameState &state, int &nextOrderId, int costWaktu); // Buat order acak

// 2. plate stack (LIFO)
struct Plate {
    int idPlate;
    string status; // "Bersih" atau "Kotor"
};

struct ElmPlate {
    Plate info;
    ElmPlate* next;
};

struct PlateStack {
    ElmPlate* top;
    int count;
};

// stack primitif
void createStack(PlateStack &S);
bool isEmptyStack(PlateStack S);
ElmPlate* allocatePlate(Plate x);
void push(PlateStack &S, Plate x);
bool pop(PlateStack &S, Plate &out);
bool peekTop(PlateStack S, Plate &out);
void showStack(PlateStack S, string label);

// subprogram tambahan stack
int washPlates(PlateStack &dirtyStack, PlateStack &cleanStack, int jumlah, int costWaktu, OrderQueue &Q, GameState &state); // Cuci piring kotor jadi bersih
bool usePlateForServing(PlateStack &cleanStack, PlateStack &dirtyStack, int &usedPlateId, int costWaktu, OrderQueue &Q, GameState &state); // Pakai 1 piring bersih untuk saji


// 3. recipe & ingredient (MLL)
struct Ingredient {
    string idBahan;
    string namaBahan;
    int stok;
};

struct ElmIngredient {
    Ingredient info;
    ElmIngredient* next;
};

struct ElmRelasi {
    ElmIngredient* ptrBahan;
    int qtyButuh;
    ElmRelasi* next;
};

struct Menu {
    string idMenu;
    string namaMenu;
    int durasiMasak;
    int skorMenu;
};

struct ElmMenu {
    Menu info;
    ElmRelasi* firstRelasi;
    ElmMenu* next;
};

struct KitchenMLL {
    ElmMenu* firstMenu;
    ElmIngredient* firstIngredient;
};

// MLL primitif
void createMLL(KitchenMLL &M);
ElmMenu* allocateMenu(Menu x);
ElmIngredient* allocateIngredient(Ingredient x);
ElmRelasi* allocateRelasi(ElmIngredient* ptrBahan, int qty);

bool insertMenu(KitchenMLL &M, Menu x);
bool insertIngredient(KitchenMLL &M, Ingredient x);
ElmMenu* searchMenuById(KitchenMLL M, string idMenu);
ElmMenu* searchMenuByName(KitchenMLL M, string namaMenu);
ElmIngredient* searchIngredientById(KitchenMLL M, string idBahan);

bool connectMenuIngredient(KitchenMLL &M, string idMenu, string idBahan, int qty);
bool restockIngredient(KitchenMLL &M, string idBahan, int tambahStok);
bool deleteMenu(KitchenMLL &M, string idMenu);
bool deleteIngredient(KitchenMLL &M, string idBahan);

void showAllIngredients(KitchenMLL M);
void showAllRecipes(KitchenMLL M);

// subprogram tambahan MLL
bool canCookMenu(KitchenMLL M, string namaMenu);
bool consumeIngredients(KitchenMLL &M, string namaMenu, int costWaktu, OrderQueue &Q, GameState &state); // Kurangi stok bahan saat masak
void showCookableMenus(KitchenMLL M);

// 4.  Leaderboard
struct LeaderboardEntry {
    string namaPemain;
    int skorAkhir;
    int orderSukses;
    int orderGagal;
};

struct ElmLeaderboard {
    LeaderboardEntry info;
    ElmLeaderboard* next;
};

struct LeaderboardList {
    ElmLeaderboard* head;
    int count;
};

void createLeaderboard(LeaderboardList &L);
ElmLeaderboard* allocateLeaderboard(LeaderboardEntry x);
void insertSortedLeaderboard(LeaderboardList &L, LeaderboardEntry x);
void recordGameToLeaderboard(LeaderboardList &L, string namaPemain, const GameState &state);
void showLeaderboard(LeaderboardList L);

// helper & inisialisasi data awal
void initDefaultKitchen(KitchenMLL &M, OrderQueue &Q, PlateStack &cleanS, PlateStack &dirtyS, GameState &state, int &nextOrderId); // Isi data awal simulasi

#endif
