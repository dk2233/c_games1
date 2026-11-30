#ifndef GAME_H
#define GAME_H

#include "world.h"

/* Maximum inventory size */
#define MAX_INVENTORY_SIZE 16

/* Game state structure definition */
typedef struct {
    Location current_location;
    Item inventory[MAX_INVENTORY_SIZE];
    int inventory_count;
} GameState;

/* Initialize game state */
void init_game_state(GameState* state);

/* Move player north */
void move_player_north(GameState* state);

/* Move player south */
void move_player_south(GameState* state);

/* Move player east */
void move_player_east(GameState* state);

/* Move player west */
void move_player_west(GameState* state);

/* Print location description */
void print_location_description(const Location* loc);

/* Add item to inventory */
int add_item_to_inventory(GameState* state, const char* item_name);

/* Remove item from inventory */
bool remove_item_from_inventory(GameState* state, const char* item_name);

/* Print inventory */
void print_inventory(const GameState* state);

/* Display help menu */
void display_help(void);

#endif /* GAME_H */
