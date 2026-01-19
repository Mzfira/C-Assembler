/*
 * Error handling module - manages error messages and error reporting
 * Provides centralized error message storage and printing functions
 */

#include <stdlib.h>
#include <stdio.h>
#include "errors.h"

const ErrorMessage errorMessages[] = {
    {0,  "[SYNTAX] No macro name found."},
    {1,  "[SYNTAX] No label name found."},
    {2,  "[SYNTAX] Macro name must start with a letter."},
    {3,  "[SYNTAX] Label name must start with a letter."},
    {4,  "[SYNTAX] Macro name contains invalid character."},
    {5,  "[SYNTAX] Label name contains invalid character."},
    {6,  "[SYNTAX] Macro name is a reserved function name."},
    {7,  "[SYNTAX] Label name is a reserved function name."},
    {8,  "[SYNTAX] Macro name is a reserved guidance name."},
    {9,  "[SYNTAX] Label name is a reserved guidance name."},
    {10, "[SYNTAX] Macro name is a reserved register name."},
    {11, "[SYNTAX] Label name is a reserved register name."},
    {12, "[SYNTAX] A macro with this name already exists."},
    {13, "[SYNTAX] Extra text after directive."},
    {14, "[SYNTAX] Macro end call syntax is invalid."},
    {15, "[SYNTAX] Line exceeds 80 characters."},
    {16, "[SYSTEM] Allocation Error, system exit."},
    {17, "[SYNTAX] Macro name must be less then 30 characters."},
    {18, "[SYNTAX] Label name must be less then 30 characters."},
    {19, "[SYNTAX] Invalid instruction or directive."},
    {20, "[SYNTAX] Invalid symbol name."},
    {21, "[SYNTAX] Label without instruction or directive."},
    {22, "[SYNTAX] Label name conflicts with reserved word."},
    {23, "[SYNTAX] Invalid operand count."},
    {24, "[SYNTAX] Invalid addressing method."},
    {25, "[SYNTAX] Missing operand or data after directive."},
    {26, "[SYNTAX] Invalid integer format or value out of range."},
    {27, "[SYNTAX] Invalid string format or missing quotes."},
    {28, "[SYSTEM] Error opening File. Skipping."},
    {29, "[SYSTEM] Out of memory."},
    {30, "[SYSTEM] File skipped due to errors."},
    {31, "[SYSTEM] Allocation Error, system exit."},
    {32, "[SYNTAX] Invalid matrix format or dimensions."},
    {33, "[SYNTAX] Invalid register in matrix addressing."},
    {34, "[SYNTAX] Invalid register name."},
    {35, "[SYNTAX] First pass processing error."},
    {36, "[SYNTAX] Symbol not found for .entry directive."},
    {37, "[SYNTAX] Matrix out of bounds - too many values provided."},
    {38, "[SYSTEM] Memory limit exceeded - program uses more than 256 words."},
    {39, "[SYSTEM] Invalid file type - assembler only accepts .as files."}
};

/* Prints error message with file name and line number if applicable */
void printError(int errorNum, int lineNum, const char *fileName) {
    if (errorNum >= 0 && errorNum < (sizeof(errorMessages) / sizeof(ErrorMessage))) {
        if (lineNum > 0) {
            printf("\n%s On file: %s , Line: %d ", errorMessages[errorNum].errorMsg, fileName, lineNum);
        } else {
            printf("\n%s On file: %s", errorMessages[errorNum].errorMsg, fileName);
        }
    } else {
        printf("\nUnknown error code: %d On file: %s", errorNum, fileName);
    }
}

/* Prints allocation error and terminates program */
void printAllocError(const char *fileName) {
    printError(31, 0, fileName);
    exit(EXIT_FAILURE);
}
