%option noyywrap

%{
#include <stdio.h>
%}

%x COMMENT

%%

"//".*              ;

"/*"                { BEGIN(COMMENT); }

<COMMENT>"*/"       { BEGIN(INITIAL); }

<COMMENT>.|\n       ;

.|\n                { putchar(yytext[0]); }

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
    return 0;
}

