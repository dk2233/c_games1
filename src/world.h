#ifndef WORLD_H
#define WORLD_H

#include <stddef.h>
#include <stdbool.h>
#include "game_types.h"

/* Function to initialize world data */
void init_world_data(void);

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
