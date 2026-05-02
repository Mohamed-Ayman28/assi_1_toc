/*
IDs:
20226086 - Mohamed Ayman Fekry
20226081 - Mark Mounir Sobhy
20226004 -  Ahmed Emad Saad
20226009   -Ahmed Nabil Ezzidin 

// Extended BNF (EBNF) Grammar:
// ----------------------------
// assignstmt -> id = expr
// expr -> term { (+|-) term }    left associative
// term -> factor { (*|/) factor }    left associative
// factor -> newexpr { ^ newexpr }    right associative
// newexpr -> ( expr ) | id
*/

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>

using namespace std;

struct Node {
    char type[10];    // "product", "inverse", "id"
    char id;
    Node* left;
    Node* right;

    Node() {
        left = NULL;
        right = NULL;
        id = 0;
        type[0] = 0;
    }
};

char input[1000];
int pos;

char peek() {
    return input[pos];
}

void advance() {
    if (input[pos] != 0) pos++;
}


Node* expr();
Node* term();
Node* factor();
Node* primary();

Node* primary() {
    if (peek() >= 'a' && peek() <= 'z') {
        Node* n = new Node;
        strcpy(n->type, "id");
        n->id = peek();
        advance();
        return n;
    }

    if (peek() == '(') {
        advance();
        Node* n = expr();
        if (peek() == ')') advance();
        return n;
    }

    return NULL;
}

Node* factor() {
    Node* left = primary();

    if (peek() == '^') {
        advance();
        
        if (peek() != '-') return left;
        advance();
        if (peek() != '1') return left;
        advance();

        Node* n = new Node;
        strcpy(n->type, "inverse");
        n->left = left;
        return n;
    }

    return left;
}

Node* term() {
    Node* left = factor();

    while (peek() == '.') {
        advance();

        Node* right = factor();

        Node* n = new Node;
        strcpy(n->type, "product");
        n->left = left;
        n->right = right;

        left = n;
    }

    return left;
}

Node* expr() {
    return term();
}

void printTree(Node* node, int depth) {
    int i;

    // stop if node is NULL to avoid crash
    if (!node) return;

    for (i = 0; i < depth; i++) {
        if (i == depth - 1) printf("|--");
        else printf("   ");
    }

    if (strcmp(node->type, "id") == 0)
        printf("%c\n", node->id);
    else
        printf("%s\n", node->type);

    if (node->left) printTree(node->left, depth + 1);
    if (node->right) printTree(node->right, depth + 1);
}


void freeTree(Node* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}


void runTest(const char* exprStr) {
    strcpy(input, exprStr);
    pos = 0;

    Node* tree = expr();

    printf("Input: %s\n", exprStr);
    printTree(tree, 0);
    printf("---------------------------------\n");

    freeTree(tree);
}

int main() {

    runTest("x");
    runTest("((x.y^-1).z)^-1");  // the left-hand-side of the last expression of (Page 460)
    runTest("x^-1");
    runTest("(x)");
    runTest("(x)^-1");
    runTest("x.y");
    runTest("x.y.z");
    runTest("(x.y).z");
    runTest("x.(y.z)");
    runTest("(x.y^-1).z");
    runTest("((x.y).z)^-1");
    runTest("x.y^-1.z");
    runTest("(x.y^-1.z)^-1");
    runTest("((a.b).(c.d))^-1");
    runTest("a.b.c.d");
    runTest("(a.b.c)^-1");
    runTest("((a.b)^-1.c)^-1");
    runTest("(a.(b.c^-1))^-1");
    runTest("((a.b^-1).(c.d^-1))^-1");
    runTest("(((x.y).z).w)^-1");

    return 0;
}