# Flashcards in C

COS 135 Final Project, Dylan Fish

**NOTE** I know the last commit before this says "next commit to check memory leaks" but I'm the goat and there were 0 memory leaks. Nothing to change. Also shout out to the github education pack for teaching me how to write awesome READMEs, check out that table of files tho...

## What the program does

This is a flashcard program that runs in the terminal. You can make flashcards with a question and an answer, then review them to study. You can also list, edit, delete, and sort your cards, and save them to a file so they're still there next time.

Each flashcard is a struct with a pointer to its question and a pointer to its answer. The cards are kept in an array made with malloc, and the array doubles in size with realloc when it fills up.

## How to run it

The program takes one command line argument: the name of the file your cards are saved in.

```
./flashcards cards.txt
```

- `cards.txt` comes with some sample cards about C.
- If the file doesn't exist yet, the program starts with no cards and makes the file the first time you save.
- If you don't give a file name, the program tells you how to run it and stops.

## The menu

1. **Add a card:** type a question and an answer.
2. **List cards:** shows every card with its number.
3. **Review cards:** shows each question and you type your answer. If it matches (capital letters don't matter) it counts as right. If it doesn't match, the program shows the real answer and asks if you got it right anyway (y/n), in case you said it a little differently. You get a score at the end.
4. **Edit a card:** pick a card by its number and type a new question and/or answer. Leave one blank to keep it the same.
5. **Delete a card:** pick a card by its number to remove it.
6. **Sort cards A-Z:** sorts the cards by their questions.
7. **Save cards:** saves all the cards to the file you gave when starting the program.
8. **Quit:** ends the program. **It does not save for you**, so use option 7 first.

## Card file format

Each card is a `Question:` line and then an `Answer:` line. Blank lines are skipped.

Ex:
Question: What function is used to reserve memory in C?
Answer: malloc

## Files

| File | What's in it |
|---|---|
| `main.c` | main and the menu |
| `flashcard.c` / `flashcard.h` | the Flashcard and Deck structs, and the functions for adding, listing, reviewing, editing, deleting, sorting, and freeing cards |
| `stringTools.c` / `stringTools.h` | string helpers: trim, copy, read input, and compare without caring about capital letters |
| `fileIO.c` / `fileIO.h` | loading cards from a file and saving them to a file |
| `Makefile` | builds the program |
| `cards.txt` | sample cards |

## Something not explicitly taught in class

1. **qsort:** the "Sort cards A-Z" option uses `qsort` from stdlib.h. qsort can sort any kind of array, but you have to give it a compare function. My `compareCards` function gets two `void` pointers, treats them as Flashcard pointers, and returns a negative number, 0, or a positive number to say which card goes first.
2. **Checking answers without caring about capital letters:** `strcmp` says "paris" and "Paris" are different, so I wrote `sameIgnoreCase`. It moves a pointer through each string one letter at a time and compares the letters after changing them to lowercase with `tolower`. The sort uses the same idea, so "apple" and "Apple" sort together instead of all the capital letters coming first.

## Problems I ran into (by commit)

**1. Menu and adding cards**
- At first the cards were in a normal array, so there was a limit of 50 cards.
- My trim function broke on an empty line or a line of only spaces, because the end pointer went back past the start of the string. I fixed it by checking for those cases.
- If the input ended early, the menu could loop forever, so the program now quits when there's no more input.
- Typing letters at the menu turns into 0 with atoi, so I added an "invalid choice" message.
- Typing a really long line (more than the buffer holds) made the extra text show up in the next prompt. I didn't fix this until commit 3.

**2. Making the array grow and splitting into files**
- I switched to an array made with malloc that starts with room for 2 cards and doubles with realloc when it's full.
- realloc can fail and return NULL. If I saved that right into my cards pointer I'd lose all my cards, so I use a temp pointer first.
- There's a lot more to free now: every question and answer, then the array, then the deck. The strings have to be freed before the array that holds them.
- If copying the question worked but copying the answer didn't, I had to free the question so it wouldn't leak.
- Splitting the code into files meant writing header files and updating the Makefile so everything gets compiled and linked together.

**3. Review mode**
- strcmp cares about capital letters, so I wrote my own compare (see above). The strings also have to end at the same spot, or "Par" would count as "Paris".
- I fixed the long-input problem by making a getInput function. If a line is too long, it throws away the rest so it doesn't spill into the next question.
- If the input ends in the middle of a review, the review stops and still shows the score so far.

**4. Editing and deleting**
- Deleting a card leaves a hole in the array. I slide every card after it back one spot with a pointer loop (`*card = *(card + 1)`).
- The deleted card's question and answer have to be freed before the other cards slide over them, or that memory is lost.
- The loop has to stop one before the last card, or it would read past the end of the array.
- When editing, I make the new copy first and only free the old one after. That way, if malloc fails, the card still has its old text.
- The user counts cards starting at 1 but the array starts at 0, so I subtract 1.
- Typing letters for a card number says "There is no card 0." It doesn't crash, it's just a weird message.

**5. Saving and loading**
- addCard asked the user for input, but loading from a file needs to add cards without asking. I split it into addCardToDeck (just stores the card) and addCard (asks the user, then calls addCardToDeck).
- The first time you run it, the file might not exist yet, so the program starts empty instead of quitting.
- Files made on Windows have `\r\n` at the end of lines. trim already removes the `\r`, so it doesn't end up in the answers.
- The file could be messy, so blank lines get skipped, an Answer with no Question before it is ignored, and a Question with no Answer gets replaced by the next one.
- Saving opens the file with "w", which wipes it and writes every card again. That's how edits and deletes get saved too.

**6. Sorting and finishing up**
- qsort sends the compare function `void` pointers, so I had to treat them as Flashcard pointers to get to the questions.
- A plain strcmp sort would put every question starting with a capital letter before the lowercase ones, so the compare ignores capital letters.
- I checked that every malloc has a matching free, including when the input ends in the middle of adding or editing a card.

## Things it doesn't do

- Quitting doesn't save automatically.
- A question or answer longer than 255 characters gets cut off.
- The array never shrinks after deleting cards. The extra space just gets used again when you add more.
