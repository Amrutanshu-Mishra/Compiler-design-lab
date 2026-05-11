%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int line_no = 1;

/* Symbol Table */
struct Symbol {
    char name[50];
    int line_no;
};

struct SymbolTable {
    struct Symbol *table;
    int size;
    int capacity;
};

struct SymbolTable symtab;

void initSymbolTable(struct SymbolTable *st) {
    st->size = 0;
    st->capacity = 10;
    st->table = (struct Symbol *)malloc(st->capacity * sizeof(struct Symbol));
}

int lookup(struct SymbolTable *st, const char *name) {
    for (int i = 0; i < st->size; i++)
        if (strcmp(st->table[i].name, name) == 0)
            return i;
    return -1;
}

void insert(struct SymbolTable *st, const char *name, int line_no) {
    if (lookup(st, name) != -1) return;

    if (st->size == st->capacity) {
        st->capacity *= 2;
        st->table = (struct Symbol *)realloc(
            st->table, st->capacity * sizeof(struct Symbol));
    }

    strcpy(st->table[st->size].name, name);
    st->table[st->size].line_no = line_no;
    st->size++;
}

void printSymbolTable(struct SymbolTable *st) {
    printf("\nSymbol Table\n");
    printf("Name\tLine No\n");
    for (int i = 0; i < st->size; i++)
        printf("%s\t%d\n", st->table[i].name, st->table[i].line_no);
}
%}

%%
"//".*                          ;
"/*"([^*]|\*+[^*/])*\*+"/"      ;

"int"|"if"|"else"|"while"|"return" {
    printf("<KEYWORD, %s>\n", yytext);
}

[a-zA-Z_][a-zA-Z0-9_]* {
    printf("<ID, %s>\n", yytext);
    insert(&symtab, yytext, line_no);
}

[0-9]+ {
    printf("<NUM, %s>\n", yytext);
}

"=="|"!="|"<="|">="|"<"|">" {
    printf("<RELOP, %s>\n", yytext);
}

"+"|"-"|"*"|"/"|"=" {
    printf("<OP, %s>\n", yytext);
}


";"|","|"("|")"|"{"|"}" {
    printf("<SEP, %s>\n", yytext);
}

\r?\n { line_no++; }

[ \t]+ ;


. {
    printf("<INVALID, %s> at line %d\n", yytext, line_no);
}
%%
int main() {
    initSymbolTable(&symtab);
    yylex();
    printSymbolTable(&symtab);
    return 0;
}
