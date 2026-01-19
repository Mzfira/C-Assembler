/*
 * Permanent constants and definitions used throughout the assembler
 * Defines sizes, limits, file extensions, and encoding values
 */

#ifndef PERMANENT_H
#define PERMANENT_H

/* Size and length constants */
#define MAX_WORD_LENGTH 81
#define MAX_LABEL_LENGTH 30
#define MAX_FILENAME_LENGTH 512
#define CHUNK_SIZE 256
#define MEMORY_LIMIT 256  /* Maximum total words (IC + DC) allowed */
#define BASE_ADDRESS 100

/* Table sizes */
#define NUM_OF_FUNCTION 16
#define NUM_OF_REGISTERS 8
#define NUM_OF_GUIDANCE 5

/* A/R/E encoding values */
#define ARE_ABSOLUTE 0
#define ARE_EXTERNAL 1
#define ARE_REALLOCATABLE 2

/* File extensions */
#define AS_EXTENSION ".as"
#define AM_EXTENSION ".am"
#define OB_EXTENSION ".ob"
#define ENT_EXTENSION ".ent"
#define EXT_EXTENSION ".ext"

#endif
