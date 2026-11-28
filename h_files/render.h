//
// Created by Admin on 05.11.2026.
//

#ifndef LOOTER_RENDER_H
#define LOOTER_RENDER_H
#include "game.h"

#include "world.h"

#define VISIBLE_ITEMS 5


extern const int screen_x;
extern const int screen_y;
void render_screen(World *world, Looter *looter);
void hideCursor();
void showCursor();
void clearScreen();
void show_inventory_menu(const Looter *player);
void show_help_menu(void);
void show_base_menu(Looter *player);
int exit_tabale(World *world, Looter *looter);

#endif //LOOTER_RENDER_H
