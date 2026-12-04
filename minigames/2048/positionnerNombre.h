#include <iostream>
#include <ctime>
#include <random>

#include "choisirChiffre.h"
#include "grillePleine.h"

#ifndef POSITIONNERNOMBRE_H
#define POSITIONNERNOMBRE_H

void positionnerNombre(int tab[4][4]){
    if(grillePleine(tab)){
        return;
    }
    int x = rand()%4;
    int y = rand()%4;
    if(tab[x][y] == 0){
        tab[x][y] = choisirChiffre();
    }
    else{
        positionnerNombre(tab);
    }
}

#endif //POSITIONNERNOMBRE_H
