#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Initialize game state with start location and empty inventory */
void init_game_state(GameState* state) {
    Location* start_loc = get_location_by_id(0);
    if (start_loc) {
        state->current_location = *start_loc;
    }

    /* Initialize inventory count */
    state->inventory_count = 0;
}

/* Move player north to next location */
void move_player_north(GameState* state) {
    Location* current = &state->current_location;
    if (current->exit_north != -1) {
        Location* next = get_location_by_id(current->exit_north);
        if (next) {
            state->current_location = *next;
            print_location_description(&state->current_location);
        }
    } else {
        printf("You cannot go north there.\n");
    }
}

/* Move player south to next location */
void move_player_south(GameState* state) {
    Location* current = &state->current_location;
    if (current->exit_south != -1) {
        Location* next = get_location_by_id(current->exit_south);
        if (next) {
            state->current_location = *next;
            print_location_description(&state->current_location);
        }
    } else {
        printf("You cannot go south there.\n");
    }
}

/* Move player east to next location */
void move_player_east(GameState* state) {
    Location* current = &state->current_location;
    if (current->exit_east != -1) {
        Location* next = get_location_by_id(current->exit_east);
        if (next) {
            state->current_location = *next;
            print_location_description(&state->current_location);
        }
    } else {
        printf("You cannot go east there.\n");
    }
}

/* Move player west to next location */
void move_player_west(GameState* state) {
    Location* current = &state->current_location;
    if (current->exit_west != -1) {
        Location* next = get_location_by_id(current->exit_west);
        if (next) {
            state->current_location = *next;
            print_location_description(&state->current_location);
        }
    } else {
        printf("You cannot go west there.\n");
    }
}

/* Print current location description */
void print_location_description(const Location* loc) {
    if (loc) {
        printf("%s\n", loc->description);
    }
}

/* Add item to inventory if slot available */
int add_item_to_inventory(GameState* state, const char* item_name) {
    for (int i = 0; i < MAX_INVENTORY_SIZE; i++) {
        if (state->inventory[i].name[0] == '\0') {
            /* Found empty slot */
            strcpy(state->inventory[i].name, item_name);
            state->inventory_count++;
            return i;
        }
    }
    printf("Inventory is full!\n");
    return -1;
}

/* Remove item from inventory by name */
bool remove_item_from_inventory(GameState* state, const char* item_name) {
    for (int i = 0; i < state->inventory_count; i++) {
        if (strcmp(state->inventory[i].name, item_name) == 0) {
            /* Shift remaining items down */
            for (int j = i; j < state->inventory_count - 1; j++) {
                state->inventory[j] = state->inventory[j + 1];
            }
            state->inventory_count--;
            return true;
        }
    }
    return false;
}

/* Print current inventory contents */
void print_inventory(const GameState* state) {
    if (state->inventory_count == 0) {
        printf("Your inventory is empty.\n");
    } else {
        printf("You are carrying:\n");
        for (int i = 0; i < state->inventory_count; i++) {
            const char* type_str = get_item_type_string(state->inventory[i].type);
            printf(" - [%s] %s\n", type_str, state->inventory[i].name);
        }
    }
}

/* Display help menu with all available commands */
void display_help(void) {
    printf("Available commands:\n");
    printf("  north, south, east, west - Move in direction\n");
    printf("  look, l                   - Show current location description and items here\n");
    printf("  search, se                - Look for hidden items\n");
    printf("  inventory, inv            - Show current items\n");
    printf("  take <item>               - Pick up item\n");
    printf("  drop <item>, put <item>   - Drop item\n");
    printf("  spawn                     - Create random items\n");
    printf("  debug                     - Show item distribution\n");
    printf("  help, ?                   - Show this help\n");
}
