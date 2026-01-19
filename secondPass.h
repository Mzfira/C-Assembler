/*
 * Second pass header - function declarations for second pass processing
 */

#ifndef SECONDPASS_H
#define SECONDPASS_H

#include <stdio.h>

/**
 * Second pass function - processes .am file, handles .entry directives and assigns correct A/R/E bits
 * @param amFile file pointer to the .am file to process
 * @param inputFileName the name of the input file being processed for error reporting
 * @return 0 on success, 1 on error
 */
int secondPass(FILE *amFile, char *inputFileName);

/**
 * Generate output files after successful second pass
 * @param inputFileName the name of the input file being processed
 * @return 0 on success, 1 on error
 */
int generateOutputFiles(const char *inputFileName);

#endif
