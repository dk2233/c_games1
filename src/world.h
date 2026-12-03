#ifndef WORLD_H
#define WORLD_H

#include <stddef.h>
#include <stdbool.h>

/* Maximum inventory size */
#define MAX_INVENTORY_SIZE 16

/* Maximum number of locations in the world */
#define MAX_LOCATIONS 16

/* Maximum number of items per location */
#define MAX_ITEMS_PER_LOCATION 8

/* Maximum length for strings */
#define MAX_STRING_LENGTH 64

/* Item structure definition */
typedef struct {
    char name[MAX_STRING_LENGTH];
    char description[MAX_STRING_LENGTH];
    bool is_consumable;
    int id;
} Item;

/* Location structure definition */
typedef struct {
    char name[MAX_STRING_LENGTH];
    char description[MAX_STRING_LENGTH];
    int exit_north;
    int exit_south;
    int exit_east;
    int exit_west;
    int item_count;
    Item items[MAX_ITEMS_PER_LOCATION];
} Location;

/* Game state structure definition */
typedef struct {
    Location current_location;
    Item inventory[MAX_INVENTORY_SIZE];
    int inventory_count;
} GameState;
/* Function to initialize world data */
void init_world_data(void);

/* Get location by ID - returns pointer to global locations array */
Location* get_location_by_id(int id);

/* Get current location from game state */
const Location* get_current_location(const GameState* state);

#endif /* WORLD_H */
