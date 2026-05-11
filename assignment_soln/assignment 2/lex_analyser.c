#include <stdio.h>
#include <ctype.h>
#include <string.h>

/* List of keywords */
const char *keywords[] = {
    "if", "else", "while", "int", "float",
    "return", "begin", "end", "print"};
int keywordCount = 9;

/* Check if string is a keyword */
int isKeyword(char *str)
{
     for (int i = 0; i < keywordCount; i++)
     {
          if (strcmp(str, keywords[i]) == 0)
               return 1;
     }
     return 0;
}

int main()
{
     FILE *fp;
     char ch;
     char lexeme[100];
     int i;

     fp = fopen("input.toy", "r");
     if (fp == NULL)
     {
          printf("Error: Cannot open file.\n");
          return 1;
     }

     while ((ch = fgetc(fp)) != EOF)
     {

          /* Skipping whitespace */
          if (isspace(ch))
               continue;

          /*Checking if
           Identifier or Keyword */
          if (isalpha(ch))
          {
               i = 0;
               lexeme[i++] = ch;

               while (isalnum(ch = fgetc(fp)))
               {
                    lexeme[i++] = ch;
               }
               lexeme[i] = '\0';
               ungetc(ch, fp);

               if (isKeyword(lexeme))
                    printf("<KEYWORD, %s>\n", lexeme);
               else
                    printf("<ID, %s>\n", lexeme);
          }

          /* Number (Integer or Float) */
          else if (isdigit(ch))
          {
               i = 0;
               int isFloat = 0;
               lexeme[i++] = ch;

               while ((ch = fgetc(fp)) != EOF)
               {
                    if (isdigit(ch))
                    {
                         lexeme[i++] = ch;
                    }
                    else if (ch == '.' && !isFloat)
                    {
                         isFloat = 1;
                         lexeme[i++] = ch;
                    }
                    else
                    {
                         break;
                    }
               }
               lexeme[i] = '\0';
               ungetc(ch, fp);

               if (isFloat)
                    printf("<NUM_FLOAT, %s>\n", lexeme);
               else
                    printf("<NUM_INT, %s>\n", lexeme);
          }

          /* Relational Operators */
          else if (ch == '<' || ch == '>' || ch == '=' || ch == '!')
          {
               char next = fgetc(fp);
               lexeme[0] = ch;
               lexeme[1] = next;
               lexeme[2] = '\0';

               if ((ch == '<' && next == '=') ||
                   (ch == '>' && next == '=') ||
                   (ch == '=' && next == '=') ||
                   (ch == '!' && next == '='))
               {
                    printf("<RELOP, %s>\n", lexeme);
               }
               else
               {
                    lexeme[1] = '\0';
                    ungetc(next, fp);

                    if (ch == '=')
                         printf("<OPERATOR, =>\n");
                    else
                         printf("<RELOP, %s>\n", lexeme);
               }
          }

          /* Arithmetic Operators */
          else if (ch == '+' || ch == '-' || ch == '*' || ch == '/')
          {
               printf("<OPERATOR, %c>\n", ch);
          }

          /* Delimiters */
          else if (ch == ';' || ch == ',' || ch == '(' || ch == ')' ||
                   ch == '{' || ch == '}')
          {
               printf("<DELIMITER, %c>\n", ch);
          }

          /* Invalid Token */
          else
          {
               printf("<INVALID, %c>\n", ch);
          }
     }

     fclose(fp);
     return 0;
}
