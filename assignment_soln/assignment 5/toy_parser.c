#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

char input[100];
char *ptr;

/* Function declarations */
bool E();
bool Ep();
bool T();
bool Tp();
bool F();

/* Error reporting */
void error(const char *msg) {
    int pos = ptr - input;
    printf("\nSyntax Error at position %d: %s\n", pos, msg);
    printf("%s\n", input);
    for (int i = 0; i < pos; i++) printf(" ");
    printf("^\n");
}

/* Match a specific character */
bool match(char c) {
    if (*ptr == c) {
        ptr++;
        return true;
    } else {
        char msg[80];
        if (*ptr == '\0')
            sprintf(msg, "Expected '%c' but found end of input", c);
        else
            sprintf(msg, "Expected '%c' but found '%c'", c, *ptr);
        error(msg);
        return false;
    }
}

/* Match identifier "id" */
bool match_id() {
    if (*ptr == 'i' && *(ptr + 1) == 'd') {
        ptr += 2;
        return true;
    } else {
        if (*ptr == '\0')
            error("Expected 'id' but found end of input");
        else
            error("Expected 'id'");
        return false;
    }
}

/* E → T E' */
bool E() {
    return T() && Ep();
}

/* E' → + T E' | ε */
bool Ep() {
    if (*ptr == '+') {
        return match('+') && T() && Ep();
    }
    return true;  // epsilon
}

/* T → F T' */
bool T() {
    return F() && Tp();
}

/* T' → * F T' | ε */
bool Tp() {
    if (*ptr == '*') {
        return match('*') && F() && Tp();
    }
    return true;  // epsilon
}

/* F → (E) | id */
bool F() {
    if (*ptr == '(') {
        if (!match('(')) return false;
        if (!E()) return false;
        if (!match(')')) {
            error("Missing closing parenthesis ')'");
            return false;
        }
        return true;
    } 
    else if (*ptr == 'i' && *(ptr + 1) == 'd') {
        return match_id();
    } 
    else {
        error("Expected '(' or 'id'");
        return false;
    }
}

int main() {
    printf("Enter input string: ");
    scanf("%s", input);

    ptr = input;

    if (E() && *ptr == '\0') {
        printf("String Accepted\n");
    } else if (*ptr != '\0') {
        error("Extra symbols after valid expression");
    }

    return 0;
}
