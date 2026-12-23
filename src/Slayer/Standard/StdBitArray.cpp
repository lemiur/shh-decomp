// flags: /O2 /Ob2
#include "StdAssert.h"
#include <exception>
unsigned int GetBits(const unsigned char* pBits, int bitOffs, int bitLength) // FUNCTION: SHH 0x10c9b300
{

	unsigned int value = 0;

	pBits += bitOffs >> 3;
	bitOffs &= 7;


	if (bitOffs)
	{
		if (bitOffs + bitLength < 8)
		{

			unsigned char data = *pBits++;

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

// Writes the bits as a text of 0s and 1s, with the lowest bit of the first byte at the right end. SetBits()
// counts the bits of a byte from the other end.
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


// Writes a number of 1 to 32 bits into a bit stream, starting at bit bitOffs. The bits of a byte are counted
// from its highest bit, and the highest bit of the number comes first. The value must fit into bitLength bits.
// GetBits() reads it back.
void SetBits(unsigned char* pBits, int bitOffs, int bitLength, unsigned int value) // FUNCTION: SHH 0x10c9b540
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
