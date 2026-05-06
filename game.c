/**
* @file game.h
* @brief implements the main game logic including initialization,level loading,input handling,collision detection, * * * gameloop,and clean up .
* @author OBAI
* @version 1.0
* @date 2026-05-1
*
*/

#include "game.h"

/**
* @brief initializes SDL,TTF,the game window,renderer,textures,font,and default game values .
* @param game pointer to the main GAME structure.
* @return 1 if initialization succeeds,0 otherwise.
*/
int initGame(GAME *game)
{
SDL_Surface *bg1;
SDL_Surface *coinsurface;
SDL_Surface *medkitsurface;
SDL_Surface *pp;
SDL_Surface *en;
SDL_Surface *es;
int texw, texh;

if(SDL_Init(SDL_INIT_VIDEO)!=0)
{
printf("sdl init error %s\n",SDL_GetError());
return 0;
}

if(!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
{
printf("init image error %s\n",IMG_GetError());
SDL_Quit();
return 0;
}

if(TTF_Init()==-1)
{
printf("init ttf error %s\n",TTF_GetError());
IMG_Quit();
SDL_Quit();
return 0;
}

game->window=SDL_CreateWindow("enemy",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,1200,715,0);
if(game->window==NULL)
{
printf("window error %s\n",SDL_GetError());
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

game->render=SDL_CreateRenderer(game->window,-1,SDL_RENDERER_ACCELERATED);
if(game->render==NULL)
{
printf("renderer error %s\n",SDL_GetError());
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

game->font=TTF_OpenFont("assest/font.ttf",40);
if(game->font==NULL)
{
printf("font load error %s\n",TTF_GetError());
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

bg1=IMG_Load("assest/background.png");
if(bg1==NULL)
{
printf("background load error %s\n",IMG_GetError());
TTF_CloseFont(game->font);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

game->backgroundlevel1=SDL_CreateTextureFromSurface(game->render,bg1);
SDL_FreeSurface(bg1);

if (game->backgroundlevel1==NULL)
{
printf("background texture error %s\n",SDL_GetError());
TTF_CloseFont(game->font);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

coinsurface=IMG_Load("assest/coin.png");
if (coinsurface==NULL)
{
printf("coin load error %s\n",IMG_GetError());
TTF_CloseFont(game->font);
SDL_DestroyTexture(game->backgroundlevel1);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

game->coin=SDL_CreateTextureFromSurface(game->render,coinsurface);
SDL_FreeSurface(coinsurface);

if(game->coin==NULL)
{
printf("coin texture error %s\n",SDL_GetError());
TTF_CloseFont(game->font);
SDL_DestroyTexture(game->backgroundlevel1);
SDL_DestroyRenderer(game->render);  
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

medkitsurface=IMG_Load("assest/medkit.png");
if(medkitsurface==NULL)
{
printf("medkit load error %s\n",IMG_GetError());
TTF_CloseFont(game->font);
SDL_DestroyTexture(game->coin);
SDL_DestroyTexture(game->backgroundlevel1);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

game->medkit=SDL_CreateTextureFromSurface(game->render,medkitsurface);
SDL_FreeSurface(medkitsurface);

if(game->medkit==NULL)
{
printf("medkit texture error %s\n",SDL_GetError());
TTF_CloseFont(game->font);
SDL_DestroyTexture(game->coin);
SDL_DestroyTexture(game->backgroundlevel1);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

pp=IMG_Load("assest/player.png");
if(pp==NULL)
{
printf("player load error %s\n",IMG_GetError());
TTF_CloseFont(game->font);
SDL_DestroyTexture(game->medkit);
SDL_DestroyTexture(game->coin);
SDL_DestroyTexture(game->backgroundlevel1);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

game->playertt=SDL_CreateTextureFromSurface(game->render,pp);
SDL_FreeSurface(pp);

if(game->playertt==NULL)
{
printf("player texture error %s\n",SDL_GetError());
TTF_CloseFont(game->font);
SDL_DestroyTexture(game->medkit);
SDL_DestroyTexture(game->coin);
SDL_DestroyTexture(game->backgroundlevel1);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

en=IMG_Load("assest/enemy.png");
if(en==NULL)
{
printf("enemy load error %s\n",IMG_GetError());
TTF_CloseFont(game->font);
SDL_DestroyTexture(game->playertt);
SDL_DestroyTexture(game->medkit);
SDL_DestroyTexture(game->coin);
SDL_DestroyTexture(game->backgroundlevel1);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

game->enemynormaltt=SDL_CreateTextureFromSurface(game->render,en);
SDL_FreeSurface(en);

if(game->enemynormaltt==NULL)
{
printf("enemy texture error %s\n",SDL_GetError());
TTF_CloseFont(game->font);
SDL_DestroyTexture(game->playertt);
SDL_DestroyTexture(game->medkit);
SDL_DestroyTexture(game->coin);
SDL_DestroyTexture(game->backgroundlevel1);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

es=IMG_Load("assest/enemystrong.png");
if(es==NULL)
{
printf("enemy strong load error %s\n",IMG_GetError());
TTF_CloseFont(game->font);
SDL_DestroyTexture(game->enemynormaltt);
SDL_DestroyTexture(game->playertt);
SDL_DestroyTexture(game->medkit);
SDL_DestroyTexture(game->coin);
SDL_DestroyTexture(game->backgroundlevel1);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

game->enemystrongtt=SDL_CreateTextureFromSurface(game->render, es);
SDL_FreeSurface(es);

if(game->enemystrongtt==NULL)
{
printf("enemy strong texture error %s\n",SDL_GetError());
TTF_CloseFont(game->font);
SDL_DestroyTexture(game->enemynormaltt);
SDL_DestroyTexture(game->playertt);
SDL_DestroyTexture(game->medkit);
SDL_DestroyTexture(game->coin);
SDL_DestroyTexture(game->backgroundlevel1);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
return 0;
}

    
SDL_QueryTexture(game->playertt,NULL,NULL,&texw,&texh);
game->playersrc.x=0;
game->playersrc.y=0;
game->playersrc.w=texw/6;
game->playersrc.h=texh/5;

   
SDL_QueryTexture(game->enemynormaltt,NULL,NULL,&texw,&texh);
game->enemynormalsrc.x=0;
game->enemynormalsrc.y=0;
game->enemynormalsrc.w=texw/6;
game->enemynormalsrc.h=texh/6;

   
SDL_QueryTexture(game->enemystrongtt,NULL,NULL,&texw,&texh);
game->enemystrongsrc.x=0;
game->enemystrongsrc.y=0;
game->enemystrongsrc.w=texw/6;
game->enemystrongsrc.h=texh/6;


game->player.rect.x=100;
game->player.rect.y=400;
game->player.rect.w=50;
game->player.rect.h=80;
game->player.speed=5;
game->player.health=100;
game->player.healthmax=100;
game->player.damagecooldown=0;
game->player.isattacking=0;
game->player.attackcooldown=0;
game->player.attackdamage=20;
game->player.rr=0;
game->player.ll=0;
game->player.att=0;

game->playerframe=0;
game->playerframecounter=0;
game->enemynormalframe=0;
game->enemynormalframecounter=0;
game->enemystrongframe=0;
game->enemystrongframecounter=0;

game->score=0;
game->level=1;
game->showleveltransition=0;
game->transitionstarttime=0;
game->nextlevel=0;
game->runn=1;

loadlevel(game,1);

return 1;
}

/**
* @brief loads the selected level and initializes its enemies,item,player position,and level-related state.
* @param game pointer to the main GAME structure.
* @param levelnumber the number of the level to load.
*/
void loadlevel(GAME *game,int levelnumber){
game->level=levelnumber;
game->player.health=game->player.healthmax;

if(levelnumber==1)
{
game->enemy[0].rect.x=180;
game->enemy[0].rect.y=480;
game->enemy[0].rect.w=30;
game->enemy[0].rect.h=60;
game->enemy[0].speed=3;
game->enemy[0].direction=1;
game->enemy[0].iscollision=0;
game->enemy[0].health=100;
game->enemy[0].healthmax=100;
game->enemy[0].damage=5;
game->enemy[0].islive=1;
game->enemy[0].leftlimit=120;
game->enemy[0].rightlimit=490;
game->enemy[0].isai=0;
game->enemy[0].ischasing=0;

game->enemy[1].rect.x=200;
game->enemy[1].rect.y=320;
game->enemy[1].rect.w=30;
game->enemy[1].rect.h=60;
game->enemy[1].speed=3;
game->enemy[1].direction=1;
game->enemy[1].iscollision=0;
game->enemy[1].health=100;
game->enemy[1].healthmax=100;
game->enemy[1].damage=5;
game->enemy[1].islive=1;
game->enemy[1].leftlimit=200;
game->enemy[1].rightlimit=650;
game->enemy[1].isai=0;
game->enemy[1].ischasing=0;

game->enemy[2].rect.x=600;
game->enemy[2].rect.y=540;
game->enemy[2].rect.w=30;
game->enemy[2].rect.h=60;
game->enemy[2].speed=3;
game->enemy[2].direction=1;
game->enemy[2].iscollision=0;
game->enemy[2].health=150;
game->enemy[2].healthmax=150;
game->enemy[2].damage=8;
game->enemy[2].islive=1;
game->enemy[2].leftlimit=400;
game->enemy[2].rightlimit=780;
game->enemy[2].isai=0;
game->enemy[2].ischasing=0;

game->enemy[3].rect.x=110;
game->enemy[3].rect.y=162;
game->enemy[3].rect.w=30;
game->enemy[3].rect.h=60;
game->enemy[3].speed=3;
game->enemy[3].direction=1;
game->enemy[3].iscollision=0;
game->enemy[3].health=150;
game->enemy[3].healthmax=150;
game->enemy[3].damage=8;
game->enemy[3].islive=1;
game->enemy[3].leftlimit=110;
game->enemy[3].rightlimit=330;
game->enemy[3].isai=0;
game->enemy[3].ischasing=0;

game->enemy[4].rect.x=850;
game->enemy[4].rect.y=382;
game->enemy[4].rect.w=30;
game->enemy[4].rect.h=60;
game->enemy[4].speed=3;
game->enemy[4].direction=1;
game->enemy[4].iscollision=0;
game->enemy[4].health=100;
game->enemy[4].healthmax=100;
game->enemy[4].damage=5;
game->enemy[4].islive=1;
game->enemy[4].leftlimit=640;
game->enemy[4].rightlimit=930;
game->enemy[4].isai=0;
game->enemy[4].ischasing=0;

game->enemy[5].rect.x=700;
game->enemy[5].rect.y=200;
game->enemy[5].rect.w=30;
game->enemy[5].rect.h=60;
game->enemy[5].speed=3;
game->enemy[5].direction=1;
game->enemy[5].iscollision=0;
game->enemy[5].health=100;
game->enemy[5].healthmax=100;
game->enemy[5].damage=5;
game->enemy[5].islive=1;
game->enemy[5].leftlimit=620;
game->enemy[5].rightlimit=960;
game->enemy[5].isai=0;
game->enemy[5].ischasing=0;

game->item[0].rect.x=150;
game->item[0].rect.y=150;
game->item[0].rect.w=32;
game->item[0].rect.h=32;
game->item[0].type=ITEM_COIN;
game->item[0].isactive=1;

game->item[1].rect.x=300;
game->item[1].rect.y=250;
game->item[1].rect.w=32;
game->item[1].rect.h=32;
game->item[1].type=ITEM_COIN;
game->item[1].isactive=1;

game->item[2].rect.x=200;
game->item[2].rect.y=400;
game->item[2].rect.w=32;
game->item[2].rect.h=32;
game->item[2].type=ITEM_MEDKIT;
game->item[2].isactive=1;

game->item[3].rect.x=700;
game->item[3].rect.y=150;
game->item[3].rect.w=32;
game->item[3].rect.h=32;
game->item[3].type=ITEM_MEDKIT;
game->item[3].isactive=1;
}
else if(levelnumber==2)
{
game->enemy[0].rect.x=180;
game->enemy[0].rect.y=480;
game->enemy[0].rect.w=30;
game->enemy[0].rect.h=60;
game->enemy[0].speed=5;
game->enemy[0].direction=1;
game->enemy[0].iscollision=0;
game->enemy[0].health=150;
game->enemy[0].healthmax=150;
game->enemy[0].damage=8;
game->enemy[0].islive=1;
game->enemy[0].leftlimit=120;
game->enemy[0].rightlimit=490;
game->enemy[0].isai=1;
game->enemy[0].ischasing=0;

game->enemy[1].rect.x=200;
game->enemy[1].rect.y=320;
game->enemy[1].rect.w=30;
game->enemy[1].rect.h=60;
game->enemy[1].speed=5;
game->enemy[1].direction=1;
game->enemy[1].iscollision=0;
game->enemy[1].health=150;
game->enemy[1].healthmax=150;
game->enemy[1].damage=8;
game->enemy[1].islive=1;
game->enemy[1].leftlimit=200;
game->enemy[1].rightlimit=650;
game->enemy[1].isai=1;
game->enemy[1].ischasing=0;

game->enemy[2].rect.x=600;
game->enemy[2].rect.y=540;
game->enemy[2].rect.w=30;
game->enemy[2].rect.h=60;
game->enemy[2].speed=4;
game->enemy[2].direction=1;
game->enemy[2].iscollision=0;
game->enemy[2].health=100;
game->enemy[2].healthmax=100;
game->enemy[2].damage=5;
game->enemy[2].islive=1;
game->enemy[2].leftlimit=440;
game->enemy[2].rightlimit=780;
game->enemy[2].isai=0;
game->enemy[2].ischasing=0;

game->enemy[3].rect.x=110;
game->enemy[3].rect.y=162;
game->enemy[3].rect.w=30;
game->enemy[3].rect.h=60;
game->enemy[3].speed=4;
game->enemy[3].direction=1;
game->enemy[3].iscollision=0;
game->enemy[3].health=100;
game->enemy[3].healthmax=100;
game->enemy[3].damage=5;
game->enemy[3].islive=1;
game->enemy[3].leftlimit=110;
game->enemy[3].rightlimit=330;
game->enemy[3].isai=0;
game->enemy[3].ischasing=0;

game->enemy[4].rect.x=850;
game->enemy[4].rect.y=380;
game->enemy[4].rect.w=30;
game->enemy[4].rect.h=60;
game->enemy[4].speed=4;
game->enemy[4].direction=1;
game->enemy[4].iscollision=0;
game->enemy[4].health=100;
game->enemy[4].healthmax=100;
game->enemy[4].damage=5;
game->enemy[4].islive=1;
game->enemy[4].leftlimit=640;
game->enemy[4].rightlimit=930;
game->enemy[4].isai=0;
game->enemy[4].ischasing=0;

game->enemy[5].rect.x=700;
game->enemy[5].rect.y=200;
game->enemy[5].rect.w=30;
game->enemy[5].rect.h=60;
game->enemy[5].speed=5;
game->enemy[5].direction=1;
game->enemy[5].iscollision=0;
game->enemy[5].health=150;
game->enemy[5].healthmax=150;
game->enemy[5].damage=8;
game->enemy[5].islive=1;
game->enemy[5].leftlimit=620;
game->enemy[5].rightlimit=960;
game->enemy[5].isai=1;
game->enemy[5].ischasing=0;

game->item[0].rect.x=900;
game->item[0].rect.y=190;
game->item[0].rect.w=32;
game->item[0].rect.h=32;
game->item[0].type=ITEM_COIN;
game->item[0].isactive=1;

game->item[1].rect.x=700;
game->item[1].rect.y=360;
game->item[1].rect.w=32;
game->item[1].rect.h=32;
game->item[1].type=ITEM_COIN;
game->item[1].isactive=1;

game->item[2].rect.x=700;
game->item[2].rect.y=530;
game->item[2].rect.w=32;
game->item[2].rect.h=32;
game->item[2].type=ITEM_MEDKIT;
game->item[2].isactive=1;

game->item[3].rect.x=300;
game->item[3].rect.y=470;
game->item[3].rect.w=32;
game->item[3].rect.h=32;
game->item[3].type=ITEM_MEDKIT;
game->item[3].isactive=1;
}
}

/**
* @brief tests whether tow sdl rectangle overlap.
* @param a first rectangle.
* @param b second rectangle.
* @return 1 if the rectangle collide,0 otherwise.
*/
int checkcollision(SDL_Rect a,SDL_Rect b){
if(a.x + a.w <= b.x)
return 0;
if(b.x + b.w <= a.x)
return 0;
if(a.y + a.h <= b.y)
return 0;
if(b.y + b.h <= a.y)
return 0;

return 1;

}

/**
* @brief handles user input and SDL events such as movement,attack,shooting,and quitting the game.
* @param game pointer to the main GAME structure.
*/
void handleEvents(GAME *game)
{
SDL_Event e;

while(SDL_PollEvent(&e))
{
if(e.type==SDL_QUIT)
 game->runn=0;
        

if(e.type==SDL_KEYDOWN){

if(e.key.keysym.sym==SDLK_r)
{
game->player.rect.x=100;
game->player.rect.y=400;
game->player.rect.w=50;
game->player.rect.h=80;
game->player.speed=5;
game->player.health=100;
game->player.healthmax=100;
game->player.damagecooldown=0;
game->player.isattacking=0;
game->player.attackcooldown=0;
game->player.attackdamage=20;
game->player.rr=0;
game->player.ll=0;
game->player.att=0;

game->score=0;
game->playerframe=0;
game->playerframecounter=0;
game->enemynormalframe=0;
game->enemynormalframecounter=0;
game->enemystrongframe=0;
game->enemystrongframecounter=0;
game->showleveltransition=0;
game->transitionstarttime=0;
game->nextlevel=0;

loadlevel(game,1);
}
}
}
}

/**
* @brief execute the main game loop,updates animations and gameplay,renders all objects,and manages level transitions.
* @param game pointer to the main GAME structure.
*/
void runGame(GAME *game)
{
while(game->runn!=0)
{
int i, j;
int allenemydead = 1;

handleEvents(game);

if(game->showleveltransition==1)
{
if(SDL_GetTicks() - game->transitionstarttime >= 2000)
{          
 game->showleveltransition=0;
 loadlevel(game,game->nextlevel);
}            
}
else{
        
const Uint8 *keystate=SDL_GetKeyboardState(NULL);

if(game->player.damagecooldown > 0)
game->player.damagecooldown--;

if(game->player.attackcooldown > 0)
game->player.attackcooldown--;

if(keystate[SDL_SCANCODE_RIGHT])
{
game->player.rect.x += game->player.speed;
game->player.rr=1;
}
else
game->player.rr=0;


if(keystate[SDL_SCANCODE_LEFT])
{
game->player.rect.x-=game->player.speed;
game->player.ll=1;
}
else
game->player.ll=0;
            

if(keystate[SDL_SCANCODE_UP])
game->player.rect.y-=game->player.speed;

if(keystate[SDL_SCANCODE_DOWN])
game->player.rect.y+=game->player.speed;

if(game->player.rect.x < 0)
game->player.rect.x=0;
if(game->player.rect.y < 0)
game->player.rect.y=0;
if(game->player.rect.y + game->player.rect.h > 715)
game->player.rect.y=715 - game->player.rect.h;
if(game->player.rect.x + game->player.rect.w > 1200)
game->player.rect.x=1200 - game->player.rect.w;

if((keystate[SDL_SCANCODE_SPACE])&&(game->player.attackcooldown==0))
{
game->player.isattacking=1;
game->player.attackcooldown=20;
game->player.att=1;
}
else{
            
game->player.isattacking=0;
game->player.att=0;
}

for(i=0;i<6;i++){              

if(game->enemy[i].isai==1){
              
 if((game->player.rect.x >= game->enemy[i].leftlimit)&&(game->player.rect.x <= game->enemy[i].rightlimit)&& (abs(game->player.rect.y - game->enemy[i].rect.y) <= 55))                     
 game->enemy[i].ischasing=1;
                    
 else
 game->enemy[i].ischasing=0;               
                        
 if(game->enemy[i].ischasing==1)
                    
 if(game->player.rect.x > game->enemy[i].rect.x){      
game->enemy[i].direction=1;
game->enemy[i].rect.x+=game->enemy[i].speed + 1;
 }
  else if(game->player.rect.x < game->enemy[i].rect.x){
  game->enemy[i].direction=-1;
  game->enemy[i].rect.x-=game->enemy[i].speed + 1;
}

     if(game->enemy[i].rect.x + game->enemy[i].rect.w >= 1200)
 game->enemy[i].rect.x=game->enemy[i].rightlimit - game->enemy[i].rect.w;
      if(game->enemy[i].rect.x <= 0)
 game->enemy[i].rect.x=game->enemy[i].leftlimit;
 }                   
else{
 game->enemy[i].rect.x += game->enemy[i].speed * game->enemy[i].direction;

if(game->enemy[i].rect.x + game->enemy[i].rect.w >= game->enemy[i].rightlimit){                       
  game->enemy[i].rect.x=game->enemy[i].rightlimit - game->enemy[i].rect.w;
  game->enemy[i].direction=-1;
 }                       

 if(game->enemy[i].rect.x <= game->enemy[i].leftlimit)
{
  game->enemy[i].rect.x=game->enemy[i].leftlimit;
  game->enemy[i].direction=1;
 }
 
else{
  game->enemy[i].rect.x += game->enemy[i].speed * game->enemy[i].direction;

  if(game->enemy[i].rect.x + game->enemy[i].rect.w >= game->enemy[i].rightlimit){                   
 game->enemy[i].rect.x=game->enemy[i].rightlimit - game->enemy[i].rect.w;
 game->enemy[i].direction=-1;
 }                  

  if(game->enemy[i].rect.x <= game->enemy[i].leftlimit){
                    
 game->enemy[i].rect.x=game->enemy[i].leftlimit;
 game->enemy[i].direction=1;
 }
 }
}
  if(game->enemy[i].islive==1)
  allenemydead=0;

  if((game->enemy[i].islive==1)&&(checkcollision(game->player.rect, game->enemy[i].rect)==1))
   {
   game->enemy[i].iscollision=1;

  if(game->player.damagecooldown==0)
   {
  game->player.health -= game->enemy[i].damage;
   if(game->player.health<0)
 game->player.health=0;
 game->player.damagecooldown=30;
 }

 if(game->player.isattacking==1){
   if (game->enemy[i].islive==1){
      
game->enemy[i].health -= game->player.attackdamage;
if (game->enemy[i].health<0)
game->enemy[i].health=0;

if (game->enemy[i].health==0)
game->enemy[i].islive=0;

}
}
}
else
 game->enemy[i].iscollision=0;
                
}

for(j=0;j<4;j++){
 if((game->item[j].isactive==1)&&( checkcollision(game->player.rect,game->item[j].rect)==1)){              
  if(game->item[j].type==ITEM_COIN){
     game->score+=10;
printf("%d\n",game->score);
 }                   
else if(game->item[j].type==ITEM_MEDKIT){
game->player.health+=25;
   if(game->player.health > game->player.healthmax)
  game->player.health=game->player.healthmax;
}
 game->item[j].isactive=0;
}
}

if((allenemydead==1)&&(game->level==1)&&(game->showleveltransition==0)){            
game->showleveltransition=1;
game->transitionstarttime=SDL_GetTicks();
game->nextlevel=2;
}
else if((allenemydead==1)&&(game->level==2)){
            
printf("YOU WIN.\n");
game->runn=0;
}

game->playerframecounter++;
if(game->playerframecounter>8){
game->playerframecounter=0;
game->playerframe++;
 if(game->playerframe >= 6)
 game->playerframe = 0;

}

game->enemynormalframecounter++;
if(game->enemynormalframecounter > 10){
            
game->enemynormalframecounter=0;
game->enemynormalframe++;
   if(game->enemynormalframe >= 6)
  game->enemynormalframe=0;
}

 game->enemystrongframecounter++;
if(game->enemystrongframecounter > 10){
game->enemystrongframecounter=0;
game->enemystrongframe++;
if(game->enemystrongframe >= 6)
game->enemystrongframe=0;
            }
}

SDL_SetRenderDrawColor(game->render,255,255,255,255);
SDL_RenderClear(game->render);
SDL_RenderCopy(game->render,game->backgroundlevel1,NULL,NULL);

        
SDL_Rect playerbarbackground={20,20,200,20};
SDL_Rect playerbar={20,20,150 * game->player.health / game->player.healthmax,20};

SDL_SetRenderDrawColor(game->render,100,100,100,255);
SDL_RenderFillRect(game->render,&playerbarbackground);

SDL_SetRenderDrawColor(game->render,0,255,0,255);
SDL_RenderFillRect(game->render,&playerbar);


char score[50];
SDL_Color white={255,255,255,255};
SDL_Surface *ss;
SDL_Texture *ts;
SDL_Rect sr;

sprintf(score,"Score : %d",game->score);
ss=TTF_RenderText_Blended(game->font,score,white);

if(ss!=NULL){
ts=SDL_CreateTextureFromSurface(game->render,ss);
if(ts!=NULL){
sr.h=ss->h;
sr.w=ss->w;
sr.y=50;
sr.x=20;
SDL_RenderCopy(game->render,ts,NULL,&sr);
SDL_DestroyTexture(ts);
}
SDL_FreeSurface(ss);
}


        

if(game->player.att==1)
game->playersrc.x=game->playerframe * game->playersrc.w;
           
else if((game->player.rr==1)||(game->player.ll==1)){
game->playersrc.y=3 * game->playersrc.h;
game->playersrc.x=game->playerframe * game->playersrc.w;
}
else
game->playersrc.y=0;

        
SDL_Rect playerdraw;
playerdraw.x=game->player.rect.x - 5;
playerdraw.y=game->player.rect.y - 10;
playerdraw.w=game->player.rect.w + 10;
playerdraw.h=game->player.rect.h + 10;

SDL_RenderCopy(game->render,game->playertt,&game->playersrc,&playerdraw);
        
for(j=0;j<4;j++){
if(game->item[j].isactive==1){
  if(game->item[j].type==ITEM_COIN)
  SDL_RenderCopy(game->render,game->coin,NULL,&game->item[j].rect);
  else if(game->item[j].type==ITEM_MEDKIT)
  SDL_RenderCopy(game->render,game->medkit, NULL,&game->item[j].rect);
}
}

for(i=0;i<6;i++){
        
SDL_Rect rr;
SDL_Rect enemydraw;
SDL_RendererFlip flip;
SDL_Rect healthbarbg;
SDL_Rect healthbar;

if (game->enemy[i].islive==1){ 
enemydraw.x=game->enemy[i].rect.x - 5;
enemydraw.y=game->enemy[i].rect.y - 10;
enemydraw.w=game->enemy[i].rect.w + 20;
enemydraw.h=game->enemy[i].rect.h + 20;

if(game->enemy[i].healthmax==150){
   rr=game->enemystrongsrc;
   if(game->enemy[i].iscollision==1)
   rr.y=4 * rr.h;
   else
   rr.y=0;

rr.x = game->enemystrongframe * rr.w;

if(game->enemy[i].direction==-1)
 flip=SDL_FLIP_HORIZONTAL;
else
 flip=SDL_FLIP_NONE;

SDL_RenderCopyEx(game->render,game->enemystrongtt,&rr,&enemydraw,0,NULL,flip);
}
else{
rr = game->enemynormalsrc;

if(game->enemy[i].iscollision==1)
rr.y=4 * rr.h;
else
rr.y=0;

rr.x=game->enemynormalframe * rr.w;

if(game->enemy[i].direction==-1)
flip=SDL_FLIP_HORIZONTAL;
else
flip=SDL_FLIP_NONE;

SDL_RenderCopyEx(game->render,game->enemynormaltt,&rr,&enemydraw,0,NULL,flip);
}

healthbarbg.x=enemydraw.x;
healthbarbg.y=enemydraw.y - 10;
healthbarbg.w=enemydraw.w;
healthbarbg.h=4;

healthbar.x=enemydraw.x;
healthbar.y=enemydraw.y - 10;
healthbar.w=enemydraw.w * game->enemy[i].health / game->enemy[i].healthmax;
healthbar.h=4;

SDL_SetRenderDrawColor(game->render, 180, 180, 180, 255);
SDL_RenderFillRect(game->render, &healthbarbg);

if(game->enemy[i].healthmax == 150)
 SDL_SetRenderDrawColor(game->render, 255, 165, 0, 255);
else
 SDL_SetRenderDrawColor(game->render, 255, 0, 0, 255);

SDL_RenderFillRect(game->render, &healthbar);
}
}

if(game->showleveltransition==1){
       
SDL_Color white={255,255,255,255};
SDL_Surface *texts;
SDL_Texture *text;
SDL_Rect textrect;
SDL_Rect over={0,0,1200,715};

SDL_SetRenderDrawBlendMode(game->render,SDL_BLENDMODE_BLEND);
SDL_SetRenderDrawColor(game->render,0,0,0,180);
SDL_RenderFillRect(game->render,&over);

texts=TTF_RenderText_Blended(game->font,"NEXT LEVEL",white);
if(texts!=NULL){
            
text=SDL_CreateTextureFromSurface(game->render,texts);
if (text!=NULL)
{
 textrect.w=texts->w;
 textrect.h=texts->h;
 textrect.x=(1200 - texts->w) / 2;
 textrect.y=(715 - texts->h) / 2;

SDL_RenderCopy(game->render, text, NULL, &textrect);
SDL_DestroyTexture(text);
 }
 SDL_FreeSurface(texts);
}
}

SDL_RenderPresent(game->render);
SDL_Delay(16);
}
}

/**
* @brief releases all allocated resources such as textures,font,renderer,and window,then shuts down SDL subsystems.
* @param game pointer to the main GAME structure.
*/
void cleanupGame(GAME *game)
{
SDL_DestroyTexture(game->coin);
SDL_DestroyTexture(game->medkit);
SDL_DestroyTexture(game->playertt);
SDL_DestroyTexture(game->enemynormaltt);
SDL_DestroyTexture(game->enemystrongtt);
SDL_DestroyTexture(game->backgroundlevel1);
TTF_CloseFont(game->font);
SDL_DestroyRenderer(game->render);
SDL_DestroyWindow(game->window);
TTF_Quit();
IMG_Quit();
SDL_Quit();
}
