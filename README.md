# MMN22 - Sets Calculator

This project is a sets calculator implemented in C, developed as part of MMN22 in the course 20465 (Programming in C) at the Open University of Israel during Semester B 2024. I received a final grade of 100 for this assignment.

## Gemini Agent Code Review
*The following notes are points for improvement generated after the Gemini AI agent reviewed this project.*

The project demonstrates an excellent understanding of bitwise operations, dynamic memory management in C, modular file division, and string parsing with error handling. However, here are some suggestions to make the code even better and more professional:

1. **Inefficiency in `realloc` (`myset.c` and `getNumbers.c`)**
   The code reads input character by character using `getchar` and calls `realloc` for *each character*. Calls to `realloc` are relatively expensive operations for the operating system.
   *Better approach:* Allocate an initial array of a certain size (e.g., 32 characters), and every time the limit is reached, double its size. This significantly reduces the number of `realloc` calls.

2. **Magic Numbers and Enums**
   In `setNameTest.c`, a nice `enum` is defined: `enum {READ, PRINT, UNION, INTERSECT, SUB, SYM_DIFF, STOP};`. However, in `callFunction.c`, hardcoded numbers are used (`case 0`, `case 2`, `case 3`, etc.).
   *Better approach:* Move this `enum` to the header file (`set.h`) and use the meaningful names (e.g., `case UNION:`) in all files instead of raw numbers.

3. **Const Correctness**
   Functions that shouldn't modify the sets they receive should accept a constant pointer.
   For example: `void print_set(const set *SETA)` or `void union_set(const set *SETA, const set *SETB, set *SETC)`. This demonstrates safe coding practices and prevents accidental modifications.

4. **Missing Newline**
   In `getNumbers.c` at line 144, the print statement `printf("unknown error2");` is missing a newline (`\n`) at the end.
