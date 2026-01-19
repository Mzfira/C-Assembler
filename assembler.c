/*
 * Main assembler program - processes assembly files written in the assembly code language.
 * The assembler can read multiple .as files, interpreting, parsing, and translating them into binary code, for the machine to read.
 * The program will output .ob, .ent and .ext files for the machine to then after link and load.
 */

#include <stdio.h>
#include <stdlib.h>

#include "errors.h"
#include "preAssembly.h"
#include "firstPass.h"
#include "secondPass.h"
#include "symbols.h"
#include "macros.h"
#include "utilityFunctions.h"
#include "instructions.h"
#include "permanents.h"

/* Main function - processes assembly files through all passes */
int main(int argc, char *argv[]) {
    FILE *asFile, *amFile;
    char *amFileName;
    int i;

    /* Process each input file */
    for (i = 1; i < argc; i++) {
        char *asFileName;

        /* Add .as extension to input filename */
        asFileName = extensionAdder(argv[i], AS_EXTENSION, NULL);
        if (!asFileName) {
            printAllocError(argv[i]);
            continue;
        }

        /* Open input .as file */
        asFile = fopen(asFileName, "r");
        if (!asFile) {
            printError(39, 0, argv[i]);
            free(asFileName);
            continue;
        }

        /* Run pre-assembly phase */
        amFile = preAssembler(asFile, argv[i]);
        amFileName = extensionAdder(argv[i], AM_EXTENSION, NULL);
        fclose(asFile);
        free(asFileName);

        /* Check if pre-assembly failed */
        if (!amFile) {
            if (amFileName) {
                free(amFileName);
            }
            /* Clear data structures for next file */
            freeSymbols();
            freeMacros();
            clearInstructionArrays();
            continue;
        }

        /* Check if amFileName allocation failed */
        if (!amFileName) {
            printAllocError(argv[i]);
            fclose(amFile);
            freeSymbols();
            freeMacros();
            clearInstructionArrays();
            continue;
        }

        /* Run first pass */
        if (firstPass(amFile, amFileName) != 1) {
            printError(30, 0, amFileName);
            fclose(amFile);
            remove(amFileName); /* Remove temporary .am file on error */
            free(amFileName);
            freeSymbols();
            freeMacros();
            clearInstructionArrays();
            continue;
        }

        /* Run second pass */
        if (secondPass(amFile, amFileName) != 1) {
            printError(30, 0, amFileName);
            fclose(amFile);
            remove(amFileName);
            free(amFileName);
            freeSymbols();
            freeMacros();
            clearInstructionArrays();
            continue;
        }

        /* Generate output files */
        if (generateOutputFiles(amFileName) < 0) {
            printError(30, 0, amFileName);
            fclose(amFile);
            remove(amFileName);
            free(amFileName);
            freeSymbols();
            freeMacros();
            clearInstructionArrays();
            continue;
        }

        /* Success - clean up for this file */
        fclose(amFile);
        free(amFileName);
        freeSymbols();
        freeMacros();
        clearInstructionArrays();

    }

    return 0;
}
