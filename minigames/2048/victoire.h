#ifndef VICTOIRE_H
#define VICTOIRE_H

bool victoire(int tab[4][4]){
    for(int i = 0 ; i < 4 ; i++){
        for(int j = 0 ; j < 4 ; j++){
            if(tab[i][j] == 2048){
                return true;
            }
        }
    }
    return false;
}

#endif //VICTOIRE_H
