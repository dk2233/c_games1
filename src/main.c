#include <stdio.h>
#include <string.h>
#include "world.h"
#include "game.h"
#include "parser.h"
#include "tools.h"


int main(void) {
    GameState state;
    char * cmd_array[WORDS_NUMBERS] = {NULL};
    
    /* Initialize world data */
    init_world_data();

    /* Initialize game state with start location */
    init_game_state(&state);

    printf("Welcome to the text adventure!\n\n");
    print_location_description(state.current_location_ptr);

    char buffer[256];
    char command[64];

    while (1) {
        printf("> ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            break;
        }

        /* Remove newline */
        buffer[strcspn(buffer, "\n")] = 0;

        split_into_words(buffer, cmd_array);

        if (strlen(buffer) == 0) continue;

        /* Simple command parsing - check longer commands FIRST to avoid partial matches */
        if (strcmp(cmd_array[CMD_IDX], "help") == 0 || strcmp(cmd_array[CMD_IDX], "?") == 0) {
            display_help();
        } else if (strcmp(cmd_array[CMD_IDX], "l") == 0 || (strcmp(cmd_array[CMD_IDX], "look") == 0)) {
            /* Shortcut: 'l' means look */
            print_location_description(state.current_location_ptr);
            search_location(state.current_location_ptr);
        } else if (strcmp(cmd_array[CMD_IDX], "se") == 0 || strncmp(buffer, "search", 6) == 0) {
            /* Shortcut: 'se' means search */
            search_location(state.current_location_ptr);
        } else if ((strcmp(cmd_array[CMD_IDX], "take") == 0 ) || (strcmp(cmd_array[CMD_IDX], "get") == 0)) {
            parse_item_command(&state, "take", cmd_array[SECOND_WORD]);
        } else if (strcmp(cmd_array[CMD_IDX], "drop") == 0 || strcmp(cmd_array[CMD_IDX], "put") == 0) {
            copy_name_to_buffer(command, buffer);
            parse_item_command(&state, "drop", command);
        } else if (strcmp(cmd_array[CMD_IDX], "eat") == 0 || strcmp(cmd_array[CMD_IDX], "consume") == 0) {
            //copy_name_to_buffer(command, buffer);
            parse_item_command(&state, cmd_array[CMD_IDX], cmd_array[SECOND_WORD]);
        } else if (strcmp(cmd_array[CMD_IDX], "inv") == 0 || strcmp(cmd_array[CMD_IDX], "inventory") == 0) {
            print_inventory(&state);
        } else if ( (strcmp(cmd_array[CMD_IDX], "north") == 0) || (strcmp(cmd_array[CMD_IDX], "n") == 0)) {
            parse_direction_command(&state, "north");
        } else if ( (strcmp(cmd_array[CMD_IDX], "south") == 0) || (strcmp(cmd_array[CMD_IDX], "s") == 0)) {
            parse_direction_command(&state, "south");
        } else if ( (strcmp(cmd_array[CMD_IDX], "east") == 0) || (strcmp(cmd_array[CMD_IDX], "e") == 0)) {
            parse_direction_command(&state, "east");
        } else if ( (strcmp(cmd_array[CMD_IDX], "west") == 0) || (strcmp(cmd_array[CMD_IDX], "w") == 0)) {
            parse_direction_command(&state, "west");
        } else if (strncmp(buffer, "spawn", 5) == 0) {
            /* Spawn a random item at current location */
            spawn_random_item_at_player(&state);
        } else if (strncmp(buffer, "debug", 5) == 0) {
            /* Debug: show all item distributions */
            debug_show_item_distribution();
        } else {
            printf("Unknown command. Try 'north', 'south', 'east', 'west', 'take <item>', 'drop <item>', 'inv', 'look', 'l', 'search', 'se', 'spawn', 'debug', 'eat' or 'help'.\n");
        }
    }

    return 0;
}
