/*
 * First pass module - processes assembly file and builds symbol table
 * Parses instructions and data directives, calculates memory requirements
 */

#include <stdio.h>
#include <stdlib.h>
#include "firstPass.h"
#include "instructions.h"
#include "symbols.h"
#include "utilityFunctions.h"
#include "errors.h"
#include "permanents.h"

/* First pass function - processes .am file and builds symbol table */
int firstPass(FILE *amFile, char *inputFileName) {
    char lineContent[MAX_WORD_LENGTH];
    int ic = 0, dc = 0; /* IC = Instruction Counter, DC = Data Counter */
    int errorFlag = 0;
    int lineNum = 0;
    int result;

    if (!amFile) {
        printError(28, 0, inputFileName);
        return 0;
    }

    rewind(amFile); /* Start reading from beginning of file */

    /* Process each line in the .am file */
    while (fgets(lineContent, sizeof(lineContent), amFile)) {
        lineNum++;
        result = parseLineFirst(lineContent, &ic, &dc, inputFileName, lineNum);
        if (result < 0) {
            errorFlag = 1;
        }

        /* Check memory limit - total IC + DC cannot exceed 256 words */
        if (ic + dc > MEMORY_LIMIT) {
            printError(38, lineNum, inputFileName);
            errorFlag = 1;
            break;
        }
    }

    /* Handle errors by cleaning up resources */
    if (errorFlag) {
        char *amFileName;
        cleanupAllResources(); /* Use consolidated cleanup function */

        /* Remove temporary .am file on error */
        amFileName = extensionAdder((char *)inputFileName, AM_EXTENSION, NULL);
        if (amFileName) {
            remove(amFileName);
            free(amFileName);
        }
        return 0;
    }

    /* Update symbol addresses with final IC value after successful processing */
    updateSymbolAddresses(ic);

    /* Set the final values for use by second pass */
    setFinalIC(ic);
    setFinalDC(dc);

    return 1; /* Return 1 for success, 0 for failure */
}
