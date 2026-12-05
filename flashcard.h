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
void addCard(Deck *deck);
void listCards(Deck *deck);
void reviewCards(Deck *deck);
int pickCard(Deck *deck);
void editCard(Deck *deck);
void deleteCard(Deck *deck);
void freeDeck(Deck *deck);

#endif
