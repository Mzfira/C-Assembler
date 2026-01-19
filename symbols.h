/*
 * Symbol table header - defines symbol structure and function declarations
 */

#ifndef SYMBOLS_H
#define SYMBOLS_H

#include "permanents.h"

typedef struct Symbol {
    char name[MAX_LABEL_LENGTH];
    int address;
    int cdType; /* 0 = none, 1 = code, 2 = data */
    int eType;  /* 0 = local, 1 = entry, 2 = external */
    struct Symbol *next;
} Symbol;

/**
 * Creates a new symbol with given parameters
 * @param name the name of the symbol
 * @param address the memory address of the symbol
 * @param cdType the code/data type (0=none, 1=code, 2=data)
 * @param eType the entry type (0=local, 1=entry, 2=external)
 * @param inputFileName the name of the file being processed for error reporting
 * @return pointer to newly created symbol, NULL on allocation error
 */
Symbol *symbolCreate(const char *name, int address, int cdType, int eType, char *inputFileName);

/**
 * Inserts a new symbol at the end of the symbol list
 * @param name the name of the symbol to insert
 * @param address the memory address of the symbol
 * @param cdType the code/data type (0=none, 1=code, 2=data)
 * @param eType the entry type (0=local, 1=entry, 2=external)
 * @param inputFileName the name of the file being processed for error reporting
 */
void insertSymbol(const char *name, int address, int cdType, int eType, char *inputFileName);

/**
 * Finds a symbol by name in the symbol list
 * @param name the name of the symbol to search for
 * @return pointer to the symbol if found, NULL otherwise
 */
Symbol* findSymbol(const char *name);

/**
 * Frees all memory allocated for the symbol list
 * Iterates through the symbol linked list and frees each node
 */
void freeSymbols(void);

/**
 * Updates symbol addresses after first pass with final IC value
 * @param icf the final instruction counter value to add to data symbols
 */
void updateSymbolAddresses(int icf);

/**
 * Returns pointer to the symbol list
 * @return pointer to the head of the symbol linked list
 */
Symbol* getSymbolList(void);

#endif
