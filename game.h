/**
* @file game.h
* @brief header file for the main game logic,entities,items,and function declaration.
* @author OBAI
* @version 1.0
* @date 2026-05-1
*
* this file contains the structures and function prototypes used to mange the game,playerenemis,items,levels
* collision and rendering.
*/

#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>

/** @brief constant representing a coin item. */
#define ITEM_COIN 1

/** @brief constant representing a medkit item. */
#define ITEM_MEDKIT 2

/**
* @struct Player
* @brief respresent the player character and its combat/movement attributes.
*/
typedef struct{
/** @brief position and size of the player pn screen. */
SDL_Rect rect;

/** @brief movement speed of the player. */
int speed;

/** @brief current health points of the player. */
int health;

/** @brief maximum health points of the player. */
int healthmax;

/** @brief damage cooldown timer to avoid repeated instant damage. */
int damagecooldown;

/** @brief indicates whether the player is currently attacking. */
int isattacking;

/** @brief cooldown timer between attacks. */
int attackcooldown;

/** @brief damage dealt by the player's attack. */
int attackdamage;

/** @brief right movement/animation state flag. */
int rr;

/** @brief left movement/animation state flag. */
int ll;

/** @brief attack animation/state flag. */
int att;
}Player;

/**
* @struct Enemy
* @brief represents an enemy with movement,health,AI,and collision behavior.
*/
typedef struct{
/** @brief position and size of the enemy on screen. */
SDL_Rect rect;

/** @brief movement speed of the enemy .*/
int speed;

/** @brief current moving direction of the enemy. */
int direction;

/** @brief collision state of the enemy. */
int iscollision;

/** @brief cuurent health points of the enemy. */
int health;

/** @brief maximum health points of the enemy. */
int healthmax;

/** @brief damage dealt by the enemy. */
int damage;

/** @brief indicates whether the enemy is alive. */
int islive;

/** @brief right movement boundary of the enemy. */
int rightlimit;

/** @brief left movement boundary of the enemy. */
int leftlimit;

/** @brief indicates whether the enemy uses ai behavior. */
int isai;

/** @brief indicates whether the enemy is currently chasing the player. */
int ischasing;
}Enemy;

/**
* @struct Item
* @brief represents a collectible or usable item in the game.
*/
typedef struct{
/** @brief position and size of the item on screen. */
SDL_Rect rect;

/** @brief type of the item such as coin or medkit. */
int type;

/** @brief indicates whether the item is still active in the level. */
int isactive;
}Item;

typedef struct
{
/** @brief main application widow. */
SDL_Window *window;

/** @brief main renderer used for drawing textures and objects. */
SDL_Renderer *render;

/** @brief game state variables such as running flag,score,and current level. */
int runn,score,level,playerframe,playerframecounter,enemynormalframe,enemynormalframecounter,enemystrongframe,enemystrongframecounter,nextlevel,showleveltransition;

/** @brief game textures for background,items,player,and enemies. */
SDL_Texture *backgroundlevel1,*coin,*medkit,*playertt,*enemynormaltt,*enemystrongtt;

/** @brief the main player object. */
Player player;

/** @brief array containing all enemies in the level. */
Enemy enemy[6];

/** @brief array containing all collectible items in the level. */
Item item[4];

/** @brief source rectangle for player animation frames. */
SDL_Rect playersrc;

/** @brief source rectangle for normal enemy animation frames. */
SDL_Rect enemynormalsrc;

/** @brief source rectangle for strong enemy animation frames.*/
SDL_Rect enemystrongsrc;

/** @brief font used for rendering text. */
TTF_Font *font;

/** @brief stores the start time of the level transition effect. */
Uint32 transitionstarttime;
}GAME;

/**
* @brief initializes SDL,creat the window and renderer,and prepares game resources.
* @param game pointer to the main GAME structure.
* @return 1 if initialization succeeds,0 otherwise.
*/
int initGame(GAME *game);

/**
* @brief loads a specific level and initializes its enemies,item,and state.
* @param game pointer to the main GAME structure.
* @param levelnumber the number of the level to load.
*/
void loadlevel(GAME *game, int levelnumber);

/**
* @brief checks whether tow rectangle overlep.
* @param a first rectangle.
* @param b second rectangle.
* @return 1 if the rectangle collide,0 otherwise.
*/
int checkcollision(SDL_Rect a, SDL_Rect b);

/**
* @brief handles keyboard,window,and player input events.
* @param game pointer to the main GAME structure.
*/
void handleEvents(GAME *game);

/**
* @brief runs the main game loop including update,rendering,and the gameplay logic.
* @param game pointer to the main GAME structure.
*/
void runGame(GAME *game);

/**
* @brief frees textures fonts,render,window,and other allocated resources.
* @param game pointer to the main GAME structure.
*/
void cleanupGame(GAME *game);

#endif
