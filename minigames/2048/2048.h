#include <iostream>
#include <cstdlib>
#include <ctime>
#include <random>

#include "creerGrille.h"
#include "afficherGrille.h"
#include "positionnerNombre.h"
#include "initGrille.h"
#include "direction.h"
#include "deplacer.h"
#include "score.h"
#include "victoire.h"
#include "defaite.h"

int partie(){
    int tab[4][4];
    int score = 0 ;
    int touche = 0 ;
    srand((unsigned int)time(0));

    creerGrille(tab);
    initGrille(tab);

    while(true){
        afficherGrille(tab);
        afficherScore(score);
        std::cout<<"Echap pour quitter"<<std::endl;

        if(victoire(tab)){
            std::cout<<"Bravo, tu as atteint 2048 ! Tu peux continuer."<<std::endl;
        }
        if(defaite(tab)){
            std::cout<<"Partie perdue : plus aucun coup possible."<<std::endl;
            break;
        }

        touche = direction();
        if(touche == 27){
            break;
        }
        if(deplacer(tab, touche, score)){
            positionnerNombre(tab);
        }
    }
    system("pause");
}