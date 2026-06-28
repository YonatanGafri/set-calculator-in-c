/*This function gets the input from the main, and check the command by comparing it to the current function we have in our calculator */
/*We have a string array that contains all the valid functions names and compare to it by a loop. and keep the index for opertate it by the call function later in the next program, and send also the input with the current index after we got the valid command to check the names of the sets*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "set.h"

#define SUM_FUNCTIONS 7
#define EQUAL  0
#define STOP 6
#define MaxLengthFuncName 20
void commandParsing (char *input, set *pointersSetsArray[]){
	
	
	
	int i = 0, func;
	int copyIndex = 0;
	char copy[MaxLengthFuncName]; /* max length of name function */ 
	char *commands[SUM_FUNCTIONS] = {"read_set", "print_set", "union_set", "intersect_set", "sub_set", "symdiff_set", "stop"};
	
		 /* Skip leading whitespace */
	while (isspace((unsigned char)input[i])){
		i++;
	}
		
	if(input[i] == '\n' || input[i] == '\0' || input[i] == EOF){
		printError(UNDEFINED_COMMAND_NAME);
		return;
	}	

		/* Check for illegal character before command */
	if(!isalpha((unsigned char)input[i])){
		printError(ILLEGAL_CHARACTER); 
		return;
	}
		/* Copy the characters until arrives whitespace*/
	while (!isspace((unsigned char)input[i]) && input[i] != '\0' && input[i] != ',' && copyIndex < MaxLengthFuncName ){
		copy[copyIndex++] = input[i++];
	}
	
	copy[copyIndex] = '\0';  /* Null-terminate the string */
	
		/* Skip whitespace after command */
	while (isspace((unsigned char)input[i])){
		i++;
	}
	
	/* Check if command matches any valid command */
    	for (func = 0; func < SUM_FUNCTIONS; func++) {
		if (strcmp(copy, commands[func]) == EQUAL){
			
			if(func == STOP){
				if(input[i] != '\0'){/* Check for illegal character after command */
					printError(EXTRA_TEXT_AFTER_COMMAND); 
					return;
				} else {
					stop(1);			
					return;
				}
			}
			else if (input[i] == '\0'){
				printError(MISSING_PARAMETER);
				return;
			} else {
				setNameTest((input+i), func, pointersSetsArray); /* Pass the remaining input and command index */
				return;
			}
		}
	}	
	printError(UNDEFINED_COMMAND_NAME); 
}
