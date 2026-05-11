#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Tree Node
typedef struct Node {
    char val[10];
    struct Node *left, *right;
    int label;
} Node;

// Node creation
Node* createNode(char *val) {
    Node* n = (Node*)malloc(sizeof(Node));
    strcpy(n->val, val);
    n->left = n->right = NULL;
    n->label = 0;
    return n;
}

// Map for TAC variables
typedef struct {
    char name[10];
    Node* node;
} MapEntry;

MapEntry table[50];
int tableSize = 0;

Node* getNode(char *name) {
    for (int i = 0; i < tableSize; i++) {
        if (strcmp(table[i].name, name) == 0)
            return table[i].node;
    }
    Node* n = createNode(name);
    strcpy(table[tableSize].name, name);
    table[tableSize].node = n;
    tableSize++;
    return n;
}


// Process TAC line
void processTAC(char *line) {
    char lhs[10], op1[10], op2[10], oper[5];

    int count = sscanf(line, "%s := %s %s %s", lhs, op1, oper, op2);

    if (count == 2) {
        // direct assignment: T := A
        Node* n = getNode(op1);
        strcpy(table[tableSize].name, lhs);
        table[tableSize].node = n;
        tableSize++;
        return;
    }

    Node* root = createNode(oper);
    root->left = getNode(op1);
    root->right = getNode(op2);

    strcpy(table[tableSize].name, lhs);
    table[tableSize].node = root;
    tableSize++;
}

// ----------------------
// Labeling
// ----------------------
int labelTree(Node* root) {
    if (!root) return 0;

    if (!root->left && !root->right) {
        root->label = 1;
        return 1;
    }

    int l = labelTree(root->left);
    int r = labelTree(root->right);

    if (l == r)
        root->label = l + 1;
    else
        root->label = (l > r) ? l : r;

    return root->label;
}

// ----------------------
// Register Management
// ----------------------
char* registers[] = {"R0", "R1", "R2", "R3"};
int used[4] = {0};

char* getReg() {
    for (int i = 0; i < 4; i++) {
        if (!used[i]) {
            used[i] = 1;
            return registers[i];
        }
    }
    return registers[0]; // fallback
}

void freeReg(char *r) {
    for (int i = 0; i < 4; i++) {
        if (strcmp(registers[i], r) == 0) {
            used[i] = 0;
            return;
        }
    }
}

// ----------------------
// Code Generation
// ----------------------
char* generate(Node* root) {
    if (!root->left && !root->right) {
        char* r = getReg();
        printf("MOV %s, %s\n", r, root->val);
        return r;
    }

    char *r1, *r2;

    if (root->left->label > root->right->label) {
        r1 = generate(root->left);
        r2 = generate(root->right);
    } else {
        r2 = generate(root->right);
        r1 = generate(root->left);
    }

    if (strcmp(root->val, "+") == 0)
        printf("ADD %s, %s\n", r1, r2);
    else if (strcmp(root->val, "-") == 0)
        printf("SUB %s, %s\n", r1, r2);
    else if (strcmp(root->val, "*") == 0)
        printf("MUL %s, %s\n", r1, r2);
    else if (strcmp(root->val, "/") == 0)
        printf("DIV %s, %s\n", r1, r2);

    freeReg(r2);
    return r1;
}

// ----------------------
// Main
// ----------------------
int main() {
    char *tac[] = {
        "T1 := A + B",
        "T2 := C + D",
        "T3 := E - T2",
        "T4 := T1 - T3",
        "T5 := T4",
        "F := T5"
    };

    int n = 6;

    for (int i = 0; i < n; i++) {
        processTAC(tac[i]);
    }

    Node* root = NULL;

    // find F
    for (int i = 0; i < tableSize; i++) {
        if (strcmp(table[i].name, "F") == 0) {
            root = table[i].node;
            break;
        }
    }

    labelTree(root);

    char* res = generate(root);

    printf("MOV F, %s\n", res);

    return 0;
}