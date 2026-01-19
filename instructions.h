/*
 * Instructions header - defines instruction structures and function declarations
 */

#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#define IMMEDIATE  0
#define DIRECT     1
#define MATRIX     2
#define REGISTER   3

#define IMMEDIATE_MASK  (1 << IMMEDIATE)
#define DIRECT_MASK     (1 << DIRECT)
#define MATRIX_MASK     (1 << MATRIX)
#define REGISTER_MASK   (1 << REGISTER)

/* A/R/E encoding values */
#define ARE_ABSOLUTE      0
#define ARE_EXTERNAL      1
#define ARE_REALLOCATABLE 2

#include "permanents.h"

typedef struct {
    int opcode;
    const char *name;
    int param;
    unsigned int sourceAddressing;
    unsigned int destAddressing;
} Function;

typedef struct {
    int id;
    const char *name;
} Guidance;

typedef struct {
    int id;
    const char *name;
} Register;

typedef struct {
    unsigned int binaryCode;
    char symbolName[MAX_LABEL_LENGTH];
} CodeEntry;

typedef struct {
    unsigned int binaryCode;
    char symbolName[MAX_LABEL_LENGTH];
} DataEntry;

/**
 * Parses a line during first pass and generates appropriate code/data
 * @param line the assembly line to parse
 * @param ic pointer to instruction counter to update
 * @param dc pointer to data counter to update
 * @param inputFileName the name of the file being processed for error reporting
 * @param lineNum current line number for error reporting
 * @return 0 on success, 1 on error
 */
int parseLineFirst(const char *line, int *ic, int *dc, const char *inputFileName, int lineNum);

/**
 * Gets the final instruction counter value after first pass
 * @return final IC value
 */
int getFinalIC(void);

/**
 * Gets the final data counter value after first pass
 * @return final DC value
 */
int getFinalDC(void);

/**
 * Sets the final instruction counter value
 * @param ic the IC value to set
 */
void setFinalIC(int ic);

/**
 * Sets the final data counter value
 * @param dc the DC value to set
 */
void setFinalDC(int dc);

/**
 * Gets pointer to the code array
 * @return pointer to the code array containing instruction binary codes
 */
CodeEntry* getCodeArray(void);

/**
 * Gets pointer to the data array
 * @return pointer to the data array containing data binary codes
 */
DataEntry* getDataArray(void);

/**
 * Searches for a function/instruction by name in the instruction table
 * @param name the name of the function to find
 * @return pointer to the Function structure if found, NULL otherwise
 */
const Function* findFunctionByName(const char *name);

/**
 * Searches for a guidance directive by name in the guidance table
 * @param name the name of the guidance to find
 * @return pointer to the Guidance structure if found, NULL otherwise
 */
const Guidance* findGuidanceByName(const char *name);

/**
 * Searches for a register by name in the register table
 * @param name the name of the register to find
 * @return pointer to the Register structure if found, NULL otherwise
 */
const Register* findRegisterByName(const char *name);

/**
 * Gets the index of a function/instruction in the instruction table
 * @param name the name of the function to find
 * @return index of the function, -1 if not found
 */
int getFunctionIndex(const char *name);

/**
 * Gets the index of a guidance directive in the guidance table
 * @param name the name of the guidance to find
 * @return index of the guidance, -1 if not found
 */
int getGuidanceIndex(const char *name);

/**
 * Gets the index of a register in the register table
 * @param name the name of the register to find
 * @return index of the register, -1 if not found
 */
int getRegisterIndex(const char *name);

/**
 * Clears code and data arrays - used for cleanup on errors
 * Resets all entries in both arrays to initial state
 */
void clearInstructionArrays(void);

#endif /* INSTRUCTIONS_H */
