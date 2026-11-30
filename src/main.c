#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "world.h"
#include "game.h"
#include "parser.h"

int main(void) {
    GameState state;
    
    /* Initialize world data */
    init_world_data();
    
    /* Initialize game state */
    init_game_state(&state);
    
    printf("Welcome to the text adventure!\n");
    print_location_description(&state.current_location);
    
    char buffer[256];
    char command[64];
    char item_name[64];
    
    while (1) {
        printf("> ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            break;
        }
        
        /* Remove newline */
        buffer[strcspn(buffer, "\n")] = 0;
        
        if (strlen(buffer) == 0) continue;
        
        /* Simple command parsing */
        if (strncmp(buffer, "help ", 4) == 0 || strncmp(buffer, "?", 1) == 0) {
            display_help();
        } else if (strncmp(buffer, "take ", 4) == 0 || strncmp(buffer, "get ", 3) == 0) {
            strcpy(command, buffer + 5);
            parse_item_command(&state, "take", command);
        } else if (strncmp(buffer, "drop ", 4) == 0 || strncmp(buffer, "put ", 3) == 0) {
            strcpy(command, buffer + 5);
            parse_item_command(&state, "drop", command);
        } else if (strncmp(buffer, "inv", 3) == 0 || strncmp(buffer, "inventory", 8) == 0) {
            print_inventory(&state);
        } else if (strncmp(buffer, "look", 4) == 0) {
            print_location_description(&state.current_location);
        } else if (strncmp(buffer, "north", 5) == 0 || strncmp(buffer, "n", 1) == 0) {
            parse_direction_command(&state, "north");
        } else if (strncmp(buffer, "south", 5) == 0 || strncmp(buffer, "s", 1) == 0) {
            parse_direction_command(&state, "south");
        } else if (strncmp(buffer, "east", 4) == 0 || strncmp(buffer, "e", 1) == 0) {
            parse_direction_command(&state, "east");
        } else if (strncmp(buffer, "west", 4) == 0 || strncmp(buffer, "w", 1) == 0) {
            parse_direction_command(&state, "west");
        } else {
            printf("Unknown command. Try 'north', 'south', 'east', 'west', 'take <item>', 'drop <item>', 'inv', 'look' or 'help'.\n");
        }
    }
    
    return 0;
}
