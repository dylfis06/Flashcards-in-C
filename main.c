/*
Name: Dylan Fish
Course: COS 135
Description: A terminal flashcard program. Right now this file has the
flashcard struct, the menu, and the functions for adding cards.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CARDS 50

// one flashcard, holds pointers to its question and answer
typedef struct {
    char *question;
    char *answer;
} Flashcard;

// Removes spaces and the newline from the front and back of a string.
// Takes the string to trim (it gets changed).
// Returns a pointer to the first non-space character of the string.
char *trim(char *str){
    int strSize = strlen(str);
    if (strSize == 0){
        return str;
    }

    char *endPtr = str + strSize - 1;

    // move the end backwards until it hits a real character
    while(endPtr > str && isspace(*endPtr)){
        endPtr--;
    }
    if (isspace(*endPtr)){ // the whole string was spaces
        *endPtr = '\0';
    } else {
        *(endPtr+1) = '\0'; // say the string ends here
    }

    // move the start forward to the first real character
    while(isspace(*str)){
        str++;
    }
    return str;
}

// Makes a copy of a string in new memory.
// Takes the string to copy.
// Returns a pointer to the copy (needs to be freed), or NULL if malloc fails.
char *copyString(char *text){
    char *copy = malloc(sizeof(char) * (strlen(text) + 1));
    if (copy == NULL){
        return NULL;
    }
    strcpy(copy, text);
    return copy;
}

// Asks the user for a question and answer and adds a new card to the array.
// Takes the array of cards and a pointer to how many cards are in it.
// Returns nothing, but the count goes up by one if the card was added.
void addCard(Flashcard cards[], int *count){
    char question[256];
    char answer[256];

    if (*count >= MAX_CARDS){
        printf("You can't have more than %d cards.\n", MAX_CARDS);
        return;
    }

    printf("Question: ");
    if (fgets(question, sizeof(question), stdin) == NULL){
        return;
    }
    printf("Answer: ");
    if (fgets(answer, sizeof(answer), stdin) == NULL){
        return;
    }

    char *q = trim(question);
    char *a = trim(answer);
    if (strlen(q) == 0 || strlen(a) == 0){
        printf("The question and answer can't be empty.\n");
        return;
    }

    cards[*count].question = copyString(q);
    cards[*count].answer = copyString(a);
    if (cards[*count].question == NULL || cards[*count].answer == NULL){
        printf("Could not get memory for the card.\n");
        free(cards[*count].question);
        free(cards[*count].answer);
        return;
    }

    (*count)++;
    printf("Card added! You have %d card(s).\n", *count);
}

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
    Flashcard cards[MAX_CARDS];
    int count = 0;
    int choice = 0;
    char buffer[100];

    while(choice != 8){
        printMenu();

        if (fgets(buffer, sizeof(buffer), stdin) == NULL){
            choice = 8; // no more input, just quit
        } else {
            choice = atoi(trim(buffer));
        }

        if (choice == 1){
            addCard(cards, &count);
        } else if (choice >= 2 && choice <= 7){
            printf("Coming soon!\n");
        } else if (choice != 8){
            printf("Please pick a number from 1 to 8.\n");
        }
    }

    // free every question and answer we malloc'ed
    for(int i = 0; i < count; i++){
        free(cards[i].question);
        free(cards[i].answer);
    }

    printf("Goodbye!\n");
    return 0;
}
