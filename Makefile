CC := gcc
flags := -Wall -g

flashcards: main.o
	$(CC) main.o $(flags) -o flashcards

main.o: main.c
	$(CC) -c main.c $(flags)

clean:
	rm -f *.o flashcards flashcards.exe
