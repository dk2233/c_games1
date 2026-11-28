#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "world.h"
#include "game.h"
#include "parser.h"

/* Implementation of world management functions */
void init_world_data(void) {
    static Location locations[MAX_LOCATIONS];
    static Item items[MAX_ITEMS];
    
    /* Initialize Locations (10 locations) */
    int loc_id = 0;
    
    /* Location 0: Start */
    strcpy(locations[loc_id].name, "Start Room");
    strcpy(locations[loc_id].description, "You are in a small room with a door to the north and east.");
    locations[loc_id].exit_north = 1;
    locations[loc_id].exit_south = -1;
    locations[loc_id].exit_east = 2;
    locations[loc_id].exit_west = -1;
    locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 1: North Room */
    strcpy(locations[loc_id].name, "North Hall");
    strcpy(locations[loc_id].description, "A cold hall with a window to the north.");
    locations[loc_id].exit_north = -1;
    locations[loc_id].exit_south = 0;
    locations[loc_id].exit_east = -1;
    locations[loc_id].exit_west = -1;
    locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 2: East Room */
    strcpy(locations[loc_id].name, "East Chamber");
    strcpy(locations[loc_id].description, "A dusty chamber with a chest.");
    locations[loc_id].exit_north = -1;
    locations[loc_id].exit_south = -1;
    locations[loc_id].exit_east = -1;
    locations[loc_id].exit_west = 0;
    locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 3: Secret Passage */
    strcpy(locations[loc_id].name, "Secret Passage");
    strcpy(locations[loc_id].description, "A hidden passage leading south.");
    locations[loc_id].exit_north = -1;
    locations[loc_id].exit_south = 4;
    locations[loc_id].exit_east = -1;
    locations[loc_id].exit_west = -1;
    locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 4: Garden */
    strcpy(locations[loc_id].name, "Garden");
    strcpy(locations[loc_id].description, "A beautiful garden with flowers.");
    locations[loc_id].exit_north = -1;
    locations[loc_id].exit_south = 3;
    locations[loc_id].exit_east = -1;
    locations[loc_id].exit_west = -1;
    locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 5: Library */
    strcpy(locations[loc_id].name, "Library");
    strcpy(locations[loc_id].description, "Rows of books line the walls.");
    locations[loc_id].exit_north = -1;
    locations[loc_id].exit_south = -1;
    locations[loc_id].exit_east = -1;
    locations[loc_id].exit_west = -1;
    locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 6: Kitchen */
    strcpy(locations[loc_id].name, "Kitchen");
    strcpy(locations[loc_id].description, "Smells like burnt toast.");
    locations[loc_id].exit_north = -1;
    locations[loc_id].exit_south = -1;
    locations[loc_id].exit_east = -1;
    locations[loc_id].exit_west = -1;
    locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 7: Basement */
    strcpy(locations[loc_id].name, "Basement");
    strcpy(locations[loc_id].description, "Dark and damp.");
    locations[loc_id].exit_north = -1;
    locations[loc_id].exit_south = -1;
    locations[loc_id].exit_east = -1;
    locations[loc_id].exit_west = -1;
    locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 8: Attic */
    strcpy(locations[loc_id].name, "Attic");
    strcpy(locations[loc_id].description, "Dusty and full of old boxes.");
    locations[loc_id].exit_north = -1;
    locations[loc_id].exit_south = -1;
    locations[loc_id].exit_east = -1;
    locations[loc_id].exit_west = -1;
    locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 9: Exit */
    strcpy(locations[loc_id].name, "Outside");
    strcpy(locations[loc_id].description, "You have escaped the house!");
    locations[loc_id].exit_north = -1;
    locations[loc_id].exit_south = -1;
    locations[loc_id].exit_east = -1;
    locations[loc_id].exit_west = -1;
    locations[loc_id].item_count = 0;
    
    /* Initialize Items (15 items) */
    int item_id = 0;
    strcpy(items[item_id].name, "Key");
    strcpy(items[item_id].description, "A rusty iron key.");
    items[item_id].is_consumable = false;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Map");
    strcpy(items[item_id].description, "An old parchment map.");
    items[item_id].is_consumable = false;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Potion");
    strcpy(items[item_id].description, "A glowing blue potion.");
    items[item_id].is_consumable = true;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Sword");
    strcpy(items[item_id].description, "A sharp steel sword.");
    items[item_id].is_consumable = false;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Shield");
    strcpy(items[item_id].description, "A wooden shield.");
    items[item_id].is_consumable = false;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Coin");
    strcpy(items[item_id].description, "A gold coin.");
    items[item_id].is_consumable = true;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Book");
    strcpy(items[item_id].description, "A mysterious book.");
    items[item_id].is_consumable = false;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Flower");
    strcpy(items[item_id].description, "A red rose.");
    items[item_id].is_consumable = true;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Stone");
    strcpy(items[item_id].description, "A heavy stone.");
    items[item_id].is_consumable = false;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Mirror");
    strcpy(items[item_id].description, "An old broken mirror.");
    items[item_id].is_consumable = false;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Lamp");
    strcpy(items[item_id].description, "A flickering oil lamp.");
    items[item_id].is_consumable = true;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Rope");
    strcpy(items[item_id].description, "A thick rope.");
    items[item_id].is_consumable = false;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Lockpick");
    strcpy(items[item_id].description, "A small lockpick tool.");
    items[item_id].is_consumable = false;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Note");
    strcpy(items[item_id].description, "A crumpled note.");
    items[item_id].is_consumable = true;
    items[item_id].id = item_id++;
    
    strcpy(items[item_id].name, "Gem");
    strcpy(items[item_id].description, "A sparkling gemstone.");
    items[item_id].is_consumable = false;
    items[item_id].id = item_id++;
}

Location* get_location_by_id(int id) {
    static Location locations[MAX_LOCATIONS];
    init_world_data();
    if (id >= 0 && id < MAX_LOCATIONS) {
        return &locations[id];
    }
    return NULL;
}

int find_item_in_location(Location* loc, const char* item_name) {
    for (int i = 0; i < loc->item_count; i++) {
        if (strcmp(loc->items[i].name, item_name) == 0) {
            return i;
        }
    }
    return -1;
}

int find_item_in_inventory(GameState* state, const char* item_name) {
    for (int i = 0; i < state->inventory_count; i++) {
        if (strcmp(state->inventory[i].name, item_name) == 0) {
            return i;
        }
    }
    return -1;
}

/* Implementation of game action functions */
void move_player_north(GameState* state) {
    Location* current = &state->current_location;
    if (current->exit_north != -1) {
        state->current_location = *get_location_by_id(current->exit_north);
        print_location_description(&state->current_location);
    } else {
        printf("You cannot go north there.\n");
    }
}

void move_player_south(GameState* state) {
    Location* current = &state->current_location;
    if (current->exit_south != -1) {
        state->current_location = *get_location_by_id(current->exit_south);
        print_location_description(&state->current_location);
    } else {
        printf("You cannot go south there.\n");
    }
}

void move_player_east(GameState* state) {
    Location* current = &state->current_location;
    if (current->exit_east != -1) {
        state->current_location = *get_location_by_id(current->exit_east);
        print_location_description(&state->current_location);
    } else {
        printf("You cannot go east there.\n");
    }
}

void move_player_west(GameState* state) {
    Location* current = &state->current_location;
    if (current->exit_west != -1) {
        state->current_location = *get_location_by_id(current->exit_west);
        print_location_description(&state->current_location);
    } else {
        printf("You cannot go west there.\n");
    }
}

void take_item_from_location(GameState* state, const char* item_name) {
    Location* current = &state->current_location;
    int item_index = find_item_in_location(current, item_name);
    if (item_index != -1) {
        Item* new_item = &state->inventory[state->inventory_count];
        strcpy(new_item->name, current->items[item_index].name);
        strcpy(new_item->description, current->items[item_index].description);
        new_item->is_consumable = current->items[item_index].is_consumable;
        state->current_location.items[item_index].id = -1; // Mark as taken
        state->inventory_count++;
        printf("You took the %s.\n", item_name);
    } else {
        printf("There is no %s here.\n", item_name);
    }
}

void drop_item_to_location(GameState* state, const char* item_name) {
    int item_index = find_item_in_inventory(state, item_name);
    if (item_index != -1) {
        Location* current = &state->current_location;
        Item* loc_item = &current->items[current->item_count];
        strcpy(loc_item->name, state->inventory[item_index].name);
        strcpy(loc_item->description, state->inventory[item_index].description);
        loc_item->is_consumable = state->inventory[item_index].is_consumable;
        current->item_count++;
        state->inventory[item_index].id = -1; // Mark as dropped
        state->inventory_count--;
        printf("You dropped the %s.\n", item_name);
    } else {
        printf("You do not have a %s.\n", item_name);
    }
}

void use_item(GameState* state, const char* item_name) {
    int item_index = find_item_in_inventory(state, item_name);
    if (item_index != -1) {
        Item* item = &state->inventory[item_index];
        if (item->is_consumable) {
            printf("You used the %s.\n", item_name);
            state->inventory_count--;
        } else {
            printf("You use the %s.\n", item_name);
        }
    } else {
        printf("You do not have a %s.\n", item_name);
    }
}

void combine_items(GameState* state, const char* item1, const char* item2) {
    int idx1 = find_item_in_inventory(state, item1);
    int idx2 = find_item_in_inventory(state, item2);
    if (idx1 != -1 && idx2 != -1) {
        printf("You combine %s and %s.\n", item1, item2);
        state->inventory_count--;
        state->inventory_count--;
    } else {
        printf("You do not have both items.\n");
    }
}

void give_item_to_player(GameState* state, const char* item_name) {
    /* Simplified: Just take it from location if possible */
    Location* current = &state->current_location;
    int idx = find_item_in_location(current, item_name);
    if (idx != -1) {
        Item* new_item = &state->inventory[state->inventory_count];
        strcpy(new_item->name, current->items[idx].name);
        strcpy(new_item->description, current->items[idx].description);
        new_item->is_consumable = current->items[idx].is_consumable;
        state->current_location.items[idx].id = -1;
        state->inventory_count++;
        printf("You took the %s.\n", item_name);
    } else {
        printf("There is no %s here.\n", item_name);
    }
}

void print_location_description(const Location* loc) {
    printf("---\n%s\n%s\n---\n", loc->name, loc->description);
}

/* Implementation of parser functions */
int parse_command(GameState* state, const char* input) {
    char command[64];
    char args[128];
    
    /* Remove leading/trailing whitespace */
    char* p = input;
    while (*p == ' ') p++;
    if (*p == '\0') return 0; // Empty input
    
    strncpy(command, p, sizeof(command) - 1);
    command[sizeof(command) - 1] = '\0';
    
    /* Check for direction commands */
    if (strcmp(command, "north") == 0) {
        move_player_north(state);
        return 1;
    }
    if (strcmp(command, "south") == 0) {
        move_player_south(state);
        return 1;
    }
    if (strcmp(command, "east") == 0) {
        move_player_east(state);
        return 1;
    }
    if (strcmp(command, "west") == 0) {
        move_player_west(state);
        return 1;
    }
    
    /* Check for look */
    if (strcmp(command, "look") == 0) {
        print_location_description(&state->current_location);
        return 1;
    }
    
    /* Check for take */
    if (strncmp(command, "take", 4) == 0) {
        strncpy(args, input + 5, sizeof(args) - 1);
        take_item_from_location(state, args);
        return 1;
    }
    
    /* Check for use */
    if (strcmp(command, "use") == 0) {
        char* rest = input + 4;
        while (*rest == ' ') rest++;
        use_item(state, rest);
        return 1;
    }
    
    /* Check for drop */
    if (strcmp(command, "drop") == 0) {
        char* rest = input + 5;
        while (*rest == ' ') rest++;
        drop_item_to_location(state, rest);
        return 1;
    }
    
    /* Check for combine */
    if (strcmp(command, "combine") == 0) {
        char* rest = input + 8;
        while (*rest == ' ') rest++;
        /* Simple parsing for two items separated by space */
        char item1[64], item2[64];
        sscanf(rest, "%s %s", item1, item2);
        combine_items(state, item1, item2);
        return 1;
    }
    
    /* Check for give */
    if (strcmp(command, "give") == 0) {
        char* rest = input + 5;
        while (*rest == ' ') rest++;
        give_item_to_player(state, rest);
        return 1;
    }
    
    /* Check for help */
    if (strcmp(command, "help") == 0) {
        print_usage();
        return 1;
    }
    
    printf("Unknown command: %s\n", command);
    return 0;
}

void print_usage(void) {
    printf("Commands:\n");
    printf("north, south, east, west - Move\n");
    printf("look - Describe location\n");
    printf("take <item> - Pick up item\n");
    printf("drop <item> - Drop item\n");
    printf("use <item> - Use item\n");
    printf("combine <item1> <item2> - Combine items\n");
    printf("give <item> - Take from location\n");
    printf("help - Show this help\n");
}

int main(void) {
    GameState state;
    char input[256];
    
    /* Initialize game */
    init_world_data();
    state.current_location = *get_location_by_id(0);
    state.inventory_count = 0;
    state.is_running = true;
    
    printf("Welcome to the Text Adventure Game!\n");
    printf("Type 'help' for commands.\n");
    print_location_description(&state.current_location);
    
    while (state.is_running) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        /* Remove newline */
        input[strcspn(input, "\n")  ] = '\0';
        
        parse_command(&state, input);
    }
    
    printf("Game ended.\n");
    return 0;
}
