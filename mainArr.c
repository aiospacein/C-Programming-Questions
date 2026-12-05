#include "stdbool.h"
#include "stdio.h"
#include "stdlib.h"
#include <limits.h>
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
  int newlen = 1;

  for (int idx = newlen; idx < len; idx++) {
    bool seen = false;
    for (int cmpIdx = 0; cmpIdx < newlen; cmpIdx++) {
      if (arr[cmpIdx] == arr[idx]) {
        seen = true;
        break;
      }
    }
    if (!seen) {
      arr[newlen++] = arr[idx];
    }
  }
  printArr(arr, newlen);
}
//=================//
// wrong
int EquilibIdx(int *arr, int len) {
  // if (!arr || len < 3) {
  return -1;
  // }
}
//=================//
// int Pivot(arr, low, int len) {
//   if (len < 0) {
//     return -1;
//   }
//   return (len / 2);
// }
// void QuickSort(int *arr, int low, int high) {
//   int pivot = Pivot(arr, low, high);

//   QuickSort(arr, low,  pivot-1);
//   QuickSort(arr, pivot+1, high);
// }
// void sort(int *arr, int len) { QuickSort(arr, 0, len); };
//=================//
void LongestConsStrech(int *arr, int len) {
  if (!arr || len < 1) {
    return;
  }
  BubbleSort(arr, len);
  int first = 0, last = 0, lenth = 0, currLength = 0, idx = 0;
  while (idx++ < len) {
    if (arr[idx] - arr[idx - 1] <= 1) {
      currLength++;
    } else {
      if (lenth < currLength) {
        lenth = currLength;
        currLength = 0;
      }
    }
  }
  if (lenth < currLength) {
    lenth = currLength;
  }
  printf("%d", lenth);
}
//=================//
void MajorityElemIdentify(int *arr, int len) {
  if (!arr || len < 1)
    return;
  int candidate = arr[0], count = 0;
  int idx = 1;
  while (idx < len) {
    if (arr[idx] == candidate) {
      count++;
    } else {
      count--;
      if (count <= 0)
        candidate = arr[idx];
    }
    idx++;
  }
}
//=================//
void MaxMinFinder(int *arr, int len) {
  if (!arr || len < 1) {
    return;
  }
  int idx = 1;
  int max = arr[0], min = arr[0];
  while (idx < len) {
    if (arr[idx] > max)
      max = arr[idx];
    if (arr[idx] < min)
      min = arr[idx];
    idx++;
  }
}
//=================//
void MinSumSubArr(int *arr, int len) {
  if (!arr || len < 1) {
    return;
  }
  int newlen = 1;
  int startIdx = 0;
  int *newArr = arr;
  int sumGlb = arr[0];
  int currSum = arr[0];
  for (int idx = 1; idx < len; idx++) {
    if (currSum < 0) {
      currSum += arr[idx];
    } else {
      currSum = arr[idx];
      startIdx = idx;
    }

    if (currSum < sumGlb) {
      sumGlb = currSum;
      newlen = idx - startIdx + 1;
      newArr = arr + startIdx;
    }
  }
  printArr(newArr, newlen);
}
//=================//
void MissingNo1To500(void) {
  int SumTotal1To500 = 500 * (501) / 2;
  int SumOfArray = (500 * (499) / 2) - 5; // after doing sum of whole array
  int missingNo = SumTotal1To500 - SumOfArray;
  printf("%d ", missingNo);
}
//=================//
void MultipleDuplicates(int *arr, int len) {
  for (int idx = 0; idx < len; idx++) {
    int foundBefore = idx - 1;
    bool doneBefore = false;
    while (foundBefore >= 0) {
      if (arr[foundBefore--] == arr[idx]) {
        doneBefore = true;
        break;
      }
    }
    if (doneBefore) {
      continue;
    }
    for (int cmpIdx = idx + 1; cmpIdx < len; cmpIdx++) {
      if (arr[idx] == arr[cmpIdx]) {
        printf("%d ", arr[idx]);
        break;
      }
    }
  }
}
//=================//
int PeakElementIdentifier(int *arr, int len) {
  if (!arr || len < 3) {
    return -1;
  }
  for (int idx = 1; idx < len - 2; idx++) {
    if ((arr[idx - 1] < arr[idx]) && (arr[idx + 1] < arr[idx])) {
      return arr[idx];
    }
  }
  return -1;
}
//=================//
void PositiveNegativeRearrange(int *arr, int len) {
  if (!arr || len < 1) {
    return;
  }
  int *aux = (int *)malloc(sizeof(*arr) * len);
  int idx = 0, auxIdx = 0;

  while (idx < len) {
    if (arr[idx] >= 0) {
      aux[auxIdx++] = arr[idx];
    }
    idx++;
  }
  idx = 0;
  while (idx < len) {
    if (arr[idx] < 0) {
      aux[auxIdx++] = arr[idx];
    }
    idx++;
  }
}
//=================//
void SelfRefrential(int *arr, int len) {
  if (!arr || len < 1) {
    return;
  }
  int *temp = (int *)malloc(sizeof(*arr) * len);
  if (!temp) {
    return;
  }
  for (int idx = 0; idx < len; idx++) {
    if ((arr[idx] < len) && (arr[idx] >= 0))
      temp[idx] = arr[arr[idx]];
    else
      temp[idx] = arr[idx];
  }
  memcpy(arr, temp, sizeof(*arr) * len);

  free(temp);
}
//=================//
int *SortedArrMerger(int *arr1, int len1, int *arr2, int len2, int *len) {
  if (!arr1 || !arr2 || len1 < 1 || len2 < 1) {
    *len = 0;
    return NULL;
  }
  int *temp = (int *)malloc(sizeof(*arr1) * (len1 + len2));
  if (!temp) {
    *len = 0;
    return NULL;
  }
  int idx1 = 0, idx2 = 0;
  for (int idx = 0; idx < (len1 + len2); idx++) {
    if (arr1[idx1] <= arr2[idx2])
      temp[idx] = arr1[idx1++];
    else
      temp[idx] = arr2[idx2++];
    if (idx1 == len1) {
      while (idx2 < len2) {
        temp[++idx] = arr2[idx2++];
      }
      break;
    }
    if (idx2 == len2) {
      while (idx1 < len1) {
        temp[++idx] = arr1[idx1++];
      }
      break;
    }
  }
  *len = len1 + len2;
  return temp;
}
//=================//
void TargetSumPair(int *arr, int len, int target) {
  if (!arr || len < 1) {
    return;
  }
  BubbleSort(arr, len);
  printArr(arr, len);
  int low = 0, high = len - 1;
  while (low < high) {
    int sum = arr[low] + arr[high];
    if (target == sum) {
      printf("%d %d \n", arr[low++], arr[high--]);
    } else if (target > sum)
      low++;
    else
      high--;
  }
}
//=================//
void ZeroSumSubarr(int *arr, int len) {
  if (!arr || len < 1) {
    return;
  }
  int sum = arr[0];
}
//=================//

//=================//

//=================//

//=================//
int main(void) {
  int buff1[] = {3, 1, -4, 2, 1, 4, 3, 2, 7, 8, 2, 3, 1};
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
  // printf("%s", DivSumPair(buff1, buff1Size, 6) ? "True" : "False");
  // RemoveDuplicates(buff1, buff1Size);
  // printf("%d", EquilibIdx(buff1, buff1Size));
  // LongestConsStrech(buff1, buff1Size);
  // MinSumSubArr(buff1, buff1Size);
  // MissingNo1To500();
  // MultipleDuplicates(buff1, buff1Size);
  TargetSumPair(buff1, buff1Size, 4);
}

// TODO
// QuickSort
// Heap Sort
// Hash Table
// prefix sum ==0
// prefix min/max sum