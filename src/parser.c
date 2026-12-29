#include "parser.h"
#include "game.h"
#include <stdio.h>
#include <string.h>
#include "tools.h"

/* Parse direction command and execute movement */
void parse_direction_command(GameState* state, const char* direction) {
    //printf("length of string '%s' %lu\n",direction,strlen(direction));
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
        int loc_idx = find_item_in_location(state->current_location_ptr, item_name);
        if (loc_idx != -1) {
            Item* item_ptr = &state->current_location_ptr->items[loc_idx];
            /* Move item from location to inventory instead of copying */
            strcpy(state->inventory[state->inventory_count].name, item_ptr->name);
            strcpy(state->inventory[state->inventory_count].description, item_ptr->description);
            state->inventory[state->inventory_count].is_consumable = item_ptr->is_consumable;
            state->inventory[state->inventory_count].id = item_ptr->id;
            state->inventory[state->inventory_count].type = item_ptr->type;
            state->inventory[state->inventory_count].target_door = item_ptr->target_door;
            state->inventory_count++;
            
            /* Remove item from location by shifting remaining items down */
            for (int i = loc_idx; i < state->current_location_ptr->item_count - 1; i++) {
                state->current_location_ptr->items[i] = state->current_location_ptr->items[i + 1];
            }
            state->current_location_ptr->item_count--;
            
            /* Reset the now-empty slot at the end to avoid stale data */
            memset(&state->current_location_ptr->items[state->current_location_ptr->item_count], 0, sizeof(Item));
            
            printf("You took %s.\n", item_name);
        } else {
            printf("%s is not in this location.\n", item_name);
        }
    } else if (strcmp(action, "drop") == 0 || strcmp(action, "put") == 0) {
        /* Check if item is in inventory */
        int inv_idx = find_item_in_inventory(state, item_name);
        if (inv_idx != -1) {
            Item* item_ptr = &state->inventory[inv_idx];
            /* Add item to location pointer's array directly */
            strcpy(state->current_location_ptr->items[state->current_location_ptr->item_count].name, item_ptr->name);
            strcpy(state->current_location_ptr->items[state->current_location_ptr->item_count].description, item_ptr->description);
            state->current_location_ptr->items[state->current_location_ptr->item_count].is_consumable = item_ptr->is_consumable;
            state->current_location_ptr->items[state->current_location_ptr->item_count].id = item_ptr->id;
            state->current_location_ptr->items[state->current_location_ptr->item_count].type = item_ptr->type;
            state->current_location_ptr->items[state->current_location_ptr->item_count].target_door = item_ptr->target_door;
            state->current_location_ptr->item_count++;
            
            /* Remove the item from inventory */
            remove_item_from_inventory(state, item_ptr->name);
            
            printf("You dropped %s.\n", item_name);
        } else {
            printf("You do not have %s.\n", item_name);
        }
    } else if (strcmp(action, "use") == 0 || strcmp(action, "u") == 0) {
        int inv_idx = find_item_in_inventory(state, item_name);
        if (inv_idx != -1)
        {
            Item * item_ptr = &state->inventory[inv_idx];
            if (item_ptr->is_consumable) {
                printf("you have eaten %s\n", item_ptr->name);
                remove_item_from_inventory(state, item_ptr->name);
            }

        }
    
    }
    else if ((strcmp(action, "eat") == 0) || (strcmp(action, "consume") == 0)) {
        printf("item name '%s'\n",item_name);
        int inv_idx = find_item_in_inventory(state, item_name);
        if (inv_idx != -1)
        {
            Item * item_ptr = &state->inventory[inv_idx];
            if (item_ptr->is_consumable) {
                printf("you have eaten %s\n", item_ptr->name);
                remove_item_from_inventory(state, item_ptr->name);
            }
            else 
            {
                printf("You cannot eat %s \n",item_ptr->name);
            }

        }
        else 
        {
            printf("You do not have %s\n",item_name);
        }
    
    }
    else {
        printf("Unknown action: %s\n", action);
    }
}

/* Find item in inventory by name - supports partial matching (case-insensitive)
   Returns index or -1 if not found */
int find_item_in_inventory(const GameState* state, const char* item_name) {
    char search_pattern[64];
    strcpy(search_pattern, item_name);
    strlower(search_pattern);
    
    for (int i = 0; i < state->inventory_count; i++) {
        if (state->inventory[i].name[0] == '\0') continue;
        
        char item_copy[MAX_STRING_LENGTH];
        strncpy(item_copy, state->inventory[i].name, sizeof(item_copy) - 1);
        strlower(item_copy);
        
        /* First: exact match */
        if (strcmp(item_copy, search_pattern) == 0) {
            return i;
        }
        
        /* Second: check if input matches at word boundaries */
        {
            char* match = strstr(item_copy, search_pattern);
            if (match != NULL && strlen(search_pattern) > 0) {
                int rel_pos = match - item_copy;
                
                /* Check boundary before (must be space/hyphen/_ or start of string) */
                if (rel_pos == 0 || 
                    (item_copy[rel_pos - 1] == ' ' || item_copy[rel_pos - 1] == '-' || item_copy[rel_pos - 1] == '_')) {
                    int word_len = strlen(search_pattern);
                    /* Check boundary after */
                    if (rel_pos + word_len >= (int)strlen(item_copy) || 
                        (item_copy[rel_pos + word_len] == ' ' || item_copy[rel_pos + word_len] == '-' || item_copy[rel_pos + word_len] == '_')) {
                        return i;
                    }
                }
            }
        }
    }
    
    /* No match found */
    return -1;
}

/* Find item in location by name - supports partial matching (case-insensitive)
   Returns index or -1 if not found */
int find_item_in_location(const Location* loc, const char* item_name) {
    char search_pattern[64];
    
    /* Create lowercase pattern for partial matching */
    strcpy(search_pattern, item_name);
    strlower(search_pattern);
    
    for (int i = 0; i < loc->item_count; i++) {
        char item_copy[MAX_STRING_LENGTH];
        strncpy(item_copy, loc->items[i].name, sizeof(item_copy) - 1);
        strlower(item_copy);
        
        /* First: exact match */
        if (strcmp(item_copy, search_pattern) == 0) {
            return i;
        }
        
        /* Second: check if input matches at word boundaries */
        {
            char* match = strstr(item_copy, search_pattern);
            if (match != NULL && strlen(search_pattern) > 0) {
                int rel_pos = match - item_copy;
                
                /* Check boundary before */
                if (rel_pos == 0 || 
                    (item_copy[rel_pos - 1] == ' ' || item_copy[rel_pos - 1] == '-' || item_copy[rel_pos - 1] == '_')) {
                    int word_len = strlen(search_pattern);
                    /* Check boundary after */
                    if (rel_pos + word_len >= (int)strlen(item_copy) || 
                        (item_copy[rel_pos + word_len] == ' ' || item_copy[rel_pos + word_len] == '-' || item_copy[rel_pos + word_len] == '_')) {
                        return i;
                    }
                }
            }
        }
    }
    
    /* No match found */
    return -1;
}
