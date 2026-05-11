%option noyywrap

%{
#include <stdio.h>
#include <string.h>

char symtab[100][50];
int symcount = 0;

int lookup(char *s)
{
    for (int i = 0; i < symcount; i++)
        if (strcmp(symtab[i], s) == 0)
            return i;
    return -1;
}

void insert(char *s)
{
    if (lookup(s) == -1)
        strcpy(symtab[symcount++], s);
}
%}

letter      [A-Za-z_]
digit       [0-9]
id          {letter}({letter}|{digit})*
intconst    {digit}+
floatconst  {digit}+"."{digit}+
ws          [ \t\n]+

%%

{ws} ;

"int"|"float"|"char"|"double"|"if"|"else"|"while"|"for"|"return"|"break"|"continue"|"void" { printf("<KEYWORD, %s>\n", yytext); }

"=="|"!="|"<="|">="|"&&"|"||"|"+"|"-"|"*"|"/"|"="|"<"|">"|"!" { printf("<OPERATOR, %s>\n", yytext); }

{floatconst} { printf("<CONSTANT, %s>\n", yytext); }
{intconst}   { printf("<CONSTANT, %s>\n", yytext); }

{id} { printf("<IDENTIFIER, %s>\n", yytext); insert(yytext); }

. ;

%%

int main(int argc, char *argv[])
{
    if (argc > 1)
    {
        yyin = fopen(argv[1], "r");
        if (!yyin)
        {
            perror("File error");
            return 1;
        }
    }

    yylex();

    printf("\n----- SYMBOL TABLE -----\n");
    printf("Index\tIdentifier\n");
    for (int i = 0; i < symcount; i++)
        printf("%d\t%s\n", i + 1, symtab[i]);

    return 0;
}

