#ifndef PARSER_H
#define PARSER_H

#include "world.h"

/* Parse direction command and execute movement */
void parse_direction_command(GameState* state, const char* direction);

/* Parse item command for take/drop actions */
void parse_item_command(GameState* state, const char* action, const char* item_name);

/* Find item in inventory by name - returns index or -1 if not found */
int find_item_in_inventory(const GameState* state, const char* item_name);

/* Find item in location by name - returns index or -1 if not found */
int find_item_in_location(const Location* loc, const char* item_name);

#endif /* PARSER_H */
