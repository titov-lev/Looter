#include <stdio.h>
#include "../h_files/render.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include <conio.h>
#include <ctype.h>

#include "../h_files/game.h"
#include "../h_files/world.h"
const int screen_x = 10;
const int screen_y = 10;
const float start_prisce_wieght = 5;
const float start_prisce_voume = 5;
#define MODEL_COUNT 4

#define UPGRADE_OPTIONS_COUNT (3 + MODEL_COUNT)

int exit_tabale(World *world, Looter *looter) {
    while (1) {
        printf("\n");
        printf("====================================================\n");
        printf("              ROBO LOOTER - SYSTEM EXIT             \n");
        printf("====================================================\n");
        printf("+--------------------------------------------------+\n");
        printf("| Are you sure you want to quit the wasteland?     |\n");
        printf("|   [Y]       - Yes, power down unit               |\n");
        printf("|   [N / ESC] - No, resume scavenging              |\n");
        printf("+--------------------------------------------------+\n");

        char key = (char)_getch();

        if (key == 0 || (unsigned char)key == 0xE0) {
            (void)_getch();
            continue;
        }

        char ch = (char)tolower((unsigned char)key);

        if (ch == 'y' || ch == 'Y') {
            printf(">> Powering down unit... Goodbye, looter.\n");
            return 0;
        }

        if (ch == 'n' || key == 27 || key == 'N') {
            printf(">> Shutdown aborted. Back to scavenging.\n");
            render_screen(world, looter);
            return 1;
        }

        printf(">> [ERR] Unknown command. Press [Y] or [N].\n");
    }
}




static int calc_scroll_start(int total_items, int selected) {
    if (total_items <= VISIBLE_ITEMS) {
        return 0;
    }
    int start = selected - (VISIBLE_ITEMS / 2);
    if (start < 0) {
        start = 0;
    }
    if (start > total_items - VISIBLE_ITEMS) {
        start = total_items - VISIBLE_ITEMS;
    }
    return start;
}



void print_dynamic_log_box(const char *message) {
    int box_width = 55;

    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "%s", message);

    int len = strlen(buffer);
    int cursor = 0;

    printf("+");
    for (int i = 0; i < box_width; i++) printf("-");
    printf("+\n");

    if (len == 0) {
        printf("|%-*s|\n", box_width, "");
    } else {
        while (cursor < len) {
            int chunk_size = box_width;

            if (cursor + chunk_size > len) {
                chunk_size = len - cursor;
            } else {
                int last_space = -1;
                for (int i = cursor + chunk_size; i > cursor; i--) {
                    if (buffer[i] == ' ') {
                        last_space = i;
                        break;
                    }
                }
                if (last_space != -1) {
                    chunk_size = last_space - cursor;
                }
            }

            printf("|%-*.*s|\n", box_width, chunk_size, &buffer[cursor]);

            cursor += chunk_size;

            while (cursor < len && buffer[cursor] == ' ') {
                cursor++;
            }
        }
    }

    printf("+");
    for (int i = 0; i < box_width; i++) printf("-");
    printf("+\n");
}




void show_help_menu(void) {
    int in_help = 1;
    int page = 0; // 0: Overview & Controls, 1: Mechanics & Capacity 2 Compass
    int maks_page = 3;

    while (in_help) {
        clearScreen();
        printf("====================================================\n");
        printf("              ROBO LOOTER - HELP & MANUAL           \n");
        printf("====================================================\n");

        if (page == 0) {
            printf("--- PAGE %d/%d: OBJECTIVES & CONTROLS ---\n\n", page+1,maks_page);
            printf("[ EXPLORATION & STORY ]\n");
            printf("  - Explore an INFINITE CHUNK WORLD generated on demand.\n");
            printf("  - Uncover the lost history of the wasteland by scanning\n");
            printf("    terminals, relics, and ancient structures.\n");
            printf("  - Scavenge for lost resources and return to Home Base [B] for sell your haul.\n\n");

            printf("[ CONTROLS ]\n");
            printf("  [W] [A] [S] [D]  - Move Robot\n");
            printf("  [H]              - Toggle Help Menu\n");
            printf("  [M]              - Open Shop / Upgrades\n");
            printf("  [Q]              - Quit Game\n");
            printf("  [E]              - Show Inventory\n");
            printf("  [B]              - Open Shop(if you in base)\n\n");
            printf("------------------------------------------------------------------------------\n");
            printf("  Page Press [A] for Prev Page|Press [D] for Next | Press [ESC] or [H] to Exit\n");
        }
        else if (page == 1) {
            printf("--- PAGE %d/%d: OBJECTIVES & CONTROLS ---\n\n", page+1,maks_page);
            printf("[ WEIGHT SYSTEM (kg) ]\n");
            printf("  - Every collected item adds mass to your inventory.\n");
            printf("  If item has mass more your  capacity you cnat take it(). \n");
            printf("  (also work with volume You need to find a balance between the value, weight, and volume of an object.) \n\n");

            printf("[ VOLUME SYSTEM (L) ]\n");
            printf("  - Bulkier items take up more physical space (Liters).\n");
            printf("  - Even light items (like plastic or empty tanks)\n");
            printf("    can fill up your storage volume quickly.\n\n");

            printf("[ TIP & STRATEGY ]\n");
            printf("  - Balance heavy scrap metals with high-volume items.\n");
            printf("  - Upgrade your storage modules at the Home Base [B].\n\n");
            printf("------------------------------------------------------------------------------\n");
            printf("  Page Press [A] for Prev Page|Press [D] for Next | Press [ESC] or [H] to Exit\n");
        }
        else if (page == 2) {
            printf("--- PAGE %d/%d: OBJECTIVES & CONTROLS ---\n", page+1,maks_page);
            printf("--- COMPASS & NAVIGATION MODULE ---\n");
            printf("              NORTH (^)\n");
            printf("                |\n");
            printf("          \\     |     /\n");
            printf("        NW \\    |    / NE\n");
            printf("            \\   |   /\n");
            printf("    WEST (<)---\\---+---(---> EAST\n");
            printf("            /   |   \\\n");
            printf("        SW /    |    \\ SE\n");
            printf("          /     |     \\\n");
            printf("                |\n");
            printf("              SOUTH (v)\n");
            printf("  The Compass is your primary lifeline while exploring\n");
            printf("  the endless wastelands. It always points toward your\n");
            printf("  Home Base [B] (coordinates 0,0).\n");

            printf("[ COMPASS UPGRADE LEVELS ]\n");

            printf("  - Level 1 [v1.0 - Direction Tracker | Cost: 75$]:\n");
            printf("    Unlocks cardinal directions (NORTH, SOUTH-EAST, etc.)\n");
            printf("    displayed live in your HUD panel.\n");

            printf("  - Level 2 [v2.0 - Distance Sensor | Cost: 120$]:\n");
            printf("    The ultimate upgrade! Adds precise distance\n");
            printf("    measurement (in meters/steps) alongside directions.\n");
            printf("    you can by it in shop\n");
            printf("------------------------------------------------------------------------------\n");
            printf("  Page Press [A] for Prev Page|Press [D] for Next | Press [ESC] or [H] to Exit\n");
        }


        char key = _getch();


        if (key == 27 || key == 'h' || key == 'H') {
            in_help = 0;
        }
        else if (key == 'd' || key == 'D') {
            page = (page+1)%maks_page;
        }
        else if (key == 'a' || key == 'A') {
            page = (page-1)%maks_page<0 ? maks_page-1:(page-1)%maks_page;
        }
    }
}


static void sell_selected_item(Looter *player, int index) {
    if (player->count <= 0 || index < 0 || index >= player->count) return;

    BlockType item = player->items[index];
    Object obj = all_object[item];

    player->capital += obj.price;
    player->current_weight -= obj.weight;
    player->current_volume -= obj.volume;

    // Защита от погрешности float (чтобы не было -0.0 kg)
    if (player->current_weight < 0.0f) player->current_weight = 0.0f;
    if (player->current_volume < 0.0f) player->current_volume = 0.0f;

    // Сдвигаем оставшиеся предметы влево
    for (int i = index; i < player->count - 1; i++) {
        player->items[i] = player->items[i + 1];
    }
    player->count--;
}


static float get_compass_price(int current_level) {
    switch (current_level) {
        case 0: return 75.0f;
        case 1: return 120.0f;
        case 2: return 180.0f;
        default: return 0.0f;
    }
}


static float get_model_price(int model_idx) {
    switch (model_idx) {
        case 0: return 0.0f;
        case 1: return 70.0f;
        case 2: return 90.0f;
        case 3: return 150.0f;
        default: return 50.0f;
    }
}


static void handle_upgrade_action(Looter *player, int choice, char *status_msg, size_t msg_size) {
    float weight_cost = start_prisce_wieght*(float)player->levl_weight;
    float volume_cost = start_prisce_voume*(float)player->levl_volume;

    if (choice == 0) {
        if (player->capital < weight_cost) {
            snprintf(status_msg, msg_size, "Not enough money! Need %.1f$", weight_cost);
            return;
        }
        player->capital -= weight_cost;
        player->capacity_weight += 5.0f;
        player->levl_weight++;
        snprintf(status_msg, msg_size, "Upgraded Max Weight to %.1f kg!", player->capacity_weight);
    }
    else if (choice == 1) {
        if (player->capital < volume_cost) {
            snprintf(status_msg, msg_size, "Not enough money! Need %.1f$", volume_cost);
            return;
        }
        player->capital -= volume_cost;
        player->capacity_volume += 5.0f;
        player->levl_volume++;
        snprintf(status_msg, msg_size, "Upgraded Max Volume to %.1f L!", player->capacity_volume);
    }
    else if (choice == 2) {
        if (player->compass_level >= 3) {
            snprintf(status_msg, msg_size, "Compass is already at MAX level (v3.0)!");
            return;
        }
        float c_cost = get_compass_price(player->compass_level);
        if (player->capital < c_cost) {
            snprintf(status_msg, msg_size, "Not enough money! Need %.1f$", c_cost);
            return;
        }
        player->capital -= c_cost;
        player->compass_level++;
        snprintf(status_msg, msg_size, "Compass upgraded to v%d.0!", player->compass_level);
    }
    else if (choice >= 3 && choice < UPGRADE_OPTIONS_COUNT) {
        int m = choice - 3;

        if (player->unlocked_models[m]) {
            player->type_model = m;
            snprintf(status_msg, msg_size, "Equipped model: %s", models[m]);
            return;
        }

        float price = get_model_price(m);
        if (player->capital < price) {
            snprintf(status_msg, msg_size, "Not enough money! Need %.1f$", price);
            return;
        }

        player->capital -= price;
        player->unlocked_models[m] = 1;
        player->type_model = m;
        snprintf(status_msg, msg_size, "Bought & equipped model: %s", models[m]);
    }
}

static void render_base_upgrades_tab(const Looter *player, int selected, const char *status_msg) {
    printf("--- [ TAB 2/2: UPGRADES & MODELS ] (A/D switch) ---\n\n");

    char lines[UPGRADE_OPTIONS_COUNT][96];
    snprintf(lines[0], sizeof(lines[0]),
             "Max Weight (+5.0 kg) | Cur: %.1f kg | Cost: %.1f$", player->capacity_weight, start_prisce_wieght*(float)player->levl_weight);
    snprintf(lines[1], sizeof(lines[1]),
             "Max Volume (+5.0 L)  | Cur: %.1f L  | Cost: %.1f$", player->capacity_volume, start_prisce_voume*(float)player->levl_volume);

    if (player->compass_level >= 3) {
        snprintf(lines[2], sizeof(lines[2]),
                 "Compass Module       | Cur: v3.0    | MAX LEVEL");
    } else {
        snprintf(lines[2], sizeof(lines[2]),
                 "Compass -> v%d.0      | Cur: v%d.0    | Cost: %.1f$",
                 player->compass_level + 1, player->compass_level,
                 get_compass_price(player->compass_level));
    }

    for (int m = 0; m < MODEL_COUNT; m++) {
        int idx = 3 + m;
        const char *equipped_tag = (player->type_model == m) ? "[EQUIPPED]" : "          ";

        if (player->unlocked_models[m]) {
            snprintf(lines[idx], sizeof(lines[idx]),
                     "Model %-6s %s | OWNED     | [ENTER: Equip]",
                     models[m], equipped_tag);
        } else {
            snprintf(lines[idx], sizeof(lines[idx]),
                     "Model %-6s %s | Cost: %.1f$ | [ENTER: Buy]",
                     models[m], equipped_tag, get_model_price(m));
        }
    }

    for (int i = 0; i < UPGRADE_OPTIONS_COUNT; i++) {
        char cursor = (i == selected) ? '>' : ' ';
        printf(" %c [%d] %s\n", cursor, i + 1, lines[i]);
    }

    printf("\n");
    print_dynamic_log_box(status_msg);
    printf("\n[ENTER / SPACE] Buy or Equip\n");
}


static void render_base_sell_tab(const Looter *player, int selected) {
    printf("--- [ TAB 1/2: SELL ITEMS ]  (Press A/D to switch) ---\n\n");

    if (player->count == 0) {
        printf("  [ Inventory is empty ]\n\n");
        return;
    }

    int start = calc_scroll_start(player->count, selected);
    int end = start + VISIBLE_ITEMS;
    if (end > player->count) end = player->count;

    if (start > 0) {
        printf("  ... (%d more above)\n", start);
    }

    for (int i = start; i < end; i++) {
        BlockType item = player->items[i];
        Object obj = all_object[item];
        char cursor = (i == selected) ? '>' : ' ';
        printf(" %c [%d] %-18s | %.1f kg | %.1f L | Price: %.1f$\n",
               cursor, i + 1, obj.name, obj.weight, obj.volume, obj.price);
    }

    if (end < player->count) {
        printf("  ... (%d more below)\n", player->count - end);
    }

    printf("\n--- SELECTED ITEM ---\n");
    Object cur = all_object[player->items[selected]];
    printf("Name: %s\n", cur.name);
    print_dynamic_log_box(cur.description ? cur.description : "No description.");
    printf("\n[ENTER / SPACE] Sell selected item\n");
}







void show_base_menu(Looter *player) {
    int tab = 0;          // 0 = SELL, 1 = UPGRADES
    int selected = 0;
    int in_menu = 1;
    char status_msg[128] = "Welcome to Base Terminal. Select an option.";

    while (in_menu) {
        clearScreen();
        printf("====================================================\n");
        printf("                    BASE SHOP                       \n");
        printf("====================================================\n");
        printf("Weight: %.1f / %.1f kg | Volume: %.1f / %.1f L | Capital: %.1f$\n",
               player->current_weight, player->capacity_weight,
               player->current_volume, player->capacity_volume, player->capital);
        printf("Items: %d\n\n", player->count);

        if (tab == 0) {
            if (player->count > 0 && selected >= player->count) {
                selected = player->count - 1;
            }
            if (selected < 0) {
                selected = 0;
            }
            render_base_sell_tab(player, selected);
        }
        else if (tab == 1) {
            if (selected >= UPGRADE_OPTIONS_COUNT) {
                selected = UPGRADE_OPTIONS_COUNT - 1;
            }
            if (selected < 0) {
                selected = 0;
            }
            render_base_upgrades_tab(player, selected, status_msg);
        }

        printf("\n[W/S] Select | [A/D] Switch Tab | [ESC / B / E] Exit\n");

        char key = _getch();

        if (key == 27 || key == 'e' || key == 'E' || key == 'b' || key == 'B') {
            in_menu = 0;
        }
        else if (key == 'a' || key == 'A' || key == 'd' || key == 'D') {
            tab = (tab + 1) % 2;
            selected = 0;
        }
        else if (key == 'w' || key == 'W') {
            int max_items = (tab == 0) ? player->count : UPGRADE_OPTIONS_COUNT;
            if (max_items > 0) {
                selected = (selected - 1 + max_items) % max_items;
            }
        }
        else if (key == 's' || key == 'S') {
            int max_items = (tab == 0) ? player->count : UPGRADE_OPTIONS_COUNT;
            if (max_items > 0) {
                selected = (selected + 1) % max_items;
            }
        }
        else if (key == 13 || key == ' ') { // Enter или Пробел
            if (tab == 0 && player->count > 0) {
                sell_selected_item(player, selected);
                if (selected >= player->count && player->count > 0) {
                    selected = player->count - 1;
                }
            }
            else if (tab == 1) {
                handle_upgrade_action(player, selected, status_msg, sizeof(status_msg));
            }
        }
    }
}


void show_inventory_menu(const Looter *player) {
    int selected = 0;
    int in_inv = 1;

    while (in_inv) {
        clearScreen();
        printf("====================================================\n");
        printf("                    INVENTORY                       \n");
        printf("====================================================\n");
        printf("Weight: %.1f / %.1f kg | Volume: %.1f / %.1f L | Capital %.1f$\n",
               player->current_weight, player->capacity_weight,
               player->current_volume, player->capacity_volume, player->capital);
        printf("Items: %d\n\n", player->count);

        if (player->count == 0) {
            printf("  [ Inventory is empty ]\n\n");
        } else {
            if (selected >= player->count) selected = player->count - 1;
            if (selected < 0) selected = 0;

            int start = calc_scroll_start(player->count, selected);
            int end = start + VISIBLE_ITEMS;
            if (end > player->count) end = player->count;

            if (start > 0) {
                printf("  ... (%d more above)\n", start);
            }

            for (int i = start; i < end; i++) {
                BlockType item = player->items[i];
                Object obj = all_object[item];
                char cursor = (i == selected) ? '>' : ' ';
                printf(" %c [%d] %-18s | %.1f kg | %.1f L | %s\n",
                       cursor, i + 1, obj.name, obj.weight, obj.volume, obj.model);
            }

            if (end < player->count) {
                printf("  ... (%d more below)\n", player->count - end);
            }

            printf("\n--- SELECTED ITEM ---\n");
            Object cur = all_object[player->items[selected]];
            printf("Name: %s\n", cur.name);
            print_dynamic_log_box(cur.description ? cur.description : "No description.");
        }

        printf("\n[W/S] Select | [E] or [ESC] Back to game\n");

        char key = _getch();
        if (key == 27 || key == 'e' || key == 'E') {
            in_inv = 0;
        } else if ((key == 'w' || key == 'W') && player->count > 0) {
            selected = (selected - 1 + player->count) % player->count;
        } else if ((key == 's' || key == 'S') && player->count > 0) {
            selected = (selected + 1) % player->count;
        }
    }
}

void print_compass(const Looter *player, int base_x, int base_y) {

    int dx = base_x - player->x;
    int dy = base_y - player->y;

    if (dx == 0 && dy == 0) {
        printf("You are at Home Base [B]\n");
        return;
    }

    if (player->compass_level <= 0) {
        printf("Module Not Installed\n");
        return;
    }

    const char *dir = "UNKNOWN";

    if (dy < 0 && dx == 0)      dir = "NORTH [^]";
    else if (dy > 0 && dx == 0) dir = "SOUTH [v]";
    else if (dx > 0 && dy == 0) dir = "EAST [>]";
    else if (dx < 0 && dy == 0) dir = "WEST [<]";
    else if (dy < 0 && dx > 0)  dir = "NORTH-EAST [/^]";
    else if (dy < 0 && dx < 0)  dir = "NORTH-WEST [^\\]";
    else if (dy > 0 && dx < 0)  dir = "SOUTH-WEST [v\\]";
    else if (dy > 0 && dx > 0)  dir = "SOUTH-EAST [/v]";

    if (player->compass_level == 1) {
        printf("[COMPASS v1.0]: Base Direction: %s\n", dir);
    }
    else if (player->compass_level == 2) {
        double distance = abs(dx) + abs(dy);

        printf("[COMPASS v2.0]: Base: %s | Distance: %.1f m\n", dir, distance);
    }
    else if (player->compass_level >= 3) {
        double distance = sqrt(dx*dx + dy*dy);

        printf("[COMPASS v3.0]: Base: %s | Distance: %.1f m\n", dir, distance);
    }
}


void hideCursor() {
    printf("\033[?25l");
}

void showCursor() {
    printf("\033[?25h");
}


void clearScreen() {
    printf("\033[H\033[2J\n");
}

void render_screen(World *world, Looter *looter) {
    clearScreen();
    printf("=== ROBO LOOTER ===\n");

    int cam_x = looter->x - screen_x / 2;
    int cam_y = looter->y - screen_y / 2;
    for (int y = 0; y < screen_y; y++) {
        for (int x = 0; x < screen_x; x++) {
            int map_x = cam_x + x;
            int map_y = cam_y + y;

            if (map_x == looter->x && map_y == looter->y) {
                printf("%-6s", models[looter->type_model]);
            }
            else {
                int cell_value = get_world_block(world, map_x, map_y);

                printf("%-6s", all_object[cell_value].model);
            }
        }
        printf("\n");
    }


    printf("\n---------- *h/H-help* -----------\n");
    printf("Name looter: %s | $: %.1f$\n", looter->name, looter->capital);
    printf("weight:   %.1f / %.1f kg\n", looter->current_weight, looter->capacity_weight);
    printf("volume: %.1f / %.1f l\n", looter->current_volume, looter->capacity_volume);
    printf("Items in the inventory: %d\n", looter->count);
    print_compass(looter, 0, 0);
    print_dynamic_log_box(looter->message);
    printf("\n-------- *e/E-inventory* --------\n");
}