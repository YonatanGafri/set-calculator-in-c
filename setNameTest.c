/*This function gets input from the user in the current char after we checked the command, and has also func that indicates the current func. and operate each function. Checks validity of set names by its by the array that contains strings with their names, and by the index we operate the pointers set array. if we in read_set it checks to getNumbers to check more.*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "set.h"

#define SET_NAME_LENGTH 4
#define SUM_SETS 6

void setNameTest(char* input, int func, set *pointersSetsArray[]) {
    int i = 0, isEqual = 0;
    int x, y, z; 
    int copyIndex = 0;
    char *set_names[SUM_SETS] = {"SETA", "SETB", "SETC", "SETD", "SETE", "SETF"};
    
    enum {READ, PRINT, UNION, INTERSECT, SUB, SYM_DIFF, STOP};
    
    char copyA[SET_NAME_LENGTH + 1], copyB[SET_NAME_LENGTH + 1], copyC[SET_NAME_LENGTH + 1];

  
        
    while (isspace((unsigned char)input[i])) {
        i++;
    }
  

    if (!isalpha((unsigned char)input[i])) {
		if(func == READ){
			printError(MISSING_PARAMETER);
			return;
		} else {
		        printError(ILLEGAL_CHARACTER); 
        		return;
		}
    }
    
    while (!isspace((unsigned char)input[i]) && input[i] != '\0' && input[i] != ',') {
        if (copyIndex >= SET_NAME_LENGTH) {
            printError(UNDEFINED_SET_NAME);
            return;
        }
        copyA[copyIndex++] = input[i++];
    }
    copyA[copyIndex] = '\0';
    copyIndex = 0;

    for (x = 0; x < SUM_SETS; x++) {
        if (strcmp(copyA, set_names[x]) == isEqual) {
            break;
        }
    }
    
    if (x == SUM_SETS) {
        printError(UNDEFINED_SET_NAME);
        return;
    }

    while (isspace((unsigned char)input[i])) {
        i++;
    }
    
    if ((unsigned char)input[i] == '\n' || input[i] == '\0' || input[i] == EOF) {
        if (func == PRINT) {
            print_set(pointersSetsArray[x]);
            return;
        } else if (func == READ) {
            printError(TERMINATED_INCORRECTLY); 
            return;
        } else {
            printError(MISSING_PARAMETER); 
            return;
        }
    } else {
        if (func == PRINT) { 
            printError(EXTRA_TEXT_AFTER_COMMAND);
            return;
        } else if (func == READ) {
            getNumbers(input + i, pointersSetsArray[x]);
            return;
        } else if (input[i] != ',') { 
            printError(MISSING_COMMA);
            return;
        }
    }
    
    while (isspace((unsigned char)input[++i]));

    if ((unsigned char)input[i] == ',') {
        printError(MULTIPLE_COMMAS);
        return;
    } else if ((unsigned char)input[i] == '\n' || input[i] == '\0' || input[i] == EOF) {
        printError(MISSING_PARAMETER); 
        return;
    } else if (!isalpha((unsigned char)input[i])) {
        printError(ILLEGAL_CHARACTER);
        return;
    }
    
    while (!isspace((unsigned char)input[i]) && input[i] != '\0' && input[i] != ',') {
        if (copyIndex >= SET_NAME_LENGTH) {
            printError(UNDEFINED_SET_NAME);
            return;
        }
        copyB[copyIndex++] = input[i++];
    }
    copyB[copyIndex] = '\0';
    copyIndex = 0;
    
    for (y = 0; y < SUM_SETS; y++) {
        if (strcmp(copyB, set_names[y]) == isEqual) {
            break;
        }
    }
    
    if (y == SUM_SETS) {
        printError(UNDEFINED_SET_NAME);
        return;
    }

    while (isspace((unsigned char)input[i])) {
        i++;
    }

    if ((unsigned char)input[i] == '\n' || input[i] == '\0' || input[i] == EOF) {
        printError(MISSING_PARAMETER); 
        return;
    } else if (input[i] != ',') {
        printError(MISSING_COMMA);
        return;
    }
    
    while (isspace((unsigned char)input[++i]));

    if ((unsigned char)input[i] == ',') {
        printError(MULTIPLE_COMMAS);
        return;
    } else if ((unsigned char)input[i] == '\n' || input[i] == '\0' || input[i] == EOF) {
        printError(MISSING_PARAMETER); 
        return;
    } else if (!isalpha((unsigned char)input[i])) {
        printError(ILLEGAL_CHARACTER);
        return;
    }
    
    while (!isspace((unsigned char)input[i]) && input[i] != '\0' && input[i] != ',') {
        if (copyIndex >= SET_NAME_LENGTH) {
            printError(UNDEFINED_SET_NAME);
            return;
        }
        copyC[copyIndex++] = input[i++];
    }
    copyC[copyIndex] = '\0';

    for (z = 0; z < SUM_SETS; z++) {
        if (strcmp(copyC, set_names[z]) == isEqual) {
            break;
        }
    }
    
    if (z == SUM_SETS) {
        printError(UNDEFINED_SET_NAME);
        return;
    }
    
    while (isspace((unsigned char)input[i])) {
        i++;
    }
    
    if ((unsigned char)input[i] == '\n' || input[i] == '\0' || input[i] == EOF) {
		
        callFunction(func, pointersSetsArray[x], pointersSetsArray[y], pointersSetsArray[z]);
        return;
    }
    printError(EXTRA_TEXT_AFTER_COMMAND);
}

