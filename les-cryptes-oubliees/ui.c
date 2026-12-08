#include "ui.h"

#include <ncurses.h>
#include <string.h>

void ui_init(void)
{
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(1, COLOR_YELLOW, -1);
        init_pair(2, COLOR_RED, -1);
        init_pair(3, COLOR_GREEN, -1);
        init_pair(4, COLOR_CYAN, -1);
        init_pair(5, COLOR_MAGENTA, -1);
    }
}

void ui_close(void)
{
    endwin();
}

int ui_read_key(void)
{
    return getch();
}

static void draw_tile(int y, int x, char tile)
{
    int color = 0;
    if (tile == '@' || tile == '$' || tile == '*') color = 1;
    else if (tile == 'M' || tile == 'B' || tile == '!') color = 2;
    else if (tile == '>' ) color = 3;
    else if (tile == 'P' || tile == 'k') color = 5;
    else if (tile == '.') color = 4;
    if (color != 0) attron(COLOR_PAIR(color) | (tile == '@' ? A_BOLD : A_NORMAL));
    mvaddch(y, x, tile);
    if (color != 0) attroff(COLOR_PAIR(color) | A_BOLD);
}

void ui_draw(Game *game)
{
    int x, y;
    int map_x = 2, map_y = 3;
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            if (x >= game->player.x - 8 && x <= game->player.x + 8 &&
                y >= game->player.y - 6 && y <= game->player.y + 6)
                game->explored[y][x] = true;
        }
    }
    erase();
    mvprintw(0, 2, "LES CRYPTES OUBLIEES  -  Etage %d/3", game->level);
    mvprintw(1, 2, "Aventurier : %-20s  PV : %d/%d  Attaque : %d",
             game->player.name, game->player.hp, game->player.max_hp, game->player.attack);
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) draw_tile(map_y + y, map_x + x, game_tile_at(game, y, x));
    }
    mvprintw(3, 45, "INVENTAIRE");
    mvprintw(5, 45, "Potions : %d", game->player.potions);
    mvprintw(6, 45, "Cles    : %d", game->player.keys);
    mvprintw(7, 45, "Or      : %d", game->player.gold);
    mvprintw(9, 45, "LEGENDE");
    mvprintw(10, 45, "@ vous   M monstre");
    mvprintw(11, 45, "! piege   P potion");
    mvprintw(12, 45, "$ or      > escalier");
    mvprintw(13, 45, "+ porte a cle");
    mvprintw(13, 45, "B boss    * artefact");
    mvprintw(20, 2, "%s", game->message);
    mvprintw(22, 2, "ZQSD/Fleches: bouger | I: inventaire | P: potion | V: sauvegarder | Entree: descendre | Echap: quitter");
    refresh();
}

void ui_message(const char *message)
{
    mvprintw(20, 2, "%s", message);
    refresh();
    getch();
}

void ui_inventory(const Game *game)
{
    erase();
    mvprintw(2, 2, "INVENTAIRE DE %s", game->player.name);
    mvprintw(4, 2, "Potions : %d (touche P pour en boire)", game->player.potions);
    mvprintw(5, 2, "Cles    : %d", game->player.keys);
    mvprintw(6, 2, "Pieces  : %d", game->player.gold);
    mvprintw(9, 2, "Appuyez sur une touche pour revenir au jeu.");
    refresh();
    getch();
}

void ui_game_over(const Game *game)
{
    erase();
    if (game->won) mvprintw(5, 5, "VICTOIRE ! Vous avez trouve l'Artefact des Cryptes.");
    else if (game->quit) mvprintw(5, 5, "Vous quittez les cryptes. A bientot, aventurier !");
    else mvprintw(5, 5, "GAME OVER - Votre aventure s'acheve ici.");
    mvprintw(7, 5, "Aventurier : %s | Or collecte : %d", game->player.name, game->player.gold);
    mvprintw(9, 5, "Appuyez sur une touche pour quitter.");
    refresh();
    getch();
}
