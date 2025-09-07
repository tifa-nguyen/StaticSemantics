//parser.h
#ifndef PARSER_H
#define PARSER_H

node_t *parser(FILE *);
node_t *S();
node_t *B();
node_t *X();
node_t *U();
node_t *M();
node_t *H();
node_t *R();
node_t *C();
node_t *A();
node_t *W();
node_t *I();
node_t *G();
node_t *E();
node_t *D();
node_t *F();
node_t *Z();
node_t *getNode(char);
void error(char *);

#endif
