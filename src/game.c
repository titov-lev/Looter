#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../h_files/game.h"


const Object all_object[BLOCK_MAX_TYPES] ={
    [BLOCK_EMPTY] = {
        .name = "Empty",
        .model = " . ",
        .can_go = 1,
        .can_up = 0,
        .width = 1,
        .height = 1,
        .description = "Nothing as always, nothing."
    },
    [BLOCK_BASE] = {
        .name = "Base",
        .model = " B ",
        .can_go = 1,
        .can_up = 0,
        .width = 1,
        .height = 1,
    },
    [BLOCK_CAN] = {
        .name = "Aluminum Can",
        .model = "o=o",
        .weight = 0.1f,
        .volume = 0.4f,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 0.5f,
        .min_distance = 0,
        .rar = 90,
        .description = "A can. Someone was thirsty. I hope they enjoyed it."
    },
    [BLOCK_PLASTIC_BOTTLE] = {
        .name = "Plastic Bottle",
        .model = "p.o",
        .weight = 0.2f,
        .volume = 1,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 0.4f,
        .min_distance = 0,
        .rar = 85,
        .description = "Still holding a little water. Not that anyone needs it."
    },
    [BLOCK_CARDBOARD_SHEET] = {
        .name = "Cardboard sheet",
        .model = "===",
        .weight = 0.05f,
        .volume = 3,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 1,
        .min_distance = 0,
        .rar = 75,
        .description = "A piece of cardboard. I wonder what it used to carry."
    },
    [BLOCK_OLD_WIRE] = {
        .name = "Old Wire",
        .model = "~/~",
        .weight = 1,
        .volume = 2,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 5,
        .min_distance = 5,
        .rar = 85,
        .description = "A wire. Perhaps something important once depended on it."
    },
    [BLOCK_OLD_BATTERY] = {
        .name = "Old Battery",
        .model = "-+-",
        .weight = 3,
        .volume = 2,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 12,
        .min_distance = 8,
        .rar = 40,
        .description = "No charge left."
    },
    [BLOCK_COPPER_COIL] = {
        .name = "Copper Coil",
        .model = "@@@",
        .weight = 6,
        .volume = 5,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 45,
        .min_distance = 15,
        .rar = 25,
        .description = "Copper. Humans used to make so many things with it."
    },
    [BLOCK_SCRAP_METAL] ={
        .name = "Scrap Metal",
        .model = "$##",
        .weight = 20,
        .volume = 30,
        .can_go = 0,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 25,
        .min_distance = 5,
        .rar = 50,
        .description = "Another piece of something that didn't last."
    },
    [BLOCK_AUTOMOBILE_TIRE] ={
        .name = "Automobile Tire",
        .model = " O ",
        .weight = 8,
        .volume = 25,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 25,
        .min_distance = 10,
        .rar = 44,
        .description = "A tire. I wonder where its vehicle went."
    },
    [BLOCK_GOLD_WATCH] ={
        .name = "Gold watch",
        .model = "(O)",
        .weight = 0.3f,
        .volume = 0.2f,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 100,
        .min_distance = 20,
        .rar = 4,
        .description = "A watch. Still ticking? No. Just another stopped clock."
    },
    [BLOCK_GOLD_BAR] ={
        .name = "Gold Bar",
        .model = "$AU",
        .weight = 4,
        .volume = 5,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 250,
        .min_distance = 50,
        .rar = 2,
        .description = "Gold! Humans really liked this shiny metal."
    },
    [BLOCK_DIAMOND] ={
        .name = "Diamond",
        .model = " <>",
        .weight = 0.1f,
        .volume = 1,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 500,
        .min_distance = 65,
        .rar = 1,
        .description = "A diamond. Beautiful. I wish someone could see it."
    },
    [BLOCK_CPU] ={
        .name = "CPU",
        .model = "CPU",
        .weight = 0.2f,
        .volume = 0.1f,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 60,
        .min_distance = 30,
        .rar = 10,
        .description = "A processor. It looks almost like my own brain."
    },
    [BLOCK_ELECTRIC_MOTOR]={
        .name = "Electric Motor",
        .model = "MOT",
        .weight = 18,
        .volume = 12,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 85,
        .min_distance = 25,
        .rar = 12,
        .description = "A motor. It used to make something move. Like me."
    },
    [BLOCK_CAT_ENGINE]={
        .name = "Cat Engine",
        .model = "ENG",
        .weight = 45,
        .volume = 35,
        .can_go = 1,
        .can_up = 1,
        .width = 1,
        .height = 1,
        .price = 180,
        .min_distance = 40,
        .rar = 5,
        .description = "An engine. I wonder if the car ever made it home."
    },
    [BLOCK_TREE] ={
        .name = "Tree",
        .model = "/|\\",
        .height =  1,
        .width = 1,
        .can_go = 0,
        .can_up = 0,
        .min_distance = 0,
        .rar = 70,
        .description = "A tree. Somehow, it kept growing."
    },
    [BLOCK_BIG_TREE] ={
        .name = "Big Tree",
        .model = "|||",
        .height = 2,
        .width = 2,
        .can_go = 0,
        .can_up = 0,
        .min_distance = 5,
        .rar = 40,
        .description = "This one is older than my oldest records."
    },
    [BLOCK_ROCK] = {
        .name = "Rock",
        .model = "/#\\",
        .height =  1,
        .width = 1,
        .can_go = 0,
        .can_up = 0,
        .min_distance = 0,
        .rar = 60,
        .description = "A rock. It has probably seen more than I ever will."
    },
    [BLOCK_BODY_OF_WATER]={
        .name = "Body of Water",
        .model = "~~~",
        .height = 3,
        .width = 2,
        .can_go = 0,
        .can_up = 0,
        .min_distance = 10,
        .rar = 19,
        .description = "Water! Still here. I wonder if it's safe to drink."
    },
    [BLOCK_ABANDONED_CAR]={
        .name = "Abandoned Car",
        .model = "[x]",
        .height = 2,
        .width = 2,
        .can_go = 0,
        .can_up = 0,
        .min_distance = 15,
        .rar = 10,
        .description = "A car. No driver, no destination. Just like me."
    },
    [BLOCK_BROKEN_ROBOT] ={
        .name = "Broken Robot",
        .model = "-_-",
        .height = 1,
        .width = 1,
        .can_go = 0,
        .can_up = 0,
        .min_distance = 30,
        .rar = 10,
        .description = "Planetary cleanup is behind schedule. Human personnel have been evacuated. Awaiting their return."
    },
    [BLOCK_RADIO_TOWER] = {
        .name = "Radio Tower",
        .model = "Y-Y",
        .height = 2,
        .width = 2,
        .can_go = 0,
        .can_up = 0,
        .min_distance = 50,
        .rar = 1,
        .description = "«Emergency signal detected. Human voice: \"Is anyone receiving this? We need help...\" Signal source unknown.» - I should report this to headquarters. ...Oh, right. No connection."
    },
    [BLOCK_NOTE] = {
        .name = "Scrap Note",
        .model = "TXT",
        .weight = 0.1f,
        .volume = 0.1f,
        .height = 1,
        .width = 1,
        .can_go = 1,
        .can_up = 1,
        .price = 2,
        .min_distance = 19,
        .rar = 2,
        .description = "[Planetary cleanup is behind schedule. Human personnel have been evacuated. Awaiting their return.] - I hope they remembered to take everything they need. I'll keep the planet clean until they return."
    },
    [BLOCK_AUDIO_LOG] = {
        .name = "Audio Log",
        .model = "REC",
        .weight = 0.2f,
        .volume = 0.1f,
        .height = 1,
        .width = 1,
        .can_go = 1,
        .can_up = 1,
        .price = 9,
        .min_distance = 10,
        .rar = 3,
        .description = "[Planetary cleanup is behind schedule. Human personnel have been evacuated. Awaiting their return.] - Understood. I'll keep working. I don't want them to come back to a dirty planet.",
    },
    [BLOCK_BULB] = {
        .name = "Bulb",
        .model = "@> ",
        .weight = 0.5f,
        .volume = 0.2f,
        .height = 1,
        .width = 1,
        .can_go = 1,
        .can_up = 1,
        .price = 0.9f,
        .min_distance = 10,
        .rar = 65,

    }

};









const char *models[] = {"(o.o)","[-_-]","\\^.^/","{z_z}"};
//char name[30]; int weight; float price; int volume;



Looter create_looter(const char *name, int x, int y) {
    Looter robot;
    strcpy(robot.name, name);
    robot.type_model = 0;
    robot.unlocked_models[0] = 1;
    robot.unlocked_models[1] = 0;
    robot.unlocked_models[2] = 0;
    robot.unlocked_models[3] = 0;
    robot.x = x;
    robot.y = y;

    robot.capital = 0;
    robot.count = 0;

    robot.capacity_weight = 5;
    robot.current_weight=0;
    robot.capacity_volume = 5;
    robot.current_volume = 0;
    robot.levl_volume = 1;
    robot.levl_weight = 1;


    robot.items = NULL;
    robot.items_capacity = 0;

    robot.compass_level = 0;

    snprintf(robot.message, sizeof(robot.message), "%s: %s",
         all_object[0].name,
         all_object[0].description);

    return robot;
}
EntityManager *em = NULL;
