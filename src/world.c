#include <stdio.h>
#include <stdlib.h>

#include "../h_files/game.h"



int to_chunk_coord(int pos) {
    int res = pos / CHUNK_SIZE;
    if (pos < 0 && pos % CHUNK_SIZE != 0) {
        res--;
    }
    return res;
}


int to_local_coord(int pos) {
    int res = pos % CHUNK_SIZE;
    if (res < 0) {
        res += CHUNK_SIZE;
    }
    return res;
}


int get_random_loot_for_distance(int distance) {
    int candidates[BLOCK_MAX_TYPES];
    int total_rar = 0;
    int count = 0;

    for (int i = BLOCK_CAN; i < BLOCK_MAX_TYPES; i++) {
        if (all_object[i].min_distance > distance) {
            continue;
        }
        if (all_object[i].rar <= 0) {
            continue;
        }
        candidates[count++] = i;
        total_rar += all_object[i].rar;
    }
    if (count == 0 || total_rar <= 0) {
        return BLOCK_EMPTY;
    }
    int roll = rand() % total_rar;
    int acc = 0;

    for (int i = 0; i < count; i++) {
        int id = candidates[i];
        acc += all_object[id].rar;
        if (roll < acc) {
            return id;
        }
    }
    return candidates[count-1];

}


typedef struct {
    int x;
    int y;
} SpawnSpot;



static int collect_valid_spots(Chunk *chunk, int w, int h, SpawnSpot *spots) {
    int count = 0;

    if (w <= 0 || h <= 0 || w > CHUNK_SIZE || h > CHUNK_SIZE) {
        return 0;
    }
    for (int ly = 0; ly <= CHUNK_SIZE - h; ly++) {
        for (int lx = 0; lx <= CHUNK_SIZE - w; lx++) {
            int free_area = 1;

            for (int dy = 0; dy < h; dy++) {
                for (int dx = 0; dx < w; dx++) {
                    if (chunk->grid[ly + dy][lx + dx] != BLOCK_EMPTY) {
                        free_area = 0;
                        break;
                    }
                }
                if (!free_area) break;
            }

            if (free_area) {
                spots[count].x = lx;
                spots[count].y = ly;
                count++;
            }
        }
    }

    return count;
}


void add_entity(EntityManager *em, BlockType obj_id, int wx, int wy) {
    if (em == NULL) return;

    if (em->count >= em->capacity) {
        int new_cap = (em->capacity == 0) ? 32 : em->capacity * 2;
        Entity *temp = realloc(em->list, new_cap * sizeof(Entity));
        if (temp == NULL) {
            printf("Memory Error Entities\n");
            exit(1);
        }
        em->list = temp;
        em->capacity = new_cap;
    }

    em->list[em->count] = (Entity){
        .id = em->next_id++,
        .type = obj_id,
        .world_x = wx,
        .world_y = wy,
        .discovered = 0,
        .collected = 0
    };
    em->count++;
}


Chunk* get_or_create_chunk(World *world, int x, int y) {
    for (int i = 0; i < world->count; i++) {
        if (world->chunks[i].cx == x && world->chunks[i].cy == y) {
            return &world->chunks[i];
        }
    }

    if (world->count >= world->capacity) {
        world->capacity = (world->capacity == 0) ? 4 : world->capacity * 2;
        Chunk *temp = realloc(world->chunks, world->capacity * sizeof(Chunk));
        if (temp == NULL) {
            printf("Memory Eror Chunks\n");
            exit(1);
        }
        world->chunks = temp;
    }

    int chunk_distance = abs(x) + abs(y);
    Chunk *new_chunk = &world->chunks[world->count];
    new_chunk->cx = x;
    new_chunk->cy = y;

    for (int  ly= 0; ly < CHUNK_SIZE; ly++) {
        for (int lx = 0; lx < CHUNK_SIZE; lx++) {
            int gx = x * CHUNK_SIZE + lx;
            int gy = y * CHUNK_SIZE + ly;


            new_chunk->grid[ly][lx] = (gx == 0 && gy == 0) ? BLOCK_BASE : BLOCK_EMPTY;
        }
    }

    if (!(x == 0 && y == 0)) {
        int items_to_spawn = rand() % 4;


        for (int i = 0; i < items_to_spawn; i++) {
            int obj_id = get_random_loot_for_distance(chunk_distance);
            if (obj_id <= 0 || obj_id >= BLOCK_MAX_TYPES || obj_id == BLOCK_BASE) {
                continue;
            }
            int w = all_object[obj_id].width;
            int h = all_object[obj_id].height;
            SpawnSpot spots[CHUNK_SIZE * CHUNK_SIZE];
            int spot_count = collect_valid_spots(new_chunk, w, h, spots);

            if (spot_count == 0) {
                continue;
            }

            int chosen_idx = rand() % spot_count;
            int sx = spots[chosen_idx].x;
            int sy = spots[chosen_idx].y;

            for (int dy = 0; dy < h; dy++) {
                for (int dx = 0; dx < w; dx++) {
                    new_chunk->grid[sy + dy][sx + dx] = obj_id;
                }
            }

            if (all_object[obj_id].can_up == 1 && em != NULL) {
                int wx = x * CHUNK_SIZE + sx;
                int wy = y * CHUNK_SIZE + sy;
                add_entity(em, (BlockType)obj_id, wx, wy);
            }
        }

    }
    world->count++;
    return new_chunk;
}


int get_world_block(World *world, int x, int y) {
    int chunk_x = to_chunk_coord(x);
    int chunk_y = to_chunk_coord(y);
    Chunk *chunk = get_or_create_chunk(world, chunk_x, chunk_y);

    int local_x = to_local_coord(x);
    int local_y = to_local_coord(y);

    return chunk->grid[local_y][local_x];
}





void set_world_block(World *world, int x, int y, int value){
    int cx = to_chunk_coord(x);
    int cy = to_chunk_coord(y);
    Chunk *chunk = get_or_create_chunk(world, cx, cy);

    int lx = to_local_coord(x);
    int ly = to_local_coord(y);
    chunk->grid[ly][lx] = value;
}

void free_world(World *w) {
    free(w->chunks);
    w->chunks = NULL;
    w->count = 0;
    w->capacity = 0;
}

World createWorld() {
    World world;
    world.chunks = NULL;
    world.count = 0;
    world.capacity = 0;
    return world;


}