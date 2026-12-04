#include <iostream>

#ifndef CREERGRILLE_H
#define CREERGRILLE_H

void creerGrille(int tab[][4]){
    for(int i = 0 ; i < 4 ; i++){
        for (int j = 0 ; j < 4 ; j++){
            tab[i][j] = 0;
        }
    }
}

#endif //CREERGRILLE_H
