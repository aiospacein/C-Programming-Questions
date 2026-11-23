// pwr a to b bitwise
// assumptio both values are >= 0
#include <stdbool.h>
#include <stdio.h>

unsigned long long pwrAtoB(int a, int b) {
  unsigned int pwr = (unsigned int)b;
  unsigned long long res = 1;
  // validate inputs and return deafault result if in invalid
  //
  unsigned long long temp = (unsigned int)a;
  while (pwr > 0) {
    if (pwr & 0x1)
      res *= temp;
    temp *= (unsigned int)temp;
    pwr = pwr >> 1;
  }
  return res;
}
//=================//
bool IsAlternateBit(unsigned a) {
  // below wont work as it is only validating no two 11's together
  // return (((a & (a >> 1)) | (a & (a << 1))) == 0);
  unsigned x = a ^ (a >> 1);
  return (x & (x + 1)) == 0;
}
//=================//
void printBin(unsigned int a) {
  int size = sizeof(a) * 8;
  while (--size >= 0) {
    printf("%u", (a & (0x1 << size)) >> size);
  }
  printf("\n");
}
//=================//
int leftMostPos(unsigned int a) {
  int count = 0;
  while (a > 0) {
    a = a >> 1;
    count++;
  }
  return count;
}
//=================//
bool IsPalindrom(unsigned int a) {
  int rightPos = 0, leftPos = leftMostPos(a) - 1;
  while (leftPos > rightPos) {
    if (((a & (1 << leftPos)) >> leftPos) != (a & (1 << rightPos)))
      return false;
    rightPos++;
    leftPos--;
  }
  return true;
}
//=================//
bool IsMulOf3(unsigned a) {
  // 2^even power and 2^odd pwr some can be checked if 0 or 3 as even power have
  // 2 rem and odd power have 1
  int odd = 0, even = 0, idx = 0;
  if (a < 4) {
    if ((a == 0) || (a == 3)) {
      return true;
    } else
      return false;
  }

  while (a > 0) {
    if (0x1 & a) {
      even++;
    }
    a = a >> 1;
    if (0x1 & a) {
      odd++;
    }
    a = a >> 1;
  }
  return IsMulOf3(odd > even ? odd - even : even - odd);
}
//=================//
unsigned clearBitsMsbToPos(unsigned data, int bitPos) {
  // find MSB pos
  // build mask msb to bit Pos
  int msbPos = leftMostPos(data) + 1;
  return data & ~((~(1 << msbPos) - 1) & (~((1 << bitPos) - 1)));
}
//=================//
int NoOfBitFlipToMatch(unsigned a, unsigned b) {
  unsigned misMatch = a ^ b;
  int count = 0;
  while (misMatch) {
    misMatch &= (misMatch - 1);
    count++;
  }
  return count;
}
//=================//
void decToBinaryStr(int data, char *arr, int len) {
  // assuming length is same as unsigned bit size
  // buff is initialised to 0
  if (data < 0) {
    arr[0] = '-';
    data = -data;
  }
  while (data) {
    *(arr + --len) = (char)(data & 0x01) + '0';
    data = data >> 1;
  }

  while (len > 1) {
    *(arr + --len) = '0';
  }

  if (arr[0] != '-') {
    arr[0] = '0';
  }
}
//=================//
bool IsSignOpp(int a, int b) { return ((a ^ b) & (1 << 31)) ? 1 : 0; }
//=================//
unsigned ExtractNBits(int data, int Width, int bitPos) {
  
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

//=================//

//=================//

//=================//

//=================//
int main(void) {
  int a = 7, b = 8;
  char arr[33] = {[32] = '\0'};
  // printf("Enter value\n");
  //=================//
  printf("Enter values a and b\n");
  scanf("%d %d", &a, &b);
  // printf("Product of %d and %d is %llu\n", a, b, pwrAtoB(a, b));
  //=================//
  // printf("Please enter value to validate alternative bits\n");
  // scanf("%d", &a);
  // printf("Binary value is: ");
  // printBin(a);
  // printBin(b);
  // printf("Result is: %s \n", IsAlternateBit(a) ? "yes" : "no");
  //=================//
  // printf("Result is: %s \n", IsPalindrom(a) ? "yes" : "no");
  //=================//
  // printf("Value is : %s\n", IsMulOf3(a) ? "Yes" : "No");
  //=================//
  // printBin(clearBitsMsbToPos(a, b));
  //=================//
  // decToBinaryStr(a, arr, 32);
  // printf("This is string: %s \n", arr);
  //=================//
  // printf("%d :: ", NoOfBitFlipToMatch(a, b));
  // Count set bit is same type
  // detecting power of two check n & (n-1) is 0 if only 1 bit is set
  //=================//
  printf("%s :: ", IsSignOpp(a, b) ? "Yes" : "No");
}