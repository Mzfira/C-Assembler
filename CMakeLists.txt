cmake_minimum_required(VERSION 3.31)
project(mmn14 C)

set(CMAKE_C_STANDARD 90)

add_executable(mmn14 assembler.c
        macros.c
        macros.h
        permanents.h
        utilityFunctions.c
        utilityFunctions.h
        errors.c
        errors.h
        preassembly.c
        preAssembly.h
        Updates.h
        Rules.h
        symbols.c
        symbols.h
        firstPass.c
        firstPass.h
        secondPass.c
        SecondPass.h
        instructions.c
        instructions.h
)

# Add cleanup target
add_custom_target(cleanup
    COMMAND ${CMAKE_COMMAND} -E remove -f *.ob *.ent *.ext *.am *temp.as
    COMMAND ${CMAKE_COMMAND} -E chdir "IOFiles" ${CMAKE_COMMAND} -E remove -f *.ob *.ent *.ext *.am *temp.as
    COMMAND ${CMAKE_COMMAND} -E chdir "IOFiles/asm_tests" ${CMAKE_COMMAND} -E remove -f *.ob *.ent *.ext *.am *temp.as
    COMMAND ${CMAKE_COMMAND} -E chdir "IOFiles/macro_error_tests" ${CMAKE_COMMAND} -E remove -f *.ob *.ent *.ext *.am *temp.as
    COMMENT "Cleaning up assembler output files"
)
