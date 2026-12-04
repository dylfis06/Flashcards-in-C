// Functions that help with strings, like trimming and copying them.

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "stringTools.h"

// Takes away spaces and the newline at the start and end of a string.
// Takes the string to trim.
// Returns a pointer to where the trimmed string starts.
char *trim(char *str){
    int strSize = strlen(str);
    if (strSize == 0){
        return str;
    }

    char *endPtr = str + strSize - 1;

    // go backwards past the spaces at the end
    while(endPtr > str && isspace(*endPtr)){
        endPtr--;
    }
    if (isspace(*endPtr)){ // the string was all spaces
        *endPtr = '\0';
    } else {
        *(endPtr+1) = '\0'; // end the string here
    }

    // go forward past the spaces at the start
    while(isspace(*str)){
        str++;
    }
    return str;
}

// Makes a copy of a string.
// Takes the string to copy.
// Returns the new copy, or NULL if there was no memory.
char *copyString(char *text){
    char *copy = malloc(sizeof(char) * (strlen(text) + 1));
    if (copy == NULL){
        return NULL;
    }
    strcpy(copy, text);
    return copy;
}
