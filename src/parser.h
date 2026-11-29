#ifndef PARSER_H
#define PARSER_H

#include "game.h"

/* Parse direction command */
void parse_direction_command(GameState* state, const char* direction);

/* Parse item command */
void parse_item_command(GameState* state, const char* action, const char* item_name);

/* Find item in inventory by name */
int find_item_in_inventory(const GameState* state, const char* item_name);

/* Find item in location by name */
int find_item_in_location(const Location* loc, const char* item_name);

#endif /* PARSER_H */
