#ifndef ITEMS_H
#define ITEMS_H


#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "game_types.h"


typedef bool (*ItemSelfUseFn)(GameState *state, ItemId item);



enum {
    FLAG_CELL_UNLOCKED = 1u << 0,
    FLAG_CANDLE_LIT    = 1u << 1
};




void use_item(GameState *state, Item * item_ptr);

#endif 
