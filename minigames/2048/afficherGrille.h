#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <random>

#ifndef AFFICHERGRILLE_H
#define AFFICHERGRILLE_H

void afficherGrille(int tab[][4]){
    system ("CLS");
    for (int i = 0; i < 4; i++){
        for (int j = 0; j < 4; j++){
            std::cout<<std::setw(5)<<tab[i][j];
        }
        std::cout<<std::endl;
    }
}
#endif //AFFICHERGRILLE_H
