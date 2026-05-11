%{
#include "y.tab.h"
%}

%%
"@ARTICLE"        return ARTICLE;
"@BOOK"           return BOOK;
"@INPROCEEDINGS"  return INPROC;

"author"          return AUTHOR;
"title"           return TITLE;
"journal"         return JOURNAL;
"year"            return YEAR;
"pages"|"page"    return PAGES;
"volume"          return VOLUME;
"publisher"       return PUBLISHER;
"editor"          return EDITOR;
"series"          return SERIES;

"{"               return LBRACE;
"}"               return RBRACE;
","               return COMMA;
"="               return EQUAL;

[0-9]+            { yylval.str = strdup(yytext); return NUMBER; }
[A-Za-z ]+        { yylval.str = strdup(yytext); return TEXT; }

[ \t\n]           ;  // ignore spaces

.                 { printf("Lexical Error: %s\n", yytext); }

%%