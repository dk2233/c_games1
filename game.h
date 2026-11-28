#ifndef GAME_H
#define GAME_H

#include "world.h"

/* Function prototypes for game actions */
void move_player_north(GameState* state);
void move_player_south(GameState* state);
void move_player_east(GameState* state);
void move_player_west(GameState* state);
void take_item_from_location(GameState* state, const char* item_name);
void drop_item_to_location(GameState* state, const char* item_name);
void use_item(GameState* state, const char* item_name);
void combine_items(GameState* state, const char* item1, const char* item2);
void give_item_to_player(GameState* state, const char* item_name);
void print_location_description(const Location* loc);

#endif /* GAME_H */
