#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_PROD 50
#define MAX_LEN 100
#define MAX_NONTERM 26
#define MAX_TERM 50
/* ============================
Data Structures
============================ */
/* Grammar Production */
typedef struct
{
     char lhs;
     char rhs[MAX_LEN];
} Production;

/* Grammar Storage */
Production grammar[MAX_PROD], newGrammar[MAX_PROD];
int prodCount = 0;

/* FIRST and FOLLOW sets */
char FIRST[MAX_NONTERM][MAX_TERM];
char FOLLOW[MAX_NONTERM][MAX_TERM];

/* Parsing Table */
char parsingTable[MAX_NONTERM][MAX_TERM][MAX_LEN];
/* Stack for LL(1) parsing */

char stack[MAX_LEN];
int top = -1;
/* ============================
Utility Functions of Stack
============================ */
void push(char c)
{
     stack[++top] = c;
}
char pop()
{
     return stack[top--];
}
void displayStack()
{
     for (int i = 0; i <= top; i++)
          printf("%c", stack[i]);
}
/* ============================
Function Prototypes
============================ */
void readGrammar();
void displayGrammar();
void removeLeftRecursion();
void leftFactoring();
void computeFirst();
void computeFirstOf(char symbol);
void computeFollow();
void computeFollowOf(char symbol);
void constructParsingTable();
void displayParsingTable();
void parseInputString();
/* ============================
MAIN DRIVER
============================ */
int main()
{
     readGrammar();
     printf("\nOriginal Grammar:\n");
     displayGrammar();
     removeLeftRecursion();
     printf("\nAfter Removing Left Recursion:\n");
     displayGrammar();
     leftFactoring();
     printf("\nAfter Left Factoring:\n");
     displayGrammar();
     computeFirst();
     computeFollow();
     constructParsingTable();
     displayParsingTable();
     parseInputString();
     return 0;
}
/* ============================
Grammar Input
============================ */
void readGrammar()
{
     int n;
     printf("Enter number of productions: ");
     scanf("%d", &n);
     for (int i = 0; i < n; i++)
     {
          printf("Enter production (e.g.S->Sa|b): ");
          scanf("%s", grammar[i].rhs);
          grammar[i].lhs = grammar[i].rhs[0];
          prodCount++;
     }
}
void displayGrammar()
{
     // printf("Display g %d\n", prodCount);
     for (int i = 0; i < prodCount; i++)
          printf("%c -> %s\n", grammar[i].lhs, grammar[i].rhs + 3);
}
/* ============================
Left Recursion Removal
============================ */
void removeLeftRecursion()
{
     /* Students must:
     1. Detect productions of form A-> A
     2. Separate
     and
     parts
     3. Create new non-terminal A’
     4. Modify grammar accordingly
     */
     int newProdCount = 0;
     for (int i = 0; i < prodCount; i++)
     {
          char A = grammar[i].lhs;
          char *rhs = grammar[i].rhs + 3;

          char alpha[MAX_LEN]="", beta[MAX_LEN]="";

          //left recursion case
          if (rhs[0] == A)
          {
               strcpy(alpha, rhs+1);
               sprintf(newGrammar[newProdCount].rhs, "%c -> %s%c", A, beta, A);
               newGrammar[newProdCount++].lhs = A;

               sprintf(newGrammar[newProdCount].rhs, "%c'->%s%c'|e", A, alpha, A);
               newGrammar[newProdCount++].lhs = A + 1; // crude A'
          }
          else{
               newGrammar[newProdCount++] = grammar[i];
          }
     }

     for(int i=0; i<newProdCount;i++){
          grammar[i] = newGrammar[i];
     }

     prodCount = newProdCount;
}
/* ============================
Left Factoring
============================ */
void leftFactoring()
{
     /* Students must:
     1. Detect common prefixes
     2. Introduce new non-terminals
     3. Rewrite productions
     */
    
}
/* ============================
FIRST Computation
============================ */
void computeFirst()
{
     /* Initialize FIRST sets */
     /* For each non-terminal call computeFirstOf() */
}
void computeFirstOf(char symbol)
{
     /* Recursive FIRST computation logic */
}
/* ============================
FOLLOW Computation
============================ */
void computeFollow()
{
     /* Initialize FOLLOW(startSymbol) with ’$’ */
     /* Call computeFollowOf() for each non-terminal */
}

void computeFollowOf(char symbol)
{
     /* FOLLOW computation logic */
}
/* ============================
Parsing Table Construction
============================ */
void constructParsingTable()
{
     /* Use FIRST and FOLLOW to fill table */
     /* Detect conflicts if multiple entries occur */
}
void displayParsingTable()
{
     printf("\nPredictive Parsing Table:\n");
     /* Display formatted matrix */
}
/* ============================
LL(1) Parsing
============================ */
void parseInputString()
{
     char input[MAX_LEN];
     int ip = 0;
     printf("\nEnter input string (end with $): ");
     scanf("%s", input);
     push('$');
     push(grammar[0].lhs);
     printf("\nStack\tInput\tProduction\n");
     printf("-------------------------------------------\n");
     while (top != -1)
     {
          displayStack();
          printf("\t%s\t", &input[ip]);
          char stackTop = stack[top];
          char currentInput = input[ip];
          if (stackTop == currentInput)
          {
               pop();
               ip++;
               printf("Match %c\n", currentInput);
          }
          else if (isupper(stackTop))
          {
               /* Lookup parsing table entry */
               printf("Apply production\n");
               /* Replace non-terminal on stack */
          }
          else
          {
               printf("Syntax Error\n");
               return;
          }
          if (stackTop == '$' && currentInput == '$')
               break;
     }
     printf("\nString Accepted\n");
}