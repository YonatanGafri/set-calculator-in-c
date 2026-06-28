#ifndef SET_H
#define SET_H


typedef unsigned char set[16];


	/*Declaration of functions that are implemented in set.c*/
void read_set(set *SETA, int size, int* arr);
void print_set(set *SETA);
void union_set(set *SETA, set *SETB, set *SETC);
void intersect_set(set *SETA, set *SETB, set *SETC);
void sub_set (set *SETA, set *SETB, set *SETC);
void symdiff_set(set *SETA, set *SETB, set *SETC);
void stop(int i);
	
	/*Declaration the function that is implemented in printError.c*/
void printError(int i);
enum {
	UNDEFINED_SET_NAME, 
	UNDEFINED_COMMAND_NAME,
	OUT_OF_RANGE,
	TERMINATED_INCORRECTLY,
	NOT_INTEGER,
	MISSING_PARAMETER,
	EXTRA_TEXT_AFTER_COMMAND, 
	MULTIPLE_COMMAS,
	MISSING_COMMA,
	ILLEGAL_CHARACTER,
	UKNOWN_ERROE};

/*Declaration the function that is implemented in commandParsing.c*/
void commandParsing(char *input, set *pointersSetsArray[]);

/*Declaration the function that is implemented in callFunction.c*/
void callFunction(int i, set *A, set *B, set *C);

/*Declaration the function that is implemented in setNameTest.c*/
void setNameTest(char* input, int func, set *pointersSetsArray[]);

void getNumbers (char *input, set *A);
#endif /* SET_H */
