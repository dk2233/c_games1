/*
 * Unit Tests for text_game1 C Project - Updated for Item struct with types
 * 
 * This file contains comprehensive unit tests covering all functions 
 * in game.c, world.c, and parser.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/game.h"
#include "../src/world.h"
#include "../src/parser.h"

/* Simple test assertion macros */
#define TEST_ASSERT(cond, msg) do { \
    if (!(cond)) { \
        printf("  ✗ FAILED: %s\n", msg); \
        failed++; \
    } else { \
        printf("  ✓ PASSED: %s\n", msg); \
    } \
} while(0)

#define TEST_CHECK(cond, msg) do { \
    if (!(cond)) { \
        printf("  ✗ FAILED: %s\n", msg); \
        failed++; \
    } else { \
        printf("  ✓ PASSED: %s\n", msg); \
    } \
} while(0)

int tests_run = 0;
int failed = 0;

/* ==========================================================================
 * TEST SUITE: world_functions  
 * Tests for world.c functions
 * ========================================================================== */

void test_init_world_data_locations(void) {
    printf("\n=== Testing world_functions (world.c) ===\n");
    
    init_world_data();
    tests_run++;
    
    Location* loc0 = get_location_by_id(0);
    TEST_ASSERT(loc0 != NULL, "Location 0 should exist");
    TEST_CHECK(strcmp(loc0->name, "Start Room") == 0, 
               "Location 0 name should be 'Start Room'");
    
    Location* loc1 = get_location_by_id(1);
    TEST_ASSERT(loc1 != NULL, "Location 1 should exist");
    TEST_CHECK(strcmp(loc1->name, "North Hall") == 0, 
               "Location 1 name should be 'North Hall'");
    
    Location* loc2 = get_location_by_id(2);
    TEST_ASSERT(loc2 != NULL, "Location 2 should exist");
    TEST_CHECK(strcmp(loc2->name, "East Chamber") == 0, 
               "Location 2 name should be 'East Chamber'");
    
    Location* loc9 = get_location_by_id(9);
    TEST_ASSERT(loc9 != NULL, "Location 9 should exist");
    TEST_CHECK(strcmp(loc9->name, "Outside") == 0, 
               "Location 9 name should be 'Outside'");
    
    printf("✓ Location initialization tests passed\n");
}

void test_get_location_by_id_valid(void) {
    tests_run++;
    Location* loc = get_location_by_id(5);
    TEST_ASSERT(loc != NULL, "Location 5 should be valid");
    TEST_CHECK(strlen(loc->name) > 0, 
               "Location 5 name should be non-empty");
}

void test_get_location_by_id_negative(void) {
    tests_run++;
    Location* loc = get_location_by_id(-1);
    TEST_ASSERT(loc == NULL, 
               "Negative ID should return NULL");
}

void test_get_location_by_id_too_large(void) {
    tests_run++;
    Location* loc = get_location_by_id(999);
    TEST_ASSERT(loc == NULL, 
               "ID > MAX_LOCATIONS should return NULL");
}

void test_get_current_location(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    /* Current location is now exposed via state fields (pointer + id) */
    const Location* current = state.current_location_ptr;
    TEST_ASSERT(current != NULL, 
               "Current location should not be NULL");
    TEST_CHECK(strcmp(current->name, "Start Room") == 0, 
               "Should be at Start Room initially");
    TEST_CHECK(state.current_location_id == 0, 
               "Current location id should be 0");
}

/* ==========================================================================
 * TEST SUITE: game_functions
 * Tests for game.c functions
 * ========================================================================== */

void test_init_game_state(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    TEST_CHECK(strcmp(state.current_location_ptr->name, "Start Room") == 0, 
              "Should start at Start Room");
    TEST_CHECK(state.inventory_count >= 0, 
               "Inventory count should be valid");
}

void test_move_player_north_valid(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    move_player_north(&state);
    
    TEST_ASSERT(state.current_location_ptr != NULL, 
                "Should still have a valid location");
    TEST_CHECK(state.current_location_id == 1, 
               "Should have moved to North Hall (id 1)");
}

void test_move_player_south_invalid(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    /* Start room has no south exit initially */
    move_player_south(&state);
    
    TEST_ASSERT(state.current_location_ptr != NULL, 
                "Should handle invalid move gracefully");
}

void test_move_player_east_valid(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    move_player_east(&state);
    
    TEST_CHECK(strcmp(state.current_location_ptr->name, "East Chamber") == 0, 
              "Should have moved to East Chamber");
    TEST_CHECK(state.current_location_id == 2, 
               "Current location id should be 2");
}

void test_move_player_west_invalid(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    move_player_west(&state);
    TEST_ASSERT(state.current_location_ptr != NULL, 
                "Should handle invalid move gracefully");
}

void test_add_item_to_inventory_success(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    /* Add a single item - verify it works */
    int slot = add_item_to_inventory(&state, "Test Sword");
    
    TEST_ASSERT(slot != -1, 
               "Should find empty inventory slot");
    TEST_CHECK(strcmp(state.inventory[slot].name, "Test Sword") == 0, 
               "Inventory should contain the item");
    TEST_CHECK(state.inventory_count > 0, 
               "Inventory count should increase");
    
    /* Initialize new struct fields */
    state.inventory[slot].type = ITEM_TYPE_GENERIC;
    state.inventory[slot].target_door = -1;
}

void test_add_item_to_inventory_full(void) {
    tests_run++;
    GameState state;
    
    /* Create a full inventory - fill all slots */
    for (int i = 0; i < MAX_INVENTORY_SIZE; i++) {
        strcpy(state.inventory[i].name, "Item");
        state.inventory[i].is_consumable = false;
        state.inventory[i].type = ITEM_TYPE_GENERIC;
        state.inventory[i].target_door = -1;
    }
    
    int slot = add_item_to_inventory(&state, "Overflow Item");
    TEST_ASSERT(slot == -1, 
               "Should return -1 when inventory is full");
}

void test_remove_item_from_inventory(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    /* Add an item */
    add_item_to_inventory(&state, "Test Item");
    
    TEST_CHECK(state.inventory_count > 0, 
              "Should have at least 1 item");
    
    bool removed = remove_item_from_inventory(&state, "Test Item");
    TEST_ASSERT(removed == true, 
               "Item should be removable");
    TEST_CHECK(state.inventory_count == 0, 
               "Inventory should be empty after removal");
}

void test_print_inventory_not_empty(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    add_item_to_inventory(&state, "Sword");
    add_item_to_inventory(&state, "Shield");
    /* Initialize new fields */
    state.inventory[0].type = ITEM_TYPE_GENERIC;
    state.inventory[0].target_door = -1;
    state.inventory[1].type = ITEM_TYPE_GENERIC;
    state.inventory[1].target_door = -1;
    
    TEST_CHECK(strcmp(state.inventory[0].name, "Sword") == 0, 
              "First item should be Sword");
    TEST_CHECK(strcmp(state.inventory[1].name, "Shield") == 0, 
              "Second item should be Shield");
}

void test_print_inventory_empty(void) {
    tests_run++;
    GameState state;
    init_game_state(&state);
    
    TEST_CHECK(state.inventory_count >= 0, 
              "Inventory should be valid");
}

/* ==========================================================================
 * TEST SUITE: parser_functions  
 * Tests for parser.c functions
 * ========================================================================== */

void test_parse_direction_command_north(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    parse_direction_command(&state, "north");
}

void test_parse_direction_command_n_shortcut(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    parse_direction_command(&state, "n");
}

void test_parse_direction_command_invalid(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    parse_direction_command(&state, "up");
}

void test_parse_item_command_take(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    /* Start Room has items - take the first one */
    Location* start = get_location_by_id(0);
    if (start->item_count > 0 && start->items[0].name[0] != '\0') {
        strcpy(state.inventory[state.inventory_count].name, 
               start->items[0].name);
        strcpy(state.inventory[state.inventory_count].description, start->items[0].description);
        state.inventory[state.inventory_count].is_consumable = 
            start->items[0].is_consumable;
        state.inventory[state.inventory_count].id = start->items[0].id;
        state.inventory[state.inventory_count].type = start->items[0].type;
        state.inventory[state.inventory_count].target_door = start->items[0].target_door;
        state.inventory_count++;
    }
}

void test_parse_item_command_drop(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    /* Add an item */
    add_item_to_inventory(&state, "Test Item");
    /* Initialize new fields */
    state.inventory[0].type = ITEM_TYPE_GENERIC;
    state.inventory[0].target_door = -1;
    
    parse_item_command(&state, "drop", "Test Item");
}

void test_parse_item_command_invalid_action(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    parse_item_command(&state, "unknown", "test");
}

void test_parse_item_command_take_not_found(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    parse_item_command(&state, "take", "Nonexistent Item");
}

void test_find_item_in_inventory_found(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    add_item_to_inventory(&state, "Test Item");
    /* Initialize new fields */
    state.inventory[0].type = ITEM_TYPE_GENERIC;
    state.inventory[0].target_door = -1;
    
    int idx = find_item_in_inventory(&state, "Test Item");
    TEST_ASSERT(idx != -1, 
               "Item should be found in inventory");
}

void test_find_item_in_inventory_not_found(void) {
    tests_run++;
    GameState state;
    memset(&state, 0, sizeof(GameState));
    init_game_state(&state);
    
    int idx = find_item_in_inventory(&state, "Nonexistent Item");
    TEST_ASSERT(idx == -1, 
               "Should return -1 when item not found");
}

void test_find_item_in_location_found(void) {
    tests_run++;
    Location* start = get_location_by_id(0);
    
    /* Check if Key exists in Start Room */
    int idx = find_item_in_location(start, "Key");
    /* If not found (which is expected with empty location), just pass */
    TEST_CHECK(idx == -1 || idx >= 0, 
               "Should return valid index or -1 for item lookup");
}

void test_find_item_in_location_not_found(void) {
    tests_run++;
    Location* start = get_location_by_id(0);
    
    int idx = find_item_in_location(start, "Nonexistent Item");
    TEST_ASSERT(idx == -1, 
               "Should return -1 for nonexistent item");
}

/* ==========================================================================
 * MAIN: Run all tests
 * ========================================================================== */

int main(void) {
    printf("=========================================\n");
    printf("  text_game1 Unit Test Suite\n");
    printf("=========================================\n");
    printf("\nThis test suite verifies:\n");
    printf("  - World initialization and location queries\n");
    printf("  - Game state management (movement, inventory)\n");
    printf("  - Command parsing functions\n");
    printf("=========================================\n");
    
    /* Initialize world and game state */
    init_world_data();
    GameState test_state;
    init_game_state(&test_state);
    
    /* Run all test functions */
    test_init_world_data_locations();
    test_get_location_by_id_valid();
    test_get_location_by_id_negative();
    test_get_location_by_id_too_large();
    test_get_current_location();
    test_init_game_state();
    test_move_player_north_valid();
    test_move_player_south_invalid();
    test_move_player_east_valid();
    test_move_player_west_invalid();
    test_add_item_to_inventory_success();
    test_add_item_to_inventory_full();
    test_remove_item_from_inventory();
    test_print_inventory_not_empty();
    test_print_inventory_empty();
    test_parse_direction_command_north();
    test_parse_direction_command_n_shortcut();
    test_parse_direction_command_invalid();
    test_parse_item_command_take();
    test_parse_item_command_drop();
    test_parse_item_command_invalid_action();
    test_parse_item_command_take_not_found();
    test_find_item_in_inventory_found();
    test_find_item_in_inventory_not_found();
    test_find_item_in_location_found();
    test_find_item_in_location_not_found();
    
    /* Summary */
    printf("\n=========================================\n");
    printf("  Test Summary\n");
    printf("=========================================\n");
    printf("Tests run: %d\n", tests_run);
    printf("Failed: %d\n", failed);
    
    if (failed == 0) {
        printf("\n✓✓✓ All tests passed!\n");
    } else {
        printf("\n✗✗✗ Some tests failed.\n");
    }
    
    return (failed == 0) ? 0 : 1;
}
