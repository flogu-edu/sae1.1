#include <iostream>
#include <stdlib.h>
#include "utils/clearScreen.h"

#include "minigames/pow_n/pow_n.h"
#include "minigames/wordle/wordle.h"
#include "minigames/pendu/pendu.h"
#include "minigames/snake/snake.h"
#include "minigames/blackjack/blackjack.h"
#include "minigames/tictacstack/tictacstack.h"

#ifdef _WIN32
#include "minigames/2048/2048.h"
#endif

void displayMenu(std::string games[], int nbGames);
int menuInput(std::string games[], int nbGames);

int menuInput(std::string games[], int nbGames) {
    int chosenGame;
    bool validEntry = false;

    while(!validEntry) {
        displayMenu(games, nbGames);
        std::cout<<"Enter a number ";
        std::cin>>chosenGame;

        if(chosenGame < 0 || chosenGame > nbGames - 1) {
            validEntry = false;
            std::cout<<"Please enter a valid number"<<std::endl;
        } else {
            validEntry = true;
        }
    }

    clearScreen();
    return chosenGame;
}

void displayMenu(std::string games[], int nbGames) {
    clearScreen();
    std::cout<<"Choose a game : "<<std::endl;
    for(int i = 0; i < nbGames; i++) {
        std::cout<<i<<" "<<games[i]<<std::endl;
    }
}

bool chooseGame(int gameNb) {
    switch (gameNb) {
    case 0:
        return false;
    
    case 1:
        pow_n();
        return true;
       
    case 2:
        tictacstack();
        return true;
       
    case 3:
        wordle();
        return true;

    case 4:
        pendu();
        return true;

    case 5:
        snakeGame();
        return true;

    case 6:
        blackjack();
        return true;

    #ifdef _WIN32
    case 7:
        partie();
        return true;
    #endif
    
    default:
        return true;
    }
}