#ifndef WORLD_H
#define WORLD_H

#include <stdbool.h>
#include <stddef.h>

/* Maximum number of locations */
#define MAX_LOCATIONS 10
/* Maximum number of items */
#define MAX_ITEMS 15
/* Maximum string length for names/descriptions */
#define MAX_STRING_LEN 64

/* Direction enumeration */
typedef enum {
    DIR_NORTH = 0,
    DIR_SOUTH,
    DIR_EAST,
    DIR_WEST,
    DIR_COUNT
} Direction;

/* Item structure */
typedef struct {
    char name[MAX_STRING_LEN];
    char description[MAX_STRING_LEN];
    bool is_consumable;
    int id;
} Item;

/* Location structure */
typedef struct {
    char name[MAX_STRING_LEN];
    char description[MAX_STRING_LEN];
    int exit_north;
    int exit_south;
    int exit_east;
    int exit_west;
    Item items[MAX_ITEMS];
    int item_count;
} Location;

/* Game state structure */
typedef struct {
    Location current_location;
    Item inventory[MAX_ITEMS];
    int inventory_count;
    bool is_running;
} GameState;

/* Function prototypes for world management */
void init_world_data(void);
Location* get_location_by_id(int id);
int find_item_in_location(Location* loc, const char* item_name);
int find_item_in_inventory(GameState* state, const char* item_name);

#endif /* WORLD_H */
