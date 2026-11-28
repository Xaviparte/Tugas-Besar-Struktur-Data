#ifndef OVERCOOKED_H
#define OVERCOOKED_H

#include <iostream>
#include <string>

using namespace std;

// 1. order queue (queue linked list)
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
void tickOrderTimer(OrderQueue &Q, int durasi, int &skor, int &orderGagal);
bool serveMatchingOrder(OrderQueue &Q, string namaMenu, int &skor, int &orderSukses);
void showMostUrgentOrder(OrderQueue Q);

// 2. plate stack (stack linked list)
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
int washPlates(PlateStack &dirtyStack, PlateStack &cleanStack, int jumlah);
bool usePlateForServing(PlateStack &cleanStack, PlateStack &dirtyStack, int &usedPlateId);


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
bool consumeIngredients(KitchenMLL &M, string namaMenu);
void showCookableMenus(KitchenMLL M);

// helper & inisialisasi data awal
string toLowerStr(string s);
void initDefaultKitchen(KitchenMLL &M, OrderQueue &Q, PlateStack &cleanS, PlateStack &dirtyS, int &nextOrderId);

#endif
