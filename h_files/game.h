#ifndef LOOTER_GAME_H
#define LOOTER_GAME_H



#define CHUNK_SIZE 5

typedef struct {
    int cx, cy;
    int grid[CHUNK_SIZE][CHUNK_SIZE];
} Chunk;

typedef struct {
    Chunk *chunks;
    int count;
    int capacity;
} World;



extern const char *models[];


typedef enum {
    BLOCK_EMPTY = 0,        // nothing
    BLOCK_BASE,             // BASE

    BLOCK_CAN,            // CAN
    BLOCK_PLASTIC_BOTTLE,          // PLASTIC BOTTLE
    BLOCK_CARDBOARD_SHEET,

    BLOCK_OLD_WIRE,
    BLOCK_OLD_BATTERY,
    BLOCK_COPPER_COIL,

    BLOCK_AUTOMOBILE_TIRE,
    BLOCK_SCRAP_METAL,

    BLOCK_ELECTRIC_MOTOR,
    BLOCK_CAT_ENGINE,

    BLOCK_GOLD_BAR,
    BLOCK_DIAMOND,
    BLOCK_CPU,
    BLOCK_GOLD_WATCH,
    //_________________________________
    BLOCK_TREE,
    BLOCK_BIG_TREE,
    BLOCK_ROCK,
    BLOCK_ABANDONED_CAR,
    BLOCK_BODY_OF_WATER,

    //_____________________________________________
    BLOCK_NOTE,
    BLOCK_AUDIO_LOG,
    BLOCK_BROKEN_ROBOT,
    BLOCK_RADIO_TOWER,
    BLOCK_BULB,
    // ...
    BLOCK_MAX_TYPES
} BlockType;

typedef struct {
    char name[30];
    int type_model;
    int x, y;
    float capacity_weight;
    float current_weight;
    float capacity_volume;
    float current_volume;
    int count;
    float capital;
    int compass_level;
    char message[120];
    BlockType *items;
    int items_capacity;
    int unlocked_models[4];
    int levl_weight;
    int levl_volume;
} Looter;

Looter create_looter(const char *name, int x, int y);


typedef struct {
    const char *name;
    const char *model;
    float weight;
    float volume;

    int width;
    int height;

    float price;
    int min_distance;
    int can_up;//0-cant up it 1-can up it
    int can_go;//0-cant go on it 1-can go on it
    int rar;
    const char *description;
} Object;

typedef struct {
    int id;
    BlockType type;

    int world_x, world_y;

    int discovered;
    int collected;

} Entity;


typedef struct {
    Entity *list;
    int count;
    int capacity;
    int next_id;
} EntityManager;


extern const Object all_object[];
extern EntityManager *em;



#endif //LOOTER_GAME_H
