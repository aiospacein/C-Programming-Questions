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
unsigned ExtractNBits(unsigned data, int bitPos, int Width) {
  // validate input
  if ((bitPos < Width) || (bitPos > 32))
    return 0;
  unsigned mask = ((1 << (bitPos + 1)) - 1) & (~((1 < (bitPos - Width)) - 1));
  return ((data & mask) >> (bitPos - Width));
}
//=================//
int FindUniqueNo(int *arr, int len) {
  int ones = 0, twos = 0;

  for (int i; i < len; i++) {
    ones = (arr[i] ^ ones) & ~twos;
    twos = (arr[i] ^ twos) & ~ones;
  }

  return ones;
}
//=================//
void FindTwoUniqueNo(int *arr, int len) {
  int num1 = 0, num2 = 0;
  int res = 0;
  int size = len;
  while (size--) {
    res ^= arr[size];
  }
  int rightSetBit = res & -res;
  while (len--) {
    if (rightSetBit & arr[len])
      num1 ^= arr[len];
    else
      num2 ^= arr[len];
  }
  printf("Nume 1 %d Num 2 is %d", num1, num2);
}
//=================//
void GenAllPossibleBitComb(int width) {
  int total = (1 << width);
  // inner loop outer loop
  for (int i = 0; i < total; i++) {        // 0,1,2,3...2^width
    for (int j = width - 1; j >= 0; j--) { // 0,1,2
      // int res = ((1 << j) & i)?1:0;
      printf("%d", ((1 << j) & i) ? 1 : 0);
    }
    printf("\n");
  }
}
//=================//
int BitwiseRightShiftWithoutOprator(int In, int ShiftBy) {
  int res = 0;
  for (int i = ShiftBy; i < 32; i++) {
    if (In & (1 << i)) {
      res |= (1 << (i - ShiftBy));
    }
  }
  return res;
}
//=================//
int XorWithoutXor(int a, int b) { return (((~a) & b) | ((a) & ~b)); }
//=================//
int IsolateRightMostSetBit(int a) { return (a & -a); }
//=================//
int MaskNBits(int a, int width) { return (((1 << (width)) - 1) & a); }
//=================//
int ReverseBits(int a) {
  int res = 0;
  res = ((a & 0x0000FFFF << 16) | (a & 0xFFFF0000 >> 16));
  res = ((res & 0x00FF00FF << 8) | (res & 0xFF00FF00 >> 8));
  res = ((res & 0x0F0F0F0F << 4) | (res & 0xF0F0F0F0 >> 4));
  res = ((res & 0x33333333 << 2) | (res & 0xCCCCCCCC >> 4));
  res = ((res & 0x55555555 << 1) | (res & 0xAAAAAAAA >> 1));
  return res;
}
//=================//
int RotateBitsLeft(int val, int shiftSize) {
  int res = val << shiftSize;
  return (res | (val >> (32 - shiftSize)));
}
//=================//
int SetBitsWoArithmeticOperations(int val) {
  int res = ((1 << val) - 1);
  return (res << (32 - val));
}
//=================//
int SingleNumberInArr(int *arr, int a) {
  int res = 0;
  while (a--) {
    res ^= arr[a];
  }
  return res;
}
//=================//
int SwapOddEvenBits(int a) {
  int res = (a & 0xAAAAAAAA) >> 1;
  return (res | ((a & 0x55555555) << 1));
}
//=================//
int Toggle3rd5thBit(int a) { return (a ^ ((1 << 3) | (1 << 5))); }
//=================//
int Exchange3rd5thBit(int a) {
  int thrd = (a >> 3) & 0x1;
  int fifth = (a >> 5) & 0x1;
  if (thrd != fifth) {
    return (a ^ ((1 << 3) | (1 << 5)));
  }
  return a;
}
//=================//
int main(void) {
  int a = 7, b = 8, c = 0;
  char arr[33] = {[32] = '\0'};
  // int buff[7] = {6, 1, 3, 3, 3, 6, 6};
  // int buff[7] = {6, 9, 3, 5, 3, 6, 5};
  //=================//
  printf("Enter values a and b\n");
  // scanf("%d %d", &a, &b);
  scanf("%d", &a);
  printBin(a);
  // printBin(b);
  // scanf("%d %d %d", &a, &b, &c);
  // printf("Product of %d and %d is %llu\n", a, b, pwrAtoB(a, b));
  //=================//
  // printf("Please enter value to validate alternative bits\n");
  // printf("Binary value is: ");
  // printBin(c);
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
  // printf("%s :: ", IsSignOpp(a, b) ? "Yes" : "No");
  //=================//
  // printf("%d ", ExtractNBits(a, b, c));
  // printBin(ExtractNBits(a, b, c));
  //=================//
  // printf("%d is ::", FindUniqueNo(buff, 7));
  // printf("%d", FindUniqueNo(buff, sizeof(buff) / sizeof(buff[0])));
  // FindTwoUniqueNo(buff, sizeof(buff) / sizeof(buff[0]));
  // GenAllPossibleBitComb(a);
  // printBin(BitwiseRightShiftWithoutOprator(a, b));
  // printBin(XorWithoutXor(a, b));
  // printBin(IsolateRightMostSetBit(a));
  // printBin(MaskNBits(a, b));
  // printBin(ReverseBits(a));
  // printBin(RotateBitsLeft(a, b));
  // printBin(SetBitsWoArithmeticOperations(a));
  // printf("%d", SingleNumberInArr(buff, sizeof(buff) / sizeof(buff[0])));
  // printBin(Toggle3rd5thBit(a));
}