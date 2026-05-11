#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

bool errorReported = false;

char input[100];
char *ptr;

void syntaxError(const char *msg)
{
     if (errorReported)
          return; // prevent multiple prints
     errorReported = true;

     int pos = ptr - input;
     printf("\nSyntax Error at position %d: %s\n", pos, msg);
     printf("%s\n", input);
     for (int i = 0; i < pos; i++)
          printf(" ");
     printf("^\n");
}

bool E();
bool Ep();
bool T();
bool Tp();
bool F();

bool F()
{
     if (*ptr == '(')
     {
          ptr++;
          if (E())
          {
               if (*ptr == ')')
               {
                    ptr++;
                    return true;
               }
               syntaxError("Missing closing parenthesis ')'");
               return false;
          }
          return false;
     }
     else if (*ptr == 'i' && *(ptr + 1) == 'd')
     {
          ptr++;
          ptr++;
          return true;
     }

     syntaxError("Expected '(' or 'id'");
     return false;
}

bool Tp()
{
     if (*ptr == '*')
     {
          ptr++;
          if (!F())
          {
               syntaxError("Expected 'id' or '(' after '*'");
               return false;
          }
          return Tp();
     }
     return true;
}

bool Ep()
{
     if (*ptr == '+')
     {
          ptr++;
          if (!T())
          {
               syntaxError("Expected 'id' or '(' after '+'");
               return false;
          }
          return Ep();
     }
     return true;
}

bool T()
{
     return F() && Tp();
}

bool E()
{
     return T() && Ep();
}

int main(){
    printf("Enter the string containing {id, + , * , (, )}: ");
    scanf("%s", input);
    ptr = input;

    if(E() && *ptr == '\0' && !errorReported){
        printf("The string has been accepted!\n");
    }
    else if(!errorReported){
        syntaxError("Invalid expression");
    }
    return 0;
}
