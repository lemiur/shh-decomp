#ifndef STDBITARRAY_H
#define STDBITARRAY_H

struct TString;

unsigned int GetBits(const unsigned char* pBits, int bitOffs, int bitLength);
void PrintBits(const unsigned char* pBits, int numBits, TString& str);
void SetBits(unsigned char* pBits, int bitOffs, int bitLength, unsigned int value);

#endif
