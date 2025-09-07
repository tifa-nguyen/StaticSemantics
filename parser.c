//parser.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "token.h"
#include "parser.h"
#include "scanner.h"

/* Global variables */
Token token;
FILE *data = NULL;
char *tokName;

/* Declare token names for printing description to screen */
char *tokenNames[] = {
	"EOF", "Identifier", "Number", "Relation", "Assignment", "And", "Add", "XOR", "Preprocessor", "Member", "Left Bracket", "Right Bracket", "Semicolon",
	"Begin", "End", "Repeat", "If", "Then", "Let", "Hop", "Mark", "Var", "Return", "See", "Scribe", "Code"
};

/* This function is the main call to the parser */
node_t *parser(FILE *input) {
	tokName = (char *)malloc(sizeof(char));
	node_t *root;
	data = input;
	
	token = scanner(data);

	root = S();

	free(tokName);

	/* If token is EOFTk */
	if (token.type == EOFTk) {
		/* Continue */
	}
	else {
		/* Else, print error message and exit */
		printf("PARSER ERROR: Line %d Value: %s	Token: %s\n", token.line, token.string, tokenNames[token.type - 1000]);
		exit(1);
	}
	return root;
}

/* Starting nonterminal */
node_t *S() {
	node_t *p = getNode('S');
	strcpy(tokName, "Code");
	if (token.type == CodeTk) {				/* Code */
		/* Token is Keyword; Do not store */
		token = scanner(data);
		p->child1 = R();				/* <R> */
		p->child2 = B();				/* <B> */
		return p;
	}
	else {
		error("S");
	}
	return p;
}

/* Nonterminal B */
node_t *B() {
	node_t *p = getNode('B');
	strcpy(tokName, "Begin");
	if (token.type == BeginTk) {				/* Begin */
		/* Token is Keyword; Do not store */
		token = scanner(data);
		p->child1 = X();				/* <X> */
		p->child2 = C();				/* <C> */
		p->child3 = U();				/* <U> */
		strcpy(tokName, "End");
		if (token.type == EndTk) { 			/* End */
			/* Token is Keyword; Do not store */
			token = scanner(data);
			return p;
		}
		else {
			error("B");
		}
	}
	else {
		error("B");
	}
	return p;
}

/* Nonterminal X */
node_t *X() {
	node_t *p = getNode('X');
	strcpy(tokName, "NULL or Var");
	if (token.type == VarTk) {				/* Var */
		/* Token is Keyword; Do not store */
		token = scanner(data);
		strcpy(tokName, "Identifier");
		if (token.type == IDTk) {			/* Identifier */
			/* Token is Identifier; Store token */
			p->token1 = token;
			token = scanner(data);
			strcpy(tokName, ".");
			if (token.type == MEMBERTk) {		/* . */
				/* Token is Operator; Store token */
				p->token2 = token;
				token = scanner(data);
			}
			else {
				error("X");
			}
			p->child1 = X();			/* <X> */
			return p;
		}
		else {
			error("X");
		}
	}
	else {							/* NULL */
		return NULL;
	}
	return p;
}

/* Nonterminal U */
node_t *U() {
	node_t *p = getNode('U');
	strcpy(tokName, ".");
	if (token.type == MEMBERTk) {				/* . */
		/* Token is Operator; Store token */
		p->token1 = token;
		token = scanner(data);
		return p;
	}
	else {
		p->child1 = X();				/* <X> */
		p->child2 = C();				/* <C> */
		strcpy(tokName, ":&");
		if (token.type == ANDTk) {			/* :& */
			/* Token is Operator; Store token */
			token = scanner(data);
			return p;
		}
		else {
			error("U");
		}
	}
	return p;
}

/* Nonterminal M */
node_t *M() {
	node_t *p = getNode('M');
	p->child1 = H();					/* <H> */
	if (token.type == ADDTk) {				/* + */
		/* Token is Operator; Store token */
		p->token1 = token;
		token = scanner(data);
		p->child2 = M();				/* <M> */
		return p;
	}
	else if (token.type == XORTk) {				/* ^ */
		/* Token is Operator; Store token */
		p->token1 = token;
		token = scanner(data);
		p->child2 = M();				/* <M> */
		return p;
	}
	else {
		return p;
	}
	return p;
}

/* Nonterminal H */
node_t *H() {
	node_t *p = getNode('H');
	if (token.type == PREPROCTk) {				/* # */
		/* Token is Operator; Store token */
		p->token1 = token;
		token = scanner(data);
		p->child1 = R();				/* <R> */
		return p;
	}
	else {
		p->child1 = R();				/* <R> */
		return p;
	}
	return p;
}

/* Nonterminal R */
node_t *R() {
	node_t *p = getNode('R');
	strcpy(tokName, "Identifier or Number");
	if (token.type == IDTk) {				/* Identifier */
		/* Token is Identifier; Store token */
		p->token1 = token;
		token = scanner(data);
		return p;
	}
	else if (token.type == NUMTk) {				/* Number */
		/* Token is Number; Store token */
		p->token1 = token;
		token = scanner(data);
		return p;
	}
	else {
		error("R");
	}
	return p;
}

/* Nonterminal C */
node_t *C() {
	node_t *p = getNode('C');
	strcpy(tokName, "Keyword");
	if (token.type == SeeTk) {				/* See */
		/* Token is Keyword; Do not store */
		p->child1 = A();				/* <A> */
		if (token.type == SemicolTk) {			/* ; */
			/* Token is Operator; Store token */
			p->token1 = token;
			token = scanner(data);
			return p;
		}
	}
	else if (token.type == ScribeTk) {			/* Scribe */
		/* Token is Keyword; Do not store */
		p->child1 = W();				/* <W> */
		if (token.type == SemicolTk) {			/* ; */
			/* Token is Operator; Store token */
			p->token1 = token;
			token = scanner(data);
			return p;
		}
	}
	else if (token.type == BeginTk) {			/* Begin */
		/* Token is Keyword; Do not store */
		p->child1 = B();				/* <B> */
		return p;
	}
	else if (token.type == IfTk) {				/* If */
		/* Token is Keyword; Do not store */
		p->child1 = I();				/* <I> */
		return p;
	}
	else if (token.type == RepeatTk) {			/* Repeat */
		/* Token is Keyword; Do not store */
		p->child1 = G();				/* <G> */
		return p;
	}
	else if (token.type == LetTk) {				/* Let */
		/* Token is Keyword; Do not store */
		p->child1 = E();				/* <E> */
		if (token.type == SemicolTk) {			/* ; */
			/* Token is Operator; Store token */
			p->token1 = token;
			token = scanner(data);
			return p;
		}
	}
	else if (token.type == MarkTk) {			/* Mark */
		/* Token is Keyword; Do not store */
		p->child1 = D();				/* <D> */
		return p;
	}
	else if (token.type == HopTk) {				/* Hop */
		/* Token is Keyword; Do not store */
		p->child1 = F();				/* <F> */
		return p;
	}
	else {
		error("C");
	}
	return p;
}

/* Nonterminal A */
node_t *A() {
	node_t *p = getNode('A');
	strcpy(tokName, "See");
	if (token.type == SeeTk) {				/* See */
		/* Token is Keyword; Do not store */
		token = scanner(data);
		strcpy(tokName, "Identifier or Number");
		if (token.type == IDTk) {			/* Identifier */
			/* Token is Identifier; Store token */
			p->token1 = token;
			token = scanner(data);
			return p;
		}
		else if (token.type == NUMTk) {			/* Number */
			/* Token is Number; Store token */
			p->token1 = token;
			token = scanner(data);
			return p;
		}
		else {
			error("A");
		}
	}
	else {
		error("A");
	}
	return p;
}

/* Nonterminal W */
node_t *W() {
	node_t *p = getNode('W');
	strcpy(tokName, "Scribe");
	if (token.type == ScribeTk) {				/* Scribe */
		/* Token is Keyword; Do not store */
		token = scanner(data);
		p->child1 = M();				/* <M> */
		return p;
	}
	else {
		error("W");
	}
	return p;
}

/* Nonterminal I */
node_t *I() {
	node_t *p = getNode('I');
	strcpy(tokName, "If");
	if (token.type == IfTk) {				/* If */
		/* Token is Keyword; Do not store */
		token = scanner(data);
		strcpy(tokName, "Left Bracket");
		if (token.type == LBRACKETTk) {			/* [ */
			/* Token is Operator; Store token */
			p->token1 = token;
			token = scanner(data);
			p->child1 = M();			/* <M> */
			p->child2 = Z();			/* <Z> */
			p->child3 = M();			/* <M> */
			strcpy(tokName, "Right Bracket");
			if (token.type == RBRACKETTk) {		/* ] */
				/* Token is Operator; Store token */
				p->token2 = token;
				token = scanner(data);
				p->child4 = B();		/* <B> */
				return p;
			}
			else {
				error("I");
			}
		}
		else {
			error("I");
		}
	}
	else {
		error("I");
	}
	return p;
}

/* Nonterminal G */
node_t *G() {
	node_t *p = getNode('G');
	strcpy(tokName, "Repeat");
	if (token.type == RepeatTk) {				/* Repeat */
		/* Token is Keyword; Do not store */
		token = scanner(data);
		strcpy(tokName, "Left Bracket");
		if (token.type == LBRACKETTk) {			/* [ */
			/* Token is Operator; Store token */
			p->token1 = token;
			token = scanner(data);
			p->child1 = M();			/* <M> */
			p->child2 = Z();			/* <Z> */
			p->child3 = M();			/* <M> */
			strcpy(tokName, "Right Bracket");
			if (token.type == RBRACKETTk) {		/* ] */
				/* Token is Operator; Store token */
				p->token2 = token;
				token = scanner(data);
				p->child4 = C();		/* <C> */
				return p;
			}
			else {
				error("G");
			}
		}
		else {
			error("G");
		}
	}
	else {
		error("G");
	}
	return p;
}

/* Nonterminal E */
node_t *E() {
	node_t *p = getNode('E');
	strcpy(tokName, "Let");
	if (token.type == LetTk) {				/* Let */
		/* Token is Keyword; Do not store */
		token = scanner(data);
		strcpy(tokName, "Identifier");
		if (token.type == IDTk) {			/* Identifier */
			/* Token is Identifier; Store token */
			p->token1 = token;
			token = scanner(data);
			p->child1 = M();			/* <M> */
			return p;
		}
		else {
			error("E");
		}
	}
	else {
		error("E");
	}
	return p;
}

/* Nonterminal D */
node_t *D() {
	node_t *p = getNode('D');
	strcpy(tokName, "Mark");
	if (token.type == MarkTk) {				/* Mark */
		/* Token is Keyword; Do not store */
		token = scanner(data);
		strcpy(tokName, "Identifier");
		if (token.type == IDTk) {			/* Identifier */
			/* Token is Identifier; Store token */
			p->token1 = token;
			token = scanner(data);
			return p;
		}
		else {
			error("D");
		}
	}
	else {
		error("D");
	}
	return p;
}

/* Nonterminal F */
node_t *F() {
	node_t *p = getNode('F');
	strcpy(tokName, "Hop");
	if (token.type == HopTk) {				/* Hop */
		/* Token is Keyword; Do not store */
		token = scanner(data);
		strcpy(tokName, "Identifier");
		if (token.type == IDTk) {			/* Identifier */
			/* Token is Identifier; Store token */
			p->token1 = token;
			token = scanner(data);
			return p;
		}
		else {
			error("F");
		}
	}
	else {
		error("F");
	}
	return p;
}

/* Nonterminal Z */
node_t *Z() {
	node_t *p = getNode('Z');
	strcpy(tokName, "Relation or Assignment");
	if (token.type == RELATETk) {				/* :< */
		/* Token is Operator; Store token */
		p->token1 = token;
		token = scanner(data);
		return p;
	}
	else if (token.type == ASSIGNTk) {			/* := */
		/* Token is Operator; Store token */
		p->token1 = token;
		token = scanner(data);
		return p;
	}
	else {
		error("Z");
	}
	return p;
}

/* This function creates and initializes a node with the label of the function creating the node */
node_t *getNode(char label) {
	/* Create and allocate memory for a node */
	node_t *node = (node_t *)malloc(sizeof(node_t));

	/* Copy the label of the function creating the node */
	node->label = label;
	
	Token *tempToken1 = malloc(sizeof(Token));
	Token *tempToken2 = malloc(sizeof(Token));

	/* Initialize the tokens and child nodes */
	node->token1 = *tempToken1;
	node->token2 = *tempToken2;

	node->child1 = NULL;
	node->child2 = NULL;
	node->child3 = NULL;
	node->child4 = NULL;

	return node;
}

void error(char *func) {
	char *funcName = (char *)malloc(sizeof(char));
	strcpy(funcName, func);
	strcat(funcName, "()");
	printf("PARSER ERROR: %s: Token was not a \"%s\". [Line %d | Value: %s | Token: %s]\n", funcName, tokName, token.line, token.string, tokenNames[token.type - 1000]);
	free(funcName);
	free(tokName);
	exit(1);
}
