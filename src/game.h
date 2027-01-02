#ifndef GAME_H
#define GAME_H

#include "game_types.h"

/* Initialize game state */
void init_game_state(GameState* state);

/* Move player north to next location */
void move_player_north(GameState* state);

/* Move player south to next location */
void move_player_south(GameState* state);

/* Move player east to next location */
void move_player_east(GameState* state);

/* Move player west to next location */
void move_player_west(GameState* state);

/* Print current location description */
void print_location_description(const Location* loc);

/* Add item to inventory if slot available */
int add_item_to_inventory(GameState* state, const char* item_name);

/* Remove item from inventory by name */
bool remove_item_from_inventory(GameState* state, const char* item_name);

/* Print current inventory contents */
void print_inventory(const GameState* state);

/* Display help menu with all available commands */
void display_help(void);


#endif /* GAME_H */
