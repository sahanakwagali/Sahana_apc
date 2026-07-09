#ifndef VALIDATE_H
#define VALIDATE_H

#define SUCCESS 0
#define FAILURE -1

int validate_cla(int argc, char *argv[]);
int validate_operand(char *str);
int validate_operator(char op);

#endif