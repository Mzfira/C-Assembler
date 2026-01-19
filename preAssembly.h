/*
 * Pre-assembly header - function declarations for macro processing
 */

#ifndef PREASSEMBLY_H
#define PREASSEMBLY_H

#include <stdio.h>

/**
 * Creates .am file with macro definitions removed and macro calls expanded
 * @param inputFile file pointer to the source .as file
 * @param inputFileName the name of the input file being processed
 * @return file pointer to the created .am file on success, NULL on error
 */
FILE* preAssembler(FILE *inputFile, char *inputFileName);

#endif /* PREASSEMBLY_H */
