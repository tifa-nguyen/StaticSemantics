CS 4280 P3: Static Semantics
Due November 28, 2021

DESCRIPTION
	This program will take a file to parse and build a preorder tree based on a pre-defined BNF and lexical definition.
	During the parse and tree building process, the program will check static semantics assuming global scope through
	the use of a symbol table.

USAGE
	1. Type 'make' to create the program, statSem.
	2. Type './statSem' to run the program.
	   a. Type './statSem [file]', where [file] is the optional argument containing the filename
	      to be parsed by the program.
	   b. File redirection can be used to open the contents of [file] by typing './statSem < [file]'.
	   c. If neither a or b are used, enter the file to open within the program.
	3. Type 'make clean' to remove the executables and object files.

ISSUES & COMMENTS
	- Extra credit option implemented into program.
	- P2_test5.txt to P2_test8.txt test files will test with extra credit option in mind.
