# Target executable
myset: myset.o set.o commandParsing.o setNameTest.o printError.o callFunction.o getNumbers.o
	gcc -ansi -Wall -g -pedantic myset.o set.o commandParsing.o setNameTest.o printError.o callFunction.o getNumbers.o -o myset

# Compile object files
myset.o: myset.c set.h
	gcc -c -ansi -Wall -g -pedantic myset.c -o myset.o

commandParsing.o: commandParsing.c set.h
	gcc -c -ansi -Wall -g -pedantic commandParsing.c -o commandParsing.o

set.o: set.c set.h
	gcc -c -ansi -Wall -g -pedantic set.c -o set.o

setNameTest.o: setNameTest.c set.h
	gcc -c -ansi -Wall -g -pedantic setNameTest.c -o setNameTest.o

printError.o: printError.c set.h
	gcc -c -ansi -Wall -g -pedantic printError.c -o printError.o

callFunction.o: callFunction.c set.h
	gcc -c -ansi -Wall -g -pedantic callFunction.c -o callFunction.o

getNumbers.o: getNumbers.c set.h
	gcc -c -ansi -Wall -g -pedantic getNumbers.c -o getNumbers.o

# Clean target to remove all object files and the final executable
.PHONY: clean
clean:
	rm -f *.o myset

