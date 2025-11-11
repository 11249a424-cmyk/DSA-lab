#include <stdio.h>
#include <ctype.h>   // For isalpha(), isdigit()
#include <stdlib.h>  // For exit()
#include <string.h>  // For strlen()

#define MAX 100

// Stack structure
char stack[MAX];
int top = -1;

// Function prototypes
void push(char x);
char pop();
int precedence(char x);
int isEmpty();

// Function to get operator precedence
int precedence(char x) {
    if (x == '^')
        return 3;
    else if (x == '*' || x == '/')
        return 2;
    else if (x == '+' || x == '-')
        return 1;
    else
        return 0;
}

// Push element onto stack
void push(char x) {
    if (top == MAX - 1)
        printf("Stack Overflow\n");
    else
        stack[++top] = x;
}

// Pop element from stack
char pop() {
    if (top == -1)
        return -1;
    else
        return stack[top--];
}

// Check if stack is empty
int isEmpty() {
    return top == -1;
}

// Main conversion function
void infixToPostfix(char *infix) {
    char postfix[MAX];
    int i = 0, k = 0;
    char ch;

    while ((ch = infix[i++]) != '\0') {
        // If operand, add to output
        if (isalnum(ch)) {
            postfix[k++] = ch;
        }
        // If '(', push to stack
        else if (ch == '(') {
            push(ch);
        }
        // If ')', pop until '('
        else if (ch == ')') {
            while (!isEmpty() && stack[top] != '(')
                postfix[k++] = pop();
            pop(); // remove '('
        }
        // If operator
        else {
            while (!isEmpty() && precedence(ch) <= precedence(stack[top]))
                postfix[k++] = pop();
            push(ch);
        }
    }

    // Pop all remaining operators
    while (!isEmpty())
        postfix[k++] = pop();

    postfix[k] = '\0'; // Null terminate string
    printf("Postfix Expression: %s\n", postfix);
}

// Driver code
int main() {
    char infix[MAX];
    printf("Enter an infix expression: ");
    scanf("%s", infix);

    infixToPostfix(infix);
    return 0;
}
