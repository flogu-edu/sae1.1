#include <iostream>
#include <ctime>
#include <random>

#ifndef CHOISIRCHIFFRE_H
#define CHOISIRCHIFFRE_H

int choisirChiffre(){
    int tab[10] = {2,2,2,2,2,2,2,2,2,4};
    int x = rand()%10 ;
    return tab[x];
}

#endif //CHOISIRCHIFFRE_H