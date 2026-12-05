#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
typedef char dataType;

typedef struct node {
  dataType data;
  struct node *next;
} node;

typedef struct Q {
  node *front;
  node *tail;
} Q;

Q q = {0};

void initQueue(Q *q) {
  if (!q)
    return;
  q->front = NULL;
  q->tail = NULL;
}

bool isEmptyQ(Q *q) {
  if (!q)
    return false;
  if ((q->front == NULL) && (q->tail == NULL))
    return true;
  return false;
}

bool enQueue(Q *q, dataType data) {
  if (!q)
    return false;
  node *newNode = (node *)malloc(sizeof(node));
  if (!newNode)
    return false;
  newNode->data = data;
  newNode->next = NULL;
  if (isEmptyQ(q)) {
    q->tail = q->front = newNode;
  } else {
    q->tail->next = newNode;
    q->tail = newNode;
  }
  return true;
}

bool deQueue(Q *q, dataType *data) {
  if (!q || data == NULL)
    return false;
  if (isEmptyQ(q))
    return false;
  *data = q->front->data;
  if (q->front == q->tail) {
    free(q->front);
    q->front = q->tail = NULL;
  } else {
    node *temp = q->front;
    q->front = q->front->next;
    free(temp);
  }
  return true;
}

bool peekQ(const Q *q, dataType *data) {
  if (!q || data == NULL)
    return false;
  if (isEmptyQ(q))
    return false;
  *data = q->front->data;
  return true;
}

void printQ(const Q *q) {
  if (!q)
    return;
  if (isEmptyQ(q))
    return;
  node *curr = q->front;
  while (curr != NULL) {
    printf("%c ", curr->data);
    curr = curr->next;
  }
}

void freeQueue(Q *q) {
  if (!q)
    return;
  if (isEmptyQ(q))
    return;
  node *curr = q->front;
  while (curr != NULL) {
    node *temp = curr;
    curr = curr->next;
    free(temp);
  }
  q->front = q->tail = NULL;
}