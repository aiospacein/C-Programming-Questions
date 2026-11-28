#include "stdbool.h"
#include "stdio.h"
#include "stdlib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void printArr(int *arr, int len) {
  int idx = 0;
  while (idx != len) {
    printf("%d ", *(arr + idx++));
  }
  printf("\n");
}
//=================//
// void swap(int *add) {
//   *add = *(add) ^ *(add + 1);
//   *(add + 1) = *(add) ^ *(add + 1);
//   *add = *(add) ^ *(add + 1);
// }

void swap(int *add1, int *add2) {
  *add1 = *(add1) ^ *(add2);
  *(add2) = *(add1) ^ *(add2);
  *add1 = *(add1) ^ *(add2);
}
//=================//
void ReverseArr(int *arr, int len) {
  if (!arr || len == 0)
    return;
  int right = len - 1, left = 0;
  while (left < right) {
    int val = arr[left];
    arr[left] = arr[right];
    arr[right] = val;
    left++;
    right--;
  }
}
//=================//
void BubbleSort(int *arr, int len) {
  int idxSorted = 0;
  while (idxSorted < len) {
    int curr = 0;
    while (curr < (len - 1 - idxSorted)) {
      if (arr[curr] > arr[curr + 1]) {
        swap(&arr[curr], &arr[curr + 1]);
      }
      curr++;
    }
    idxSorted++;
  }
}
//=================//
void ArrayInteraction(int *arr1, int len1, int *arr2, int len2) {
  BubbleSort(arr1, len1);
  BubbleSort(arr2, len2);
  printArr(arr1, len1);
  printArr(arr2, len2);
  int ptr1 = 0, ptr2 = 0;
  while ((ptr1 < len1) & (ptr2 < len2)) {
    if (*(arr1 + ptr1) == *(arr2 + ptr2)) {
      printf("%d ", *(arr1 + ptr1));
      ptr1++;
      ptr2++;
    } else if (*(arr1 + ptr1) < *(arr2 + ptr2)) {
      ptr1++;
    } else {
      ptr2++;
    }
  }
}
//=================//
void ArrayLeader(int *arr, int len) {
  int lastLargest = 0;
  while (len--) {
    if (*(arr + len) > lastLargest) {
      printf("%d ", *(arr + len));
      lastLargest = *(arr + len);
    }
  }
}

void ProductExcSelf(int *arr, int len) {
  int *leftProd = (int *)malloc(sizeof(int) * len);
  int *rightProd = (int *)malloc(sizeof(int) * len);
  int *resProd = (int *)malloc(sizeof(int) * len);
  if (!leftProd || !rightProd) {
    free(leftProd);
    free(rightProd);
    return;
  }
  int idx = 0;
  int leftAccProd = 1, rightAccProd = 1;
  while (idx < len) {
    leftAccProd *= *(arr + idx);
    *(leftProd + idx) = leftAccProd;
    rightAccProd *= *(arr + (len - idx - 1));
    *(rightProd + (len - idx - 1)) = rightAccProd;
    idx++;
  }

  printArr(rightProd, len);
  printArr(leftProd, len);
  idx = 1;
  *resProd = rightProd[1];
  resProd[len - 1] = leftProd[len - 2];
  while (idx < len - 1) {
    resProd[idx] = (rightProd[idx + 1] * leftProd[idx - 1]);
    idx++;
  }
  printArr(resProd, len);
  free(leftProd);
  free(rightProd);
  free(resProd);
}
//=================//
void ArrayRotatorRight(int *arr, int len, int rotateBy) {
  if (!arr || len == 0)
    return;
  ReverseArr(arr, len);
  ReverseArr(arr, rotateBy);
  ReverseArr(arr + rotateBy, len - rotateBy);
  printArr(arr, len);
}
//=================//
bool DivSumPair(int *arr, int len, int k) {
  if (!arr || len <= 0 || len % 2 != 0 || k <= 0)
    return false;
  int *freqCount = calloc((size_t)k, sizeof(*freqCount));
  if (!freqCount) {
    return false;
  }
  int idx = len;
  while (idx-- > 0) {
    freqCount[((arr[idx] % k) + k) % k]++;
  }
  if (freqCount[0] % 2 != 0) {
    return false;
  }
  if (freqCount[k / 2] % 2 != 0) {
    return false;
  }
  idx = 1;
  int uprIdx = k / 2;
  while (idx < uprIdx) {
    if (freqCount[idx] != freqCount[k - idx]) {
      return false;
    }
    idx++;
  }
  if (idx == uprIdx) {
    return true;
  }
  return false;
}

//=================//
int DupNoDetector(int *arr, int len) {
  if (!arr || len < 2) {
    return -1;
  }
  // assuming [1 to n range and n+1 elments]
  // validate inputs range all between 1 to n
  int slow = arr[0];
  int fast = arr[0];
  do {
    slow = arr[slow];
    fast = arr[arr[fast]];
  } while (slow != fast);
  slow = arr[0];
  while (slow != fast) {
    slow = arr[slow];
    fast = arr[fast];
  }
  return slow;
}
//=================//
void RemoveDuplicates(int *arr, int len) {
  if (!arr || len < 2) {
    return;
  }
  int lastValidPos = 0;
  int lastDupIdx = 1;
  for (int idx = 0; idx < len; idx++) {
    for (int chk = lastValidPos + 1; chk < len; chk++) {
      if (arr[idx] != arr[chk]) {
        lastValidPos = chk;
      } else {
        lastDupIdx = chk;
      }
    }
  }
}
//=================//

//=================//
void QuickSort(int *arr, int len) {
  
    }
    //=================//

    //=================//

    //=================//

    //=================//

    //=================//

    //=================//

    //=================//

    //=================//

    //=================//

    //=================//

    //=================//

    //=================//
    int main(void) {
  int buff1[4] = {9, 7, 5, -3};
  // int buff1[5] = {1, 2, 3, 4, 5};
  int buff2[7] = {5, 10, 3, 7, 9, 8, 11};
  int buff1Size = sizeof(buff1) / sizeof(buff1[0]);
  int buff2Size = sizeof(buff2) / sizeof(buff2[0]);
  //   printArr(buff1, sizeof(buff1) / sizeof(buff1[0]));
  //   BubbleSort(buff1, buff1Size);
  //   printArr(buff1, buff1Size);
  //=================//
  //   ArrayInteraction(buff1, buff1Size, buff2, buff2Size);
  //   ArrayLeader(buff1, buff1Size);
  //   ProductExcSelf(buff1, buff1Size);
  // ArrayRotatorRight(buff1, buff1Size, 2);
  printf("%s", DivSumPair(buff1, buff1Size, 6) ? "True" : "False");
}
