/*
Name: Dylan Fish
Course: COS 135
Description: A terminal flashcard program. This file has the functions
that run the program: printing the menu and main, which loads the cards,
handles the menu choices, and frees everything at the end.
*/

#include <stdio.h>
#include <stdlib.h>
#include "flashcard.h"
#include "stringTools.h"
#include "fileIO.h"

// Prints the menu choices.
// Takes nothing and returns nothing.
void printMenu(){
    printf("\n--- Flashcards ---\n");
    printf("1. Add a card\n");
    printf("2. List cards\n");
    printf("3. Review cards\n");
    printf("4. Edit a card\n");
    printf("5. Delete a card\n");
    printf("6. Sort cards A-Z\n");
    printf("7. Save cards\n");
    printf("8. Quit\n");
    printf("Choice: ");
}

// Starts the program. Loads the cards from the file, shows the menu
// until the user quits, then frees the deck.
// Takes the command line arguments (argv[1] is the card file name).
// Returns 0 if everything went fine, 1 if something went wrong.
int main(int argc, char *argv[]){
    int choice = 0;
    char buffer[100];

    // need the name of the file to load and save cards
    if (argc != 2){
        printf("Usage: %s <card-file>\n", argv[0]);
        return 1;
    }
    char *filename = argv[1];

    Deck *deck = createDeck();
    if (deck == NULL){
        printf("Could not make the deck.\n");
        return 1;
    }
    loadDeck(deck, filename);

    while(choice != 8){
        printMenu();

        char *input = getInput(buffer, sizeof(buffer));
        if (input == NULL){
            choice = 8; // no more input, just quit
        } else {
            choice = atoi(input);
        }

        if (choice == 1){
            addCard(deck);
        } else if (choice == 2){
            listCards(deck);
        } else if (choice == 3){
            reviewCards(deck);
        } else if (choice == 4){
            editCard(deck);
        } else if (choice == 5){
            deleteCard(deck);
        } else if (choice == 6){
            printf("Coming soon!\n");
        } else if (choice == 7){
            if (saveDeck(deck, filename)){
                printf("Saved %d card(s) to %s.\n", deck->count, filename);
            }
        } else if (choice != 8){
            printf("Please pick a number from 1 to 8.\n");
        }
    }

    freeDeck(deck);
    printf("Goodbye!\n");
    return 0;
}
