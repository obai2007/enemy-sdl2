#include "game.h"
int main(){
GAME game;
if(initGame(&game)==0)
return 1;
runGame(&game);
cleanupGame(&game);
return 0;
}

