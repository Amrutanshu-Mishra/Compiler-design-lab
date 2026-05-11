%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void yyerror(const char *s);
int yylex();
%}

%union {
    char* str;
}

%token ARTICLE BOOK INPROC
%token AUTHOR TITLE JOURNAL YEAR PAGES VOLUME PUBLISHER EDITOR SERIES
%token LBRACE RBRACE COMMA EQUAL
%token <str> TEXT NUMBER

%%

start:
    entries
    ;

entries:
    entries entry
    | entry
    ;

entry:
    article
    | book
    | inproc
    ;

article:
    ARTICLE LBRACE TEXT COMMA fields RBRACE
    {
        printf("</ARTICLE>\n");
    }
    ;

book:
    BOOK LBRACE TEXT COMMA fields RBRACE
    {
        printf("</BOOK>\n");
    }
    ;

inproc:
    INPROC LBRACE TEXT COMMA fields RBRACE
    {
        printf("</INPROCEEDINGS>\n");
    }
    ;

fields:
    fields field
    | field
    ;

field:
    AUTHOR EQUAL LBRACE TEXT RBRACE COMMA
        { printf("<author>%s</author>\n", $4); }
    | TITLE EQUAL LBRACE TEXT RBRACE COMMA
        { printf("<title>%s</title>\n", $4); }
    | JOURNAL EQUAL LBRACE TEXT RBRACE COMMA
        { printf("<journal>%s</journal>\n", $4); }
    | YEAR EQUAL NUMBER COMMA
        { printf("<year>%s</year>\n", $3); }
    | PAGES EQUAL NUMBER COMMA
        { printf("<page>%s</page>\n", $3); }
    | VOLUME EQUAL NUMBER COMMA
        { printf("<volume>%s</volume>\n", $3); }
    | PUBLISHER EQUAL LBRACE TEXT RBRACE COMMA
        { printf("<publisher>%s</publisher>\n", $4); }
    | EDITOR EQUAL LBRACE TEXT RBRACE COMMA
        { printf("<editor>%s</editor>\n", $4); }
    | SERIES EQUAL LBRACE TEXT RBRACE COMMA
        { printf("<series>%s</series>\n", $4); }
    ;

%%

void yyerror(const char *s) {
    printf("Syntax Error: %s\n", s);
}

int main() {
    printf("<document>\n");
    yyparse();
    printf("</document>\n");
    return 0;
}