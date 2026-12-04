#include "grillePleine.h"

#ifndef DEFAITE_H
#define DEFAITE_H

bool defaite(int tab[4][4]){
    if(!grillePleine(tab)){
        return false;
    }
    for(int i = 0 ; i < 4 ; i++){
        for(int j = 0 ; j < 4 ; j++){
            if( (j+1 < 4) && (tab[i][j] == tab[i][j+1]) ){
                return false;
            }
            if( (i+1 < 4) && (tab[i][j] == tab[i+1][j]) ){
                return false;
            }
        }
    }
    return true;
}

#endif //DEFAITE_H
