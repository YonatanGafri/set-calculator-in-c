/*This function gets number i that indicates the needed function to be called, with the pointers to the requested sets */
#include <stdio.h>
#include "set.h"

void callFunction(int i, set *A, set *B, set *C) {
    switch (i) {
        case 0:
            return;
        case 1:
            return;
        case 2:
             union_set(A, B, C);
            return;
        case 3:
	    intersect_set(A, B, C);
            return;
        case 4:
	   sub_set(A, B, C);
	    return;
	case 5:
	  symdiff_set(A, B, C);
	    return;
	case 6:
	    stop(0);
	    return;
    }
}


