#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void header(char *, FILE *, char *);
void comment(char **);
void macro(char *, FILE *);
void replace(char *, FILE *);
int is_identifier(char);
