#include <iostream>

#ifndef GRILLEPLEINE_H
#define GRILLEPLEINE_H

bool grillePleine(int tab[4][4]){
    for(int i = 0 ; i < 4 ; i++){
        for(int j = 0 ; j < 4 ; j++){
            if(tab[i][j] == 0){
                return false;
            }
        }
    }
    return true;
}

#endif //GRILLEPLEINE_H
