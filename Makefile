CC := gcc
flags := -Wall -g

flashcards: main.o flashcard.o stringTools.o
	$(CC) main.o flashcard.o stringTools.o $(flags) -o flashcards

main.o: main.c flashcard.h stringTools.h
	$(CC) -c main.c $(flags)

flashcard.o: flashcard.c flashcard.h stringTools.h
	$(CC) -c flashcard.c $(flags)

stringTools.o: stringTools.c stringTools.h
	$(CC) -c stringTools.c $(flags)

clean:
	rm -f *.o flashcards flashcards.exe
