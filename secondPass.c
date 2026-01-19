#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "secondPass.h"
#include "instructions.h"
#include "symbols.h"
#include "macros.h"
#include "utilityFunctions.h"
#include "errors.h"
#include "permanents.h"

static int parseLineSecond(const char *line, const char *inputFileName);
static int finalBinaryCoding(const char *inputFileName);
static int generateObjectFile(const char *inputFileName);
static int generateEntryFile(const char *inputFileName);
static int generateExternalFile(const char *inputFileName);

/* Second pass function - processes .am file, handles .entry directives and assigns correct A/R/E bits */
int secondPass(FILE *amFile, char *inputFileName) {
    char lineContent[MAX_WORD_LENGTH];
    int errorFlag = 0;
    char *amFileName;

    if (!amFile) {
        printError(28, 0, inputFileName);
        return 0;
    }

    rewind(amFile); /* Start reading from beginning of file */

    /* Process each line in the .am file */
    while (fgets(lineContent, sizeof(lineContent), amFile)) {
        int result = parseLineSecond(lineContent, inputFileName);
        if (result < 0) {
            errorFlag = 1;
        }
    }

    /* Complete binary coding if no errors in line parsing */
    if (!errorFlag) {
        int binaryResult = finalBinaryCoding(inputFileName);
        if (binaryResult < 0) {
            errorFlag = 1;
        }
    }

    /* Handle errors by cleaning up resources */
    if (errorFlag) {
        amFileName = extensionAdder((char *)inputFileName, AM_EXTENSION, NULL);
        if (amFileName) {
            remove(amFileName);
            free(amFileName);
        }
        freeSymbols();
        freeMacros();
        clearInstructionArrays(); /* Clear code and data arrays */
        return 0;
    }

    return 1; /* Success */
}

/* function to parse line function for second pass - handles the .entry directives  */
static int parseLineSecond(const char *line, const char *inputFileName) {
    char lineCopy[MAX_WORD_LENGTH];
    char *firstToken, *secondToken, *entrySymbol;
    char *extraToken;
    Symbol *symbol;

    strcpy(lineCopy, line);
    firstToken = strtok(lineCopy, " \t\r\n");
    if (firstToken[strlen(firstToken) - 1] == ':') {
        secondToken = strtok(NULL, " \t\r\n");
        if (!secondToken) {
            return 0;
        }
    } else {
        /* no symbol, first token is the instruction/guidance */
        secondToken = firstToken;
    }
    /* skip guidance lines except .entry */
    if (strcmp(secondToken, ".data") == 0 ||
        strcmp(secondToken, ".string") == 0 ||
        strcmp(secondToken, ".mat") == 0 ||
        strcmp(secondToken, ".extern") == 0) {
        return 0;
    }

    if (strcmp(secondToken, ".entry") == 0) {
        entrySymbol = strtok(NULL, " \t\r\n");
        if (!entrySymbol) {
            printError(25, 0, inputFileName);
            return -1;
        }

        extraToken = strtok(NULL, " \t\r\n");
        if (extraToken) {
            printError(13, 0, inputFileName);
            return -1;
        }

        symbol = findSymbol(entrySymbol);
        if (!symbol) {
            printError(36, 0, inputFileName);
            return -1;
        }
        symbol->eType = 1;
        return 0;
    }

    /* if it's not a guidance, it's an instruction so skip it */
    return 0;
}

/* function that completes symbol addresses in code and data arrays */
static int finalBinaryCoding(const char *inputFileName) {
    int i;
    int errorFlag = 0;
    CodeEntry* codeArray = getCodeArray();
    int finalIC = getFinalIC();
    Symbol *symbol;
    unsigned int addressBits, areBits;

    for (i = 0; i < finalIC; i++) {
        if (codeArray[i].symbolName[0] != '\0') {
            symbol = findSymbol(codeArray[i].symbolName);
            if (!symbol) {
                printError(36, 0, inputFileName);
                errorFlag = 1;
                continue;
            }
            addressBits = (symbol->address & 0xFF) << 2; /* 8 bits shifted left by 2 */

            /* set A/R/E types in array */
            if (symbol->eType == 2) {
                areBits = ARE_EXTERNAL;
            } else {
                areBits = ARE_REALLOCATABLE;
            }

            /* replace the address with the actual symbol address */
            codeArray[i].binaryCode = addressBits | areBits;
        }
    }

    if (errorFlag) {
        return -1;
    }
    return 0;
}

/* Generate output files after successful second pass */
int generateOutputFiles(const char *inputFileName) {
    int result = 0;
    if (generateObjectFile(inputFileName) < 0) {
        result = -1;
    }
    if (generateEntryFile(inputFileName) < 0) {
        result = -1;
    }
    if (generateExternalFile(inputFileName) < 0) {
        result = -1;
    }
    return result;
}

/* generate .ob object file with final machine code */
static int generateObjectFile(const char *inputFileName) {
    char *outputFileName;
    FILE *obFile;
    int i;
    CodeEntry* codeArray = getCodeArray();
    DataEntry* dataArray = getDataArray();
    int finalIC = getFinalIC();
    int finalDC = getFinalDC();
    char *icStr, *dcStr;

    outputFileName = extensionAdder((char *)inputFileName, ".ob", NULL);
    if (!outputFileName) {
        printAllocError(inputFileName);
        return -1;
    }

    obFile = fopen(outputFileName, "w");
    if (!obFile) {
        printError(28, 0, inputFileName);
        free(outputFileName);
        return -1;
    }

    /* Write header with instruction and data counts in base-4 with adequate digits */
    icStr = convertToBase4(finalIC, 3, inputFileName);
    dcStr = convertToBase4(finalDC, 3, inputFileName);
    if (!icStr || !dcStr) {
        printAllocError(inputFileName);
        if (icStr) free(icStr);
        if (dcStr) free(dcStr);
        fclose(obFile);
        free(outputFileName);
        return -1;
    }
    /* Remove leading 'a's from IC and DC counts */
    removeLeadingAs(icStr);
    removeLeadingAs(dcStr);
    fprintf(obFile, "%s %s\n", icStr, dcStr);
    free(icStr);
    free(dcStr);

    /* write code segment */
    for (i = 0; i < finalIC; i++) {
        char *addressStr = convertToBase4(BASE_ADDRESS + i, 4, inputFileName);
        char *codeStr = convertToBase4(codeArray[i].binaryCode, 5, inputFileName);

        if (!addressStr || !codeStr) {
            printAllocError(inputFileName);
            if (addressStr) free(addressStr);
            if (codeStr) free(codeStr);
            fclose(obFile);
            free(outputFileName);
            return -1;
        }
        fprintf(obFile, "%s %s\n", addressStr, codeStr);
        free(addressStr);
        free(codeStr);
    }

    /* write data segment */
    for (i = 0; i < finalDC; i++) {
        char *addressStr = convertToBase4(BASE_ADDRESS + finalIC + i, 4, inputFileName);
        char *dataStr = convertToBase4(dataArray[i].binaryCode, 5, inputFileName);

        if (!addressStr || !dataStr) {
            printAllocError(inputFileName);
            if (addressStr) free(addressStr);
            if (dataStr) free(dataStr);
            fclose(obFile);
            free(outputFileName);
            return -1;
        }
        fprintf(obFile, "%s %s\n", addressStr, dataStr);
        free(addressStr);
        free(dataStr);
    }
    fclose(obFile);
    free(outputFileName);
    return 0;
}

/* Generate .ent entry file with entry symbols */
static int generateEntryFile(const char *inputFileName) {
    char *outputFileName;
    FILE *entFile = NULL;
    Symbol *current = getSymbolList();
    int hasEntrySymbols = 0;

    while (current) {
        if (current->eType == 1) {
            hasEntrySymbols = 1;
            break;
        }
        current = current->next;
    }
    if (!hasEntrySymbols) {
        return 0;
    }

    outputFileName = extensionAdder((char *)inputFileName, ".ent", NULL);
    if (!outputFileName) {
        printAllocError(inputFileName);
        return -1;
    }

    entFile = fopen(outputFileName, "w");
    if (!entFile) {
        printError(2, 0, inputFileName);
        free(outputFileName);
        return -1;
    }

    current = getSymbolList();
    while (current) {
        if (current->eType == 1) {
            char *base4Address = convertToBase4(current->address, 4, inputFileName);
            if (!base4Address) {
                printAllocError(inputFileName);
                fclose(entFile);
                free(outputFileName);
                return -1;
            }
            fprintf(entFile, "%s %s\n", current->name, base4Address);
            free(base4Address);
        }
        current = current->next;
    }

    fclose(entFile);
    free(outputFileName);
    return 0;
}

/* Generate .ext external file with external symbol references */
static int generateExternalFile(const char *inputFileName) {
    char *outputFileName;
    FILE *extFile = NULL;
    int i;
    int hasExternalRefs = 0;
    CodeEntry* codeArray = getCodeArray();
    int finalIC = getFinalIC();

    for (i = 0; i < finalIC; i++) {
        if (codeArray[i].symbolName[0] != '\0') {
            Symbol *symbol = findSymbol(codeArray[i].symbolName);
            if (symbol && symbol->eType == 2) { /* External symbol */
                hasExternalRefs = 1;
                break;
            }
        }
    }
    if (!hasExternalRefs) {
        return 0;
    }

    outputFileName = extensionAdder((char *)inputFileName, ".ext", NULL);
    if (!outputFileName) {
        printAllocError(inputFileName);
        return -1;
    }

    extFile = fopen(outputFileName, "w");
    if (!extFile) {
        printError(28, 0, inputFileName);
        free(outputFileName);
        return -1;
    }

    for (i = 0; i < finalIC; i++) {
        if (codeArray[i].symbolName[0] != '\0') {
            Symbol *symbol = findSymbol(codeArray[i].symbolName);
            if (symbol && symbol->eType == 2) {
                char *addressStr = convertToBase4(BASE_ADDRESS + i, 4, inputFileName);
                if (!addressStr) {
                    printAllocError(inputFileName);
                    fclose(extFile);
                    free(outputFileName);
                    return -1;
                }
                fprintf(extFile, "%s %s\n", symbol->name, addressStr);
                free(addressStr);
            }
        }
    }

    fclose(extFile);
    free(outputFileName);
    return 0;
}
