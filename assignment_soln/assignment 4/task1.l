%{
#include <stdio.h>

int line_no=1;
int keyword_no=0;
int id_no=0;
int num_no=0;
int op_no=0;
int sep_no=0;

%}

%%
"int"|"if"|"else"|"while"|"return" {
	printf("<KEYWORD, %s>\n", yytext);
	keyword_no++;
}

[a-zA-Z_][a-zA-Z0-9_]* {
	printf("<ID,%s>\n",yytext);
	id_no++;
}

[0-9]+ {
	printf("<NUM, %s>\n", yytext);
	num_no++;
}

"=="|"!="|"<="|">="|"<"|">" {
	printf("<RELOP, %s>\n", yytext);
	op_no++;
}

"+"|"-"|"*"|"/"|"=" {
	printf("<OP,%s>\n",yytext);
	op_no++;
}

";"|","|"("|")"|"{"|"}" {
	printf("<SEP,%s>",yytext);
	sep_no++;
}

\n {
	line_no++;
}

[ \t]+ ;

. {
	printf("<INVALID,%s> at line %d\n", yytext, line_no);	
}

%%

int main(){
	yylex();
	printf("The number of keywords = %d", keyword_no);
	printf("The number of identifiers = %d", id_no);
	printf("The number of numbers = %d", num_no);
	printf("The number of operators = %d, op_no");
	printf("The number of operators = %d, sep_no");
	printf("The total count = %d",keyword_no + id_no + num_no + op_no + sep_no);
}
