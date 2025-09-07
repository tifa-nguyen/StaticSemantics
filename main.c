//main.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "token.h"
#include "parser.h"
#include "testTree.h"

/* Global variables */
char *prgmName = NULL;

void help(void);

int main(int argc, char* argv[]) {
	/* Initial variables and initializations */
	int option;
	FILE *fptr = NULL;
	FILE *ftemp = NULL;
	char *fileTemp = "temp.txt";
	char buffer[1024];

	/* Set program name for error handling messages */
	prgmName = argv[0];

        /* Switch Case for getopt */
	while ((option = getopt(argc, argv, "h")) != -1) {
		switch(option) {
			case 'h':
			help();
			exit(0);
		case '?':
			fprintf(stderr, "Invalid option. Type %s -h for usage help.\n", argv[0]);
			exit(1);
		default:
			break;
		}
	}

	/* Create empty node_t called root */
	node_t *root = NULL;

	/* Check number of arguments */
	/* If 3 or more arguments, print error and exit */
	if (argc >= 3) {
		fprintf(stderr, "Fatal: Improper usage\n");
		help();
		exit(1);
	}
	/* If exactly 2 arguments, use argument as filename to open */
	else if (argc == 2) {
		/* Open argv[1] in read and assign to fptr. If fptr is empty, print error and exit. */
		if ((fptr = fopen(argv[1], "r")) == NULL) {
			fprintf(stderr, "Error: File could not be opened or does not exist.\n");
			exit(1);
		}
		
		/* Call to parser() with fptr */
		root = parser(fptr);

		/* When parser is complete, close fptr */
		fclose(fptr);
	}
	else if (argc == 1) {   // If 1 argument, get filename input from stdin until EOF
		do {
			scanf("%s", buffer);
		} while (feof(stdin));

		/* Create tempory file with contents of buffer */
		ftemp = fopen(fileTemp, "w");
		fprintf(ftemp, "%s", buffer);
		fclose(ftemp);
		
		/* If the string from buffer is a filename, open file and process fptr */
		if ((fptr = fopen(buffer, "r")) != NULL) {
			/* Call to parser() with fptr */
			root = parser(fptr);

			/* When parser is complete, close fptr */
			fclose(fptr);
		}
		/* If the string from buffer is not a filename, process stdin */
		else {
			/* Copy stdin to fptr and open fileTemp to append */
			fptr = stdin;
			/* If ftemp is empty, print error and exit */
			if ((ftemp = fopen(fileTemp, "a")) == NULL) {
				fprintf(stderr, "Error: File could not be opened or does not exist.\n");
				exit(1);
			}

			/* Write remainder of stdin in fptr to ftemp */
			char c = fgetc(fptr);
			while (c != EOF) {
				fputc(c, ftemp);
				c = fgetc(fptr);
			}

			/* Close ftemp and fptr */
			fclose(ftemp);
			fclose(fptr);

			/* Reopen ftemp for reading */
			ftemp = fopen(fileTemp, "r");

			/* Call to parser() with ftemp */
			root = parser(ftemp);

			/* When parser is complete, close ftemp and remove fileTemp */
			fclose(ftemp);
		}
	}

	/* Using preorder traversal of the parse tree, test the semantics of the parse tree and print if no semantics error */
	testSemantics(root);
	
	return 0;
}

/* This function prints a help message to screen */
void help(void) {
	printf("Usage:\n");
	printf("   %s [filename]", prgmName);
	printf("\nOptions:\n");
	printf("   -h		display help message and exit\n");
	printf("\n");
	printf("filename	optional source filename to scan from\n");
	printf("		file redirection is supported with filename\n");
}
