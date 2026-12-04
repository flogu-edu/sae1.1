#include <iostream>
#include <conio.h>

#ifndef DIRECTION_H
#define DIRECTION_H

int direction(){
    int x ;
    do{
        x = _getch();
        if(x == 224){
            x = x + _getch();
        }
        else if(x == 0){
            _getch();
        }
    }while(!(x == 27 ||
             x == 115 || x == 113 || x == 122 || x == 100 ||
             x == (224 + 77) || x == (224 + 72) || x == (224 + 80) || x == (224 + 75)));
    return x;
}

#endif //DIRECTION_H
