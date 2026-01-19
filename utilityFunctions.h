/*
 * Utility functions header - declarations for common helper functions
 */

#ifndef OTHERFUNCTIONS_H
#define OTHERFUNCTIONS_H

#include <stdio.h>

/**
 * Creates new filename with specified extension
 * @param fileName the base filename without extension
 * @param extension the extension to add (e.g., ".as", ".am")
 * @param file file pointer for error reporting context
 * @return dynamically allocated string with new filename, NULL on error
 */
char *extensionAdder(char *fileName, const char *extension, FILE *file);

/**
 * Validates macro or label name according to syntax rules
 * @param name the name to validate
 * @param isLabel 1 if validating a label, 0 if validating a macro
 * @param lineNum current line number for error reporting
 * @param inputFileName the name of the file being processed for error reporting
 * @return 0 if valid, 1 if invalid
 */
int isValidName(const char *name, int isLabel, int lineNum, const char *inputFileName);

/**
 * Checks if name is a reserved guidance name
 * @param name the name to check
 * @param isLabel 1 if checking a label, 0 otherwise
 * @param lineNum current line number for error reporting
 * @param inputFileName the name of the file being processed for error reporting
 * @return 1 if reserved guidance name, 0 otherwise
 */
int isReservedGuidanceName(const char *name, int isLabel, int lineNum, const char *inputFileName);

/**
 * Checks if name is a reserved function name
 * @param name the name to check
 * @param isLabel 1 if checking a label, 0 otherwise
 * @param lineNum current line number for error reporting
 * @param inputFileName the name of the file being processed for error reporting
 * @return 1 if reserved function name, 0 otherwise
 */
int isReservedFunctionName(const char *name, int isLabel, int lineNum, const char *inputFileName);

/**
 * Checks if name is a reserved register name
 * @param name the name to check
 * @param isLabel 1 if checking a label, 0 otherwise
 * @param lineNum current line number for error reporting
 * @param inputFileName the name of the file being processed for error reporting
 * @return 1 if reserved register name, 0 otherwise
 */
int isReservedRegisterName(const char *name, int isLabel, int lineNum, const char *inputFileName);

/**
 * Converts value to base-4 representation using a,b,c,d characters
 * @param value the unsigned integer value to convert
 * @param digits number of digits in the result (with leading zeros/a's if needed)
 * @param inputFileName the name of the file being processed for error reporting
 * @return dynamically allocated string with base-4 representation, NULL on error
 */
char *convertToBase4(unsigned int value, int digits, const char *inputFileName);

/**
 * Remove leading 'a's from base-4 string but keep at least one character
 * @param base4String the base-4 string to process
 * @return pointer to the modified string (same string, modified in place)
 */
char *removeLeadingAs(char *base4String);

/**
 * Performs complete cleanup of all dynamically allocated resources
 * Frees all memory allocated for macros, symbols, and other resources
 */
void cleanupAllResources(void);

#endif /* OTHERFUNCTIONS_H */
