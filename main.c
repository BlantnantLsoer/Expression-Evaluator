#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024
#define STACK_SIZE 20

typedef enum { PLUS, MINUS, MULTPLY, DIVIDE, TOTAL } Operator;

typedef struct {
  int top;
  size_t size;
  int *data;
} NumbersStack;

typedef struct {
  Operator top;
  size_t size;
  char *data;
} OperatorsStack;

NumbersStack *createNumbersStack(size_t size) {
  NumbersStack *stack = (NumbersStack *)malloc(sizeof(NumbersStack));
  stack->top = -1;
  stack->size = size;
  stack->data = (int *)malloc(size * sizeof(int));
  return stack;
}

OperatorsStack *createOperatorsStack(size_t size) {
  OperatorsStack *stack = (OperatorsStack *)malloc(sizeof(OperatorsStack));
  stack->top = -1;
  stack->size = size;
  stack->data = (char *)malloc(size * sizeof(int));
  return stack;
}

bool isNumber(char c) { return 0; }

void evaluate(char *input, size_t size) {
  NumbersStack *numberStack = createNumbersStack(STACK_SIZE);
  OperatorsStack *operatorStack = createOperatorsStack(STACK_SIZE);

  for (size_t i = 0; i < size; ++i) {
    if (isNumber(input[i])) {

    } else {
    }
  }
}

int main(int argc, char **argv) {
  char input[BUFFER_SIZE];
  printf("Please enter an expression (+, -, x, /) for me to evaluate: \n");
  if (fgets(input, BUFFER_SIZE, stdin) == NULL) {
    return -1;
  }
  printf("%s", input);
  evaluate(input, sizeof(input));

  return 0;
}
