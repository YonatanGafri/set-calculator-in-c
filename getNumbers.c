/*This function get the input after we have confirmed the validity of the command read_set and the set name, for check the numbers wether they are written properly, with only one comma seperates them and -1 at the end. we do it by creating a token until we got to either whitespace or comma or '\0', and then convert to integer and check if is at the range, and other validities. As well, we keep variable called comma to check if we have more than one comma between two numbers. when we encouner comma then comma++, and when we have some char that is not comma, comma=0. As well we check missing comma*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "set.h"

#define MAX_RANGE 127
#define MIN_RANGE 0
#define DEFAULT -2
#define TERMINATOR -1
#define EXISTS 1

void getNumbers(char *input, set *SETA) {
    int i = 0, j, num = DEFAULT;
    char *token = NULL;
    size_t tokenLen = 0;
    int *arr = NULL;
    size_t arrLen = 0;
    int *tempArr = NULL;
    int comma = 0;
   	
      while (1) {
		
		if(input[i] == ','){
			comma++; 
		}else if (!isspace((unsigned char)input[i])){
			comma = 0;
		}

		if(comma == 2){
			printError(MULTIPLE_COMMAS);
			free(token);
			free(arr);
			return;
		}

		if (isspace((unsigned char)input[i])){/*Check if missing comma */
			j = i;/*in order to keep the original index, we copy its value to j*/
			while (isspace((unsigned char)input[j])) {
                		j++;
            		}
				
			if( (input[i] != '\0') && (input[j] != ',') && comma == 0){
				printError(MISSING_COMMA);	/*Arrives to char with no any comma before*/			
				free(token);
				free(arr);
				return;
			}
		}

			
		if (isspace((unsigned char)input[i]) || input[i] == ','  || input[i] == '\0'){
			if (token != NULL && tokenLen > 0) { /* Null-terminate the string */
                		token = (char *)realloc(token, tokenLen + 1);
                		if (!token) {
                   			printf("Allocation failed\n");
                    			free(arr);
                    			exit(1);
                		}
                		token[tokenLen] = '\0';
            		
            			/* Convert token to integer and check validity, then insert it into the array */
               	 		num = atoi(token);

			        if (num < TERMINATOR || num > MAX_RANGE) {
		                   	printError(OUT_OF_RANGE);
                		        free(arr);
					free(token);
                			return;
                		}
				 /* Check if token contains '.' or other invalid characters */
                		for (j = 0; j < tokenLen; j++) {
                    			if (!isdigit((unsigned char)token[j]) && token[j] != '-') {
                        			if (num == TERMINATOR) {
                            				printError(TERMINATED_INCORRECTLY);
                            				free(arr);
							free(token);
                            				return;
                        			} else {
                            				printError(NOT_INTEGER);
                            				free(arr);
							free(token);
                            				return;
                        			}
                    			}
                		}
				/* Check if token contains '-' not in the first char */
                		for (j = 1; j < tokenLen; j++) {
                    			if (token[j] == '-') {
                        		printError(NOT_INTEGER);
                        		free(arr);
					free(token);
                        		return;
                    			}
                		}
				if (num != TERMINATOR && num <= MAX_RANGE && num >= MIN_RANGE) { /* Set the number into the array */
					if( input[i] == '\0'){
						printError(TERMINATED_INCORRECTLY);
						free(arr);
						free(token);
						return;
					}
                    			tempArr = (int *)realloc(arr, (arrLen + 1) * sizeof(int));
                    			if (!tempArr) {
                        			printf("Allocation failed");
                        			free(arr);
						free(token);
                        			exit(1);
                    			}
                    			arr = tempArr;
                    			arr[arrLen++] = num;
					free(token);
					token = NULL;
					tokenLen = 0;
					i++;
					continue;/*continue to the next char for creating a new token*/ 
                		}
			}

		}else if(input[i] != '\0' && input[i] != ',' && !isspace((unsigned char)input[i])){
                	token = (char *)realloc(token, tokenLen + 1);
                	if (!token) {
                    		printf("Allocation failed\n");
                    		free(arr);
                    	exit(1);
                	}
                	token[tokenLen++] = input[i];
			i++;
			continue;
		}
            	
		
                if(num == TERMINATOR){
			read_set(SETA, arrLen, arr);/*send the current set, with the numbers array ant its length*/
			free(arr);
			return;
	        }
		if(input[i] == '\0'){ 
			if(num != TERMINATOR){
			printError(TERMINATED_INCORRECTLY);
			return;
			}	
			printf("unknown error2");		
		}
	i++;/*the current char is either whitespace or comma, so increasing i for the next char*/
	}
	
	return;
}

