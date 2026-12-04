#include <iostream>
#include <ctime>
#include <random>

#include "afficherGrille.h"
#include "positionnerNombre.h"

#ifndef INITGRILLE_H
#define INITGRILLE_H

void initGrille(int tab[4][4]){
    positionnerNombre(tab);
    positionnerNombre(tab);
    afficherGrille(tab);
}

#endif //INITGRILLE_H