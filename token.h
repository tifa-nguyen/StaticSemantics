//token.h
#ifndef TOKEN_H
#define TOKEN_H

/* Max length of tokens + 1 for lookahead */
#define MAX_TOKEN_LENGTH 9

/* Enumeration table of lexical analysis tokens and their corresponding final state values */
typedef enum {
	/* EOF, ID, NUM
	 * Operators and delimiters
	 * Keywords
	 */

	EOFTk = 1000, IDTk = 1001, NUMTk = 1002,
	RELATETk = 1003, ASSIGNTk = 1004, ANDTk = 1005, ADDTk = 1006, XORTk = 1007, PREPROCTk = 1008, MEMBERTk = 1009, LBRACKETTk = 1010, RBRACKETTk = 1011, SemicolTk = 1012,
	BeginTk = 1013, EndTk = 1014, RepeatTk = 1015, IfTk = 1016, ThenTk = 1017, LetTk = 1018, HopTk = 1019, MarkTk = 1020, VarTk = 1021, ReturnTk = 1022, SeeTk = 1023, ScribeTk = 1024, CodeTk = 1025
} tokenID;

/* Token structure for lexical analysis tokens */
typedef struct token_struct {
	tokenID type;
	char string[MAX_TOKEN_LENGTH];
	int line;
} Token;

/* Node structure for parse tree */
typedef struct node {
        char label;		/* Label identifying the function that created the node */
	Token token1;		/* Token 2 stored in node */
	Token token2;		/* Token 2 stored in node */
	
	/* Child nodes stored per node; at most 3-4 nonterminals on the RHS of any production */
	struct node *child1;	/* Child 1 stored per node */
	struct node *child2;	/* Child 2 stored per node */
	struct node *child3;	/* Child 3 stored per node */
	struct node *child4;	/* Child 4 stored per node */
} node_t;

/* Symbol table for static semantics */
typedef struct symbol_table {
	char string[MAX_TOKEN_LENGTH];	/* The identifier being defined */
	struct symbol_table *next;	/* The next node of the symbol table */
} Symbol;

#endif
