#include "the4.h"

// do not add extra libraries here

int divide_land(int X, int Y, bool** possible_plots){
    int la[X+1][Y+1];
    int c=0;
    for(int i=0; i<X+1; i++)
        for(int j=0; j<Y+1; j++)
            la[i][j]= INT_MAX;
    for (int i = 1; i < X+1; i++) {
        for (int j = 1; j < Y+1; j++) {
            if (possible_plots[i][j]) {
                c++;
                if(c>200) return INT_MAX;
                la[i][j] = 0; 
            }
        }
    }
    for (int i = 1; i < X+1; i++) {
        for (int j = 1; j <Y+1; j++) {
            if(possible_plots[i][j]) 
                continue;
            la[i][j] = i * j; 
            for (int a = 1; a < i; a++){
                la[i][j] = std::min(la[i][j], la[a][j] + la[i - a][j]);
            }
            for (int b = 1; b < j; b++){
                 la[i][j] = std::min(la[i][j],la[i][b] + la[i][j - b]);
            }
        }
    }
    
    
    return la[X][Y];
}
