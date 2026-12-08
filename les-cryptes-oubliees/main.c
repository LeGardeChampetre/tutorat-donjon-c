#include "game.h"
#include "ui.h"

#include <ncurses.h>
#include <stdio.h>
#include <string.h>

static void ask_name(char *name, size_t size)
{
    printf("Nom de votre aventurier : ");
    if (fgets(name, (int)size, stdin) == NULL) {
        snprintf(name, size, "Aventurier");
        return;
    }
    name[strcspn(name, "\n")] = '\0';
    if (name[0] == '\0') snprintf(name, size, "Aventurier");
}

int main(void)
{
    Game game;
    char name[MAX_NAME];
    int key;
    bool loaded = false;

    memset(&game, 0, sizeof(game));
    printf("=== LES CRYPTES OUBLIEES ===\n");
    printf("1. Nouvelle partie\n2. Charger la sauvegarde\nChoix : ");
    if (scanf("%d", &key) != 1) key = 1;
    while (getchar() != '\n' && !feof(stdin)) { }
    if (key == 2) loaded = game_load(&game, SAVE_FILE);
    if (!loaded) {
        ask_name(name, sizeof(name));
        if (!game_init(&game, name)) {
            fprintf(stderr, "Impossible d'initialiser le jeu (memoire insuffisante).\n");
            return 1;
        }
    }

    ui_init();
    while (game.running) {
        ui_draw(&game);
        key = ui_read_key();
        switch (key) {
        case 'z': case 'Z': case KEY_UP: game_move(&game, 0, -1); break;
        case 's': case 'S': case KEY_DOWN: game_move(&game, 0, 1); break;
        case 'q': case 'Q': case KEY_LEFT: game_move(&game, -1, 0); break;
        case 'd': case 'D': case KEY_RIGHT: game_move(&game, 1, 0); break;
        case 'p': case 'P': game_use_potion(&game); break;
        case 'i': case 'I': ui_inventory(&game); break;
        case 'v': case 'V':
            if (game_save(&game, SAVE_FILE)) snprintf(game.message, sizeof(game.message), "Partie sauvegardee dans %s.", SAVE_FILE);
            else snprintf(game.message, sizeof(game.message), "Erreur lors de la sauvegarde.");
            break;
        case '\n': case KEY_ENTER: game_next_level(&game); break;
        case 27: game.quit = true; game.running = false; break;
        default: break;
        }
    }
    ui_game_over(&game);
    ui_close();
    game_destroy(&game);
    return 0;
}
