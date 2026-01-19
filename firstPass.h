/*
 * First pass header - function declarations for first pass processing
 */

#ifndef FIRSTPASS_H
#define FIRSTPASS_H

#include <stdio.h>

/**
 * First pass function - processes .am file and builds symbol table
 * @param amFile file pointer to the .am file to process
 * @param inputFileName the name of the input file being processed for error reporting
 * @return 0 on success, 1 on error
 */
int firstPass(FILE *amFile, char *inputFileName);


#endif /* FIRSTPASS_H */
