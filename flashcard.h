// The Flashcard and Deck structs, and the list of functions that work on
// the deck (adding, listing, reviewing, editing, deleting, sorting, and freeing).

#ifndef FLASHCARD_H
#define FLASHCARD_H

// one flashcard, holds pointers to its question and answer
typedef struct {
    char *question;
    char *answer;
} Flashcard;

// the list of all the cards
typedef struct {
    Flashcard *cards;
    int count;    // how many cards there are
    int capacity; // how many cards fit before we need more space
} Deck;

Deck *createDeck();
int addCardToDeck(Deck *deck, char *question, char *answer);
void addCard(Deck *deck);
void listCards(Deck *deck);
void reviewCards(Deck *deck);
int pickCard(Deck *deck);
void editCard(Deck *deck);
void deleteCard(Deck *deck);
int compareCards(const void *first, const void *second);
void sortCards(Deck *deck);
void freeDeck(Deck *deck);

#endif
