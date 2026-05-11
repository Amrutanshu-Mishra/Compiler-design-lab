%{
#include "parser.tab.h"
%}

%%
[0-9]+     {return NUMBER;}
"+"        {return '+';}
"-"        {return '-';}
"*"        {return '*';}
"/"        {return '/';}
"("        {return '(';}
")"        {return ')';}

[ \t\n]    ;   /*ignore whitespaces*/

.          {return yytext[0];}

%%

int yywrap()
{
     return 1;
}
