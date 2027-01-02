#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include "stdbool.h"
#include "location.h"

#define WORDS_NUMBERS  (4)

#define CMD_IDX (0)

#define SECOND_WORD  (1)
/* Maximum length for strings */
#define MAX_STRING_LENGTH 1024
/* Maximum inventory size */
#define MAX_INVENTORY_SIZE 16

/* Maximum number of locations in the world */
#define MAX_LOCATIONS 16

/* Maximum number of items per location */
#define MAX_ITEMS_PER_LOCATION 16 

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

typedef enum {
    ITEM_NONE = 0,
    ITEM_RUSTY_KEY,
    ITEM_APPLE,
    ITEM_MATCH,
    ITEM_CANDLE,
    ITEM_LIT_CANDLE,
    ITEM_COUNT
} ItemId;


typedef enum {
    TARGET_NONE = 0,
    TARGET_CELL_DOOR,
    TARGET_CANDLE_HOLDER
} TargetId;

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
    int hp;
    int max_hp;
} GameState;


typedef struct {
    LocationId location;
    TargetId target;      /* TARGET_NONE if triggered by 'use <item>' in room */
    ItemId item;
    ItemId second_item;   /* Optional: ITEM_NONE for single-item use */
    const char *message;
    ItemId give_item;
    bool consume_item;
    bool consume_second;
    unsigned int set_flag;
    unsigned int requires_flag;
} UseRule;

/* External declarations for global arrays used by world.c functions */
extern Location g_locations[];
#endif
