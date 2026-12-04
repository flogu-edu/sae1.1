#include <iostream>

#ifndef COMPARER_H
#define COMPARER_H

bool comparer(int tab[4][4], int temp[4][4]){
    for(int i = 0 ; i < 4 ; i++){
        for (int j = 0 ; j < 4 ; j++){
            if(temp[i][j] != tab[i][j]){
                return true;
            }
        }
    }
    return false;
}

#endif //COMPARER_H