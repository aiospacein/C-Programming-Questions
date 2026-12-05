#include <_time.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define STACK_SIZE 100
typedef char stackType;
stackType stack[STACK_SIZE] = {0};
int stackPtr = 0;
bool isEmpty() { return (stackPtr == 0); }
bool isFull() { return stackPtr == STACK_SIZE; }
stackType pop(void) {
  if (isEmpty()) {
    printf("Stack is empty");
    return (stackType)-1;
  }
  return stack[--stackPtr];
}
void push(stackType data) {
  if (isFull())
    return;
  stack[stackPtr++] = data;
}
void IsParenthesisBalanced(char *str) {
  int c;
  while ((c = *str++) != '\0') {
    if ((c == '[') || (c == '(') || (c == '{')) {
      push(c);
    } else if ((c == ']') || (c == ')') || (c == '}')) {
      int lastElem = pop();
      if (!((c == ']' && lastElem == '[') || (c == ')' && lastElem == '(') ||
            (c == '}' && lastElem == '{'))) {
        printf("Not Balanced Parenthsis");
        return;
      }
    }
  }
  if (isEmpty()) {
    printf("String is balanced");
    return;
  }
  printf("Not Balanced Parenthsis");
}

// int main(void) {
//   char *str = "{[()]}";
//   IsParenthesisBalanced(str);
// }

////Queue===========///////
#define QUEUE_SIZE 5
typedef char queueType;

typedef struct queue {
  int head;
  int tail;
  int count;
  queueType data[QUEUE_SIZE];
} queue;

queue Q = {.head = 0, .tail = 0, .count = 0, .data = {0}};

bool isEmptyQ(const queue *q) {
  if (!q)
    return false;
  return (!q->count);
}
bool isFullQ(const queue *q) {
  if (!q)
    return false;
  return (q->count == QUEUE_SIZE);
}

void enQueue(queue *q, queueType data) {
  if (isFullQ(q)) {
    return;
  }
  if (!q)
    return;
  q->data[q->tail] = data;
  q->tail = (q->tail + 1) % QUEUE_SIZE;
  q->count++;
}

bool deQueue(queue *q, queueType *result) {
  if (q == NULL || result == NULL || isEmptyQ(q)) {
    return false;
  }
  *result = q->data[q->head];
  q->head = (q->head + 1) % QUEUE_SIZE;
  q->count--;
  return true;
}

void printQ(const queue *q) {
  if ((!q) || (isEmptyQ(q))) {
    return;
  }
  int idx = q->head;
  do {
    printf("%c ", q->data[idx]);
    idx = (idx + 1) % QUEUE_SIZE;
  } while (idx != q->tail);
  printf("\n");
}

int main(void) {
  queueType result;
  enQueue(&Q, 'A');
  enQueue(&Q, 'B');
  enQueue(&Q, 'C');
  deQueue(&Q, &result);
  printf("%c ", result);
  enQueue(&Q, 'D');
  enQueue(&Q, 'E');
  enQueue(&Q, 'F');
  printQ(&Q);
}
