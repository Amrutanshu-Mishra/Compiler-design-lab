%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex();
void yyerror(char *s);

/* ---------- TEMP VARIABLE ---------- */
int tempCount = 0;

char* newTemp() {
    char *t = (char*)malloc(10);
    sprintf(t, "t%d", tempCount++);
    return t;
}

/* ---------- SYNTAX TREE ---------- */
typedef struct Node {
    char value[10];
    struct Node *left, *right;
} Node;

Node* createLeaf(char *val) {
    Node* n = (Node*)malloc(sizeof(Node));
    strcpy(n->value, val);
    n->left = n->right = NULL;
    return n;
}

Node* createNode(char *op, Node *l, Node *r) {
    Node* n = (Node*)malloc(sizeof(Node));
    strcpy(n->value, op);
    n->left = l;
    n->right = r;
    return n;
}

/* ---------- TREE PRINT ---------- */
void preorder(Node* root) {
    if (!root) return;
    printf("%s ", root->value);
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    printf("%s ", root->value);
    inorder(root->right);
}

/* Store final root */
Node* root;

%}

/* ---------- UNION ---------- */
%union {
    int num;
    char* id;
    struct {
        char* place;   // for TAC
        Node* node;    // for tree
    } expr;
}

/* ---------- TOKENS ---------- */
%token <num> NUMBER
%token <id> ID

%type <expr> E T F

%%

E : E '+' T {
        printf("+ ");   // postfix

        char* temp = newTemp();
        printf("%s = %s + %s\n", temp, $1.place, $3.place);

        $$.place = temp;
        $$.node = createNode("+", $1.node, $3.node);
    }
  | E '-' T {
        printf("- ");

        char* temp = newTemp();
        printf("%s = %s - %s\n", temp, $1.place, $3.place);

        $$.place = temp;
        $$.node = createNode("-", $1.node, $3.node);
    }
  | T {
        $$.place = $1.place;
        $$.node = $1.node;
    }
  ;

T : T '*' F {
        printf("* ");

        char* temp = newTemp();
        printf("%s = %s * %s\n", temp, $1.place, $3.place);

        $$.place = temp;
        $$.node = createNode("*", $1.node, $3.node);
    }
  | T '/' F {
        printf("/ ");

        char* temp = newTemp();
        printf("%s = %s / %s\n", temp, $1.place, $3.place);

        $$.place = temp;
        $$.node = createNode("/", $1.node, $3.node);
    }
  | F {
        $$.place = $1.place;
        $$.node = $1.node;
    }
  ;

F : '(' E ')' {
        $$.place = $2.place;
        $$.node = $2.node;
    }
  | NUMBER {
        char buf[10];
        sprintf(buf, "%d", $1);

        printf("%d ", $1);   // postfix

        $$.place = strdup(buf);
        $$.node = createLeaf(buf);
    }
  | ID {
        printf("%s ", $1);

        $$.place = strdup($1);
        $$.node = createLeaf($1);
    }
  ;

%%

int main() {
    printf("Enter expression:\n");

    yyparse();

    printf("\n\n--- Syntax Tree Traversals ---\n");

    printf("Preorder: ");
    preorder(root);
    printf("\n");

    printf("Inorder: ");
    inorder(root);
    printf("\n");

    return 0;
}

void yyerror(char *s) {
    printf("Syntax Error\n");
}