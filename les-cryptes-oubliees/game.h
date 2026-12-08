#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stddef.h>

#define MAP_H 15
#define MAP_W 40
#define MAX_NAME 32
#define SAVE_FILE "cryptes.sav"

typedef struct {
    char name[MAX_NAME];
    int hp;
    int max_hp;
    int attack;
    int gold;
    int x;
    int y;
    int potions;
    int keys;
} Player;

typedef struct {
    char name[MAX_NAME];
    int hp;
    int attack;
    int x;
    int y;
    bool alive;
    bool boss;
} Monster;

typedef enum { ITEM_POTION, ITEM_GOLD, ITEM_KEY, ITEM_ARTIFACT } ItemType;

typedef struct {
    ItemType type;
    int x;
    int y;
    int amount;
    bool taken;
} Item;

typedef struct {
    Player player;
    char map[MAP_H][MAP_W];
    bool explored[MAP_H][MAP_W];
    bool traps[MAP_H][MAP_W];
    int level;
    Monster *monsters;
    size_t monster_count;
    Item *items;
    size_t item_count;
    bool running;
    bool won;
    bool quit;
    bool door_open;
    char message[160];
} Game;

bool game_init(Game *game, const char *name);
void game_destroy(Game *game);
void game_move(Game *game, int dx, int dy);
void game_use_potion(Game *game);
void game_show_inventory(Game *game);
void game_next_level(Game *game);
bool game_save(const Game *game, const char *filename);
bool game_load(Game *game, const char *filename);
char game_tile_at(const Game *game, int y, int x);

#endif
