/*
 * Utility functions module - provides common helper functions
 * File operations, name validation, and string manipulation utilities
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utilityFunctions.h"
#include "permanents.h"
#include "errors.h"
#include "instructions.h"
#include "symbols.h"
#include "macros.h"

/* Creates new filename with specified extension */
char *extensionAdder(char *fileName, const char *extension, FILE *file) {
    char *newFileName, *cut;
    size_t len = strlen(fileName);
    size_t extensionLength = strlen(extension);

    newFileName = malloc(len + extensionLength + 1);
    if (!newFileName) {
        if (file) fclose(file);
        printAllocError(fileName);
        return NULL;
    }

    strcpy(newFileName, fileName);
    cut = strrchr(newFileName, '.');
    if (cut != NULL) {
        *cut = '\0';
    }
    strcat(newFileName, extension);

    return newFileName;
}

/* Validates macro or label name according to syntax rules */
int isValidName(const char *name, int isLabel, int lineNum, const char *inputFileName) {
    int i, len;

    if (!name) {
        printError(0 + isLabel, lineNum, inputFileName);
        return 1;
    }

    len = strlen(name);
    if (!isalpha(name[0])) {
        printError(2 + isLabel, lineNum, inputFileName);
        return 1;
    }

    if (len >= MAX_LABEL_LENGTH) {
        printError(17 + isLabel, lineNum, inputFileName);
        return 1;
    }

    if (isLabel) {
        for (i = 1; i < len; i++) {
            if (!isalnum(name[i])) {
                printError(5, lineNum, inputFileName);
                return 1;
            }
        }
    } else {
        for (i = 1; i < len; i++) {
            if (!isalnum(name[i]) && name[i] != '_') {
                printError(4, lineNum, inputFileName);
                return 1;
            }
        }
    }

    if (findMacro(name) != NULL) {
        printError(12, lineNum, inputFileName);
        return 1;
    }

    return isReservedFunctionName(name, isLabel, lineNum, inputFileName) ||
           isReservedGuidanceName(name, isLabel, lineNum, inputFileName) ||
           isReservedRegisterName(name, isLabel, lineNum, inputFileName);
}

/* Checks if name is a reserved function name */
int isReservedFunctionName(const char *name, int isLabel, int lineNum, const char *inputFileName) {
    if (getFunctionIndex(name) != -1) {
        printError(6 + isLabel, lineNum, inputFileName);
        return 1;
    }
    return 0;
}

/* Checks if name is a reserved guidance name */
int isReservedGuidanceName(const char *name, int isLabel, int lineNum, const char *inputFileName) {
    if (getGuidanceIndex(name) != -1) {
        printError(8 + isLabel, lineNum, inputFileName);
        return 1;
    }
    return 0;
}

/* Checks if name is a reserved register name */
int isReservedRegisterName(const char *name, int isLabel, int lineNum, const char *inputFileName) {
    if (getRegisterIndex(name) != -1) {
        printError(10 + isLabel, lineNum, inputFileName);
        return 1;
    }
    return 0;
}

/* Converts value to base-4 representation using a,b,c,d characters */
char *convertToBase4(unsigned int value, int digits, const char *inputFileName) {
    char *base4String = malloc(digits + 1);
    char base4Chars[] = "abcd";
    int i;

    if (!base4String) {
        printAllocError(inputFileName);
        return NULL;
    }

    /* Initialize all digits to 'a' (representing 0) */
    for (i = 0; i < digits; i++) {
        base4String[i] = 'a';
    }
    base4String[digits] = '\0';

    /* Convert value to base-4 from right to left */
    for (i = digits - 1; i >= 0 && value > 0; i--) {
        base4String[i] = base4Chars[value % 4];
        value /= 4;
    }

    return base4String;
}

/* Remove leading 'a's from base-4 string but keep at least one character */
char *removeLeadingAs(char *base4String) {
    char *start = base4String;

    /* Skip leading 'a's but keep at least one character */
    while (*start == 'a' && *(start + 1) != '\0') {
        start++;
    }

    /* If we need to move the string, do it in place */
    if (start != base4String) {
        char *dest = base4String;
        while (*start) {
            *dest++ = *start++;
        }
        *dest = '\0';
    }

    return base4String;
}

/* Performs complete cleanup of all dynamically allocated resources */
void cleanupAllResources(void) {
    freeSymbols();
    freeMacros();
    clearInstructionArrays();
}
