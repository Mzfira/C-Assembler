/*
 * Instructions module - handles instruction parsing and code generation
 * Manages instruction tables, operand parsing, and binary code generation
 */

#include "instructions.h"
#include "permanents.h"
#include "utilityFunctions.h"
#include "errors.h"
#include "symbols.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

/* Forward declarations for static functions */
static int parseDataNumbers(const char *dataContent, int dcStart, const char *inputFileName, int lineNum);
static int parseDataString(const char *dataContent, int dcStart, const char *inputFileName, int lineNum);
static int parseDataMatrix(const char *dataContent, int dcStart, const char *inputFileName, int lineNum);
static int parseInstruction(const char *line, int functionIndex, int icStart, const char *inputFileName, int lineNum);
static int generateOperandWords(const char *operand, int addressingMethod, int isSource, int *currentIndex, const char *inputFileName, int lineNum);
static int generateRegisterPairWord(const char *sourceReg, const char *destReg, int wordIndex);
static int getRegisterNumber(const char *regName);
static int getAddressingMethod(const char *operand, int lineNum, const char *inputFileName);

/* Instruction table with opcode, name, operand count, and valid addressing methods */
static const Function functions[] = {
    {0,  "mov", 2, IMMEDIATE_MASK|DIRECT_MASK|MATRIX_MASK|REGISTER_MASK, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {1,  "cmp", 2, IMMEDIATE_MASK|DIRECT_MASK|MATRIX_MASK|REGISTER_MASK, IMMEDIATE_MASK|DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {2,  "add", 2, IMMEDIATE_MASK|DIRECT_MASK|MATRIX_MASK|REGISTER_MASK, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {3,  "sub", 2, IMMEDIATE_MASK|DIRECT_MASK|MATRIX_MASK|REGISTER_MASK, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {4,  "lea", 2, DIRECT_MASK|MATRIX_MASK, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {5,  "clr", 1, 0, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {6,  "not", 1, 0, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {7,  "inc", 1, 0, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {8,  "dec", 1, 0, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {9,  "jmp", 1, 0, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {10, "bne", 1, 0, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {11, "jsr", 1, 0, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {12, "red", 1, 0, DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {13, "prn", 1, 0, IMMEDIATE_MASK|DIRECT_MASK|MATRIX_MASK|REGISTER_MASK},
    {14, "rts", 0, 0, 0},
    {15, "stop", 0, 0, 0}
};

/* Guidance directives table */
static const Guidance guidances[] = {
    {0, ".data"},
    {1, ".string"},
    {2, ".mat"},
    {3, ".entry"},
    {4, ".extern"}
};

/* Register table */
static const Register registers[] = {
    {0, "r0"}, {1, "r1"}, {2, "r2"}, {3, "r3"},
    {4, "r4"}, {5, "r5"}, {6, "r6"}, {7, "r7"}
};

static CodeEntry codeArray[CHUNK_SIZE];
static DataEntry dataArray[CHUNK_SIZE];
static int finalIC = 0;
static int finalDC = 0;

/* Parses a line during first pass and generates appropriate code/data */
int parseLineFirst(const char *line, int *ic, int *dc, const char *inputFileName, int lineNum) {
    char lineCopy[MAX_WORD_LENGTH];
    char *firstToken, *secondToken, *dataContent;
    int symbolFlag = 0;
    char symbolName[MAX_LABEL_LENGTH] = "";
    int wordsNeeded = 0;
    int i;
    int functionIndex;

    strcpy(lineCopy, line);
    firstToken = strtok(lineCopy, " \t\r\n");

    /* Check for label */
    if (firstToken && firstToken[strlen(firstToken) - 1] == ':') {
        symbolFlag = 1;
        firstToken[strlen(firstToken) - 1] = '\0';
        if (isValidName(firstToken, 1, lineNum, inputFileName)) {
            return -1;
        }
        strcpy(symbolName, firstToken);
        secondToken = strtok(NULL, " \t\r\n");
        if (!secondToken) {
            printError(21, lineNum, inputFileName);
            return -1;
        }
    } else {
        secondToken = firstToken;
    }

    /* Check for data guidance */
    if (secondToken && (strcmp(secondToken, ".data") == 0 ||
                       strcmp(secondToken, ".string") == 0 ||
                       strcmp(secondToken, ".mat") == 0)) {

        if (symbolFlag) {
            insertSymbol(symbolName, *dc, 2, 0, (char *)inputFileName);
        }

        dataContent = strtok(NULL, "");
        if (!dataContent) {
            printError(25, lineNum, inputFileName);
            return -1;
        }

        if (strcmp(secondToken, ".data") == 0) {
            wordsNeeded = parseDataNumbers(dataContent, *dc, inputFileName, lineNum);
        } else if (strcmp(secondToken, ".string") == 0) {
            wordsNeeded = parseDataString(dataContent, *dc, inputFileName, lineNum);
        } else if (strcmp(secondToken, ".mat") == 0) {
            wordsNeeded = parseDataMatrix(dataContent, *dc, inputFileName, lineNum);
        }

        if (wordsNeeded < 0) {
            return -1;
        }
        *dc += wordsNeeded;
        return 0;
    }

    /* Handle .entry directive - skip in first pass */
    if (secondToken && strcmp(secondToken, ".entry") == 0) {
        return 0;
    }

    /* Handle .extern directive */
    if (secondToken && strcmp(secondToken, ".extern") == 0) {
        char *externSymbol = strtok(NULL, " \t\r\n");
        if (!externSymbol) {
            printError(25, lineNum, inputFileName);
            return -1;
        }
        insertSymbol(externSymbol, 0, 0, 2, (char *)inputFileName);
        return 0;
    }

    /* Must be an instruction */
    if (symbolFlag) {
        insertSymbol(symbolName, *ic, 1, 0, (char *)inputFileName);
    }

    /* Find instruction in function table */
    functionIndex = -1;
    for (i = 0; i < NUM_OF_FUNCTION; i++) {
        if (strcmp(secondToken, functions[i].name) == 0) {
            functionIndex = i;
            break;
        }
    }

    if (functionIndex == -1) {
        printError(19, lineNum, inputFileName);
        return -1;
    }

    wordsNeeded = parseInstruction(line, functionIndex, *ic, inputFileName, lineNum);
    if (wordsNeeded < 0) {
        return -1;
    }

    *ic += wordsNeeded;
    return 0;
}

/* function to parse .data */
static int parseDataNumbers(const char *dataContent, int dcStart, const char *inputFileName, int lineNum) {
    char dataCopy[MAX_WORD_LENGTH];
    char *token;
    long value;
    char *endptr;
    int wordsCount = 0;

    strcpy(dataCopy, dataContent);
    token = strtok(dataCopy, " ,\t\r\n");

    while (token) {
        value = strtol(token, &endptr, 10);
        if (endptr == token || *endptr != '\0') {
            printError(26, lineNum, inputFileName);
            return -1;
        }
        if (value < -512 || value > 511) {
            printError(26, lineNum, inputFileName);
            return -1;
        }
        dataArray[dcStart + wordsCount].binaryCode = (unsigned int)(value & 0x3FF);
        dataArray[dcStart + wordsCount].symbolName[0] = '\0';
        wordsCount++;
        token = strtok(NULL, " ,\t\r\n");
    }
    return wordsCount;
}

/* function to parse .string */
static int parseDataString(const char *dataContent, int dcStart, const char *inputFileName, int lineNum) {
    char dataCopy[MAX_WORD_LENGTH];
    int i, wordsCount = 0;
    size_t len;
    char *stringStart, *stringEnd;

    strcpy(dataCopy, dataContent);

    stringStart = strchr(dataCopy, '"');
    if (!stringStart) {
        printError(27, lineNum, inputFileName);
        return -1;
    }
    stringStart++;
    stringEnd = strrchr(dataCopy, '"');
    if (!stringEnd || stringEnd == stringStart - 1) {
        printError(27, lineNum, inputFileName);
        return -1;
    }
    *stringEnd = '\0';
    len = strlen(stringStart);

    for (i = 0; i < (int)len; i++) {
        dataArray[dcStart + wordsCount].binaryCode = (unsigned int)stringStart[i];
        dataArray[dcStart + wordsCount].symbolName[0] = '\0';
        wordsCount++;
    }

    dataArray[dcStart + wordsCount].binaryCode = 0;
    dataArray[dcStart + wordsCount].symbolName[0] = '\0';
    wordsCount++;

    return wordsCount;
}

/* function to parse .mat */
static int parseDataMatrix(const char *dataContent, int dcStart, const char *inputFileName, int lineNum) {
    char dataCopy[MAX_WORD_LENGTH];
    char *dimensionStart, *dimensionEnd, *valuesStart;
    int rows, cols, totalSize, i;
    char *token;

    strcpy(dataCopy, dataContent);
    dimensionStart = strchr(dataCopy, '[');
    if (!dimensionStart) {
        printError(26, lineNum, inputFileName);
        return -1;
    }

    if (sscanf(dimensionStart, "[%d][%d]", &rows, &cols) != 2) {
        printError(26, lineNum, inputFileName);
        return -1;
    }

    if (rows <= 0 || cols <= 0) {
        printError(32, lineNum, inputFileName);
        return -1;
    }
    totalSize = rows * cols;
    dimensionEnd = strstr(dataCopy, "]");
    if (dimensionEnd) {
        dimensionEnd = strstr(dimensionEnd + 1, "]");
        if (dimensionEnd) {
            valuesStart = dimensionEnd + 1;
            while (*valuesStart == ' ' || *valuesStart == '\t') valuesStart++;
        } else {
            valuesStart = NULL;
        }
    } else {
        valuesStart = NULL;
    }

    for (i = 0; i < totalSize; i++) {
        dataArray[dcStart + i].binaryCode = 0;
        dataArray[dcStart + i].symbolName[0] = '\0';
    }

    if (valuesStart && strlen(valuesStart) > 0) {
        char *endptr;
        token = strtok(valuesStart, " ,\t\r\n");
        i = 0;

        while (token && i < totalSize) {
            long longValue = strtol(token, &endptr, 10);

            if (endptr == token || *endptr != '\0') {
                printError(26, lineNum, inputFileName);
                return -1;
            }

            if (longValue < -512 || longValue > 511) {
                printError(26, lineNum, inputFileName);
                return -1;
            }

            dataArray[dcStart + i].binaryCode = (unsigned int)(longValue & 0x3FF);
            i++;
            token = strtok(NULL, " ,\t\r\n");
        }

        /* Check for extra values beyond matrix capacity (Out Of Bounds Exception) */
        if (token) {
            printError(37, lineNum, inputFileName);
            return -1;
        }
    }

    return totalSize;
}

/* function to parse instruction operands and generate binary code */
static int parseInstruction(const char *line, int functionIndex, int icStart, const char *inputFileName, int lineNum) {
    char lineCopy[MAX_WORD_LENGTH];
    char *token, *operand1 = NULL, *operand2 = NULL;
    int sourceAddr = 0, destAddr = 0;
    int wordsNeeded = 1; /* Each instruction needs at least 1 word */
    unsigned int instructionWord = 0;
    int currentWordIndex = icStart + 1; /* Start after instruction word */
    char *extraToken;

    strcpy(lineCopy, line);

    token = strtok(lineCopy, " \t\r\n");
    if (token[strlen(token) - 1] == ':') {
        token = strtok(NULL, " \t\r\n");
    }
    if (functions[functionIndex].param >= 1) {
        operand1 = strtok(NULL, " ,\t\r\n");
        if (!operand1) {
            printError(25, lineNum, inputFileName);
            return -1;
        }
    }
    if (functions[functionIndex].param == 2) {
        operand2 = strtok(NULL, " ,\t\r\n");
        if (!operand2) {
            printError(25, lineNum, inputFileName);
            return -1;
        }
    }
    extraToken = strtok(NULL, " ,\t\r\n");
    if (extraToken) {
        printError(23, lineNum, inputFileName);
        return -1;
    }
    if (functions[functionIndex].param >= 1) {
        if (functions[functionIndex].param == 2) {
            sourceAddr = getAddressingMethod(operand1, lineNum, inputFileName);
            destAddr = getAddressingMethod(operand2, lineNum, inputFileName);

            if (sourceAddr == -1 || destAddr == -1) {
                printError(24, lineNum, inputFileName);
                return -1;
            }
            if (!(functions[functionIndex].sourceAddressing & (1 << sourceAddr))) {
                printError(24, lineNum, inputFileName);
                return -1;
            }
            if (!(functions[functionIndex].destAddressing & (1 << destAddr))) {
                printError(24, lineNum, inputFileName);
                return -1;
            }

        } else {
            destAddr = getAddressingMethod(operand1, lineNum, inputFileName);

            if (destAddr == -1) {
                printError(24, lineNum, inputFileName);
                return -1;
            }
            if (!(functions[functionIndex].destAddressing & (1 << destAddr))) {
                printError(24, lineNum, inputFileName);
                return -1;
            }
        }
    }


    instructionWord = (functions[functionIndex].opcode << 6) |
                     (sourceAddr << 4) |
                     (destAddr << 2) |
                     ARE_ABSOLUTE;
    codeArray[icStart].binaryCode = instructionWord;
    codeArray[icStart].symbolName[0] = '\0';

    if (functions[functionIndex].param >= 1) {
        if (functions[functionIndex].param == 2) {
            /* special case if both operands are registers - share one word */
            if (sourceAddr == REGISTER && destAddr == REGISTER) {
                wordsNeeded += generateRegisterPairWord(operand1, operand2, currentWordIndex);
            } else {
                wordsNeeded += generateOperandWords(operand1, sourceAddr, 1, &currentWordIndex, inputFileName, lineNum);
                wordsNeeded += generateOperandWords(operand2, destAddr, 0, &currentWordIndex, inputFileName, lineNum);
            }
        } else {
            wordsNeeded += generateOperandWords(operand1, destAddr, 0, &currentWordIndex, inputFileName, lineNum);
        }
    }
    return wordsNeeded;
}
/* function to generate operand words based on addressing method */
static int generateOperandWords(const char *operand, int addressingMethod, int isSource, int *currentIndex, const char *inputFileName, int lineNum) {
    unsigned int operandWord = 0;
    int wordsUsed = 0;
    char operandCopy[MAX_WORD_LENGTH];
    char *labelEnd, *reg1Start, *reg1End, *reg2Start, *reg2End;
    int reg1Num, reg2Num, regNum;
    char *endptr;
    long value;

    switch (addressingMethod) {
        case IMMEDIATE:
            value = strtol(operand + 1, &endptr, 10);
            if (value < -CHUNK_SIZE || value > CHUNK_SIZE - 1) {
                printError(26, lineNum, inputFileName);
                return -1;
            }
            operandWord = ((value & 0xFF) << 2) | ARE_ABSOLUTE;
            codeArray[*currentIndex].binaryCode = operandWord;
            codeArray[*currentIndex].symbolName[0] = '\0';
            (*currentIndex)++;
            wordsUsed = 1;
            break;

        case DIRECT:
            operandWord = 0;
            codeArray[*currentIndex].binaryCode = operandWord;
            strncpy(codeArray[*currentIndex].symbolName, operand, MAX_LABEL_LENGTH - 1);
            codeArray[*currentIndex].symbolName[MAX_LABEL_LENGTH - 1] = '\0';
            (*currentIndex)++;
            wordsUsed = 1;
            break;

        case MATRIX:
            strcpy(operandCopy, operand);
            labelEnd = strchr(operandCopy, '[');
            if (!labelEnd) {
                printError(24, lineNum, inputFileName);
                return -1;
            }
            *labelEnd = '\0';
            operandWord = 0;
            codeArray[*currentIndex].binaryCode = operandWord;
            strncpy(codeArray[*currentIndex].symbolName, operandCopy, MAX_LABEL_LENGTH - 1);
            codeArray[*currentIndex].symbolName[MAX_LABEL_LENGTH - 1] = '\0';
            (*currentIndex)++;

            reg1Start = labelEnd + 1;
            reg1End = strchr(reg1Start, ']');
            reg2Start = strchr(reg1End + 1, '[');
            reg2End = strchr(reg2Start + 1, ']');

            if (!reg1End || !reg2Start || !reg2End) {
                printError(24, lineNum, inputFileName);
                return -1;
            }
            *reg1End = '\0';
            *reg2End = '\0';
            reg2Start++;

            reg1Num = getRegisterNumber(reg1Start);
            reg2Num = getRegisterNumber(reg2Start);

            if (reg1Num == -1 || reg2Num == -1) {
                printError(34, lineNum, inputFileName);
                return -1;
            }
            operandWord = (reg1Num << 6) | (reg2Num << 2) | ARE_ABSOLUTE;
            codeArray[*currentIndex].binaryCode = operandWord;
            codeArray[*currentIndex].symbolName[0] = '\0';
            (*currentIndex)++;
            wordsUsed = 2;
            break;

        case REGISTER:
            regNum = getRegisterNumber(operand);
            if (regNum == -1) {
                printError(24, lineNum, inputFileName);
                return -1;
            }

            if (isSource) {
                operandWord = (regNum << 6) | ARE_ABSOLUTE;
            } else {
                operandWord = (regNum << 2) | ARE_ABSOLUTE;
            }

            codeArray[*currentIndex].binaryCode = operandWord;
            codeArray[*currentIndex].symbolName[0] = '\0';
            (*currentIndex)++;
            wordsUsed = 1;
            break;

        default:
            printError(24, lineNum, inputFileName);
            return -1;
    }
    return wordsUsed;
}

/* function to generate single word for register pair (both source and dest are registers) */
static int generateRegisterPairWord(const char *sourceReg, const char *destReg, int wordIndex) {
    int sourceNum = getRegisterNumber(sourceReg);
    int destNum = getRegisterNumber(destReg);
    unsigned int registerWord;

    if (sourceNum == -1 || destNum == -1) {
        return 0;
    }
    registerWord = (sourceNum << 6) | (destNum << 2) | ARE_ABSOLUTE;

    codeArray[wordIndex].binaryCode = registerWord;
    codeArray[wordIndex].symbolName[0] = '\0';

    return 1; /* Used 1 word */
}

/* function to get register number from register name */
static int getRegisterNumber(const char *regName) {
    int i;
    for (i = 0; i < NUM_OF_REGISTERS; i++) {
        if (strcmp(regName, registers[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

/* function to get addressing method for operand */
static int getAddressingMethod(const char *operand, int lineNum, const char *inputFileName) {
    int i;

    if (!operand || operand[0] == '\0') {
        return -1;
    }
    if (operand[0] == '#') {
        return IMMEDIATE;
    }
    for (i = 0; i < NUM_OF_REGISTERS; i++) {
        if (strcmp(operand, registers[i].name) == 0) {
            return REGISTER;
        }
    }
    if (strchr(operand, '[') != NULL && strchr(operand, ']') != NULL) {
        char *firstBracket = strchr(operand, '[');
        char *lastBracket = strrchr(operand, ']');

        if (firstBracket && lastBracket && firstBracket < lastBracket) {
            return MATRIX;
        }
        return -1;
    }

    /* if none of the above its direct addressing */
    if (isValidName(operand, 1, lineNum, inputFileName)) {
        return -1;
    }
    return DIRECT;
}

/* Getter functions to access final IC, DC, and arrays */

int getFinalIC(void) {
    return finalIC;
}

int getFinalDC(void) {
    return finalDC;
}

/* Setter functions to update final IC and DC values */
void setFinalIC(int ic) {
    finalIC = ic;
}

void setFinalDC(int dc) {
    finalDC = dc;
}

CodeEntry* getCodeArray(void) {
    return codeArray;
}

DataEntry* getDataArray(void) {
    return dataArray;
}

const Function* findFunctionByName(const char *name) {
    int i;
    for (i = 0; i < NUM_OF_FUNCTION; i++) {
        if (strcmp(name, functions[i].name) == 0) {
            return &functions[i];
        }
    }
    return NULL;
}

const Guidance* findGuidanceByName(const char *name) {
    int i;
    for (i = 0; i < NUM_OF_GUIDANCE; i++) {
        if (strcmp(name, guidances[i].name) == 0) {
            return &guidances[i];
        }
    }
    return NULL;
}

const Register* findRegisterByName(const char *name) {
    int i;
    for (i = 0; i < NUM_OF_REGISTERS; i++) {
        if (strcmp(name, registers[i].name) == 0) {
            return &registers[i];
        }
    }
    return NULL;
}

int getFunctionIndex(const char *name) {
    int i;
    for (i = 0; i < NUM_OF_FUNCTION; i++) {
        if (strcmp(name, functions[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

int getGuidanceIndex(const char *name) {
    int i;
    for (i = 0; i < NUM_OF_GUIDANCE; i++) {
        if (strcmp(name, guidances[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

int getRegisterIndex(const char *name) {
    int i;
    for (i = 0; i < NUM_OF_REGISTERS; i++) {
        if (strcmp(name, registers[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

/* Clears code and data arrays - used for cleanup on errors */
void clearInstructionArrays(void) {
    int i;

    /* Clear code array */
    for (i = 0; i < CHUNK_SIZE; i++) {
        codeArray[i].binaryCode = 0;
        codeArray[i].symbolName[0] = '\0';
    }

    /* Clear data array */
    for (i = 0; i < CHUNK_SIZE; i++) {
        dataArray[i].binaryCode = 0;
        dataArray[i].symbolName[0] = '\0';
    }

    /* Reset counters */
    finalIC = 0;
    finalDC = 0;
}
