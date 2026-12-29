#ifndef TOOLS_H
#define TOOLS_H 

#include <ctype.h>
#include <stdio.h>

#define WORDS_NUMBERS  (4)

#define CMD_IDX (0)
#define SECOND_WORD  (1)
/* Convert string to lowercase for comparison */
static inline void strlower(char* str) {
    char* p = str;
    while (*p) {
        *p = (char)tolower((unsigned char)*p);
        p++;
    }
}

static inline void split_into_words(char * buffer, char ** cmd_array)
{

    int idx = 0;

    for(int i = 0; i < WORDS_NUMBERS; i++)
    {
        cmd_array[i] = NULL;
    }

    char * save_ptr = buffer ;

    while(idx < WORDS_NUMBERS) {
        char * s = strtok_r(save_ptr," ", &save_ptr);
        if (s == NULL) break;
        cmd_array[idx++] = s;
    }

}

static inline void copy_name_to_buffer(char* command, char * buffer)
{

    char * ptr = strchr(buffer, ' ');
    if (ptr != NULL) strcpy(command, ptr + 1);
}

#endif
