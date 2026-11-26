//
// Created by Admin on 01.11.2026.
//

#ifndef LOOTER_WORLD_H
#define LOOTER_WORLD_H

#include "game.h"



World createWorld();
void free_world(World *world);
int get_world_block(World *world, int x, int y);
void set_world_block(World *world, int x, int y, int value);


#endif //LOOTER_WORLD_H
