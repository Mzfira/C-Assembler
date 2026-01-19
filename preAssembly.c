/*
 * Pre-assembly module - handles macro definitions and expansions
 * Processes input file to expand macros and create .am file for next phases
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utilityFunctions.h"
#include "permanents.h"
#include "macros.h"
#include "preAssembly.h"
#include "errors.h"

/* Creates .am file with macro definitions removed and macro calls expanded */
FILE* preAssembler(FILE *inputFile, char *inputFileName) {
    char *outputFileName;
    FILE *outputFile;
    char lineContent[MAX_WORD_LENGTH];
    int lineNum = 0, errorFlag = 0;
    char lineCopy[MAX_WORD_LENGTH];
    char *firstWord, *secondWord;
    FILE *readFile;

    /* Create filename for output file */
    outputFileName = extensionAdder(inputFileName, AM_EXTENSION, inputFile);
    if (!outputFileName) {
        printAllocError(inputFileName);
        return NULL;
    }

    /* Open output file for writing */
    outputFile = fopen(outputFileName, "w");
    if (!outputFile) {
        free(outputFileName);
        printError(28, 0, inputFileName);
        return NULL;
    }

    /* Process each line in the input file */
    while (fgets(lineContent, sizeof(lineContent), inputFile)) {
        strcpy(lineCopy, lineContent);
        lineNum++;

        /* Check for line length limit */
        if (strchr(lineCopy, '\n') == NULL && !feof(inputFile)) {
            printError(15, lineNum, inputFileName);
            errorFlag = 1;
        }

        /* Skip comment lines starting with semicolon */
        if (lineContent[0] == ';') {
            continue;
        }

        firstWord = strtok(lineCopy, " \t\r\n");
        secondWord = strtok(NULL, " \t\r\n");

        /* Skip empty lines */
        if (!firstWord) {
            continue;
        }

        /* Check if first word is a macro call */
        if (firstWord) {
            Macro *macro = findMacro(firstWord);
            if (macro) {
                if (!secondWord) {
                    fputs(macro->macroContent, outputFile);
                    continue;
                } else {
                    printError(13, lineNum, inputFileName); /* Extra text after macro call */
                    errorFlag = 1;
                    continue;
                }
            }
        }

        /* Check for macro definition start */
        if (firstWord && strcmp(firstWord, "mcro") == 0) {
            int nameValidation = isValidName(secondWord, 0, lineNum, inputFileName);
            if (nameValidation) {
                errorFlag = 1;
                /* Read and discard invalid macro content */
                (void)readMacroContent(inputFile, &lineNum, inputFileName);
                continue;
            } else {
                char *macroContent = readMacroContent(inputFile, &lineNum, inputFileName);
                if (macroContent) {
                    insertMacro(secondWord, macroContent, inputFileName);
                    free(macroContent);
                } else {
                    errorFlag = 1;
                    continue;
                }
            }
            continue;
        }

        /* Write regular line to output file */
        fputs(lineContent, outputFile);
    }

    /* Handle errors by cleaning up and returning NULL */
    if (errorFlag) {
        fclose(outputFile);
        remove(outputFileName);
        free(outputFileName);
        freeMacros();
        return NULL;
    }

    /* Clean up temporary resources */
    fclose(outputFile);

    /* Open the processed file for reading and return */
    readFile = fopen(outputFileName, "r");
    if (!readFile) {
        remove(outputFileName);
        free(outputFileName);
        printError(28, 0, inputFileName);
        freeMacros();
        return NULL;
    }

    free(outputFileName);
    return readFile;
}
