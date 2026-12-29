#ifndef WORLD_H
#define WORLD_H

#include <stddef.h>
#include <stdbool.h>

/* Maximum inventory size */
#define MAX_INVENTORY_SIZE 16

/* Maximum number of locations in the world */
#define MAX_LOCATIONS 16

/* Maximum number of items per location */
#define MAX_ITEMS_PER_LOCATION 16 

/* Maximum length for strings */
#define MAX_STRING_LENGTH 1024

/* Item types enum */
typedef enum {
    ITEM_TYPE_GENERIC = 0,
    ITEM_TYPE_KEY,
    ITEM_TYPE_WEAPON,
    ITEM_TYPE_POTION,
    ITEM_TYPE_CONSUMABLE
} ItemType;

typedef enum {
    ITEM_NORTH = 0,
    ITEM_SOUTH,
    ITEM_EAST, 
    ITEM_WEST,

} ItemOpenExitType;
/* Extended item structure with types and door targets */
typedef struct {
    char name[MAX_STRING_LENGTH];
    char description[MAX_STRING_LENGTH];
    bool is_consumable;
    int id;
    ItemType type;        /* Generic, Key, Weapon, Potion, Consumable */
    ItemOpenExitType target_door;      /* -1 = none, 0=N, 1=S, 2=E, 3=W (for keys) */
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
    Location* current_location_ptr;  /* Pointer to global location data */
    int current_location_id;         /* Which global location this points to */
    Item inventory[MAX_INVENTORY_SIZE];
    int inventory_count;
} GameState;

/* External declarations for global arrays used by world.c functions */
extern Location g_locations[];

/* Function to initialize world data */
void init_world_data(void);

/* Get location by ID - returns pointer to global locations array */
Location* get_location_by_id(int id);

/* External declaration for global locations array */
extern Location g_locations[];

/* Initialize random number generator (call once at startup) */
void init_random_items(void);
/* Generate a random subset of items for a location */
void generate_random_items_for_location(Location* loc, int count);

/* Randomly distribute items across all world locations */
void distribute_items_across_world(void);

/* Search location to reveal hidden items */
void search_location(Location* loc);

/* Spawn a random item at player's current location */
void spawn_random_item_at_player(GameState* state);

/* Debug: Show all item distributions */
void debug_show_item_distribution(void);

/* Get item type as string for display */
const char* get_item_type_string(ItemType type);

#endif /* WORLD_H */
