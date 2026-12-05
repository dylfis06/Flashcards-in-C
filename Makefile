# Builds the flashcard program from all the .c files.
# "make" builds it, "make clean" removes the .o files and the program.

CC := gcc
flags := -Wall -g

flashcards: main.o flashcard.o stringTools.o fileIO.o
	$(CC) main.o flashcard.o stringTools.o fileIO.o $(flags) -o flashcards

main.o: main.c flashcard.h stringTools.h fileIO.h
	$(CC) -c main.c $(flags)

fileIO.o: fileIO.c fileIO.h flashcard.h stringTools.h
	$(CC) -c fileIO.c $(flags)

flashcard.o: flashcard.c flashcard.h stringTools.h
	$(CC) -c flashcard.c $(flags)

stringTools.o: stringTools.c stringTools.h
	$(CC) -c stringTools.c $(flags)

clean:
	rm -f *.o flashcards flashcards.exe
