#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROD 50
#define MAX_LEN 100

typedef struct
{
     char lhs;
     char rhs[MAX_LEN];
} Production;

Production grammar[MAX_PROD], newGrammar[MAX_PROD];
int prodCount = 0, newProdCount = 0;

char FIRST[26][MAX_LEN];
char FOLLOW[26][MAX_LEN];

char parsingTable[26][27][MAX_LEN]; // 26 terminals + $

char stack[MAX_LEN];
int top = -1;

char nextNonTerminal = 'Z';

//////////////////////////////////////////////////////////////

int isNonTerminal(char c) { return c >= 'A' && c <= 'Z'; }

int termIndex(char c)
{
     if (c == '$')
          return 26;
     return c - 'a';
}

void push(char c) { stack[++top] = c; }
char pop() { return stack[top--]; }

void displayStack()
{
     for (int i = 0; i <= top; i++)
          printf("%c", stack[i]);
}

void addToSet(char set[], char c)
{
     if (!strchr(set, c))
     {
          int len = strlen(set);
          set[len] = c;
          set[len + 1] = '\0';
     }
}

//////////////////////////////////////////////////////////////
// FIRST OF STRING
//////////////////////////////////////////////////////////////

void firstOfString(char *str, char *result)
{
     result[0] = '\0';

     if (!isNonTerminal(str[0]))
     {
          addToSet(result, str[0]);
          return;
     }

     for (int k = 0; k < strlen(FIRST[str[0] - 'A']); k++)
     {
          char f = FIRST[str[0] - 'A'][k];
          if (f != '#')
               addToSet(result, f);
     }

     if (strchr(FIRST[str[0] - 'A'], '#'))
     {
          if (str[1] != '\0')
               firstOfString(str + 1, result);
          else
               addToSet(result, '#');
     }
}

//////////////////////////////////////////////////////////////
// INPUT + DISPLAY
//////////////////////////////////////////////////////////////

void readGrammar()
{
     int n;
     printf("Enter number of productions: ");
     scanf("%d", &n);

     for (int i = 0; i < n; i++)
     {
          printf("Enter production (use # for epsilon): ");
          scanf("%s", grammar[i].rhs);
          grammar[i].lhs = grammar[i].rhs[0];
          prodCount++;
     }
}

void displayGrammar()
{
     for (int i = 0; i < prodCount; i++)
          printf("%c -> %s\n", grammar[i].lhs, grammar[i].rhs + 3);
}

//////////////////////////////////////////////////////////////
// LEFT RECURSION REMOVAL
//////////////////////////////////////////////////////////////

void removeLeftRecursion()
{
     newProdCount = 0;

     for (int i = 0; i < prodCount; i++)
     {
          char A = grammar[i].lhs;
          char rhsCopy[MAX_LEN];
          strcpy(rhsCopy, grammar[i].rhs + 3);

          char alpha[10][MAX_LEN], beta[10][MAX_LEN];
          int aCount = 0, bCount = 0;

          char *token = strtok(rhsCopy, "|");
          while (token)
          {
               if (token[0] == A)
                    strcpy(alpha[aCount++], token + 1);
               else
                    strcpy(beta[bCount++], token);
               token = strtok(NULL, "|");
          }

          if (aCount > 0)
          {
               char Aprime = nextNonTerminal--;

               char buffer[MAX_LEN] = "";
               for (int j = 0; j < bCount; j++)
               {
                    strcat(buffer, beta[j]);
                    int len = strlen(buffer);
                    buffer[len] = Aprime;
                    buffer[len + 1] = '|';
                    buffer[len + 2] = '\0';
               }
               if (bCount > 0)
                    buffer[strlen(buffer) - 1] = '\0';

               sprintf(newGrammar[newProdCount].rhs, "%c->%s", A, buffer);
               newGrammar[newProdCount++].lhs = A;

               buffer[0] = '\0';
               for (int j = 0; j < aCount; j++)
               {
                    strcat(buffer, alpha[j]);
                    int len = strlen(buffer);
                    buffer[len] = Aprime;
                    buffer[len + 1] = '|';
                    buffer[len + 2] = '\0';
               }
               strcat(buffer, "#");

               sprintf(newGrammar[newProdCount].rhs, "%c->%s", Aprime, buffer);
               newGrammar[newProdCount++].lhs = Aprime;
          }
          else
          {
               newGrammar[newProdCount++] = grammar[i];
          }
     }

     for (int i = 0; i < newProdCount; i++)
          grammar[i] = newGrammar[i];

     prodCount = newProdCount;
}

//////////////////////////////////////////////////////////////
// FIRST
//////////////////////////////////////////////////////////////

void computeFirstOf(char symbol)
{
     if (!isNonTerminal(symbol))
     {
          addToSet(FIRST[symbol - 'A'], symbol);
          return;
     }

     for (int i = 0; i < prodCount; i++)
     {
          if (grammar[i].lhs == symbol)
          {
               char *rhs = grammar[i].rhs + 3;

               if (rhs[0] == '#')
                    addToSet(FIRST[symbol - 'A'], '#');
               else if (!isNonTerminal(rhs[0]))
                    addToSet(FIRST[symbol - 'A'], rhs[0]);
               else
               {
                    computeFirstOf(rhs[0]);
                    for (int j = 0; j < strlen(FIRST[rhs[0] - 'A']); j++)
                         if (FIRST[rhs[0] - 'A'][j] != '#')
                              addToSet(FIRST[symbol - 'A'], FIRST[rhs[0] - 'A'][j]);
               }
          }
     }
}

void computeFirst()
{
     for (int i = 0; i < 26; i++)
          FIRST[i][0] = '\0';

     for (int i = 0; i < prodCount; i++)
          computeFirstOf(grammar[i].lhs);

     printf("\nFIRST Sets:\n");
     for (int i = 0; i < 26; i++)
          if (strlen(FIRST[i]) > 0)
               printf("FIRST(%c) = { %s }\n", 'A' + i, FIRST[i]);
}

//////////////////////////////////////////////////////////////
// FOLLOW
//////////////////////////////////////////////////////////////

void computeFollow()
{
     for (int i = 0; i < 26; i++)
          FOLLOW[i][0] = '\0';

     addToSet(FOLLOW[grammar[0].lhs - 'A'], '$');

     int changed;
     do
     {
          changed = 0;

          for (int i = 0; i < prodCount; i++)
          {
               char A = grammar[i].lhs;
               char *rhs = grammar[i].rhs + 3;

               for (int j = 0; j < strlen(rhs); j++)
               {
                    if (isNonTerminal(rhs[j]))
                    {
                         if (rhs[j + 1] != '\0')
                         {
                              if (!isNonTerminal(rhs[j + 1]))
                                   addToSet(FOLLOW[rhs[j] - 'A'], rhs[j + 1]);
                              else
                              {
                                   int hasEpsilon = 0;
                                   for (int k = 0; k < strlen(FIRST[rhs[j + 1] - 'A']); k++)
                                   {
                                        char f = FIRST[rhs[j + 1] - 'A'][k];
                                        if (f == '#')
                                             hasEpsilon = 1;
                                        else
                                             addToSet(FOLLOW[rhs[j] - 'A'], f);
                                   }

                                   if (hasEpsilon)
                                        for (int k = 0; k < strlen(FOLLOW[A - 'A']); k++)
                                             addToSet(FOLLOW[rhs[j] - 'A'], FOLLOW[A - 'A'][k]);
                              }
                         }
                         else
                         {
                              for (int k = 0; k < strlen(FOLLOW[A - 'A']); k++)
                                   addToSet(FOLLOW[rhs[j] - 'A'], FOLLOW[A - 'A'][k]);
                         }
                    }
               }
          }
     } while (changed);

     printf("\nFOLLOW Sets:\n");
     for (int i = 0; i < 26; i++)
          if (strlen(FOLLOW[i]) > 0)
               printf("FOLLOW(%c) = { %s }\n", 'A' + i, FOLLOW[i]);
}

//////////////////////////////////////////////////////////////
// PARSING TABLE
//////////////////////////////////////////////////////////////

void constructParsingTable()
{
     for (int i = 0; i < 26; i++)
          for (int j = 0; j < 27; j++)
               parsingTable[i][j][0] = '\0';

     char firstSet[MAX_LEN];

     for (int i = 0; i < prodCount; i++)
     {
          char A = grammar[i].lhs;
          char *rhs = grammar[i].rhs + 3;

          firstOfString(rhs, firstSet);

          for (int k = 0; k < strlen(firstSet); k++)
          {
               char t = firstSet[k];
               if (t != '#')
                    strcpy(parsingTable[A - 'A'][termIndex(t)], rhs);
          }

          if (strchr(firstSet, '#'))
          {
               for (int k = 0; k < strlen(FOLLOW[A - 'A']); k++)
                    strcpy(parsingTable[A - 'A'][termIndex(FOLLOW[A - 'A'][k])], "#");
          }
     }
}

void displayParsingTable()
{
     printf("\nPredictive Parsing Table:\n");
     for (int i = 0; i < 26; i++)
          for (int j = 0; j < 27; j++)
               if (strlen(parsingTable[i][j]) > 0)
                    printf("M[%c,%c] = %s\n", 'A' + i, (j == 26 ? '$' : 'a' + j), parsingTable[i][j]);
}

//////////////////////////////////////////////////////////////
// LL(1) PARSER
//////////////////////////////////////////////////////////////

void parseInputString()
{
     char input[MAX_LEN];
     printf("\nEnter input string ending with $: ");
     scanf("%s", input);

     top = -1;
     push('$');
     push(grammar[0].lhs);

     int ip = 0;
     printf("\nStack\tInput\tAction\n");

     while (top >= 0)
     {
          char X = stack[top];
          char a = input[ip];

          displayStack();
          printf("\t%s\t", &input[ip]);

          if (X == a)
          {
               pop();
               ip++;
               printf("Match %c\n", a);
          }
          else if (isNonTerminal(X))
          {
               char *prod = parsingTable[X - 'A'][termIndex(a)];
               if (strlen(prod) == 0)
               {
                    printf("Syntax Error\n");
                    return;
               }

               pop();
               if (prod[0] != '#')
                    for (int i = strlen(prod) - 1; i >= 0; i--)
                         push(prod[i]);

               printf("%c->%s\n", X, prod);
          }
          else
          {
               printf("Syntax Error\n");
               return;
          }

          if (X == '$' && a == '$')
               break;
     }

     printf("\nString Accepted!\n");
}

//////////////////////////////////////////////////////////////

int main()
{
     readGrammar();

     printf("\nOriginal Grammar:\n");
     displayGrammar();

     removeLeftRecursion();
     printf("\nAfter Removing Left Recursion:\n");
     displayGrammar();

     computeFirst();
     computeFollow();

     constructParsingTable();
     displayParsingTable();

     parseInputString();
     return 0;
}
