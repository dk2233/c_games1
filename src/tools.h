#ifndef TOOLS_H
#define TOOLS_H 

#include <ctype.h>

/* Convert string to lowercase for comparison */
static inline void strlower(char* str) {
    char* p = str;
    while (*p) {
        *p = (char)tolower((unsigned char)*p);
        p++;
    }
}


#endif
