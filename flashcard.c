// Functions for making the deck and adding, listing, and freeing cards.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

// Asks the user for a question and answer and adds the card to the deck.
// Makes the deck bigger if it is full.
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

    // deck is full, double the space
    if (deck->count == deck->capacity){
        Flashcard *temp = realloc(deck->cards, sizeof(Flashcard) * deck->capacity * 2);
        if (temp == NULL){
            printf("Could not get more memory for cards.\n");
            return;
        }
        deck->cards = temp;
        deck->capacity = deck->capacity * 2;
    }

    char *newQuestion = copyString(q);
    char *newAnswer = copyString(a);
    if (newQuestion == NULL || newAnswer == NULL){
        printf("Could not get memory for the card.\n");
        free(newQuestion);
        free(newAnswer);
        return;
    }

    deck->cards[deck->count].question = newQuestion;
    deck->cards[deck->count].answer = newAnswer;
    deck->count++;
    printf("Card added! You have %d card(s).\n", deck->count);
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
        printf("Your answer: ");
        char *guess = getInput(buffer, sizeof(buffer));
        if (guess == NULL){
            break; // no more input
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
