// The list of string helper functions: trimming, copying, reading input,
// and comparing without caring about capital letters.

#ifndef STRINGTOOLS_H
#define STRINGTOOLS_H

char *trim(char *str);
char *copyString(char *text);
char *getInput(char *buffer, int size);
int sameIgnoreCase(char *first, char *second);

#endif
