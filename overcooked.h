#ifndef OVERCOOKED_H
#define OVERCOOKED_H

#include <iostream>
#include <string>

using namespace std;

struct gamestate {
    int waktuberjalan;
    int skor;
    int ordersukses;
    int ordergagal;
    unsigned int seed;
};

string toLowerstr(string s);
int nextrandom(gamestate &state, int maxval);
void advancetime(gamestate &state, struct orderqueue &q, int costwaktu);

// 1. Order Queue (FIFO)
struct order {
    int idorder;
    string namamenu;
    int sisawaktu;
    int skordasar;
};

struct elmorder {
    order info;
    elmorder* next;
};

struct orderqueue {
    elmorder* head;
    elmorder* tail;
    int count;
};

void createqueue(orderqueue &q);
bool isEmptyqueue(orderqueue q);
elmorder* allocateorder(order x);
void enqueue(orderqueue &q, order x);
bool dequeue(orderqueue &q, order &out);
void showqueue(orderqueue q);

void tickOrdertimer(orderqueue &q, int costwaktu, int &skor, int &ordergagal);
bool serveFrontorder(orderqueue &q, string namamenumasakan, int costwaktu, gamestate &state);
void generateRandomorder(orderqueue &q, const struct kitchenmll &m, gamestate &state, int &nextorderid, int costwaktu);

// 2. Plate Stack (LIFO)
struct plate {
    int idplate;
    string status;
};

struct elmplate {
    plate info;
    elmplate* next;
};

struct platestack {
    elmplate* top;
    int count;
};

void createstack(platestack &s);
bool isEmptystack(platestack s);
elmplate* allocateplate(plate x);
void push(platestack &s, plate x);
bool pop(platestack &s, plate &out);
bool peektop(platestack s, plate &out);
void showstack(platestack s, string label);

int washplates(platestack &dirtystack, platestack &cleanstack, int jumlah, int costwaktu, orderqueue &q, gamestate &state);
bool usePlateforserving(platestack &cleanstack, platestack &dirtystack, int &usedplateid, int costwaktu, orderqueue &q, gamestate &state);

// 3. Recipe & Ingredient (MLL)
struct ingredient {
    string idbahan;
    string namabahan;
    int stok;
};

struct elmingredient {
    ingredient info;
    elmingredient* next;
};

struct elmrelasi {
    elmingredient* ptrbahan;
    int qtybutuh;
    elmrelasi* next;
};

struct menu {
    string idmenu;
    string namamenu;
    int durasimasak;
    int skormenu;
};

struct elmmenu {
    menu info;
    elmrelasi* firstrelasi;
    elmmenu* next;
};

struct kitchenmll {
    elmmenu* firstmenu;
    elmingredient* firstingredient;
};

void createmll(kitchenmll &m);
elmmenu* allocatemenu(menu x);
elmingredient* allocateingredient(ingredient x);
elmrelasi* allocaterelasi(elmingredient* ptrbahan, int qty);

bool insertmenu(kitchenmll &m, menu x);
bool insertingredient(kitchenmll &m, ingredient x);
elmmenu* searchMenubyid(kitchenmll m, string idmenu);
elmmenu* searchMenubyname(kitchenmll m, string namamenu);
elmingredient* searchIngredientbyid(kitchenmll m, string idbahan);

bool connectMenuingredient(kitchenmll &m, string idmenu, string idbahan, int qty);
bool restockingredient(kitchenmll &m, string idbahan, int tambahstok);
bool deletemenu(kitchenmll &m, string idmenu);
bool deleteingredient(kitchenmll &m, string idbahan);

void showAllingredients(kitchenmll m);
void showAllrecipes(kitchenmll m);

bool canCookmenu(kitchenmll m, string namamenu);
bool consumeingredients(kitchenmll &m, string namamenu, int costwaktu, orderqueue &q, gamestate &state);
void showCookablemenus(kitchenmll m);

// 4. Leaderboard
struct leaderboardentry {
    string namapemain;
    int skorakhir;
    int ordersukses;
    int ordergagal;
};

struct elmleaderboard {
    leaderboardentry info;
    elmleaderboard* next;
};

struct leaderboardlist {
    elmleaderboard* head;
    int count;
};

void createleaderboard(leaderboardlist &l);
elmleaderboard* allocateleaderboard(leaderboardentry x);
void insertSortedleaderboard(leaderboardlist &l, leaderboardentry x);
void recordGametoleaderboard(leaderboardlist &l, string namapemain, const gamestate &state);
void showleaderboard(leaderboardlist l);

void initDefaultkitchen(kitchenmll &m, orderqueue &q, platestack &cleans, platestack &dirtys, gamestate &state, int &nextorderid);

#endif
