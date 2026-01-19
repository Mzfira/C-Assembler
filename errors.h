/*
 * Error handling header - defines error message structure and function declarations
 */

#ifndef ERRORS_H
#define ERRORS_H

typedef struct {
    int errorNum;
    const char *errorMsg;
} ErrorMessage;

/**
 * Prints error message with file name and line number if applicable
 * @param errorNum the error number to display from the error message array
 * @param lineNum the line number where the error occurred (0 if not applicable)
 * @param fileName the name of the file where the error occurred
 */
void printError(int errorNum, int lineNum, const char *fileName);

/**
 * Prints allocation error and terminates program
 * @param fileName the name of the file being processed when allocation failed
 */
void printAllocError(const char *fileName);

#endif /* ERRORS_H */
