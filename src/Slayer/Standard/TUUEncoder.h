#ifndef TUUENCODER_H
#define TUUENCODER_H

struct TUUEncoder
{
	static bool UUEncode(const unsigned char* pbSrcData, int nSrcLen, char* pszDest, int* pnDestLen);
	static bool UUDecode(unsigned char* pbSrcData, int nSrcLen, unsigned char* pbDest, int* pnDestLen);
	static int UUEncodeGetRequiredLength(int nSrcLen);
	static int UUDecodeGetRequiredLength(int nSrcLen);
};

#endif
