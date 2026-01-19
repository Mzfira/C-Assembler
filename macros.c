/*
 * Macro handling module - manages macro definitions, storage, and expansion
 * Provides functionality for creating, storing, finding, and freeing macros
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "macros.h"
#include "errors.h"


static Macro *macroList = NULL;

/* Creates a new macro with given name and content */
Macro *macroCreate(const char *name, const char *macroContent, char *inputFileName) {
    Macro *macro = malloc(sizeof(Macro));
    if (!macro) {
        freeMacros();
        printAllocError(inputFileName);
    }

    strncpy(macro->name, name, MAX_LABEL_LENGTH - 1);
    macro->name[MAX_LABEL_LENGTH - 1] = '\0';

    macro->macroContent = malloc(strlen(macroContent) + 1);
    if (!macro->macroContent) {
        free(macro);
        freeMacros();
        printAllocError(inputFileName);
        return NULL;
    }
    strcpy(macro->macroContent, macroContent);

    macro->next = NULL;
    return macro;
}

/* Inserts a new macro at the end of the macro list */
void insertMacro(const char *name, const char *lines, char *inputFileName) {
    Macro **list = &macroList;
    while (*list) {
        list = &(*list)->next;
    }
    *list = macroCreate(name, lines, inputFileName);
}

/* Finds a macro by name in the macro list */
Macro *findMacro(const char *name) {
    Macro *mcr;
    for (mcr = macroList; mcr != NULL; mcr = mcr->next) {
        if (strcmp(mcr->name, name) == 0) {
            return mcr;
        }
    }
    return NULL;
}

/* Reads macro content from file until "mcroend" is found */
char *readMacroContent(FILE *inputFile, int *lineNum, char *inputFileName) {
    int length, capacity, contentSize;
    char lineContent[MAX_WORD_LENGTH];
    char *macroContent;
    char lineCopy[MAX_WORD_LENGTH];
    char *firstWord, *secondWord;

    capacity = CHUNK_SIZE;

    /* Allocate initial buffer for macro content */
    macroContent = malloc(capacity);
    if (!macroContent) {
        freeMacros();
        printAllocError(inputFileName);
        return NULL;
    }

    length = 0;
    contentSize = 0;
    macroContent[0] = '\0'; /* Initialize as empty string */

    /* Read lines from the file until "mcroend" is encountered */
    while (fgets(lineContent, MAX_WORD_LENGTH, inputFile)) {
        strcpy(lineCopy, lineContent);
        (*lineNum)++;
        length = (int)strlen(lineCopy);

        /* Check line length limit */
        if (strchr(lineCopy, '\n') == NULL && !feof(inputFile)) {
            printError(15, *lineNum, inputFileName);
            continue;
        }

        /* Skip comment lines starting with semicolon */
        if (lineContent[0] == ';') {
            continue;
        }

        firstWord = strtok(lineCopy, " \t\r\n");
        secondWord = strtok(NULL, " \t\r\n");

        /* Check for macro end directive */
        if (firstWord && strcmp(firstWord, "mcroend") == 0) {
            if (secondWord) {
                printError(14, *lineNum, inputFileName);
                free(macroContent);
                return NULL;
            }
            return macroContent;
        }

        /* Skip empty lines */
        if (!firstWord) {
            continue;
        }

        /* Expand buffer if needed to accommodate new line */
        if (length + contentSize + 1 >= capacity) {
            char *newContent = realloc(macroContent, capacity + CHUNK_SIZE);
            if (!newContent) {
                free(macroContent);
                freeMacros();
                printAllocError(inputFileName);
                return NULL;
            }
            macroContent = newContent;
            capacity += CHUNK_SIZE;
        }

        /* Append line to macro content */
        strcat(macroContent, lineContent);
        contentSize = (int)strlen(macroContent);
    }

    /* If we reach here, mcroend was not found - error condition */
    free(macroContent);
    return NULL;
}

/* Frees all memory allocated for the macro list */
void freeMacros(void) {
    Macro *temp;
    while (macroList) {
        temp = macroList;
        macroList = macroList->next;
        if (temp->macroContent) {
            free(temp->macroContent);
        }
        free(temp);
    }
}
