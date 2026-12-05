// Functions for loading cards from a file and saving cards to a file.

#include <stdio.h>
#include <string.h>
#include "fileIO.h"
#include "flashcard.h"
#include "stringTools.h"

// Reads cards from a file and adds them to the deck.
// The file has a "Question:" line and then an "Answer:" line for each card.
// If the file doesn't exist yet, the deck just starts empty.
// Takes the deck and the name of the file. Returns nothing.
void loadDeck(Deck *deck, char *filename){
    FILE *fp = fopen(filename, "r");
    if (fp == NULL){
        printf("No file called %s yet, starting with no cards.\n", filename);
        return;
    }

    char line[300];
    char question[300];
    int haveQuestion = 0; // 1 once we read a question and are waiting for its answer

    while(fgets(line, sizeof(line), fp) != NULL){
        char *text = trim(line);

        if (strncmp(text, "Question:", 9) == 0){
            strcpy(question, trim(text + 9));
            haveQuestion = 1;
        } else if (strncmp(text, "Answer:", 7) == 0 && haveQuestion == 1){
            char *answer = trim(text + 7);
            if (strlen(question) > 0 && strlen(answer) > 0){
                if (addCardToDeck(deck, question, answer) == 0){
                    break; // out of memory, stop reading
                }
            }
            haveQuestion = 0;
        }
        // any other line (like a blank one) gets skipped
    }

    fclose(fp);
    printf("Loaded %d card(s) from %s.\n", deck->count, filename);
}

// Writes every card in the deck to a file.
// Takes the deck and the name of the file.
// Returns 1 if it saved, 0 if the file couldn't be opened.
int saveDeck(Deck *deck, char *filename){
    FILE *fp = fopen(filename, "w");
    if (fp == NULL){
        perror("Could not save cards");
        return 0;
    }

    Flashcard *card = deck->cards;
    Flashcard *end = deck->cards + deck->count;
    while(card < end){
        fprintf(fp, "Question: %s\n", card->question);
        fprintf(fp, "Answer: %s\n\n", card->answer);
        card++;
    }

    fclose(fp);
    return 1;
}
