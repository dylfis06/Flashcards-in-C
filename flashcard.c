// Functions that work on the deck of cards: making the deck, adding,
// listing, reviewing, picking, editing, deleting, and sorting cards, and
// freeing all the memory at the end.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "flashcard.h"
#include "stringTools.h"

// Makes a new empty deck.
// Takes nothing.
// Returns the new deck, or NULL if there was no memory.
Deck *createDeck(){
    Deck *deck = malloc(sizeof(Deck));
    if (deck == NULL){
        return NULL;
    }

    deck->capacity = 2;
    deck->count = 0;
    deck->cards = malloc(sizeof(Flashcard) * deck->capacity);
    if (deck->cards == NULL){
        free(deck);
        return NULL;
    }
    return deck;
}

// Puts a new card with this question and answer at the end of the deck.
// Makes the deck bigger if it is full.
// Takes the deck, the question, and the answer.
// Returns 1 if the card was added, 0 if there was no memory.
int addCardToDeck(Deck *deck, char *question, char *answer){
    // deck is full, double the space
    if (deck->count == deck->capacity){
        Flashcard *temp = realloc(deck->cards, sizeof(Flashcard) * deck->capacity * 2);
        if (temp == NULL){
            printf("Could not get more memory for cards.\n");
            return 0;
        }
        deck->cards = temp;
        deck->capacity = deck->capacity * 2;
    }

    char *newQuestion = copyString(question);
    char *newAnswer = copyString(answer);
    if (newQuestion == NULL || newAnswer == NULL){
        printf("Could not get memory for the card.\n");
        free(newQuestion);
        free(newAnswer);
        return 0;
    }

    deck->cards[deck->count].question = newQuestion;
    deck->cards[deck->count].answer = newAnswer;
    deck->count++;
    return 1;
}

// Asks the user for a question and answer and adds the card to the deck.
// Takes the deck. Returns nothing.
void addCard(Deck *deck){
    char question[256];
    char answer[256];

    printf("Question: ");
    char *q = getInput(question, sizeof(question));
    if (q == NULL){
        return;
    }
    printf("Answer: ");
    char *a = getInput(answer, sizeof(answer));
    if (a == NULL){
        return;
    }

    if (strlen(q) == 0 || strlen(a) == 0){
        printf("The question and answer can't be empty.\n");
        return;
    }

    if (addCardToDeck(deck, q, a)){
        printf("Card added! You have %d card(s).\n", deck->count);
    }
}

// Prints every card in the deck.
// Takes the deck. Returns nothing.
void listCards(Deck *deck){
    if (deck->count == 0){
        printf("No cards yet.\n");
        return;
    }

    Flashcard *card = deck->cards;
    Flashcard *end = deck->cards + deck->count;
    int number = 1;

    // move the pointer one card at a time
    while(card < end){
        printf("%d. Q: %s\n   A: %s\n", number, card->question, card->answer);
        card++;
        number++;
    }
}

// Goes through every card and asks the user for the answer.
// If the answer matches (capital letters don't matter) it counts as right.
// If not, it shows the real answer and the user says if they got it.
// Typing q stops the review early and shows the score so far.
// Takes the deck. Returns nothing.
void reviewCards(Deck *deck){
    char buffer[256];
    int correct = 0;
    int answered = 0;

    if (deck->count == 0){
        printf("No cards to review.\n");
        return;
    }

    Flashcard *card = deck->cards;
    Flashcard *end = deck->cards + deck->count;

    while(card < end){
        printf("\nCard %d of %d\n", answered + 1, deck->count);
        printf("Q: %s\n", card->question);
        printf("Your answer (or q to quit): ");
        char *guess = getInput(buffer, sizeof(buffer));
        if (guess == NULL){
            break; // no more input
        }
        if (sameIgnoreCase(guess, "q")){
            break; // the user wants to stop early
        }

        if (sameIgnoreCase(guess, card->answer)){
            printf("Correct!\n");
            correct++;
        } else {
            printf("The answer was: %s\n", card->answer);
            printf("Did you get it right? (y/n): ");
            char *yesNo = getInput(buffer, sizeof(buffer));
            if (yesNo == NULL){
                break;
            }
            if (yesNo[0] == 'y' || yesNo[0] == 'Y'){
                correct++;
            }
        }
        answered++;
        card++;
    }

    printf("\nYou got %d out of %d right.\n", correct, answered);
}

// Shows the cards and asks the user to pick one by its number.
// Takes the deck.
// Returns the spot of the card in the array, or -1 if the pick was bad.
int pickCard(Deck *deck){
    char buffer[100];

    listCards(deck);
    printf("Card number: ");
    char *input = getInput(buffer, sizeof(buffer));
    if (input == NULL){
        return -1;
    }

    int number = atoi(input);
    if (number < 1 || number > deck->count){
        printf("There is no card %d.\n", number);
        return -1;
    }
    return number - 1; // the array starts at 0
}

// Lets the user change the question and answer of a card.
// Leaving one blank keeps the old one.
// Takes the deck. Returns nothing.
void editCard(Deck *deck){
    char buffer[256];

    if (deck->count == 0){
        printf("No cards to edit.\n");
        return;
    }

    int spot = pickCard(deck);
    if (spot == -1){
        return;
    }
    Flashcard *card = deck->cards + spot;

    printf("New question (leave blank to keep it): ");
    char *input = getInput(buffer, sizeof(buffer));
    if (input == NULL){
        return;
    }
    if (strlen(input) > 0){
        char *newQuestion = copyString(input);
        if (newQuestion == NULL){
            printf("Could not get memory for the question.\n");
            return;
        }
        free(card->question); // free the old one before we lose it
        card->question = newQuestion;
    }

    printf("New answer (leave blank to keep it): ");
    input = getInput(buffer, sizeof(buffer));
    if (input == NULL){
        return;
    }
    if (strlen(input) > 0){
        char *newAnswer = copyString(input);
        if (newAnswer == NULL){
            printf("Could not get memory for the answer.\n");
            return;
        }
        free(card->answer);
        card->answer = newAnswer;
    }

    printf("Card updated.\n");
}

// Takes a card out of the deck and frees its memory.
// Moves the cards after it back one spot to fill the hole.
// Takes the deck. Returns nothing.
void deleteCard(Deck *deck){
    if (deck->count == 0){
        printf("No cards to delete.\n");
        return;
    }

    int spot = pickCard(deck);
    if (spot == -1){
        return;
    }

    Flashcard *card = deck->cards + spot;
    free(card->question);
    free(card->answer);

    // slide every card after this one back by one
    Flashcard *last = deck->cards + deck->count - 1;
    while(card < last){
        *card = *(card + 1);
        card++;
    }

    deck->count--;
    printf("Card deleted. You have %d card(s).\n", deck->count);
}

// Compares two cards by their questions, not caring about capital letters,
// so "w" and "W" count as the same letter.
// Takes pointers to the two cards.
// Returns a negative number if the first card goes first, a positive number
// if the second card goes first, and 0 if they are the same.
int compareCards(Flashcard *cardA, Flashcard *cardB){
    char *a = cardA->question;
    char *b = cardB->question;

    // move along both questions until the letters are different
    while(*a != '\0' && tolower(*a) == tolower(*b)){
        a++;
        b++;
    }
    return tolower(*a) - tolower(*b);
}

// Sorts the cards A-Z by their questions using bubble sort.
// Takes the deck. Returns nothing.
void sortCards(Deck *deck){
    if (deck->count < 2){
        printf("Need at least 2 cards to sort.\n");
        return;
    }

    // each pass pushes the biggest card left to the end, so the
    // last cards are already in place and don't need checking again
    
    for(int pass = 0; pass < deck->count - 1; pass++){
        int swapped = 0;
        for (int i = 0; i < deck->count - 1 - pass; i++){
            Flashcard *card = deck->cards + i;
            // Only swap if the next card goes first, so "w" and "W" stay together.
            if(compareCards(card, card + 1) > 0){
                Flashcard temp = *card;
                *card = *(card + 1);
                *(card + 1) = temp;
                swapped = 1;
            }
        }
        if (swapped == 0){
            break; // Nothing moved, so the cards are already sorted
        }
    }
    printf("Cards sorted A-Z.\n");
}

// Frees all the cards and the deck.
// Takes the deck. Returns nothing.
void freeDeck(Deck *deck){
    for(int i = 0; i < deck->count; i++){
        free(deck->cards[i].question);
        free(deck->cards[i].answer);
    }
    free(deck->cards);
    free(deck);
}
