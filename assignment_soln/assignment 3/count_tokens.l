%option noyywrap

%{
#include <stdio.h>

int keyword_count = 0;
int identifier_count = 0;
int operator_count = 0;
int constant_count = 0;
%}

letter      [A-Za-z_]
digit       [0-9]
id          {letter}({letter}|{digit})*
intconst    {digit}+
floatconst  {digit}+"."{digit}+
ws          [ \t\n]+

%%

{ws}        ;

"int"|"float"|"char"|"double"|"if"|"else"|"while"|"for"|"return"|"break"|"continue"|"void" { keyword_count++; }

"=="|"!="|"<="|">="|"&&"|"||"|"+"|"-"|"*"|"/"|"="|"<"|">"|"!" { operator_count++; }

{floatconst} { constant_count++; }
{intconst}   { constant_count++; }

{id}         { identifier_count++; }

.            ;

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

    printf("Number of keywords    = %d\n", keyword_count);
    printf("Number of identifiers = %d\n", identifier_count);
    printf("Number of operators   = %d\n", operator_count);
    printf("Number of constants   = %d\n", constant_count);

    return 0;
}
