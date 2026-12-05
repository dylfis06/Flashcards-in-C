// The list of file functions: loading cards from a file and saving
// cards to a file.

#ifndef FILEIO_H
#define FILEIO_H

#include "flashcard.h"

void loadDeck(Deck *deck, char *filename);
int saveDeck(Deck *deck, char *filename);

#endif
