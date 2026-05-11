#include <stdio.h>
#include <string.h>

#define MAX 10
#define LEN 200

char R[MAX][MAX][MAX][LEN]; // R[k][i][j]

// Union of two regex
void makeUnion(char *a, char *b, char *res)
{
     if (strlen(a) == 0)
     {
          strcpy(res, b);
          return;
     }
     if (strlen(b) == 0)
     {
          strcpy(res, a);
          return;
     }
     if (strcmp(a, b) == 0)
     {
          strcpy(res, a);
          return;
     }

     sprintf(res, "%s|%s", a, b);
}

// Concatenation
void concat(char *a, char *b, char *res)
{
     if (strlen(a) == 0 || strlen(b) == 0)
     {
          strcpy(res, "");
          return;
     }

     if (strcmp(a, "e") == 0)
     {
          strcpy(res, b);
          return;
     }
     if (strcmp(b, "e") == 0)
     {
          strcpy(res, a);
          return;
     }

     sprintf(res, "%s%s", a, b);
}

// Star
void star(char *a, char *res)
{
     if (strlen(a) == 0 || strcmp(a, "e") == 0)
     {
          strcpy(res, "e");
          return;
     }

     if (strlen(a) == 1)
          sprintf(res, "%s*", a);
     else
          sprintf(res, "(%s)*", a);
}

int main(int argc, char *argv[])
{
     printf("Program started\n");

     printf("argc = %d\n", argc);

     for (int i = 0; i < argc; i++)
          printf("arg[%d] = %s\n", i, argv[i]);

     if (argc < 2)
     {
          printf("NO FILE GIVEN\n");
          return 0;
     }

     FILE *fp = fopen(argv[1], "r");

     if (fp == NULL)
     {
          printf("CANNOT OPEN FILE: %s\n", argv[1]);
          return 0;
     }

     printf("File opened successfully\n");

     int nStates, nSymbols, init, nTrans;
     if (fscanf(fp, "%d %d %d %d",
                &nStates, &nSymbols, &init, &nTrans) != 4)
     {
          printf("Input file format wrong!\n");
          return 0;
     }

     printf("DEBUG: States=%d Symbols=%d Init=%d Trans=%d\n",
            nStates, nSymbols, init, nTrans);

     if (nStates > MAX || nStates <= 0)
     {
          printf("Invalid number of states!\n");
          return 0;
     }

     init--; 


     for (int k = 0; k < nStates; k++)
          for (int i = 0; i < nStates; i++)
               for (int j = 0; j < nStates; j++)
                    strcpy(R[k][i][j], "");


     for (int t = 0; t < nTrans; t++)
     {
          int p, sym, q;
          fscanf(fp, "%d %d %d", &p, &sym, &q);

          p--;
          q--;

          char s[2];
          s[0] = 'a' + sym - 1;
          s[1] = '\0';

          char temp[LEN];
          makeUnion(R[0][p][q], s, temp);
          strcpy(R[0][p][q], temp);
     }


     for (int i = 0; i < nStates; i++)
     {
          char temp[LEN];
          makeUnion(R[0][i][i], "e", temp);
          strcpy(R[0][i][i], temp);
     }


     int nFinal, finals[MAX];
     fscanf(fp, "%d", &nFinal);

     for (int i = 0; i < nFinal; i++)
     {
          fscanf(fp, "%d", &finals[i]);
          finals[i]--;
     }

     fclose(fp);


     for (int k = 1; k < nStates; k++)
     {
          for (int i = 0; i < nStates; i++)
          {
               for (int j = 0; j < nStates; j++)
               {
                    char part1[LEN], part2[LEN], part3[LEN], temp[LEN];

                    star(R[k - 1][k - 1][k - 1], part1);

                    concat(R[k - 1][i][k - 1], part1, part2);

                    concat(part2, R[k - 1][k - 1][j], part3);

                    makeUnion(part3, R[k - 1][i][j], temp);

                    strcpy(R[k][i][j], temp);
               }
          }
     }

     // ===== FIXED RESULT ACCESS =====
     char result[LEN] = "";

     for (int i = 0; i < nFinal; i++)
     {
          char temp[LEN];
          makeUnion(result,
                    R[nStates-1][init][finals[i]],
                    temp);

          strcpy(result, temp);
     }

     printf("Regular Expression:\n%s\n", result);

     return 0;
}
