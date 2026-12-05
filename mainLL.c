#include "stdio.h"
#include "stdlib.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct node {
  int data;
  struct node *next;
} node;

void insertFirst(node **head, int data) {
  node *new = (node *)malloc(sizeof(node));
  if (!new)
    return;
  new->next = (*head);
  new->data = data;
  *head = new;
}

void insertLast(node **head, int data) {
  node *temp = *head;
  node *new = (node *)malloc(sizeof(node));
  if (!new)
    return;
  new->data = data;
  new->next = NULL;
  if (temp == NULL) {
    *head = new;
    return;
  }
  while (temp->next != NULL)
    temp = temp->next;
  temp->next = new;
}

void insertAtPosition(node **head, int data, int position) {
  if (position < 0) {
    return;
  }
  node *temp = *head;
  node *new = (node *)malloc(sizeof(node));
  if (!new)
    return;
  new->data = data;
  if (position == 0) {
    *head = new;
    if (temp == NULL)
      new->next = NULL;
    else
      new->next = temp;
    return;
  }
  int currPos = 0;
  node *prev = temp;
  if (temp == NULL) {
    printf("Invalid Position");
    free(new);
    return;
  }
  temp = temp->next;
  while (temp != NULL) {
    if (++currPos == position) {
      prev->next = new;
      new->next = temp;
      return;
    }
    prev = temp;
    temp = temp->next;
  }
  if (currPos + 1 == position) {
    prev->next = new;
    new->next = temp;
    return;
  }
  printf("Invalid Position");
  free(new);
}

void deletePos(node **head, int position) {
  if (position < 0 || *head == NULL) {
    return;
  }
  node *prev = NULL;
  node *curr = *head;
  int currNode = 0;
  while (curr != NULL) {
    if (currNode == position) {
      if (prev == NULL)
        *head = curr->next;
      else
        prev->next = curr->next;
      free(curr);
      return;
    }
    prev = curr;
    curr = curr->next;
    currNode++;
  }
  printf("Invalid Position");
}

node *MiddleNode(node *head) {
  node *slow = head;
  node *fast = head;
  while (fast != NULL && fast->next != NULL) {
    fast = fast->next->next;
    slow = slow->next;
  }
  if (slow)
    return slow;
  return NULL;
}

node *NthNodeFromEnd(node *head, int position) {
  if (position < 1)
    return NULL;
  node *NthNode = NULL;
  int currPos = 0;
  node *temp = head;
  while (head != NULL) {
    if (currPos == position - 1)
      NthNode = temp;
    else if (currPos >= position)
      NthNode = NthNode->next;
    head = head->next;
    currPos++;
  }
  if (NthNode)
    return NthNode;
  return NULL;
}

node *FindNthNodeFromEnd(node *head, int position) {
  if (!head || position < 1)
    return NULL;
  int currPos = 0;
  node *slow = head;
  while (head != NULL) {
    if (currPos == position - 1)
      break;
    currPos++;
    head = head->next;
  }
  if (!head)
    return NULL;
  while (head->next != NULL) {
    head = head->next;
    slow = slow->next;
  }
  return slow;
}

node *detectCycle(node *head) {
  node *slow = head;
  node *fast = head;
  while (fast != NULL && fast->next != NULL) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) {
      break;
    }
  }
  if (fast == NULL || fast->next == NULL)
    return NULL;
  slow = head;
  node *meetPoint = fast;
  while (slow != meetPoint) {
    slow = slow->next;
    fast = fast->next;
  }
  return fast;
}

int detectCycleLength(node *head) {
  node *fast = head;
  node *slow = head;
  while (fast != NULL && fast->next != NULL) {
    fast = fast->next->next;
    slow = slow->next;
    if (slow == fast)
      break;
  }
  if (fast == NULL || fast->next == NULL) {
    return 0;
  }
  fast = fast->next;
  int cycleLen = 1;
  while (fast != slow) {
    fast = fast->next;
    cycleLen++;
  }
  return cycleLen;
}

void removeCycle(node *head) {
  node *slow = head;
  node *fast = head;
  while (fast != NULL && fast->next != NULL) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast)
      break;
  }
  if (fast == NULL || fast->next == NULL)
    return;
  slow = head;
  if (slow == fast) {
    while (fast->next != slow) {
      fast = fast->next;
    }
    fast->next = NULL;
    return;
  }
  node *meetPoint = fast;
  node *prev = slow;
  while (slow != fast) {
    prev = fast;
    fast = fast->next;
    slow = slow->next;
  }
  prev->next = NULL;
}
void reverseList(node **head1) {
  if (!*head1 || (*head1)->next == NULL)
    return;
  node *prev = *head1;
  node *curr = (*head1)->next;
  prev->next = NULL;
  while (curr->next != NULL) {
    node *temp = curr->next;
    curr->next = prev;
    prev = curr;
    curr = temp;
  }
  curr->next = prev;
  *head1 = curr;
}

int main(void) {
  node *head = NULL;
  node *head2 = NULL;
}
