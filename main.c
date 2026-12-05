/*
Name: Dylan Fish
Course: COS 135
Description: A terminal flashcard program. This file has the menu and
main, which runs the program.
*/

#include <stdio.h>
#include <stdlib.h>
#include "flashcard.h"
#include "stringTools.h"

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

int main(){
    int choice = 0;
    char buffer[100];

    Deck *deck = createDeck();
    if (deck == NULL){
        printf("Could not make the deck.\n");
        return 1;
    }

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
        } else if (choice == 6 || choice == 7){
            printf("Coming soon!\n");
        } else if (choice != 8){
            printf("Please pick a number from 1 to 8.\n");
        }
    }

    freeDeck(deck);
    printf("Goodbye!\n");
    return 0;
}
