#include "world.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Global static array for locations - initialized once */
Location g_locations[MAX_LOCATIONS];

/* List of all possible item types for random distribution */
static const char* ALL_ITEM_NAMES[] = {
    "Iron Key", "Old Map", "Blue Potion", "Steel Sword", "Wooden Shield",
    "Gold Coin", "Mysterious Book", "Red Rose", "Heavy Stone", "Broken Mirror",
    "Oil Lamp", "Thick Rope", "Lockpick Tool", "Crumpled Note", "Sparkling Gem",
    "Rusty Dagger", "Magic Wand", "Ancient Scroll", "Silver Necklace", "Crystal Orb",
    "Bread"
};

static const char* ALL_ITEM_DESCRIPTIONS[] = {
    "A rusty iron key that might unlock something.",
    "An old parchment map with faded markings.",
    "A glowing blue potion, possibly healing.",
    "A sharp steel sword ready for battle.",
    "A sturdy wooden shield for defense.",
    "A gold coin worth some treasure.",
    "A mysterious book with unknown contents.",
    "A beautiful red rose from a distant garden.",
    "A heavy stone that could be used as a weapon.",
    "An old broken mirror showing strange reflections.",
    "A flickering oil lamp providing light.",
    "A thick rope for climbing or binding.",
    "A small lockpick tool for opening locks.",
    "A crumpled note with hidden secrets.",
    "A sparkling gemstone of unknown power.",
    "A rusty dagger with a curved blade.",
    "A magical wand humming with energy.",
    "An ancient scroll with forgotten knowledge.",
    "A silver necklace with an emerald pendant.",
    "A crystal orb containing strange visions.",
    "A home made bread. Delicious."
};

/**
 * Initialize world data with maze-like structure
 * 
 * MAZE LAYOUT - "The Old Manor Mystery":
 * =========================================
 * 
 * CONNECTIONS:
 * Start Room (0) --north--> North Hall (1)
 *   |                           |--west--> [SECRET PASSAGE] --hidden--> Library (5)
 *   |--east---> East Chamber (2)                 S
 *   |--south--> Basement (7)                     E blocked
 *                                              North Hall (1) <--south<
 *                                              |                 |
 *                                         Library (5) <--east--|---east--> Kitchen (6)
 *                                         |--north--> Garden (4) - EXTERIOR!
 *                                          --------------+----------E--------------+
 *                                              Secret Passage (3) connects to Outside!
 *                                                 S
 *                                                  v
 *                                           Outside (9) - escape route
 *     
 * SPECIAL FEATURES:
 * - One-way door from East Chamber North (blocked initially, key opens it)
 * - Attic reachable only from Basement
 * - Garden and Kitchen are exterior locations accessible from Library
 * 
 */

void init_world_data(void) {
    int loc_id = 0;
    
    /* Initialize all items arrays to zero first */
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        memset(&g_locations[i].items, 0, sizeof(g_locations[i].items));
    }
    
    /* =========================================
       MAZE LAYOUT - Location definitions:
       =========================================
    */

    /* Location 0: Start Room */
    strcpy(g_locations[loc_id].name, "Start Room");
    strcpy(g_locations[loc_id].description, 
        "You find yourself in a small start room. A wooden door looms to the north.\n"
        "Another door stands eastward. The passage south descends into darkness.\n"
        "Your inventory is empty.");
    g_locations[loc_id].exit_north = 1;   /* North Hall */
    g_locations[loc_id].exit_south = 7;   /* Basement */
    g_locations[loc_id].exit_east = 2;    /* East Chamber */
    g_locations[loc_id].exit_west = -1;   /* Blocked wall */
    g_locations[loc_id].item_count = 0;
    loc_id++;
    
    /* Location 1: North Hall */
    strcpy(g_locations[loc_id].name, "North Hall");
    strcpy(g_locations[loc_id].description, 
        "A cold north wind blows through this long hall. A sturdy oak door\n"
        "guards your southern approach. To the east, a kitchen doorway beckons.\n"
        "You feel a strange pressure against the western wall - like someone's standing behind you!");
    g_locations[loc_id].exit_north = -1;  /* Dead end north */
    g_locations[loc_id].exit_south = 0;   /* Back to Start Room */
    g_locations[loc_id].exit_east = 6;    /* Kitchen */
    g_locations[loc_id].exit_west = -1;   /* Solid wall */
    g_locations[loc_id].item_count = 3;   /* Has items */
    
    /* Item 0: Iron Key - opens blocked north door in East Chamber */
    strcpy(g_locations[loc_id].items[0].name, "Iron Key");
    strcpy(g_locations[loc_id].items[0].description, 
        "This heavy iron key glimmers with purpose.\n"
        "It was found behind the north wall painting.\n"
        "TYPE: KEY - Opens the blocked north door in East Chamber!");
    g_locations[loc_id].items[0].is_consumable = false;
    g_locations[loc_id].items[0].id = 0;
    g_locations[loc_id].items[0].type = ITEM_TYPE_KEY;
    g_locations[loc_id].items[0].target_door = ITEM_NORTH;
    /* Item 1: Old Map - reveals secret passage */
    strcpy(g_locations[loc_id].items[1].name, "Old Map");
    strcpy(g_locations[loc_id].items[1].description, 
        "A weathered parchment shows the manor's secret passages.\n"
        "The faded ink hints at hidden routes beneath the floorboards.");
    g_locations[loc_id].items[1].is_consumable = false;
    g_locations[loc_id].items[1].id = 1;
    g_locations[loc_id].items[1].type = ITEM_TYPE_GENERIC;

    strcpy(g_locations[loc_id].items[2].name, ALL_ITEM_NAMES[20]);
    strcpy(g_locations[loc_id].items[2].description, ALL_ITEM_DESCRIPTIONS[20]);
    g_locations[loc_id].items[2].is_consumable = true;
    g_locations[loc_id].items[2].id = 2;
    g_locations[loc_id].items[2].type = ITEM_TYPE_CONSUMABLE;
    
    loc_id++;
    
    /* Location 2: East Chamber */
    strcpy(g_locations[loc_id].name, "East Chamber");
    strcpy(g_locations[loc_id].description, 
        "Dust coats every surface here. A heavy oak door marks your eastern edge.\n"
        "To the south, a passage leads deeper into mystery.\n"
        "The north wall seems solid - perhaps it always has been? Check again with Iron Key.");
    g_locations[loc_id].exit_north = -1;   /* One-way blocked north (needs key to open) */
    g_locations[loc_id].exit_south = 3;    /* Secret Passage */
    g_locations[loc_id].exit_east = -1;    /* Solid wall */
    g_locations[loc_id].exit_west = 0;    /* Back to Start Room */
    g_locations[loc_id].item_count = 1;   /* Has items */
    
    /* Item 0: Sparkling Gem */
    strcpy(g_locations[loc_id].items[0].name, "Sparkling Gem");
    strcpy(g_locations[loc_id].items[0].description, 
        "A crystal gem pulses with inner light.\n"
        "Strange energy courses through it...");
    g_locations[loc_id].items[0].is_consumable = false;
    g_locations[loc_id].items[0].id = 0;
    g_locations[loc_id].items[0].type = ITEM_TYPE_GENERIC;
    
    loc_id++;
    
    /* Location 3: Secret Passage */
    strcpy(g_locations[loc_id].name, "Secret Passage");
    strcpy(g_locations[loc_id].description, 
        "You've stumbled into a hidden passage! The walls are covered in faded maps.\n"
        "To the north lies the East Chamber. Down here, you hear... something.\n"
        "The eastern wall is blocked by rubble - maybe it could be moved?");
    g_locations[loc_id].exit_north = 2;    /* Back to East Chamber */
    g_locations[loc_id].exit_south = 9;   /* OUTSIDE! Escape route */
    g_locations[loc_id].exit_east = -1;   /* Blocked by rubble (can clear with Thick Rope) */
    g_locations[loc_id].exit_west = -1;   /* Solid wall */
    g_locations[loc_id].item_count = 1;   /* Has items */
    
    /* Item 0: Thick Rope */
    strcpy(g_locations[loc_id].items[0].name, "Thick Rope");
    strcpy(g_locations[loc_id].items[0].description, 
        "A sturdy hemp rope lies coiled on the ground.\n"
        "Could use it to move that rubble blocking the east exit...");
    g_locations[loc_id].items[0].is_consumable = false;
    g_locations[loc_id].items[0].id = 0;
    g_locations[loc_id].items[0].type = ITEM_TYPE_GENERIC;
    
    loc_id++;
    
    /* Location 4: Garden (EXTERIOR LOCATION - OUTSIDE WORLD) */
    strcpy(g_locations[loc_id].name, "Garden");
    strcpy(g_locations[loc_id].description, 
        "\n\n*** YOU ARE NOW OUTSIDE! ***\n\n"
        "Fresh air fills your lungs. Flowers bloom in the spring breeze.\n"
        "A stone path leads north back to the library's garden door.\n"
        "You've escaped the manor! What a journey!");
    g_locations[loc_id].exit_north = 5;   /* Back to Library */
    g_locations[loc_id].exit_south = -1;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 2;
    
    /* Item 0: Blue Potion */
    strcpy(g_locations[loc_id].items[0].name, "Blue Potion");
    strcpy(g_locations[loc_id].items[0].description, 
        "A vial containing shimmering blue liquid.\n"
        "TYPE: POTION - Drinking restores health!");
    g_locations[loc_id].items[0].is_consumable = true;
    g_locations[loc_id].items[0].id = 0;
    g_locations[loc_id].items[0].type = ITEM_TYPE_POTION;
    
    /* Item 1: Steel Sword */
    strcpy(g_locations[loc_id].items[1].name, "Steel Sword");
    strcpy(g_locations[loc_id].items[1].description, 
        "A well-honed blade gleams in the sunlight.\n"
        "TYPE: WEAPON - Useful for combat scenarios!");
    g_locations[loc_id].items[1].is_consumable = false;
    g_locations[loc_id].items[1].id = 1;
    g_locations[loc_id].items[1].type = ITEM_TYPE_WEAPON;
    
    loc_id++;
    
    /* Location 5: Library */
    strcpy(g_locations[loc_id].name, "Library");
    strcpy(g_locations[loc_id].description, 
        "Rows of ancient books line the walls here. A comfortable reading chair\n"
        "awaits your presence.\n\n"
        "Access points:\n"
        " - North: Garden (exterior world)\n"
        " - West: Secret Passage leading to escape route\n"
        " - East: Kitchen doorway");
    g_locations[loc_id].exit_north = 4;   /* Garden - outside */
    g_locations[loc_id].exit_south = -1;  /* Blocked floor/void */
    g_locations[loc_id].exit_east = 6;   /* Kitchen */
    g_locations[loc_id].exit_west = 3;   /* Secret Passage (hidden) */
    g_locations[loc_id].item_count = 2;
    
    /* Item 0: Crumpled Note */
    strcpy(g_locations[loc_id].items[0].name, "Crumpled Note");
    strcpy(g_locations[loc_id].items[0].description, 
        "A crumpled piece of paper on the floor.\n"
        "Someone wrote: 'The map shows where to look...'");
    g_locations[loc_id].items[0].is_consumable = true;
    g_locations[loc_id].items[0].id = 0;
    g_locations[loc_id].items[0].type = ITEM_TYPE_CONSUMABLE;
    
    /* Item 1: Mysterious Book */
    strcpy(g_locations[loc_id].items[1].name, "Mysterious Book");
    strcpy(g_locations[loc_id].items[1].description, 
        "An ancient tome with strange runes binding its cover.\n"
        "Could contain secrets about the manor's past...");
    g_locations[loc_id].items[1].is_consumable = false;
    g_locations[loc_id].items[1].id = 1;
    g_locations[loc_id].items[1].type = ITEM_TYPE_GENERIC;
    
    loc_id++;
    
    /* Location 6: Kitchen */
    strcpy(g_locations[loc_id].name, "Kitchen");
    strcpy(g_locations[loc_id].description, 
        "Smoke wafts from the stove. Wooden shelves hold jars of pickles.\n"
        "The western door leads back to the library.\n"
        "This place has been abandoned for decades.");
    g_locations[loc_id].exit_north = -1;   /* Blocked by counter */
    g_locations[loc_id].exit_south = -1;   /* Solid wall */
    g_locations[loc_id].exit_east = -1;   /* Kitchen sink area (blocked) */
    g_locations[loc_id].exit_west = 5;    /* Back to Library */
    g_locations[loc_id].item_count = 0;   /* Empty kitchen */
    
    loc_id++;
    
    /* Location 7: Basement */
    strcpy(g_locations[loc_id].name, "Basement");
    strcpy(g_locations[loc_id].description, 
        "Damp air coats your clothes. Wooden stairs descend here.\n"
        "To the north, a hidden passage leads up to the library.\n"
        "The eastern wall seems solid - wait, that's an old attic door above.");
    g_locations[loc_id].exit_north = -1;   /* Down into darkness */
    g_locations[loc_id].exit_south = -1;  /* Basement stairs (down) */
    g_locations[loc_id].exit_east = 8;   /* Attic (one-way upward) */
    g_locations[loc_id].exit_west = 5;   /* Library */
    g_locations[loc_id].item_count = 2;
    
    /* Item 0: Blue Potion */
    strcpy(g_locations[loc_id].items[0].name, "Blue Potion");
    strcpy(g_locations[loc_id].items[0].description, 
        "A vial of glowing blue liquid sits in a corner.\n"
        "TYPE: POTION - Could save your life!");
    g_locations[loc_id].items[0].is_consumable = true;
    g_locations[loc_id].items[0].id = 0;
    g_locations[loc_id].items[0].type = ITEM_TYPE_POTION;
    
    /* Item 1: Wooden Shield */
    strcpy(g_locations[loc_id].items[1].name, "Wooden Shield");
    strcpy(g_locations[loc_id].items[1].description, 
        "A battle-worn wooden shield with cracked leather straps.\n"
        "TYPE: WEAPON - Provides defense!");
    g_locations[loc_id].items[1].is_consumable = false;
    g_locations[loc_id].items[1].id = 1;
    g_locations[loc_id].items[1].type = ITEM_TYPE_WEAPON;
    
    loc_id++;
    
    /* Location 8: Attic */
    strcpy(g_locations[loc_id].name, "Attic");
    strcpy(g_locations[loc_id].description, 
        "\n\n*** ATTIC ***\n\n"
        "Dust fills the air. Old boxes line the walls.\n"
        "To the west, a hatch opens to the basement stairs below.\n"
        "This is the highest point in the manor.");
    g_locations[loc_id].exit_north = -1;   /* Solid ceiling */
    g_locations[loc_id].exit_south = -1;   /* Attic slope (blocked) */
    g_locations[loc_id].exit_east = -1;   /* Wall */
    g_locations[loc_id].exit_west = 7;   /* Down to Basement */
    g_locations[loc_id].item_count = 2;
    
    /* Item 0: Red Rose */
    strcpy(g_locations[loc_id].items[0].name, "Red Rose");
    strcpy(g_locations[loc_id].items[0].description, 
        "A beautiful red rose in a dried vase.\n"
        "TYPE: CONSUMABLE - A memento from someone special.");
    g_locations[loc_id].items[0].is_consumable = true;
    g_locations[loc_id].items[0].id = 0;
    g_locations[loc_id].items[0].type = ITEM_TYPE_CONSUMABLE;
    
    /* Item 1: Gold Coin */
    strcpy(g_locations[loc_id].items[1].name, "Gold Coin");
    strcpy(g_locations[loc_id].items[1].description, 
        "An ancient gold coin from a lost era.\n"
        "Could be valuable or cursed...");
    g_locations[loc_id].items[1].is_consumable = true;
    g_locations[loc_id].items[1].id = 1;
    g_locations[loc_id].items[1].type = ITEM_TYPE_GENERIC;
    
    loc_id++;
    
    /* Location 9: Outside (Escape Destination) */
    strcpy(g_locations[loc_id].name, "Outside");
    strcpy(g_locations[loc_id].description, 
        "\n\n*** ESCAPE SUCCESSFUL! ***\n\n"
        "You stand on a grassy hill. The wind carries you far from that house.\n"
        "To the north, a mysterious gate leads back to the Secret Passage.\n"
        "What an adventure it has been!");
    g_locations[loc_id].exit_north = 3;   /* Back to Secret Passage */
    g_locations[loc_id].exit_south = -1;
    g_locations[loc_id].exit_east = -1;
    g_locations[loc_id].exit_west = -1;
    g_locations[loc_id].item_count = 0;
}

/* Get location by ID - returns pointer to global locations array */
Location* get_location_by_id(int id) {
    if (id >= 0 && id < MAX_LOCATIONS) {
        return &g_locations[id];
    }
    return NULL;
}


/**
 * Initialize random number generator (call once at startup)
 */
void init_random_items(void) {
    /* Seed only once to ensure consistent world generation */
    static int seeded = 0;
    if (!seeded) {
        srand(time(NULL));
        seeded = 1;
    }
}

/**
 * Roll random number between min and max (inclusive)
 */
static int roll(int min, int max) {
    return rand() % (max - min + 1) + min;
}

/**
 * Generate a random subset of items for a location
 */
void generate_random_items_for_location(Location* loc, int count) {
    /* Shuffle the item pool to get variety each time */
    int num_all_items = sizeof(ALL_ITEM_NAMES) / sizeof(ALL_ITEM_NAMES[0]);

    /* Create array of indices [0..num_all_items-1] */
    int indices[num_all_items];
    for (int i = 0; i < num_all_items; i++) {
        indices[i] = i;
    }

    /* Fisher-Yates shuffle */
    for (int i = num_all_items - 1; i > 0; i--) {
        int j = roll(0, i);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }

    /* Pick random items and copy to location */
    int actual_count = (count < num_all_items) ? count : num_all_items;
    loc->item_count = 0;

    for (int i = 0; i < actual_count; i++) {
        int idx = indices[i];

        if (loc->item_count >= MAX_ITEMS_PER_LOCATION) {
            break;
        }

        /* Copy item data */
        strcpy(loc->items[loc->item_count].name, ALL_ITEM_NAMES[idx]);
        strcpy(loc->items[loc->item_count].description, ALL_ITEM_DESCRIPTIONS[idx]);
        loc->items[loc->item_count].is_consumable = 0; /* Default: not consumable */

        /* Give some items a chance to be consumable (50% for variety) */
        if (roll(1, 2) == 1) {
            loc->items[loc->item_count].is_consumable = true;
        }

        loc->items[loc->item_count].id = loc->item_count;
        loc->item_count++;
    }
}

/**
 * Search a location to reveal hidden items
 * Used when player types "search" or looks carefully
 */
void search_location(Location* loc) {
    int found_count = 0;

    for (int i = 0; i < MAX_ITEMS_PER_LOCATION; i++) {
        /* Check if slot is used */
        if (loc->items[i].id >= 0 && i < loc->item_count) {
            found_count++;
        }
    }

    if (found_count > 0) {
        printf("\n\n=== ITEMS FOUND HERE ===\n");

        for (int i = 0; i < loc->item_count; i++) {
            Item* item = &loc->items[i];
            printf("\n[Item %d]\n", i + 1);
            printf("  Name:    %s\n", item->name);
            printf("  Type:    %s\n", get_item_type_string(item->type));
            printf("  Desc:    %s\n", item->description);
        }
        printf("\n=== END ITEMS ===\n\n");

        /* Show location has hidden items */
        printf("The area feels alive with hidden treasures!\n");
    } else {
        printf("You search the room carefully...\n");
        printf("Nothing immediately visible, but you sense something is here.\n");
    }
}

/**
 * Spawn a random item at player's current location
 * Called when player discovers a special zone or triggers an event
 */
void spawn_random_item_at_player(GameState* state) {
    if (state->current_location_ptr == NULL) return;

    /* Only spawn if there's room for items */
    if (state->current_location_ptr->item_count >= MAX_ITEMS_PER_LOCATION) {
        printf("This area is already full of items!\n");
        return;
    }

    /* Pick a random item from the pool */
    int num_all_items = sizeof(ALL_ITEM_NAMES) / sizeof(ALL_ITEM_NAMES[0]);
    int random_idx = rand() % num_all_items;

    Item* new_item = &state->current_location_ptr->items[state->current_location_ptr->item_count];
    strcpy(new_item->name, ALL_ITEM_NAMES[random_idx]);
    strcpy(new_item->description, ALL_ITEM_DESCRIPTIONS[random_idx]);
    new_item->is_consumable = (rand() % 2 == 0) ? true : false;
    new_item->id = state->current_location_ptr->item_count;

    /* Assign random item type */
    new_item->type = rand() % 6; /* Generic, Key, Weapon, Potion, Consumable */

    state->current_location_ptr->item_count++;

    printf("A mysterious %s appeared in your location!\n", ALL_ITEM_NAMES[random_idx]);
    printf("%s\n", ALL_ITEM_DESCRIPTIONS[random_idx]);
}

/**
 * Debug: Show all locations with their item distributions
 */
void debug_show_item_distribution(void) {
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        Location* loc = &g_locations[i];

        if (loc->item_count > 0 || i == 0) {
            printf("Location %d (%s): %d items\n",
                   i, loc->name, loc->item_count);

            for (int j = 0; j < loc->item_count; j++) {
                Item* item = &loc->items[j];
                printf("  - [%d] %s\n", item->id + 1, item->name);
                printf("       Type: %s\n", get_item_type_string(item->type));
                if (item->description[0]) {
                    printf("       Desc: %s\n", item->description);
                }
            }
        }
    }
}

/**
 * Get item type as string for display
 */
const char* get_item_type_string(ItemType type) {
    switch (type) {
        case ITEM_TYPE_GENERIC:   return "Generic Item";
        case ITEM_TYPE_KEY:       return "Key";
        case ITEM_TYPE_WEAPON:    return "Weapon";
        case ITEM_TYPE_POTION:    return "Potion";
        case ITEM_TYPE_CONSUMABLE: return "Consumable";
        default:                  return "Unknown";
    }
}
