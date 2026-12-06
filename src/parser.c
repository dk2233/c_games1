#include "parser.h"
#include "game.h"
#include <stdio.h>
#include <string.h>

/* Parse direction command and execute movement */
void parse_direction_command(GameState* state, const char* direction) {
    if (strcmp(direction, "north") == 0 || strcmp(direction, "n") == 0) {
        move_player_north(state);
    } else if (strcmp(direction, "south") == 0 || strcmp(direction, "s") == 0) {
        move_player_south(state);
    } else if (strcmp(direction, "east") == 0 || strcmp(direction, "e") == 0) {
        move_player_east(state);
    } else if (strcmp(direction, "west") == 0 || strcmp(direction, "w") == 0) {
        move_player_west(state);
    } else {
        printf("Unknown direction: %s\n", direction);
    }
}

/* Parse item command for take/drop actions */
void parse_item_command(GameState* state, const char* action, const char* item_name) {
    if (strcmp(action, "take") == 0 || strcmp(action, "get") == 0) {
        /* Check if item is in current location */
        int loc_idx = find_item_in_location(&state->current_location, item_name);
        if (loc_idx != -1) {
            Item* item_ptr = &state->current_location.items[loc_idx];
            /* Copy ALL fields including type and target_door */
            strcpy(state->inventory[state->inventory_count].name, item_ptr->name);
            strcpy(state->inventory[state->inventory_count].description, item_ptr->description);
            state->inventory[state->inventory_count].is_consumable = item_ptr->is_consumable;
            state->inventory[state->inventory_count].id = item_ptr->id;
            state->inventory[state->inventory_count].type = item_ptr->type;
            state->inventory[state->inventory_count].target_door = item_ptr->target_door;
            state->inventory_count++;
            printf("You took %s.\n", item_name);
        } else {
            printf("%s is not in this location.\n", item_name);
        }
    } else if (strcmp(action, "drop") == 0 || strcmp(action, "put") == 0) {
        /* Check if item is in inventory */
        int inv_idx = find_item_in_inventory(state, item_name);
        if (inv_idx != -1) {
            Item* item_ptr = &state->inventory[inv_idx];
            /* Copy ALL fields including type and target_door */
            strcpy(state->current_location.items[state->current_location.item_count].name, item_ptr->name);
            strcpy(state->current_location.items[state->current_location.item_count].description, item_ptr->description);
            state->current_location.items[state->current_location.item_count].is_consumable = item_ptr->is_consumable;
            state->current_location.items[state->current_location.item_count].id = item_ptr->id;
            state->current_location.items[state->current_location.item_count].type = item_ptr->type;
            state->current_location.items[state->current_location.item_count].target_door = item_ptr->target_door;
            state->current_location.item_count++;
            printf("You dropped %s.\n", item_name);
        } else {
            printf("You do not have %s.\n", item_name);
        }
    } else {
        printf("Unknown action: %s\n", action);
    }
}

/* Find item in inventory by name - returns index or -1 if not found */
int find_item_in_inventory(const GameState* state, const char* item_name) {
    for (int i = 0; i < state->inventory_count; i++) {
        if (strcmp(state->inventory[i].name, item_name) == 0) {
            return i;
        }
    }
    return -1;
}

/* Find item in location by name - returns index or -1 if not found */
int find_item_in_location(const Location* loc, const char* item_name) {
    for (int i = 0; i < loc->item_count; i++) {
        if (strcmp(loc->items[i].name, item_name) == 0) {
            return i;
        }
    }
    return -1;
}
