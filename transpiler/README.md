# Two way transpiler between PHP and Python

FIT BUT Brno, academic year 2024/2025  
**Author:** Marek Halamka  
**Login:** xhalam16  
Practical part of **bachelor thesis**  
**Language:** C++  
**Standard:** C++17  
**Date**: May 2025

## Description

This project is a two-way transpiler between subsets of PHP and Python. The transpiler, unlike other tools, also performs **semantic analysis** and **type checking**, achieved using the  
**type inference** technique. The transpiler is designed to be extensible, allowing for the addition of new features and support for other languages in the future.

The newly created languages **Sub(PHP)** and **Sub(Python)** preserve basic constructs of the original languages, but are simplified to make the transpiler easier to implement.
They **require** static typing in specific constructors, such as function definitions and parameter declarations (this is different from the original languages).

The transpiler preserves **non-inline comments** from the original languages. The target code also follows **custom**, but **conventional** formatting rules.

As regular compilers, the transpiler consists of several phases. Used technique is **syntax driven translation**. The phases are:

0. **Preprocessing** - this is heavily dependent on the source language. The PHP preprocessor handles _PHP tags_ (removal, merging) and _require_ directives (code inclusion). The Python preprocessor handles _whitespaces_.

1. **Lexical analysis** - this phase is responsible for tokenizing the input code. The lexer uses regular expressions to identify tokens and their types.
2. **Parsing** - analyzes the token stream and validates the syntax of the input code based on the specified grammar rules. Communicates with **Semantic analysis** to build
   the _AST_ (Abstract Syntax Tree) and fill the _symbol tables_.
3. **Semantic analysis** - performs semantic actions and checks. Semantic actions mean building the _AST_ and **managing symbol tables**.
   Semantic checks include various actions, like type checking (using type inference), scope resolution, declaration checks and more. The checks are performed on the built _AST_ and _symbol tables_.
4. **Code generation** - generates the target code from the intermediate representation (in our case, the _AST_) of the source code.

For more theoretical details, please refer to the **theoretical thesis**.

## Content structuring

The project is structured into several directories, each serving a specific purpose:

- `doc` - contains `Doxyfile` and holds the generated documentation. More on generating documentation below.
- `examples` - contains some usage examples of the transpiler
- `grammars` - contains files with grammar definitions for the newly created languages Sub(PHP) and Sub(Python). The grammars are in `BNF` format.
- `obj` - this is where the generated files during building are stored. Created automatically.
- `src` - contains source code files of the transpiler.

  - `src/includes/*` - contains header files
  - `src/modules/*` - contains modules (corresponding header file implementations)
  - `src/templates/*` - contains implementations for `template` C++ constructs
  - The content is further structured into subdirectories, each corresponding to a specific phase of the transpiler, or used data structure.
  - `src/main.cpp` - main entry point of the application

- `tests` - contains test sets for validating the correct functionality of the transpiler.
  Some tests validate the correctness of the transpilation process, while others check if the transpiler can correctly detect errors in the source code.  
  They are divided into two subdirectories:
  - `tests/php2py` - contains tests for cases where the source code is in PHP
  - `tests/py2php` - contains tests for cases where the source code is in Python
  - `tests/runtest.sh` - script for running the tests. More on running the tests below.
- `Makefile` - provides various `make` commands for managing the project. Commands are described below.
- `README.md` - this file
- `phpy_transpiler` - prebuilt executable program. Built using `Apple clang version 16.0.0`.

## Makefile commands

<span style="color: red">**NOTE**</span> The `make` commands are designed to be run from the project root. Also the `Makefile` was developed using `GNU Make`, so be cautious when using other `make` implementations.

- `make` - builds the project. The executable is called `phpy_transpiler` and is created in the root directory of the project. Object files are generated into the `obj` directory.
- `make tests` - runs **ALL** tests.
- `make tests_php` - runs **ALL** tests where the source code is in PHP.
- `make tests_python` - runs **ALL** tests where the source code is in Python.
- `make test LANG=<lang> NUM=<num>` - runs a specific test. The `LANG` parameter specifies the language of the source code (PHP or Python) and the `NUM` parameter specifies the number of the test.  
  For example, `make test LANG=php NUM=1` runs the first test in the PHP test set.

- `make clean` - removes all object files and the executable. Also removes any log files
  created during tests.
- `make tree` - generates AST in PDF based on generated `ast.dot` file that is automatically created (in project root) when the transpilation process finishes. Resulting PDF is called `ast.pdf` and is also created in the project root.
- `make doc` - generates documentation using `Doxygen`. The generated documentation is stored in the `doc` directory. See more on `Doxygen` tool here: [Doxygen](https://www.doxygen.nl/index.html).

## How to run

<span style="color: red">**NOTE:**</span> The transpiler is designed to be run from the root directory of the project. The reason is that it injects the grammar files (`grammars` folder) from the source code, and paths relative to the project root are used.

Following CLI arguments are supported:

```
./phpy_transpiler [-i source_file] [-o output_file] [--from (php|python)] [--to (php|python)] [--verbose]
```

Where:

- The order of the arguments does not matter.
- `-i` - specifies the input file. If not specified, or its equal to `-` or `stdin`, the input is read from standard input.
- `-o` - specifies the output file. If not specified, a new file called `output.(php|py)` is created in the project root directory and the output is written there. The file extension is determined by the target language.
- `--from` - specifies the source language, if it cannot be determined automatically. Possible values are `php` or `python`. If not specified, the program tries to determine the language based on the _input_ or _output_ file extension or the `--to` argument (where it takes the opposite value).
- `--to` - specifies the target language. Same as `--from`, possible values are `php` or `python`. If not specified, the program tries to determine it by the _output_ or _input_ file extension or the `--from` argument (where it takes the opposite value).
- `--verbose` - enables verbose mode. In this mode, the transpiler prints additional debug statements to the standard output. This mode is useful for debugging and understanding the transpilation process.
- `-h` or `--help` - prints help message and exits.

### Example on how to run

```
./phpy_transpiler -i examples/someExample.php
```

In this case, the languages get automatically determined (PHP as source and Python as target) and the output is written to `output.py` in the project root directory.

```
./phpy_transpiler -i examples/someExample.py -o myOutput --verbose
```

Now the input language is infered as Python and the target language is therefore PHP.
The output is written to provided `myOutput` file. The transpiler also prints additional debug statements to the standard output.

```
./phpy_transpiler -i myInput -o myOutput --from php
```

The `--from` argument here is needed, otherwise the program would not know the input/output languages.

## Tests

As mentioned above, the tests are divided into two sets, one for PHP and one for Python.
You can run tests using the `make tests` (to run **ALL** tests) or `make tests_php` or `make tests_python` commands for specific language tests.

You can also run specific test using the `make test LANG=<lang> NUM=<num>` command, where `LANG` is the language of the source code (PHP or Python) and `NUM` is the number of the test.
This just calls the script `tests/runtest.sh` with specified parameters, which are:

- `LANG` - language of the source code (`php` or `php` or `all`)
- `NUM` - number of the test (the test number is in the folder name, xx-testname). This option cannot be used with `LANG=all`.

<span style="color: red">**NOTE:**</span> The script `tests/runtest.sh` is expected to be run from the root directory of the project. Developed and tested on `bash`, so be cautious when using other shells.

Each test folder either contains a file called `expected_output` or `expected_code`.
In the first case, the transpiler is expected to produce the same output as in the `expected_output` file. Error code `0` is assumed.  
In the second case, the transpiler is expected to produce the same code as in the `expected_code` file.  
Testing input is always located in the `input.(py|php)` file. Some tests, especially those that check for errors, contain multiple input files. In that case the test is successful if <span style="color: red">**ALL**</span> of the input files produce the same code as `expected_code` or the same output as `expected_output`.

## Error codes

Transpiler can return various error codes based on the result of the process.
The error codes are:

- `0` - success
- `1` - invalid arguments (invalid command line arguments)
- `10` - Preprocessing error (heavily language dependent), but includes things like invalid PHP tags, included file not found, etc.
- `20` - Lexical error (invalid token)
- `30` - Parsing error (invalid syntax)
  - `31` - Indentation error (Python only)
- `40` - General semantic error
  - `41` - Name error (undefined symbol)
  - `42` - Type error (invalid type operation against the language type system)
  - `43` - Value error (invalid value in specific context), like non-assignable left-hand side, division by zero, etc.
  - `44` - Argument error (invalid number of arguments in function/method call)
  - `45` - Encapsulation error (invalid access to class members)
  - `46` - Redefinition error (redefinition of symbol)
  - `47` - Return error (missing/extra return statement)
- `50` - Code generation error (rarely used, typically when code gen does not support specific construct)
- `99` - General error (bad usage, usually does not happen during run, but rather during debugging)
- `100` - Internal error (error out of the transpiler's control, like memory allocation failure, etc.)

## Final notes
The transpiler was tested successfully on `merlin@fit.vutbr.cz` server, and on local machine with `macOS Sequoia 15.3.2`.
