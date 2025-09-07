//testTree.c
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "token.h"
#include "testTree.h"

static Symbol *headptr = NULL;
static Symbol *tailptr = NULL;
static int largestID;
static int currentID;
static char idNum[MAX_TOKEN_LENGTH];
bool isError = false;

/* This function prints a parse tree using preorder traversal */
void testSemantics(node_t *root) {
	/* Initialize global variables */
	largestID = 0;
	currentID = 0;
	idNum[0] = '\0';

	int i = 1;
	traversePreOrder(root, i);

	if (isError == false) {
		printf("Symbol Table:\n");
		printSymbolTable();
	}
}

/* This function traverses the parse tree in preorder traversal */
void traversePreOrder(node_t *root, int level) {
	/* If the node is empty, return to previous call */
	if (root == NULL) {
		return;
	}
	
	/* Output contents of node from tree traversal
	 * Requirement in P2, debugging only for P3 */
	//printf("%*c%c: %s %s\n", level * 2, ' ', root->label, root->token1.string, root->token2.string);

	/* If visiting <X> and there is an identifier token, insert into symbol table */
	if (root->label == 'X') {
		if ((insert(root->token1.string)) != 0) {
			printf("SEMANTICS ERROR:\n");
			printf("\tREDEFINED: \"%s\" (line %d) was previously defined.\n", root->token1.string, root->token1.line);
			isError = true;
		}
	}
	/* If not in <X> and an identifier token is found, verify if it is in the symbol table */
	else {
		if (root->token1.type == IDTk) {
			bool isThere = verify(root->token1.string);
			if (isThere == false) {
				printf("SEMANTICS ERROR:\n");
				printf("\tUNDEFINED: \"%s\" (line %d) was not previously defined.\n", root->token1.string, root->token1.line);
				isError = true;
			}
		}
		else if (root->token2.type == IDTk) {
			bool isThere = verify(root->token2.string);
			if (isThere == false) {
				printf("SEMANTICS ERROR:\n");
				printf("\tUNDEFINED: \"%s\" (line %d) was not previously defined.\n", root->token2.string, root->token2.line);
				isError = true;
			}
		}
	}

	/* Continue tree traversal */
	traversePreOrder(root->child1, level + 1);
	traversePreOrder(root->child2, level + 1);
	traversePreOrder(root->child3, level + 1);
	traversePreOrder(root->child4, level + 1);
}

/* This function prints the symbol table */
void printSymbolTable() {
	Symbol *tempNode = copyTable(headptr);
	while (tempNode != NULL) {
		printf("\t%s\n", tempNode->string);
		tempNode = tempNode->next;
	}
}

/* This function inserts the Identifier string value into the symbol table */
int insert(char *string) {
	bool isThere = verify(string);
	/* If the string is not in the symbol table, insert the string */
	if (isThere == false) {
		/* Create temporary newnode and allocate memory */
		Symbol *newnode;
		if ((newnode =(Symbol *)malloc(sizeof(Symbol))) == NULL) {
			printf("SEMANTICS ERROR: Newnode is NULL.\n");
			exit(1);
		}
		/* Test for identifiers to have increasing numbers at the end of the string. Print error and exit if it fails */
		if ((testID(string)) == false) {
			printf("SEMANTICS ERROR: Identifiers ending in numbers must be greater than previously defined identifiers ending in numbers.\n");
			exit(1);
		}

		/* Copy string to symbol table */
		strcpy(newnode->string, string);
		newnode->next = NULL;
		/* If the symbol table is empty, insert newnode as first item */
		if (headptr == NULL) {
			headptr = newnode;
		}
		/* Else, insert newnode as the next node in the list */
		else {
			tailptr->next = newnode;
		}
		tailptr = newnode;
		return 0;
	}
	/* If the string is already in the symbol table, return 1 for error handling */
	else {
		return 1;
	}
}

/* This function verifies if a specific Identifier string value already exists in the symbol table */
bool verify(char *string) {
	bool isThere = false;
	/* Make copy of symbol table for traversal */
	Symbol *newnode = copyTable(headptr);
	/* Traverse the tree and compare the string with the symbol list. Return true if strcmp is true */
	while (newnode != NULL) {
		if (strcmp(string, newnode->string) == 0) {
			isThere = true;
			break;
		}
		newnode = newnode->next;
	}
	return isThere;
}

/* This function tests for identifiers to have increasing numbers at the end of the string */
bool testID(char *string) {
	bool flag;
	int i;
	int j;
	int k = 0;
	
	/* Read through string and check if character is digit or alpha */
	for (i = 0; i < sizeof(string); i++) {
		/* If character is digit, write to idNum array and increment k count */
		if (isdigit(string[i])) {
			idNum[k] = string[i];
			k++;	
		}
		/* Else if character is alpha, clear idNum array and reset k count to 0 */
		else if (isalpha(string[i])) {
			for (j = 0; j < sizeof(idNum); j++) {
				idNum[j] = '\0';
			}
			k = 0;
		}
	}
	
	/* Set idNum as integer to currentID */
	currentID = atoi(idNum);

	/* Check value of currentID to largestID */
	/* If the identifier does not end in a number, return true */
	if (currentID == 0) {
		flag = true;
	}
	/* If the current ID is greater than the number of the last identifier,
	 * return true and set the new largest ID */
	else if (currentID > largestID) {
		largestID = currentID;
		currentID = 0;
		flag = true;
	}
	/* If the current ID is less than or equal to the number of the last identifier,
	 * return false */
	else if (currentID <= largestID) {
		flag = false;
	}

	/* Clear idNum array */
	for (j = 0; j < sizeof(idNum); j++) {
		idNum[j] = '\0';
	}

	return flag;
}

/* This function copies the current symbol table and returns the copy to the caller */
Symbol *copyTable(Symbol *head) {
	Symbol *newnode;
	if (head == NULL) {
		return NULL;
	}
	else {
		if ((newnode = (Symbol *)malloc(sizeof(Symbol))) == NULL) {
			printf("SEMANTICS ERROR: Newnode is NULL.\n");
			exit(1);
		}
		strcpy(newnode->string, head->string);
		newnode->next = copyTable(head->next);
	}
	return newnode;
}
