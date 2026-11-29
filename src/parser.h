#ifndef PARSER_H
#define PARSER_H

#include "world.h"

/* Function prototypes for input parsing */
int parse_command(GameState* state, const char* input);
void print_usage(void);

#endif /* PARSER_H */
