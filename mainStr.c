
#include "string.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void printArr(int *arr, int len) {
  int idx = 0;
  while (idx != len) {
    printf("%d ", *(arr + idx++));
  }
  printf("\n");
}

int StrLen(char *c) {
  int len = 0;
  while (*c++ != '\0') {
    len++;
  }
  return len;
}

void AlphabetEncodeBy3(char *c) {
  int len = StrLen(c);
  while (len--) {
    *c = *c + 3;
    if (*c > 'z') {
      *c = *c % 'z';
    }
  }
}

bool IsPanagram(char *str) {
  unsigned chk = 0;
  char c;
  while (*str != '\0') {
    c = *str++;
    if ((c >= 'a') && (c <= 'z')) {
      chk |= (1 << (c - 'a'));
    } else if ((c >= 'A') && (c <= 'Z')) {
      chk |= (1 << (c - 'A'));
    }
    if (chk == 0x3FFFFFFU)
      return true;
  }
  return false;
}

bool SubStr(char *str, char *subStr) {
  int subStrIdx = 0;
  for (; *str != '\0'; str++) {
    char c = *str;
    if (c == *(subStr + subStrIdx)) {
      subStrIdx++;
      if (*(subStr + subStrIdx) == '\0') {
        return true;
      }
    } else {
      subStrIdx = 0;
    }
  }
  return false;
}

void ReversString(char *str) {
  int len = StrLen(str);
  int low = 0, high = len - 1;
  while (low < high) {
    char temp = str[low];
    str[low++] = str[high];
    str[high--] = temp;
  }
}

int CountingBalanced01s(char *str) {
  if (*str == '\0') {
    return -1;
  }
  int len = StrLen(str);
  int *freq = (int *)calloc(2 * len + 1, sizeof(int));
  if (!freq)
    return -1;
  int *MidPtr = freq + len + 1;
  MidPtr[0] = 1;
  int val = 0;
  int count = 0;
  for (; *str != '\0'; str++) {
    if (*str == '0')
      val--;
    else
      val++;
    count += MidPtr[val];
    MidPtr[val]++;
  }
  free(freq);
  return count;
}

int CountCharOccurance(char *str, char ch) {
  if (!str || ch == '\0') {
    return -1;
  }
  int count = 0;
  for (; *str != '\0'; str++) {
    if (*str == ch) {
      count++;
    }
  }
  return count;
}

void Lps(char *str, int *lps) {
  int len = StrLen(str);
  lps[0] = 0;
  for (int idx = 1; idx < len; idx++) {
    int count = 0;
    for (int i = 0; i < idx; i++) {
      int j = 0;
      while (j <= i && (str[j] == str[idx - i + j])) {
        j++;
      }
      if (j > i) {
        count = i + 1;
      }
    }
    lps[idx] = count;
  }
}

int CountSubStrOccurance(char *str, char *subStr) {
  if (!str || !subStr) {
    return -1;
  }
  int lenSubStr = StrLen(subStr);
  if (lenSubStr < 1) {
    return -1;
  }
  int *lps = (int *)calloc(lenSubStr, sizeof(*lps));
  Lps(subStr, lps);
  printArr(lps, lenSubStr);
  int count = 0;
  int subStrCount = 0;
  for (; *str != '\0'; str++) {
    while (count > 0 && *str != subStr[count]) {
      count = lps[count - 1];
    }
    if (*str == subStr[count]) {
      count++;
    }
    if (count == lenSubStr) {
      count = 0;
      subStrCount++;
    }
  }
  return subStrCount;
}

void ConsonantVowel(char *str) {
  int vowel = 0, consanant = 0;
  for (; *str != '\0'; str++) {
    if ((*str == 'a') || (*str == 'e') || (*str == 'i') || (*str == 'o') ||
        (*str == 'u') || (*str == 'A') || (*str == 'E') || (*str == 'I') ||
        (*str == 'O') || (*str == 'U')) {
      vowel++;
    } else {
      if ((*str <= 'z' && *str >= 'a') || (*str <= 'Z' && *str >= 'A')) {
        consanant++;
      }
    }
  }
  printf("vowel: %d, Consnat %d", vowel, consanant);
}

bool IsPalindrom(char *str, int len) {
  if (!str)
    return false;
  //   int len = StrLen(str);
  if (len < 0)
    return false;
  //   printf("%d \n", len);
  int low = 0, high = len - 1;
  while (low < high && (str[low] == str[high])) {
    low++;
    high--;
  }
  if (low >= high) {
    return true;
  }
  return false;
}

void LongestPalindromSubstr(char *str) {
  // brut force
  if (!str) {
    return;
  }
  int strLen = StrLen(str);
  if (strLen < 2) {
    return;
  }
  int length = 0;
  for (int start = 0; start < strLen; start++) {
    for (int len = 1; start + len <= strLen; len++) {
      if (len > length && IsPalindrom(str + start, len)) {
        length = len;
      }
    }
  }
  printf("%d ", length);
}

void countFreq(char *str) {
  if (!str)
    return;
  int freq['z' + 1] = {0};
  char c;
  while ((c = *str++) != '\0') {
    if ((c >= 'a') && (c <= 'z') || (c >= 'A') && (c <= 'Z')) {
      freq[c]++;
    }
  }
  int idx = 'A';
  printf("Output:");
  do {
    if (freq[idx] == 0)
      continue;
    printf("%c : %d \n", idx, freq[idx]);
  } while (idx++ < 'z');
}

char firstNonRepeating(char *str) {
  if (!str)
    return '\0';
  int freq['z' + 1] = {0};
  int c;
  char *stratPtr = str;
  while ((c = *str++) != '\0') {
    if (((c >= 'A') && (c <= 'Z')) || ((c >= 'a') && (c <= 'z')))
      freq[c]++;
  }
  while ((c = *stratPtr++) != '\0') {
    if ((((c >= 'A') && (c <= 'Z')) || ((c >= 'a') && (c <= 'z'))) &&
        (freq[c] == 1))
      return c;
  }
  return '\0';
}

char firstRepeating(char *str) {
  if (!str)
    return '\0';
  int freq['z' + 1] = {0};
  int c;
  char *startPtr = str;
  while ((c = *str++) != '\0') {
    if (((c >= 'A') && (c <= 'Z')) || ((c >= 'a') && (c <= 'z'))) {
      freq[c]++;
    }
  }
  while ((c = *startPtr++) != '\0') {
    if ((((c >= 'A') && (c <= 'Z')) || ((c >= 'a') && (c <= 'z'))) &&
        (freq[c] > 1))
      return c;
  }
  return '\0';
}

void advanceByOne(char *str) {
  if (!str)
    return;
  while (str[1] != '\0') {
    *str = str[1];
    str++;
  }
}

void removeDuplicates(char *str) {
  if (!str)
    return;
  int len = StrLen(str);
  int newLen = len;
  for (int idx = 0; idx < len; idx++) {
    for (int idx2 = idx + 1; idx2 < newLen; idx2++) {
      if (str[idx] == str[idx2]) {
        advanceByOne(str + idx2--);
        newLen--;
      }
    }
  }
  str[newLen] = '\0';
}

void removeDuplicates01(char *str) {
  if (!str)
    return;
  int freq[256] = {0};
  unsigned char c;
  char *read = str, *write = str;
  while ((c = *str++) != '\0') {
    freq[c]++;
  }
  while ((c = *read++) != '\0') {
    if (freq[c] >= 1) {
      freq[c] = 0;
      *write++ = c;
    }
  }
  *write = '\0';
}

bool areAnagrams(char *str1, char *str2) {
  if ((!str1) || (!str2))
    return false;
  int freq1[256] = {0};
  int freq2[256] = {0};
  int len1 = StrLen(str1);
  int len2 = StrLen(str2);
  while (--len1 >= 0) {
    unsigned char c1 = str1[len1];
    unsigned char c2 = str2[len1];
    if (((c1 >= 'A') && (c1 <= 'Z')) || ((c1 >= 'a') && (c1 <= 'z')))
      freq1[c1]++;
    if (((c2 >= 'A') && (c2 <= 'Z')) || ((c2 >= 'a') && (c2 <= 'z')))
      freq2[c2]++;
  }
  while (--len2 >= 0) {
    unsigned char c1 = str1[len2];
    if (freq1[c1] != freq2[c1])
      return false;
  }
  return true;
}

bool IsPalindromeIgnoreNonAlpha(char *str) {
  if (!str)
    return false;
  int len = StrLen(str);
  int low = 0, high = len - 1;
  while (low < high) {
    while ((low < high) && !isalpha(str[low])) {
      low++;
    }
    while ((low < high) && !isalpha(str[high])) {
      high--;
    }
    if (!((str[low] == str[high]) ||
          (abs(str[low] - str[high]) == ('a' - 'A'))))
      return false;
    low++;
    high--;
  }
  return true;
}

bool isRotation(char *str1, char *str2) {
  if (!str1 || !str2)
    return false;
  int len1 = StrLen(str1);
  if (len1 != StrLen(str2))
    return false;
  if (len1 == 0)
    return true;
  for (int shift = 0; shift < len1; shift++) {
    int idx1 = 0;
    while (idx1 < len1 && str1[idx1] == str2[(idx1 + shift) % len1])
      idx1++;
    if (idx1 == len1)
      return true;
  }
  return false;
}

bool isSubStr(char *str, char *subStr) {
  // brute force
  if (!str || !subStr)
    return false;

  int len = StrLen(str);
  int subLen = StrLen(subStr);
  if (subLen > len)
    return false;
  for (int idx = 0; idx < len - subLen + 1; idx++) {
    int k = 0;
    while ((k < subLen) && (str[idx + k] == subStr[k]))
      k++;
    if (k == subLen)
      return true;
  }
  return false;
}

bool isRotation01(char *str1, char *str2) {
  if (!str1 || !str2)
    return false;
  int len1 = StrLen(str1);
  if (len1 != StrLen(str2))
    return false;
  if (len1 == 0)
    return true;
  char *conc = (char *)malloc(2 * len1 * sizeof(*str1));
  if (!conc)
    return false;
  int idx = 0;
  while (idx < (2 * len1 - 1)) {
    conc[idx] = str1[idx % len1];
    idx++;
  }
  conc[idx] = '\0';
  bool result = isSubStr(conc, str2);
  free(conc);
  return result;
}

int longestUniqueSubstring(char *str) {
  if (!str)
    return 0;
  int len = StrLen(str);
  if (!len)
    return 0;
  int freq[256] = {0};
  int idx = 0, length = 0;
  int currLength = 0;
  int stratPtr = 0;
  while (idx < len) {
    unsigned char c = str[idx];
    if (freq[c] > 0) {
      if (currLength > length)
        length = currLength;
      int inc = stratPtr;
      while ((unsigned char)str[stratPtr] != c) {
        freq[(unsigned char)str[stratPtr]]--;
        stratPtr++;
      }
      currLength = currLength - (stratPtr - inc);
      stratPtr++;
    } else {
      freq[(unsigned char)c]++;
      currLength++;
    }
    idx++;
  }
  if (currLength > length)
    length = currLength;
  return length;
}

void reverseStrLen(char *str, int len) {
  if (!str || len < 2)
    return;
  int low = 0, high = len - 1;
  while (low < high) {
    char temp = str[low];
    str[low++] = str[high];
    str[high--] = temp;
  }
}

void reverseWords(char *str) {
  if (!str)
    return;
  int len = StrLen(str);
  if (!len)
    return;
  int idx = 0;
  while (idx < len) {
    int wrdLen = 0;
    while ((idx < len) && str[idx] != ' ') {
      wrdLen++;
      idx++;
    }
    reverseStrLen(str + (idx - wrdLen), wrdLen);
    idx++;
  }
}

void reverseString(char *str) {
  // reverse whole string
  //reverse each letter
}

int main(void) {
  char str[] = "xabay";
  char subStr[] = "ana";
  //   printf("%d",StrLen(str));
  //   AlphabetEncodeBy3(str);
  //   printf("%d", SubStr(str, "ffer"));
  //   printf("%s\n", str);
  //   ReversString(str);
  //   printf("%s\n", str);
  //   printf("%d\n", CountSubStrOccurance(str, subStr));
  //   printf("%d\n", IsPalindrom(str, sizeof(str) / sizeof(*str) - 1));
  LongestPalindromSubstr(str);
  // printf("%d\n", IsPalindrom(str, sizeof(str) / sizeof(*str) - 1));
}

// 10 have to do
