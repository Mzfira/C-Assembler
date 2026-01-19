/*
 * Symbol table module - manages symbol definitions and lookups
 * Handles symbol creation, insertion, searching, and memory management
 */

#include <stdlib.h>
#include <string.h>
#include "symbols.h"
#include "errors.h"
#include "permanents.h"

static Symbol *symbolList = NULL;

/* Creates a new symbol with given parameters */
Symbol *symbolCreate(const char *name, int address, int cdType, int eType, char *inputFileName) {
    Symbol *symbol = malloc(sizeof(Symbol));
    if (!symbol) {
        freeSymbols();
        printAllocError(inputFileName);
        return NULL;
    }
    strncpy(symbol->name, name, MAX_LABEL_LENGTH - 1);
    symbol->name[MAX_LABEL_LENGTH - 1] = '\0';
    symbol->address = address;
    symbol->cdType = cdType;
    symbol->eType = eType;
    symbol->next = NULL;
    return symbol;
}

/* Inserts a new symbol at the end of the symbol list */
void insertSymbol(const char *name, int address, int cdType, int eType, char *inputFileName) {
    Symbol **list = &symbolList;
    while (*list) {
        list = &(*list)->next;
    }
    *list = symbolCreate(name, address, cdType, eType, inputFileName);
}

/* Finds a symbol by name in the symbol list */
Symbol* findSymbol(const char *name) {
    Symbol *sym;
    for (sym = symbolList; sym != NULL; sym = sym->next) {
        if (strcmp(sym->name, name) == 0) {
            return sym;
        }
    }
    return NULL;
}

/* Updates symbol addresses after first pass with final IC value */
void updateSymbolAddresses(int icf) {
    Symbol *curr = symbolList;
    while (curr) {
        /* External symbols get address 0 */
        if (curr->eType == 2) {
            curr->address = 0;
        }
        /* Code symbols get base address added */
        else if (curr->cdType == 1) {
            curr->address += BASE_ADDRESS;
        }
        /* Data symbols get ICF + base address added */
        else if (curr->cdType == 2) {
            curr->address += icf + BASE_ADDRESS;
        }
        curr = curr->next;
    }
}

/* Frees all memory allocated for the symbol list */
void freeSymbols(void) {
    Symbol *temp;
    while (symbolList) {
        temp = symbolList;
        symbolList = symbolList->next;
        free(temp);
    }
}

/* Returns pointer to the symbol list */
Symbol* getSymbolList(void) {
    return symbolList;
}
