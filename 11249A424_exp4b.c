#include <stdio.h>
#include <ctype.h>   // for isdigit()
#include <stdlib.h>  // for atoi()

#define MAX 100

int stack[MAX];
int top = -1;

void push(int x) {
    if (top == MAX - 1)
        printf("Stack Overflow\n");
    else
        stack[++top] = x;
}

int pop() {
    if (top == -1) {
        printf("Stack Underflow\n");
        return -1;
    } else
        return stack[top--];
}

int evaluatePostfix(char *exp) {
    int i;
    char ch;
    int val1, val2, result;

    for (i = 0; (ch = exp[i]) != '\0'; i++) {
        if (isdigit(ch)) {
            push(ch - '0');  // convert char to int
        } else {
            val2 = pop();
            val1 = pop();

            switch (ch) {
                case '+': result = val1 + val2; break;
                case '-': result = val1 - val2; break;
                case '*': result = val1 * val2; break;
                case '/': result = val1 / val2; break;
                case '^':
                    result = 1;
                    for (int j = 0; j < val2; j++)
                        result *= val1;
                    break;
                default:
                    printf("Invalid operator: %c\n", ch);
                    exit(1);
            }
            push(result);
        }
    }
    return pop();
}

int main() {
    char exp[MAX];
    printf("Enter a postfix expression (use digits only, no spaces): ");
    scanf("%s", exp);

    int result = evaluatePostfix(exp);
    printf("Result = %d\n", result);

    return 0;
}
