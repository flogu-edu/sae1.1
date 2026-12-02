#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>

#include "poke_battle.h"
#include "../../utils/clearScreen.h"
#include "../../utils/backToMenu.h"
using namespace std;

struct Type{
    string name;
    int id;
    vector<int> weakness;
    vector<int> resistance;
    vector<int> immunity;
};

struct Move{
    string name;
    string categorie;
    int maxPP;
    int currentPP;
    int accuracy;
    int power;
    int priority;
};

struct Stats{
    int pv;
    int atk;
    int def;
    int spa;
    int spd;
    int spe;
};

struct Pokemon{
    string name;
    vector<Type> types;
    Stats statistics;
    int currentPV;
    vector<Move> movepool;
};

