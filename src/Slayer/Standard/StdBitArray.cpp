// flags: /O2 /Ob2
#include "StdBitArray.h"
#include "StdAssert.h"
unsigned int GetBits(const unsigned char* pBits, int bitOffs, int bitLength) // STUB: SHH 0x10c9b300 // Partial-byte extraction uses different byte registers and shift sequences.
{
	pBits += bitOffs >> 3;
	bitOffs &= 7;
	unsigned int value = 0;

	if (bitOffs)
	{
		if (bitOffs + bitLength < 8)
		{
			unsigned char data = *pBits;
			unsigned char shift = 8 - bitLength - bitOffs;
			unsigned char mask = ((1 << bitLength) - 1) << shift;
			return (data & mask) >> shift;
		}

		int bits = 8 - bitOffs;
		unsigned char mask = (1 << bits) - 1;
		value = *pBits & mask;
		++pBits;
		bitLength -= bits;
	}

	if (bitLength >= 8)
	{
		unsigned int bytes = static_cast<unsigned int>(bitLength) >> 3;
		bitLength -= bytes * 8;
		do
		{
			value = (value << 8) | *pBits++;
		}
		while (--bytes);
	}

	if (bitLength)
	{
		unsigned char mask = (1 << bitLength) - 1;
		value = (value << bitLength) | ((*pBits >> (8 - bitLength)) & mask);
	}
	return value;
}




























void PrintBits(const unsigned char* pBits, int numBits, TString& str) // STUB: SHH 0x10c9b3f0 // Bit test and TString temporary lifetime produce different code.
{
	str = "";
	for (int bit = 0; bit < numBits; ++bit)
	{
		int bitInByte = bit & 7;
		unsigned char mask = 1 << bitInByte;
		if ((pBits[static_cast<unsigned int>(bit) >> 3] & mask) > 0)
		{
			str = TString("1") + str;
		}
		else
		{
			str = TString("0") + str;
		}
	}
}





void SetBits(unsigned char* pBits, int bitOffs, int bitLength, unsigned int value) // STUB: SHH 0x10c9b540 // Partial-byte merge ordering and loop register allocation differ.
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
			unsigned char mask = ((1 << bitLength) - 1) << shift;
			unsigned char bits = value >> (24 + bitOffs);
			*pBits = (*pBits & ~mask) | (bits & mask);
			bitLength = 0;
		}
		else
		{
			int bits = 8 - bitOffs;
			unsigned char data = value >> (32 - bits);
			unsigned char mask = (1 << bits) - 1;
			*pBits = (*pBits & ~mask) | (data & mask);
			++pBits;
			value <<= bits;
			bitLength -= bits;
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
		unsigned char mask = ((1 << bitLength) - 1) << shift;
		unsigned char bits = (value >> (32 - bitLength)) << shift;
		*pBits = (*pBits & ~mask) | (bits & mask);
	}



























	ASSERT(valueOrig == GetBits( pBitsOrig, bitOffsOrig, bitLengthOrig ));
}
