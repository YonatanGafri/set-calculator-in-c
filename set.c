/*This program contains the function that were declared in the header file set.h. These opertions functions for sets calculator. by using citwise operators we calculate the results. read_set get numbers into a set. print_set prints the values in the set and if empty print a message. and all the rest you identify them by their names*/ 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "set.h"
#define LAST_CHAR 15
#define MAX_PRINTS 15
#define numBits 8
#define IS_EMPTY 0
void read_set(set *SETA, int size, int* arr){
	int i = 0;
	int index, bit_position;
	unsigned int mask;
	
		/* Initialize all elements of SETA to zero*/
	for (i = 0; i <= LAST_CHAR; i++) {
    		(*SETA)[i] = 0;
	}	/*end of for*/
	 
    	for(i = 0; i < size; i++){
		index = arr[i] / numBits; /* Calculate the index in SETA->data*/
    		bit_position = arr[i] % numBits; /* Calculate the bit position within the char*/
		mask = 1 << bit_position; /* Calculate the mask */
    		(*SETA)[index] |= mask; /* Set the bit at the calculated position*/
        	
	}	/*end of while*/
	
	return;
}	/*end of read_set function*/

	
	


/*This function get set as a parameter and print it, at most 16 numbers in one line*/
void print_set(set *SETA){
	
	
	int i, j;
	unsigned int mask;
	int printBit;
	int printCounter = 0;
	int flag = IS_EMPTY;
	for (i = 0; i <= LAST_CHAR; i++){
		for (j = 0; j < numBits; j++){
			
			mask = 1 << j;
			
			if ((*SETA)[i] & mask){
				printBit = j + i * numBits;
				flag++;
				if (printCounter ==  MAX_PRINTS){
					printf("\n");
					printCounter = 0;
				}/*end of internal if*/					
				printf(" %d ", printBit);
				printCounter++;
			} 	/*end of if*/
		}	/*end of inner loop*/
		
	}	/*end of outer loop*/
	if(flag == IS_EMPTY){
		printf("The set is empty\n");
	} else{
		printf("\n");
	}
}	/*end of print_set function*/

/*Union two sets and the result is SETC*/
void union_set(set *SETA, set *SETB, set *SETC){
	int i, j;
	unsigned int mask =1;
	set TEMP_SET; /*Temporary set for anazlyzing*/
	
	/* Initialize all elements of SETC -set of result- to zero*/
	for (i = 0; i <= LAST_CHAR; i++) {
    		TEMP_SET[i] = 0;
	}	/*end of for*/

	for(i = 0; i <= LAST_CHAR; i++){
		for(j = 0; j < numBits; j++){
			mask = 1 << j;
			if (((*SETA)[i] & mask) || ((*SETB)[i] & mask)){
				TEMP_SET[i] |= mask;
			}	/*end of if*/
		}	/*end of inner loop*/
	}	/*end of outer loop*/
	
	/* Copy the temporary set to SETC */
    for (i = 0; i < LAST_CHAR; i++) 
        (*SETC)[i] = TEMP_SET[i];
}	/*end of union_set*/


/*Find the intersection of two sets. The result is SETC*/
void intersect_set(set *SETA, set *SETB, set *SETC){
	
	int i, j;
	unsigned int mask =1;
	set TEMP_SET;	/* Temporary set for analyzing */

	/* Initialize all elements of SETC -set of result- to zero*/
	for (i = 0; i <= LAST_CHAR; i++) {
    		TEMP_SET[i] = 0;
	}	/*end of for*/
	for(i = 0; i <= LAST_CHAR; i++){
		for(j = 0; j < numBits; j++){
			mask = 1 << j;
		
			if (((*SETA)[i] & mask) && ((*SETB)[i] & mask)){
				TEMP_SET[i] |= mask;
			}	/*end of if*/
			
		}	/*end of inner loop*/
	}	/*end of outer loop*/
	/* Copy the temporary set to SETC */
    	for (i = 0; i <= LAST_CHAR; i++) 
        	(*SETC)[i] = TEMP_SET[i];
}	/*end of intersect_set function*/

/*Subtract SETB's numbers from SETA, the result is SETC*/
void sub_set (set *SETA, set *SETB, set *SETC){
	
	int i, j;
	unsigned int mask;
	set TEMP_SET;	

	/* Initialize all elements of TEMP_SET to SETA's values */
	for (i = 0; i <= LAST_CHAR; i++) {
    		TEMP_SET[i] = (*SETA)[i];
	}	/*end of for*/

	for(i = 0; i <= LAST_CHAR; i++){ /*Run from the first char to the last one*/
		for(j = 0; j < numBits; j++){/*Run from the LSB to The MSB*/
			mask = 1 << j;			
			if ((*SETB)[i] & mask){
				TEMP_SET[i] &= (~mask);
			}	/*end of if*/
		}	/*end of inner loop*/
	}	/*end of outer loop*/
	/* Copy the temporary set to SETC */
    for (i = 0; i <= LAST_CHAR; i++) 
        (*SETC)[i] = TEMP_SET[i];
}/*end of sub_set function*/


	/*Find the symetric difference of two sets, the result is SETC*/
void symdiff_set(set *SETA, set *SETB, set *SETC){
	int i, j;
	unsigned int mask; 
	set TEMP_SET;
	
	/* Initialize all elements of TEMP_SET to zero */
	for (i = 0; i <= LAST_CHAR; i++) {
    		TEMP_SET[i] = 0;
	}	/*end of for*/
	
	
	for(i = 0; i <= LAST_CHAR; i++){
		for(j = 0; j < numBits; j++){
			mask = 1 << j;
			if (((*SETA)[i] & mask) && (!((*SETB)[i] & mask))){
				TEMP_SET[i] |= mask;
			}	/*end of if*/
			else if (((*SETB)[i] & mask) && (!((*SETA)[i] & mask))) {
                		TEMP_SET[i] |= mask;
           		}
			
		}	/*end of  first innerloop*/
		
	}	/*end of outer loop*/
	/* Copy the temporary set to SETC */
    	for (i = 0; i <= LAST_CHAR; i++) 
        	(*SETC)[i] = TEMP_SET[i];
}/*end of symdiff_set function*/
/*Stop the program. i indecates wether it exit dut to error i=1, else i=0*/
void stop(int i){
	printf("The program has stopped\n");
	exit(i);
}
