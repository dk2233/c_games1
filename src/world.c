#include "world.h"
#include <string.h>
#include "game.h"
/* Global static array for locations - initialized once */
static Location g_locations[MAX_LOCATIONS];

/* Initialize world data with all locations and items */
void init_world_data(void) {
    int loc_id = 0;
    
    /* Location 0: Start */
    strcpy(g_locations[loc_id].name, "Start Room");
    strcpy(g_locations[loc_id].description, "You are in a small room with a door to the north and east.");
    g_locations[loc_id].exit_north = 1;
    g_locations[loc_id].exit_south = -1;
    g_locations[loc_id].exit_east = 2;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 1: North Room */
    strcpy(g_locations[loc_id].name, "North Hall");
    strcpy(g_locations[loc_id].description, "A cold hall with a window to the north.");
    g_locations[loc_id].exit_north = -1;
    g_locations[loc_id].exit_south = 0;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 2: East Room */
    strcpy(g_locations[loc_id].name, "East Chamber");
    strcpy(g_locations[loc_id].description, "A dusty chamber with a chest.");
    g_locations[loc_id].exit_north = -1;
    g_locations[loc_id].exit_south = -1;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = 0;
    g_locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 3: Secret Passage */
    strcpy(g_locations[loc_id].name, "Secret Passage");
    strcpy(g_locations[loc_id].description, "A hidden passage leading south.");
    g_locations[loc_id].exit_north = -1;
    g_locations[loc_id].exit_south = 4;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 4: Garden */
    strcpy(g_locations[loc_id].name, "Garden");
    strcpy(g_locations[loc_id].description, "A beautiful garden with flowers.");
    g_locations[loc_id].exit_north = -1;
    g_locations[loc_id].exit_south = 3;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 5: Library */
    strcpy(g_locations[loc_id].name, "Library");
    strcpy(g_locations[loc_id].description, "Rows of books line the walls.");
    g_locations[loc_id].exit_north = -1;
    g_locations[loc_id].exit_south = -1;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 6: Kitchen */
    strcpy(g_locations[loc_id].name, "Kitchen");
    strcpy(g_locations[loc_id].description, "Smells like burnt toast.");
    g_locations[loc_id].exit_north = -1;
    g_locations[loc_id].exit_south = -1;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 7: Basement */
    strcpy(g_locations[loc_id].name, "Basement");
    strcpy(g_locations[loc_id].description, "Dark and damp.");
    g_locations[loc_id].exit_north = -1;
    g_locations[loc_id].exit_south = -1;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 8: Attic */
    strcpy(g_locations[loc_id].name, "Attic");
    strcpy(g_locations[loc_id].description, "Dusty and full of old boxes.");
    g_locations[loc_id].exit_north = -1;
    g_locations[loc_id].exit_south = -1;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 9: Exit */
    strcpy(g_locations[loc_id].name, "Outside");
    strcpy(g_locations[loc_id].description, "You have escaped the house!");
    g_locations[loc_id].exit_north = -1;
    g_locations[loc_id].exit_south = -1;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 0;
    
    /* Initialize Items (15 items) */
    int item_id = 0;
    strcpy(g_locations[0].items[item_id].name, "Key");
    strcpy(g_locations[0].items[item_id].description, "A rusty iron key.");
    g_locations[0].items[item_id].is_consumable = false;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Map");
    strcpy(g_locations[0].items[item_id].description, "An old parchment map.");
    g_locations[0].items[item_id].is_consumable = false;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Potion");
    strcpy(g_locations[0].items[item_id].description, "A glowing blue potion.");
    g_locations[0].items[item_id].is_consumable = true;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Sword");
    strcpy(g_locations[0].items[item_id].description, "A sharp steel sword.");
    g_locations[0].items[item_id].is_consumable = false;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Shield");
    strcpy(g_locations[0].items[item_id].description, "A wooden shield.");
    g_locations[0].items[item_id].is_consumable = false;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Coin");
    strcpy(g_locations[0].items[item_id].description, "A gold coin.");
    g_locations[0].items[item_id].is_consumable = true;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Book");
    strcpy(g_locations[0].items[item_id].description, "A mysterious book.");
    g_locations[0].items[item_id].is_consumable = false;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Flower");
    strcpy(g_locations[0].items[item_id].description, "A red rose.");
    g_locations[0].items[item_id].is_consumable = true;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Stone");
    strcpy(g_locations[0].items[item_id].description, "A heavy stone.");
    g_locations[0].items[item_id].is_consumable = false;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Mirror");
    strcpy(g_locations[0].items[item_id].description, "An old broken mirror.");
    g_locations[0].items[item_id].is_consumable = false;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Lamp");
    strcpy(g_locations[0].items[item_id].description, "A flickering oil lamp.");
    g_locations[0].items[item_id].is_consumable = true;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Rope");
    strcpy(g_locations[0].items[item_id].description, "A thick rope.");
    g_locations[0].items[item_id].is_consumable = false;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Lockpick");
    strcpy(g_locations[0].items[item_id].description, "A small lockpick tool.");
    g_locations[0].items[item_id].is_consumable = false;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Note");
    strcpy(g_locations[0].items[item_id].description, "A crumpled note.");
    g_locations[0].items[item_id].is_consumable = true;
    g_locations[0].items[item_id].id = item_id++;
    
    strcpy(g_locations[0].items[item_id].name, "Gem");
    strcpy(g_locations[0].items[item_id].description, "A sparkling gemstone.");
    g_locations[0].items[item_id].is_consumable = false;
    g_locations[0].items[item_id].id = item_id++;
}

/* Get location by ID - returns pointer to global locations array */
Location* get_location_by_id(int id) {
    if (id >= 0 && id < MAX_LOCATIONS) {
        return &g_locations[id];
    }
    return NULL;
}

/* Get current location from game state */
const Location* get_current_location(const GameState* state) {
    return &state->current_location;
}
