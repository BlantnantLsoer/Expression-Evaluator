#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define STACK_SIZE 20

typedef struct {
  double *data;
  size_t size;
  size_t capacity;
} NumbersStack;

typedef struct {
  char *data;
  size_t size;
  size_t capacity;
} OperatorsStack;

NumbersStack *createNumbersStack(size_t size) {
  NumbersStack *stack = (NumbersStack *)malloc(sizeof(NumbersStack));
  stack->capacity = size;
  stack->size = 0;
  stack->data = (double *)malloc(size * sizeof(double));
  return stack;
}

OperatorsStack *createOperatorsStack(size_t size) {
  OperatorsStack *stack = (OperatorsStack *)malloc(sizeof(OperatorsStack));
  stack->capacity = size;
  stack->size = 0;
  stack->data = (char *)malloc(size * sizeof(char));
  return stack;
}

void number_stack_push(NumbersStack *stack, double num) {
  if ((stack->size + 1) > stack->capacity) {
    stack->data = (double *)realloc(stack->data, stack->capacity * 1.5);
    stack->capacity = stack->capacity * 1.5;
  }
  stack->data[stack->size] = num;
  stack->size++;
}

double number_stack_pop(NumbersStack *stack) {
  double number = stack->data[stack->size - 1];
  stack->size--;
  return number;
}

char peekOperatorStack(OperatorsStack *stack) {
  return stack->data[stack->size - 1];
}

int determinePrecedence(char operator) {
  int precedence;
  switch (operator) {
  case '+':
  case '-':
    precedence = 1;
    break;
  case '*':
  case '/':
    precedence = 2;
    break;
  }
  return precedence;
}

bool isHigherPrecedence(char operator, char top) {

  return determinePrecedence(operator) > determinePrecedence(top) ? true
                                                                  : false;
}

double doOperation(double op1, double op2, char operator) {
  double answer = 0;
  switch (operator) {
  case '+':
    answer = op1 + op2;
    break;
  case '-':
    answer = op1 - op2;
    break;
  case '*':
    answer = op1 * op2;
    break;
  case '/':
    if (op2 > 0)
      answer = op1 / op2;
    else
      answer = 0;
    break;
  }
  return answer;
}

void operator_stack_push(OperatorsStack *stack, char operator) {

  if ((stack->size + 1) > stack->capacity) {
    stack->data = (char *)realloc(stack->data, stack->capacity * 1.5);
    stack->capacity = stack->capacity * 1.5;
  }
  stack->data[stack->size] = operator;
  stack->size++;
}

char operator_stack_pop(OperatorsStack *stack) {
  char operator = stack->data[stack->size - 1];
  stack->size--;
  return operator;
}

void calculate(NumbersStack *stack, char operator) {
  double operand2 = number_stack_pop(stack);
  double operand1 = number_stack_pop(stack);
  double answer = doOperation(operand1, operand2, operator);
  // printf("Expression: %lf %c %lf = %lf\n", operand1, operator, operand2,
  //        answer);
  number_stack_push(stack, answer);
}
double evaluate(char *input, size_t size) {
  NumbersStack *numberStack = createNumbersStack(STACK_SIZE);
  OperatorsStack *operatorStack = createOperatorsStack(STACK_SIZE);
  char *str = input;
  char *end;
  // Parse white space
  while (*str) {
    if (isspace(*str)) {
      str++;
      // Parse Numbers
    } else if (isdigit(*str)) {
      double number = (double)strtol(str, &end, 10);
      number_stack_push(numberStack, number);
      str = end;
    } else {
      // Parse Operators
      char operator = *str;
      // printf("operator: %c\n", operator);
      if (operatorStack->size > 0) {
        if (isHigherPrecedence(operator, peekOperatorStack(operatorStack))) {
          operator_stack_push(operatorStack, operator);
        } else {
          while (
              !isHigherPrecedence(operator, peekOperatorStack(operatorStack)) &&
              operatorStack->size > 0) {
            char top = operator_stack_pop(operatorStack);
            calculate(numberStack, top);
          }
          operator_stack_push(operatorStack, operator);
        }
      } else {
        operator_stack_push(operatorStack, operator);
      }
      str++;
    }
  }
  while (operatorStack->size > 0) {
    char operator = operator_stack_pop(operatorStack);
    calculate(numberStack, operator);
  }
  double answer = number_stack_pop(numberStack);
  free(numberStack);
  free(operatorStack);
  return answer;
}

int main(int argc, char **argv) {
  char input[BUFFER_SIZE];
  bool check = 0;
  printf("(ctrl + c to exit) \n\n");
  
  while (true) {
	check = 0;
    printf("Please enter an expression (+, -, x, /) for me to evaluate: \n");
	
	
    if (fgets(input, BUFFER_SIZE, stdin) == NULL) {
      exit(EXIT_FAILURE);
    }
	
	
    if (strchr(input, '\n') == NULL) {
      fprintf(stderr,
              "Input was too long. Please keep your expression within %d "
              "characters.\n",
              BUFFER_SIZE);
      exit(EXIT_FAILURE);
    }
	
	// checker for alphabets characters
	// TODO: add a checker for other non-desirable characters (e.g. @, :, ;, etc.)
	
	// bruh my original logic was wack af like what was i even thinking
	for (int i = 0; i < strlen(input); i++) {
		if (isalpha(input[i]) != 0) { printf("***There is a letter in this expression. Please remove it.***\n\n"); check = 1; break; }
	}
	
	
	if (check == 0) {
		double answer = evaluate(input, sizeof(input));
		printf("= %.15g\n\n", answer);
	}
	
	
	
    
  }
  return 0;
}
