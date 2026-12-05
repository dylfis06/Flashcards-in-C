// Functions that help with strings, like trimming, copying, comparing,
// and reading a line from the user.

#include <stdio.h>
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

// Reads a line from the user and trims it.
// Takes a buffer to put the line in and the size of the buffer.
// Returns the trimmed line, or NULL if there is no more input.
char *getInput(char *buffer, int size){
    if (fgets(buffer, size, stdin) == NULL){
        return NULL;
    }

    // the line was too long, throw away the rest so it doesn't
    // show up in the next question
    if (strchr(buffer, '\n') == NULL){
        int c = getchar();
        while(c != '\n' && c != EOF){
            c = getchar();
        }
    }
    return trim(buffer);
}

// Checks if two strings are the same, not caring about capital letters.
// Takes the two strings.
// Returns 1 if they are the same, 0 if they are not.
int sameIgnoreCase(char *first, char *second){
    // move both pointers one letter at a time
    while(*first != '\0' && *second != '\0'){
        if (tolower(*first) != tolower(*second)){
            return 0;
        }
        first++;
        second++;
    }
    // both strings have to end at the same spot
    if (*first == '\0' && *second == '\0'){
        return 1;
    }
    return 0;
}
