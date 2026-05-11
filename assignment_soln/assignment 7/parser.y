%{
#include <stdio.h>
#include <stdlib.h>
%}
%token NUMBER
%%
expr : expr '+' term
     | expr '-' term
     | term
     ;

term : term '*' factor
     | term '/' factor
     | factor
     ;

factor : '(' expr ')'
     | NUMBER
     ;
%%

int main()
{
     printf("Enter␣expression:\n");
     if(yyparse()==0)
          printf("Parsing␣successful\n");
     return 0;
}

int yyerror(char *s)
{
     printf("Syntax Error\n");
     return 0;
}