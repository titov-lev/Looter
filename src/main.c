#include "../h_files/game.h"
#include "../h_files/world.h"
#include "../h_files/render.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>
#include <windows.h>

void trigger_base_interaction(Looter *looter) {
    const char *base_quotes[] = {
        "Home. Well... my designated operating station.",
        "Base operational. Everything is where I left it..",
        "My little corner of the world. Still waiting for its owners.",
        "All systems operational. I wish someone would check on me.",
        "Home sweet home. I wonder if humans had something like this."
    };

    int random_index = rand() % 5;

    snprintf(looter->message, sizeof(looter->message), "%s", base_quotes[random_index]);
}


void trigger_base_outing(Looter *looter) {
    const char *base_quotes[] = {
        "Another productive day ahead!",
        "I hope the humans will be proud of my progress.",
        "Back to work. The planet won't clean itself!",
        "Maybe today I'll find someone.",
        "Don't worry, little planet. I'll take care of you."
    };

    int random_index = rand() % 5;

    snprintf(looter->message, sizeof(looter->message), "%s", base_quotes[random_index]);
}







int main(int argc, char *argv[]) {
    int flag_on_base = 0;
    srand(time(NULL));
    char name[30];
    World world = createWorld();
    printf("type name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    Looter player = create_looter(name, 0, 1);
    system("cls");
    hideCursor();
    int running = 1;
    LARGE_INTEGER frequency;
    LARGE_INTEGER lastMove;
    LARGE_INTEGER currentTime;

    QueryPerformanceFrequency(&frequency);

    QueryPerformanceCounter(&lastMove);
    render_screen(&world, &player);
    while (running) {

        char key = _getch();


        int new_x = player.x;
        int new_y = player.y;

        QueryPerformanceCounter(&currentTime);
        double elapsed_ms = (double)(currentTime.QuadPart - lastMove.QuadPart) * 1000.0 / frequency.QuadPart;
        if (elapsed_ms >= 175) {

            lastMove = currentTime;


            if (key == 'w' || key == 'W') {
                new_y--;
            }
            else if (key == 's' || key == 'S') {
                new_y++;
            }
            else if (key == 'a' || key == 'A') {
                printf("left");
                new_x--;
            }
            else if (key == 'd' || key == 'D') {
                new_x++;
            }
            else if (key == 'q' || key == 'Q') {
                running = exit_tabale(&world,&player);
                continue;
            }
            else if (key == 'h' || key == 'H') {
                show_help_menu();
            }
            else if (key == 'e' || key == 'E') {
                show_inventory_menu(&player);
            }
            else if ((key == 'b' || key == 'B') && flag_on_base) {
                show_base_menu(&player);
            }
            else {
                continue;
            }

            int target_block = get_world_block(&world, new_x, new_y);
            const Object *target_obj = &all_object[target_block];

            if (target_block == BLOCK_BASE) {
                player.x = new_x;
                player.y = new_y;
                trigger_base_interaction(&player);
                flag_on_base = 1;
            }
            else if (target_obj->can_go == 0) {
                snprintf(player.message, sizeof(player.message), "%s: %s",
                         target_obj->name, target_obj->description);
                if (flag_on_base) {
                    flag_on_base = 0;
                    trigger_base_outing(&player);
                }
            }
            else {
                player.x = new_x;
                player.y = new_y;

                if (target_block == BLOCK_EMPTY) {
                    snprintf(player.message, sizeof(player.message), "%s: %s",
                             target_obj->name, target_obj->description);
                }
                else if (target_obj->can_up == 1) {
                    int fits_weight = (player.current_weight + target_obj->weight) <= player.capacity_weight;
                    int fits_volume = (player.current_volume + target_obj->volume) <= player.capacity_volume;

                    if (fits_weight && fits_volume) {
                        player.current_weight += target_obj->weight;
                        player.current_volume += target_obj->volume;

                        set_world_block(&world, new_x, new_y, BLOCK_EMPTY);

                        snprintf(player.message, sizeof(player.message), "Picked up: %s: %s",
                                 target_obj->name, target_obj->description);

                        if (player.count >= player.items_capacity) {
                            int new_cap = (player.items_capacity == 0) ? 8 : player.items_capacity * 2;
                            BlockType *temp = realloc(player.items, new_cap * sizeof(BlockType));
                            if (temp == NULL) {
                                printf("Memory Error Inventory\n");
                                exit(1);
                            }
                            player.items = temp;
                            player.items_capacity = new_cap;
                        }

                        player.items[player.count++] = (BlockType)target_block;
                    }
                    else {
                        snprintf(player.message, sizeof(player.message), "%s: %s (too heavy/bulky to carry)",
                                 target_obj->name, target_obj->description);
                    }
                }
                else {
                    snprintf(player.message, sizeof(player.message), "%s: %s",
                             target_obj->name, target_obj->description);
                }


                if (flag_on_base) {
                    flag_on_base = 0;
                    trigger_base_outing(&player);
                }

            }
            render_screen(&world, &player);
        }

    }

    free_world(&world);
    free(em);
    free(player.items);
}

