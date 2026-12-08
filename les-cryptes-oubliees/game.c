#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void set_message(Game *game, const char *message)
{
    snprintf(game->message, sizeof(game->message), "%s", message);
}

static bool add_monster(Game *game, const char *name, int hp, int attack,
                        int x, int y, bool boss)
{
    Monster *tmp = realloc(game->monsters,
                           (game->monster_count + 1) * sizeof(*game->monsters));
    if (tmp == NULL) return false;
    game->monsters = tmp;
    snprintf(tmp[game->monster_count].name, MAX_NAME, "%s", name);
    tmp[game->monster_count].hp = hp;
    tmp[game->monster_count].attack = attack;
    tmp[game->monster_count].x = x;
    tmp[game->monster_count].y = y;
    tmp[game->monster_count].alive = true;
    tmp[game->monster_count].boss = boss;
    game->monster_count++;
    return true;
}

static bool add_item(Game *game, ItemType type, int x, int y, int amount)
{
    Item *tmp = realloc(game->items, (game->item_count + 1) * sizeof(*game->items));
    if (tmp == NULL) return false;
    game->items = tmp;
    tmp[game->item_count].type = type;
    tmp[game->item_count].x = x;
    tmp[game->item_count].y = y;
    tmp[game->item_count].amount = amount;
    tmp[game->item_count].taken = false;
    game->item_count++;
    return true;
}

static void build_map(Game *game)
{
    int x, y;
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            game->map[y][x] = (y == 0 || y == MAP_H - 1 || x == 0 || x == MAP_W - 1) ? '#' : '.';
            game->explored[y][x] = false;
            game->traps[y][x] = false;
        }
    }
    /* Cloisons qui dessinent des salles et des couloirs. */
    for (x = 5; x < 30; x++) game->map[4][x] = '#';
    game->map[4][10] = '.';
    game->map[4][23] = '.';
    for (x = 2; x < 34; x++) game->map[9][x] = '#';
    game->map[9][7] = '.';
    game->map[9][19] = '.';
    game->map[9][29] = '.';
    for (y = 2; y < 9; y++) game->map[y][16] = '#';
    game->map[6][16] = '.';
    for (y = 5; y < 13; y++) game->map[y][33] = '#';
    game->map[8][33] = '+';
    game->traps[3][8] = true;
    game->traps[7][12] = true;
    game->traps[11][25] = true;
    if (game->level >= 2) {
        for (x = 20; x < 28; x++) game->map[6][x] = '#';
        game->map[6][24] = '.';
        game->traps[5][22] = true;
        game->traps[12][8] = true;
    }
    if (game->level >= 3) {
        for (y = 2; y < 8; y++) game->map[y][28] = '#';
        game->map[5][28] = '.';
        game->traps[6][30] = true;
        game->traps[10][18] = true;
    }
    game->map[13][36] = '>';
}

static bool populate_level(Game *game)
{
    free(game->monsters);
    free(game->items);
    game->monsters = NULL;
    game->items = NULL;
    game->monster_count = 0;
    game->item_count = 0;
    game->door_open = false;
    build_map(game);

    if (!add_monster(game, "Rat-geant", 8 + game->level, 2, 8, 2, false)) return false;
    if (!add_monster(game, "Squelette", 12 + game->level * 2, 3, 25, 6, false)) return false;
    if (game->level >= 2 && !add_monster(game, "Gardien", 18, 4, 30, 11, false)) return false;
    if (game->level == 3 && !add_monster(game, "Gardien-des-cryptes", 35, 6, 35, 12, true)) return false;

    if (!add_item(game, ITEM_POTION, 4, 2, 1)) return false;
    if (!add_item(game, ITEM_GOLD, 12, 6, 8 + game->level * 3)) return false;
    if (!add_item(game, ITEM_KEY, 28, 12, 1)) return false;
    if (game->level == 3 && !add_item(game, ITEM_ARTIFACT, 36, 12, 1)) return false;
    return true;
}

bool game_init(Game *game, const char *name)
{
    memset(game, 0, sizeof(*game));
    snprintf(game->player.name, MAX_NAME, "%s", name != NULL && name[0] != '\0' ? name : "Aventurier");
    game->player.max_hp = 30;
    game->player.hp = 30;
    game->player.attack = 5;
    game->player.potions = 1;
    game->player.x = 2;
    game->player.y = 2;
    game->level = 1;
    game->running = true;
    if (!populate_level(game)) {
        game_destroy(game);
        return false;
    }
    set_message(game, "Bienvenue dans les Cryptes oubliees !");
    return true;
}

void game_destroy(Game *game)
{
    free(game->monsters);
    free(game->items);
    game->monsters = NULL;
    game->items = NULL;
    game->monster_count = 0;
    game->item_count = 0;
}

static Monster *monster_at(Game *game, int x, int y)
{
    size_t i;
    for (i = 0; i < game->monster_count; i++) {
        if (game->monsters[i].alive && game->monsters[i].x == x && game->monsters[i].y == y)
            return &game->monsters[i];
    }
    return NULL;
}

static void monster_turn(Game *game)
{
    size_t i;
    for (i = 0; i < game->monster_count; i++) {
        Monster *m = &game->monsters[i];
        int dx = 0, dy = 0;
        if (!m->alive) continue;
        if (abs(game->player.x - m->x) + abs(game->player.y - m->y) <= 1) {
            game->player.hp -= m->attack;
            snprintf(game->message, sizeof(game->message), "%s vous frappe (-%d PV).", m->name, m->attack);
            if (game->player.hp <= 0) {
                game->player.hp = 0;
                game->running = false;
                set_message(game, "Vous etes tombe dans les cryptes. Partie terminee.");
                return;
            }
        } else if (abs(game->player.x - m->x) + abs(game->player.y - m->y) < 8) {
            if (game->player.x > m->x) dx = 1;
            else if (game->player.x < m->x) dx = -1;
            else if (game->player.y > m->y) dy = 1;
            else if (game->player.y < m->y) dy = -1;
            if (game->map[m->y + dy][m->x + dx] == '.' &&
                monster_at(game, m->x + dx, m->y + dy) == NULL &&
                !(game->player.x == m->x + dx && game->player.y == m->y + dy)) {
                m->x += dx;
                m->y += dy;
            }
        }
    }
}

static void collect_items(Game *game)
{
    size_t i;
    for (i = 0; i < game->item_count; i++) {
        Item *item = &game->items[i];
        if (item->taken || item->x != game->player.x || item->y != game->player.y) continue;
        item->taken = true;
        if (item->type == ITEM_POTION) {
            game->player.potions += item->amount;
            set_message(game, "Vous trouvez une potion.");
        } else if (item->type == ITEM_GOLD) {
            game->player.gold += item->amount;
            snprintf(game->message, sizeof(game->message), "Vous trouvez %d pieces d'or.", item->amount);
        } else if (item->type == ITEM_KEY) {
            game->player.keys += item->amount;
            set_message(game, "Vous trouvez une cle ancienne.");
        } else {
            game->won = true;
            game->running = false;
            set_message(game, "Vous avez retrouve l'Artefact ! La crypte est sauvee.");
        }
    }
}

void game_move(Game *game, int dx, int dy)
{
    int nx = game->player.x + dx;
    int ny = game->player.y + dy;
    Monster *monster;
    if (!game->running || nx < 1 || nx >= MAP_W - 1 || ny < 1 || ny >= MAP_H - 1) return;
    if (game->map[ny][nx] == '#') {
        set_message(game, "Un mur vous bloque le passage.");
        return;
    }
    if (game->map[ny][nx] == '+') {
        if (game->player.keys <= 0) {
            set_message(game, "Porte verrouillee : trouvez une cle.");
            return;
        }
        game->player.keys--;
        game->map[ny][nx] = '.';
        game->door_open = true;
        set_message(game, "Vous utilisez une cle et ouvrez la porte.");
    }
    monster = monster_at(game, nx, ny);
    if (monster != NULL) {
        monster->hp -= game->player.attack;
        snprintf(game->message, sizeof(game->message), "Vous frappez %s (-%d PV).", monster->name, game->player.attack);
        if (monster->hp <= 0) {
            monster->alive = false;
            game->player.gold += monster->boss ? 25 : 3;
            set_message(game, monster->boss ? "Le gardien est vaincu !" : "Monstre vaincu ! (+3 or)");
        }
        monster_turn(game);
        return;
    }
    game->player.x = nx;
    game->player.y = ny;
    if (game->traps[ny][nx]) {
        game->traps[ny][nx] = false;
        game->player.hp -= 5;
        set_message(game, "Piege ! Vous perdez 5 points de vie.");
        if (game->player.hp <= 0) {
            game->player.hp = 0;
            game->running = false;
            return;
        }
    } else {
        set_message(game, "Vous avancez prudemment.");
    }
    collect_items(game);
    if (game->map[ny][nx] == '>') {
        if (game->level < 3) set_message(game, "Escalier trouve : appuyez sur ENTREE pour descendre.");
        else set_message(game, "Vous avez atteint le fond de la crypte.");
    }
    monster_turn(game);
}

void game_use_potion(Game *game)
{
    if (game->player.potions <= 0) {
        set_message(game, "Vous n'avez plus de potion.");
        return;
    }
    if (game->player.hp == game->player.max_hp) {
        set_message(game, "Vos points de vie sont deja au maximum.");
        return;
    }
    game->player.potions--;
    game->player.hp += 12;
    if (game->player.hp > game->player.max_hp) game->player.hp = game->player.max_hp;
    set_message(game, "Vous buvez une potion (+12 PV).");
    monster_turn(game);
}

void game_show_inventory(Game *game)
{
    snprintf(game->message, sizeof(game->message), "Inventaire : %d potion(s), %d cle(s), %d pieces d'or.",
             game->player.potions, game->player.keys, game->player.gold);
}

void game_next_level(Game *game)
{
    if (game->player.x != 36 || game->player.y != 13) {
        set_message(game, "Vous devez rejoindre l'escalier (>) pour descendre.");
        return;
    }
    if (game->level >= 3) {
        set_message(game, "C'est le dernier niveau. Trouvez l'artefact !");
        return;
    }
    game->level++;
    game->player.x = 2;
    game->player.y = 2;
    if (!populate_level(game)) {
        game->running = false;
        set_message(game, "Erreur : memoire insuffisante.");
        return;
    }
    snprintf(game->message, sizeof(game->message), "Vous descendez au niveau %d.", game->level);
}

char game_tile_at(const Game *game, int y, int x)
{
    size_t i;
    if (y < 0 || y >= MAP_H || x < 0 || x >= MAP_W) return ' ';
    if (!game->explored[y][x]) return ' ';
    if (game->player.x == x && game->player.y == y) return '@';
    for (i = 0; i < game->monster_count; i++) {
        if (game->monsters[i].alive && game->monsters[i].x == x && game->monsters[i].y == y)
            return game->monsters[i].boss ? 'B' : 'M';
    }
    for (i = 0; i < game->item_count; i++) {
        if (!game->items[i].taken && game->items[i].x == x && game->items[i].y == y) {
            if (game->items[i].type == ITEM_POTION) return 'P';
            if (game->items[i].type == ITEM_GOLD) return '$';
            if (game->items[i].type == ITEM_KEY) return 'k';
            if (game->items[i].type == ITEM_ARTIFACT) return '*';
        }
    }
    if (game->traps[y][x]) return '!';
    return game->map[y][x];
}

bool game_save(const Game *game, const char *filename)
{
    FILE *file = fopen(filename, "w");
    size_t i;
    int y, x;
    if (file == NULL) return false;
    fprintf(file, "%s\n%d %d %d %d %d %d %d %d %d\n", game->player.name,
            game->player.hp, game->player.max_hp, game->player.attack, game->player.gold,
            game->player.x, game->player.y, game->player.potions, game->player.keys, game->level);
    fprintf(file, "%d\n", game->door_open ? 1 : 0);
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) fprintf(file, "%d", game->explored[y][x] ? 1 : 0);
        fputc('\n', file);
    }
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) fprintf(file, "%d", game->traps[y][x] ? 1 : 0);
        fputc('\n', file);
    }
    fprintf(file, "%zu\n", game->monster_count);
    for (i = 0; i < game->monster_count; i++) {
        const Monster *m = &game->monsters[i];
        fprintf(file, "%s %d %d %d %d %d %d\n", m->name, m->hp, m->attack, m->x, m->y, m->alive, m->boss);
    }
    fprintf(file, "%zu\n", game->item_count);
    for (i = 0; i < game->item_count; i++) {
        const Item *item = &game->items[i];
        fprintf(file, "%d %d %d %d %d\n", (int)item->type, item->x, item->y, item->amount, item->taken);
    }
    fclose(file);
    return true;
}

bool game_load(Game *game, const char *filename)
{
    FILE *file = fopen(filename, "r");
    size_t i, count;
    int y, x, value, door_open;
    if (file == NULL) return false;
    game_destroy(game);
    memset(game, 0, sizeof(*game));
    if (fgets(game->player.name, MAX_NAME, file) == NULL ||
        fscanf(file, "%d %d %d %d %d %d %d %d %d", &game->player.hp, &game->player.max_hp,
               &game->player.attack, &game->player.gold, &game->player.x, &game->player.y,
               &game->player.potions, &game->player.keys, &game->level) != 9) goto failure;
    if (fscanf(file, "%d", &door_open) != 1) goto failure;
    game->player.name[strcspn(game->player.name, "\n")] = '\0';
    build_map(game);
    game->door_open = door_open != 0;
    if (game->door_open) game->map[8][33] = '.';
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            if (fscanf(file, "%1d", &value) != 1) goto failure;
            game->explored[y][x] = value != 0;
        }
    }
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            if (fscanf(file, "%1d", &value) != 1) goto failure;
            game->traps[y][x] = value != 0;
        }
    }
    if (fscanf(file, "%zu", &count) != 1 || count > 1000) goto failure;
    for (i = 0; i < count; i++) {
        Monster m;
        int alive, boss;
        if (fscanf(file, "%31s %d %d %d %d %d %d", m.name, &m.hp, &m.attack,
                   &m.x, &m.y, &alive, &boss) != 7) goto failure;
        if (!add_monster(game, m.name, m.hp, m.attack, m.x, m.y, boss != 0)) goto failure;
        game->monsters[game->monster_count - 1].alive = alive != 0;
    }
    if (fscanf(file, "%zu", &count) != 1 || count > 1000) goto failure;
    for (i = 0; i < count; i++) {
        int type, ix, iy, amount, taken;
        if (fscanf(file, "%d %d %d %d %d", &type, &ix, &iy, &amount, &taken) != 5 ||
            type < ITEM_POTION || type > ITEM_ARTIFACT) goto failure;
        if (!add_item(game, (ItemType)type, ix, iy, amount)) goto failure;
        game->items[game->item_count - 1].taken = taken != 0;
    }
    fclose(file);
    game->running = true;
    set_message(game, "Partie chargee.");
    return true;

failure:
    fclose(file);
    game_destroy(game);
    return false;
}
