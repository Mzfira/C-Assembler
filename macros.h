/*
 * Macro handling header - defines macro structure and function declarations
 */

#ifndef MACROS_H
#define MACROS_H

#include <stdio.h>
#include "permanents.h"

typedef struct Macro {
    char name[MAX_LABEL_LENGTH];
    char *macroContent;
    struct Macro *next;
} Macro;

/**
 * Finds a macro by name in the macro list
 * @param name the name of the macro to search for
 * @return pointer to the macro if found, NULL otherwise
 */
Macro* findMacro(const char *name);

/**
 * Inserts a new macro at the end of the macro list
 * @param name the name of the macro to insert
 * @param lines the content of the macro
 * @param inputFileName the name of the file being processed for error reporting
 */
void insertMacro(const char *name, const char *lines, char *inputFileName);

/**
 * Reads macro content from file until "mcroend" is found
 * @param inputFile file pointer to read from
 * @param lineNum pointer to current line number for tracking
 * @param inputFileName the name of the file being processed for error reporting
 * @return dynamically allocated string containing macro content, NULL on error
 */
char *readMacroContent(FILE *inputFile, int *lineNum, char *inputFileName);

/**
 * Frees all memory allocated for the macro list
 * Iterates through the macro linked list and frees each node and its content
 */
void freeMacros(void);

#endif
