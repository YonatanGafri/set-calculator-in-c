/*In this function we got input from the user by a dynamic allocation untill we encounter '\n' or EOF. Then, send it to the commandParsing to check validity. if after all the program has no command, so it sends an error message due to abcense of command*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h> 
#include "set.h"
#define SUM_SETS 6
#define END 1

int main(){
	
	/*Initialize the sets to be empty*/
    	set SETA = {0};
    	set SETB = {0};
    	set SETC = {0};
    	set SETD = {0};
    	set SETE = {0};
    	set SETF = {0};
	
	set *pointersSetsArray[SUM_SETS];
	char *inputStore = NULL; /*Initialzied to NULL, to allow use realloc without using either calloc or malloc beforehead*/
	char *temp = NULL;
    	int c;
	size_t inputLen = 0;		
	int end = END;
	/* Assign addresses to the array elements */
	pointersSetsArray[0] = &SETA;
	pointersSetsArray[1] = &SETB;
        pointersSetsArray[2] = &SETC;
        pointersSetsArray[3] = &SETD;
        pointersSetsArray[4] = &SETE;
        pointersSetsArray[5] = &SETF;
	
	
	
	
	
	
	printf("Welcome! Here is your sets calculator\n");
    	printf("You have 6 sets to work with:\nSETA, SETB, SETC, SETD, SETE, SETF\n");
    	printf("Here are your functions: read_set, print_set, union_set, sub_set, symdiff_set, intersect_set, stop\n");
    	printf("Pay attention to write it accurately.\n");
	
	while(end != EOF){
		temp = (char *) realloc (inputStore, inputLen + 1);
		if (!temp){
			printf("Allocation failed");
			free(inputStore); /*Free allocated memory before exit*/
			exit(1);
		}
		
		inputStore = temp;
		c = getchar();
		
		if (c  == '\n' || c == EOF) {
			if(c == EOF){
				inputStore[inputLen] = EOF;
				inputStore[++inputLen] = '\0';
				end = EOF;
			} else {
			inputStore[inputLen] = '\0';
			}
			printf("* * * This is your input as i got it * * * \n");
			printf("\t \"%s\" \n", inputStore);
			commandParsing(inputStore, pointersSetsArray);
			
			free(inputStore);  /*Free allocated memory*/
            		inputStore = NULL;  /* Reset pointer for next input*/
            		inputLen = 0;  /*Reset length for next input*/
			if(end == EOF)
				printf("Error: Program has stopped due to absence of command\n");
			if (c == EOF){
				exit(1);
			}
		}	
		else {
			inputStore[inputLen++] = (char)c;
		}
	} 
	return 0;
}
