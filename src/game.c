#include "world.h"
#include "game.h"
#include <stdio.h>
#include <string.h>
#include "tools.h"


/* Initialize game state with start location pointer and empty inventory */
void init_game_state(GameState* state) {
    Location* start_loc = get_location_by_id(0);
    if (start_loc) {
        state->current_location_ptr = start_loc;  /* Store pointer, not copy */
        state->current_location_id = 0;
    } else {
        state->current_location_ptr = NULL;
        state->current_location_id = -1;
    }

    /* Initialize inventory count */
    state->inventory_count = 0;
}


/* Move player north to next location */
void move_player_north(GameState* state) {
    if (state->current_location_ptr && state->current_location_ptr->exit_north != -1) {
        Location* next = get_location_by_id(state->current_location_ptr->exit_north);
        if (next) {
            state->current_location_ptr = next;  /* Update pointer directly */
            state->current_location_id = next - g_locations;  /* Calculate index from pointer */
            print_location_description(next);
        }
    } else {
        printf("You cannot go north there.\n");
    }
}


/* Move player south to next location */
void move_player_south(GameState* state) {
    if (state->current_location_ptr && state->current_location_ptr->exit_south != -1) {
        Location* next = get_location_by_id(state->current_location_ptr->exit_south);
        if (next) {
            state->current_location_ptr = next;  /* Update pointer directly */
            state->current_location_id = next - g_locations;  /* Calculate index from pointer */
            print_location_description(next);
        }
    } else {
        printf("You cannot go south there.\n");
    }
}


/* Move player east to next location */
void move_player_east(GameState* state) {
    if (state->current_location_ptr && state->current_location_ptr->exit_east != -1) {
        Location* next = get_location_by_id(state->current_location_ptr->exit_east);
        if (next) {
            state->current_location_ptr = next;  /* Update pointer directly */
            state->current_location_id = next - g_locations;  /* Calculate index from pointer */
            print_location_description(next);
        }
    } else {
        printf("You cannot go east there.\n");
    }
}


/* Move player west to next location */
void move_player_west(GameState* state) {
    if (state->current_location_ptr && state->current_location_ptr->exit_west != -1) {
        Location* next = get_location_by_id(state->current_location_ptr->exit_west);
        if (next) {
            state->current_location_ptr = next;  /* Update pointer directly */
            state->current_location_id = next - g_locations;  /* Calculate index from pointer */
            print_location_description(next);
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
            /* Found empty slot - initialize all fields properly */
            strcpy(state->inventory[i].name, item_name);
            state->inventory[i].description[0] = '\0';
            state->inventory[i].is_consumable = false;
            state->inventory[i].id = -1;
            state->inventory[i].type = ITEM_TYPE_GENERIC;
            state->inventory[i].target_door = -1;
            state->inventory_count++;
            return i;
        }
    }
    printf("Inventory is full!\n");
    return -1;
}


/* Remove item from inventory by name */
bool remove_item_from_inventory(GameState* state, const char* item_name) {
    char search_pattern[64];
    /* Create lowercase pattern for smart partial matching */
    strcpy(search_pattern, item_name);
    strlower(search_pattern);
    
    /* Build full wildcard pattern: *pattern* (as literal string for manual checking) */
    char full_pattern[MAX_STRING_LENGTH];
    strcpy(full_pattern, "*");
    strcat(full_pattern, search_pattern);
    strcat(full_pattern, "*");
    
    for (int i = 0; i < state->inventory_count; i++) {
        if (state->inventory[i].name[0] == '\0') continue;
        
        char item_copy[MAX_STRING_LENGTH];
        strncpy(item_copy, state->inventory[i].name, sizeof(item_copy) - 1);
        item_copy[sizeof(item_copy) - 1] = '\0';
        
        /* Make item name lowercase for comparison */
        strlower(item_copy);
        
        /* Smart matching: check if search_pattern exists in item_copy with boundary awareness */
        {
            char* match = strstr(item_copy, search_pattern);
            if (match != NULL && strlen(search_pattern) > 0) {
                int rel_pos = match - item_copy;
                
                /* Check boundary before (must be space/hyphen/_ or start of string for partial match, or exact match) */
                bool is_exact = rel_pos == 0;
                bool has_boundary_before = !is_exact && 
                    (item_copy[rel_pos - 1] == ' ' || item_copy[rel_pos - 1] == '-' || item_copy[rel_pos - 1] == '_');
                
                /* Check boundary after */
                int word_len = strlen(search_pattern);
                bool is_end_of_string = rel_pos + word_len >= (int)strlen(item_copy);
                bool has_boundary_after = !is_end_of_string && 
                    (item_copy[rel_pos + word_len] == ' ' || item_copy[rel_pos + word_len] == '-' || item_copy[rel_pos + word_len] == '_');
                
                /* Accept if: exact match OR (partial match with boundaries on both sides) */
                if (is_exact || (has_boundary_before && has_boundary_after)) {
                    /* Shift remaining items down */
                    for (int j = i; j < state->inventory_count - 1; j++) {
                        state->inventory[j] = state->inventory[j + 1];
                    }
                    state->inventory_count--;
                    
                    /* Reset the now-empty slot at the end to avoid stale data */
                    memset(&state->inventory[state->inventory_count], 0, sizeof(Item));
                    
                    return true;
                }
            }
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
    printf("  eat\\consume              - Eat item \n");
    printf("  use                       - Use item \n");
    printf("  help, ?                   - Show this help\n");
}
