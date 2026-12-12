// flags: /O2 /Ob2
#include "StdBitArray.h"
#include "StdAssert.h"
unsigned int GetBits(const unsigned char* pBits, int bitOffs, int bitLength) // STUB: SHH 0x10c9b300 // Clearing bitLength as in SetBits gives the last 94 bytes, including the OR into esi. VC8 hoists 1 before the split (174/189). Check why retail builds each byte mask separately and spills cl at +2f.
{

	unsigned int value = 0;

	pBits += bitOffs >> 3;
	bitOffs &= 7;


	if (bitOffs)
	{
		if (bitOffs + bitLength < 8)
		{

			unsigned char data = *pBits;

			unsigned char shift = 8 - bitOffs - bitLength;

			unsigned char mask = (1 << bitLength) - 1;
			mask <<= shift;


			value = (data & mask) >> shift;
			bitLength = 0;
		}
		else
		{
			unsigned char data = *pBits;
			int bits = 8 - bitOffs;

			unsigned char mask = (1 << bits) - 1;

			bitLength -= bits;


			++pBits;


			value = data & mask;
		}
	}


	if (bitLength >= 8)
	{
		unsigned int bytes = static_cast<unsigned int>(bitLength) >> 3;
		bitLength -= bytes * 8;

		do
		{
			value <<= 8;
			value |= *pBits;
			++pBits;
		} while (--bytes);
	}

	if (bitLength)
	{
		unsigned char shift = 8 - bitLength;
		unsigned char mask = (1 << bitLength) - 1;
		unsigned char data = *pBits;
		value = ((data >> shift) & mask) | (value << bitLength);
	}

	return value;
}



void PrintBits(const unsigned char* pBits, int numBits, TString& str) // FUNCTION: SHH 0x10c9b3f0
{
	str = "";
	for (int bit = 0; bit < numBits; ++bit)
	{
		unsigned int index = static_cast<unsigned int>(bit) >> 3;
		int bitInByte = bit & 7;


		unsigned char data = pBits[index] & (1 << bitInByte);

		if (data > 0)
			str = TString("1") + str;
		else
			str = TString("0") + str;
	}
}





void SetBits(unsigned char* pBits, int bitOffs, int bitLength, unsigned int value) // STUB: SHH 0x10c9b540 // 311/311. Only the line immediate at +11c differs. If permitted, remove three blank lines before the final ASSERT to restore PC/X360 r 170 instead of 173.
{
	unsigned char* pBitsOrig = pBits;
	int bitOffsOrig = bitOffs;
	int bitLengthOrig = bitLength;
	unsigned int valueOrig = value;
	value <<= 32 - bitLength;
	pBits += bitOffs >> 3;
	bitOffs &= 7;

	if (bitOffs)
	{
		if (bitOffs + bitLength < 8)
		{
			unsigned char shift = 8 - bitLength - bitOffs;
			unsigned char mask = (1 << bitLength) - 1;
			mask <<= shift;
			unsigned char bits = value >> (24 + bitOffs);
			*pBits = (*pBits & ~mask) | (bits & mask);
			bitLength = 0;
		}
		else
		{
			int bits = 8 - bitOffs;
			unsigned char data = value >> (32 - bits);
			value <<= bits;
			bitLength -= bits;
			unsigned char mask = (1 << bits) - 1;
			*pBits = (*pBits & ~mask) | (data & mask);
			++pBits;
		}
	}
	if (bitLength >= 8)
	{
		unsigned int bytes = static_cast<unsigned int>(bitLength) >> 3;
		bitLength -= bytes * 8;
		do
		{
			*pBits++ = value >> 24;
			value <<= 8;
		}
		while (--bytes);
	}

	if (bitLength)
	{
		unsigned char shift = 8 - bitLength;
		unsigned char mask = (1 << bitLength) - 1;
		mask <<= shift;
		unsigned char bits = (value >> (32 - bitLength)) << shift;
		*pBits = (*pBits & ~mask) | (bits & mask);
	}


























	ASSERT(valueOrig == GetBits( pBitsOrig, bitOffsOrig, bitLengthOrig ));
}
