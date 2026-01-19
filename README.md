# MMN14 Assembler

A comprehensive two-pass assembler for the assembly language, implemented in ANSI C with macro preprocessing support.

## 🚀 Features

- **Two-Pass Assembly**: Complete symbol resolution and address calculation
- **Macro Processing**: Full macro expansion with parameter substitution
- **Symbol Table Management**: Efficient symbol storage and lookup
- **Error Handling**: Comprehensive error detection and reporting
- **Multiple Output Formats**: Generates `.ob` (object), `.ent` (entry), and `.ext` (external) files
- **ANSI C Compliant**: Written in portable ANSI C for maximum compatibility

## 📋 Prerequisites

- GCC compiler
- Make utility (or CMake as alternative)
- ANSI C compatible environment

## 🔧 Building the Project

### Using Make
```bash
make
```
```
### Using CMake (Alternative)
``` bash
mkdir build
cd build
cmake ..
make
```
### Clean Build Files
``` bash
make clean
```
## 🎯 Usage
``` bash
./mmn14 <input_file>
```
**Example:**
``` bash
./mmn14 example.as
```
This will generate:
- `example.ob` - Object file with machine code
- `example.ent` - Entry symbols file (if any)
- `example.ext` - External symbols file (if any)

## 📁 Project Structure
``` 
mmn14/
├── assembler.c          # Main entry point and program orchestration
├── firstPass.c/.h       # First pass: symbol table creation and validation
├── secondPass.c/.h      # Second pass: code generation and address resolution
├── preAssembly.c/.h     # Preprocessing stage: macro expansion
├── macros.c/.h          # Macro definition and expansion handling
├── symbols.c/.h         # Symbol table management and operations
├── instructions.c/.h    # Instruction parsing and binary code generation
├── errors.c/.h          # Error handling and reporting system
├── utilityFunctions.c/.h # Common utility functions and helpers
├── permanents.h         # Global constants and definitions
├── Makefile            # Build configuration
├── CMakeLists.txt      # Alternative CMake build configuration
└── IOFiles/            # Sample input/output files for testing
```
## 🔍 Technical Details
### Assembly Process
1. **Pre-Assembly**: Macro expansion and preprocessing
2. **First Pass**:
    - Symbol table construction
    - Label definition collection
    - Initial syntax validation

3. **Second Pass**:
    - Machine code generation
    - Address resolution
    - External/Entry symbol processing

### Addressing Modes
- **Immediate**: `#value`
- **Direct**: `label`
- **Matrix**: `label[index]`
- **Register**: `r0-r7`

### Supported Instructions
The assembler supports the complete MMN14 instruction set including:
- Arithmetic operations (add, sub, mul, div)
- Logic operations (and, or, xor, not)
- Data movement (mov, cmp)
- Control flow (jmp, bne, jsr, rts)
- System operations (stop)

### Data Directives
- `.data` - Define integer data
- `.string` - Define string data
- `.entry` - Mark symbols as entry points
- `.extern` - Declare external symbols

## 📊 Output Files
### Object File (`.ob`)
Contains the assembled machine code in a specific format with instruction and data sections.
### Entry File (`.ent`)
Lists symbols marked with `.entry` directive and their addresses.
### External File (`.ext`)
Lists references to external symbols and their usage locations.
## 🧪 Example Assembly Code
``` assembly
; Macro definition
mcr m_mcr
    mov r1, r2
    add #5, r1
endmcr

; Code section
MAIN:   mov #3, r1
        m_mcr           ; Macro expansion
        cmp r1, #hello
        bne END
        
DATA:   .data 10, 15, -6
hello:  .string "Hello World"
        .entry MAIN
        .extern printf

END:    stop
```
## 🔨 Development
### Compilation Flags
The project uses strict compilation flags for robust code:
- `-Wall` - All warnings enabled
- `-ansi` - ANSI C compliance
- `-pedantic` - Strict standards compliance
- `-g` - Debug information included

### Code Standards
- ANSI C compatible
- Consistent naming conventions
- Comprehensive error handling
- Modular design with clear separation of concerns

## 🚧 Error Handling
The assembler provides detailed error messages including:
- Line numbers and file names
- Specific error descriptions
- Suggestions for common mistakes
- Multiple error detection in single pass

## 🏗️ Architecture
The project follows a clean, modular architecture:
- **Separation of Concerns**: Each module handles specific functionality
- **Error Propagation**: Centralized error handling system
- **Memory Management**: Careful allocation and deallocation
- **State Management**: Clear data flow between processing stages

## 📝 License
This project is available under the MIT License - see the LICENSE file for details.
## 👨‍💻 Author
Developed as part of systems programming coursework, demonstrating proficiency in:
- C programming and memory management
- Compiler design principles
- Two-pass assembly algorithms
- Macro processing systems
- Error handling and validation
- Modular software architecture

_This assembler demonstrates advanced C programming techniques including complex parsing, symbol table management, and multi-pass compilation algorithms._
