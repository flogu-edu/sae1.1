#include <iostream>
#include <string>

#include "direction.h"
#include "comparer.h"

#ifndef DEPLACER_H
#define DEPLACER_H

bool deplacer(int tab[4][4], int x, int &score){
    int k = 1 ;

    // ---------- DROITE (d ou flèche droite) ----------
    if(x == 100 || x == (224 + 77)){
        int temp[4][4];
        for(int i = 0 ; i < 4 ; i++){
            for (int j = 0 ; j < 4 ; j++){
                temp[i][j] = tab[i][j];
            }
        }
        bool fusionne[4][4] = {};   // true = cette case vient de fusionner pendant ce coup
        for(int i = 3 ; i >= 0 ; i--){
            for(int j = 3 ; j >= 0 ; j--){
                if(tab[i][j] != 0) { 
                    // la tuile glisse tant que la case suivante est vide
                    while( (j+k < 4) && (tab[i][j+k] == 0)){
                        tab[i][j+k] = tab[i][j+k-1];
                        tab[i][j+k-1] = 0 ;
                        k++ ;
                    }
                    // la tuile est maintenant en j+k-1 : elle fusionne si sa voisine est identique
                    if( (j+k < 4) && (tab[i][j+k] == tab[i][j+k-1]) && !fusionne[i][j+k] ){
                        tab[i][j+k] = tab[i][j+k] * 2 ;
                        score = score + tab[i][j+k] ;
                        tab[i][j+k-1] = 0 ;
                        fusionne[i][j+k] = true ;
                    }
                    k = 1 ;
                }    
            }    
        }
        return comparer(tab, temp);
    }

    // ---------- HAUT (z ou flèche haut) ----------
    if(x == 122 || x == (224 + 72)){
        int temp[4][4];
        for(int i = 0 ; i < 4 ; i++){
            for (int j = 0 ; j < 4 ; j++){
                temp[i][j] = tab[i][j];
            }
        }
        bool fusionne[4][4] = {};
        for(int i = 3 ; i >= 0 ; i--){
            for(int j = 0 ; j <= 3 ; j++){
                if(tab[j][i] != 0) {
                    // la tuile monte tant que la case au-dessus est vide
                    while( (j-k >= 0) && (tab[j-k][i] == 0)){
                        tab[j-k][i] = tab[j-k+1][i];
                        tab[j-k+1][i] = 0 ;
                        k++ ;
                    }
                    // la tuile est maintenant en ligne j-k+1 : elle fusionne avec celle du dessus si identique
                    if( (j-k >= 0) && (tab[j-k][i] == tab[j-k+1][i]) && !fusionne[j-k][i] ){
                        tab[j-k][i] = tab[j-k][i] * 2 ;
                        score = score + tab[j-k][i] ;
                        tab[j-k+1][i] = 0 ;
                        fusionne[j-k][i] = true ;
                    }
                    k = 1 ;
                }
            }
        }
        return comparer(tab, temp);
    }

    // ---------- BAS (s ou flèche bas) ----------
    if(x == 115 || x == (224 + 80)){
        int temp[4][4];
        for(int i = 0 ; i < 4 ; i++){
            for (int j = 0 ; j < 4 ; j++){
              temp[i][j] = tab[i][j];
            }
        }
        bool fusionne[4][4] = {};
        for(int i = 0 ; i <= 3 ; i++){
            for(int j = 3 ; j >= 0 ; j--){
                if(tab[j][i] != 0) { 
                    // la tuile descend tant que la case en dessous est vide
                    while( (j+k < 4) && (tab[j+k][i] == 0)){
                        tab[j+k][i] = tab[j+k-1][i];
                        tab[j+k-1][i] = 0 ;
                        k++ ;
                    }
                    // la tuile est maintenant en ligne j+k-1 : elle fusionne avec celle du dessous si identique
                    if( (j+k < 4) && (tab[j+k][i] == tab[j+k-1][i]) && !fusionne[j+k][i] ){
                        tab[j+k][i] = tab[j+k][i] * 2 ;
                        score = score + tab[j+k][i] ;
                        tab[j+k-1][i] = 0 ;
                        fusionne[j+k][i] = true ;
                    }
                    k = 1 ;
                }    
            }    
        }
        return comparer(tab, temp);
    }

    // ---------- GAUCHE (q ou flèche gauche) ----------
    if(x == 113 || x == (224 + 75)){
        int temp[4][4];
        for(int i = 0 ; i < 4 ; i++){
            for (int j = 0 ; j < 4 ; j++){
              temp[i][j] = tab[i][j];
            }
        }
        bool fusionne[4][4] = {};
        for(int i = 0 ; i <= 3 ; i++){
            for(int j = 0 ; j <= 3 ; j++){
                if(tab[i][j] != 0) { 
                    // la tuile glisse à gauche tant que la case précédente est vide
                    while( (j-k >= 0) && (tab[i][j-k] == 0)){
                        tab[i][j-k] = tab[i][j-k+1];
                        tab[i][j-k+1] = 0 ;
                        k++ ;
                    }
                    // la tuile est maintenant en j-k+1 : elle fusionne avec sa voisine de gauche si identique
                    if( (j-k >= 0) && (tab[i][j-k] == tab[i][j-k+1]) && !fusionne[i][j-k] ){
                        tab[i][j-k] = tab[i][j-k] * 2 ;
                        score = score + tab[i][j-k] ;
                        tab[i][j-k+1] = 0 ;
                        fusionne[i][j-k] = true ;
                    }
                    k = 1 ;
                }    
            }    
        }
        return comparer(tab, temp);
    }

    // touche inconnue : rien n'a bougé
    return false ;
}

#endif //DEPLACER_H
