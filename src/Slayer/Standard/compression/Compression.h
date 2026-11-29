#ifndef COMPRESSION_COMPRESSION_H
#define COMPRESSION_COMPRESSION_H

enum ECompressionMethod
{
	COMP_NONE,
	COMP_LZO,
	NUM_COMP_TYPES
};

bool IsCompressedFile(char* pId);
int GetCompressedBlockSize(unsigned char* pHeader);
void ParseCompressionHeader(unsigned char* data, int& size, ECompressionMethod& method);
int CompressData(int method, int inSize, void* inData, int* outSize, void** outData);
int DecompressBlock(int method, int inSize, void* inData, int* outSize, void* outData);

#endif
