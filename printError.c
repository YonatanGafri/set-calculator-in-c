/*This function gets a integer that indicates to the requested error message*/
#include <stdio.h>
#include "set.h"  

void printError(int i) {
    switch (i) {
        case 0:
            printf("Undefined set name \n");
            break;
        case 1:
            printf("Undefined command name\n");
            break;
        case 2:
            printf("Invalid set member – value out of range\n");
            break;
        case 3:
            printf("List of set members is not terminated correctly\n");
            break;
        case 4:
            printf("Invalid set member – not an integer\n");
            break;
        case 5:
            printf("Missing parameter\n");
            break;
        case 6:
            printf("Extraneous text after end of command\n");
            break;
        case 7:
            printf("Multiple consecutive commas\n");
            break;
        case 8:
            printf("Missing comma\n");
            break;
        case 9:
            printf("Illegal comma or character\n");
            break;
        default:
            printf("Unknown error\n");
            break;
    }
}

