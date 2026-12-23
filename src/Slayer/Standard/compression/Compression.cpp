// Compression.cpp -- compression headers and LZO blocks.
#include "Compression.h"
#include "minilzo.h"
#include "../StdMem_Helper.h"
#include "../StdMem_Track.h"
#include <string.h>
#include <exception>
enum { COMPRESSION_BLOCK_SIZE = 64 * 1024 };

union TCompressionId
{
	char name[4];
	unsigned int code;
};
struct TCompressionSize { unsigned char bytes[4]; };

struct TCompressionMethod
{
	TCompressionId id;
	ECompressionMethod method;
};

static const TCompressionMethod methods[NUM_COMP_TYPES] =
{
	{ { "NUL" }, COMP_NONE },
	{ { "LZO" }, COMP_LZO }
};
static ECompressionMethod GetMethod(char* name) // FUNCTION: SHH 0x100a73d0 static GetMethod
{
	ECompressionMethod CompressionType = COMP_NONE;
	unsigned int Index = NUM_COMP_TYPES;
	while (Index--)
	{
		if (StrICmp(methods[Index].id.name, name) == 0)
		{
			CompressionType = methods[Index].method;
			break;
		}
	}
	return CompressionType;
}

struct TCompressionHeader
{
	TCompressionId id;
	TCompressionSize size;
};








bool IsCompressedFile(char* pId) // FUNCTION: SHH 0x100a7300
{
	return StrICmp(pId, "LZO") == 0;
}

int GetCompressedBlockSize(unsigned char* pHeader) // FUNCTION: SHH 0x100a7320
{
	int size = 0;
	for (int i = 0; i < static_cast<int>(sizeof(TCompressionSize)); ++i)
	{
		size = (size << 8) + pHeader[i];
	}
	return size;
}

void ParseCompressionHeader(unsigned char* data, int& size, ECompressionMethod& method) // FUNCTION: SHH 0x100a7370
{
	method = GetMethod(reinterpret_cast<char*>(data));
	size = 0;
	for (int i = sizeof(TCompressionId); i < static_cast<int>(sizeof(TCompressionHeader)); ++i)
	{
		size = (size << 8) + data[i];
	}
}

static void WriteCompressionHeader(TCompressionHeader* data, int size, int method) // FUNCTION: SHH 0x100a7660 static WriteCompressionHeader
{
	TCompressionSize encodedSize;
	data->id.code = methods[method].id.code;
	for (int i = 0; i < static_cast<int>(sizeof(encodedSize.bytes)); ++i)
	{
		encodedSize.bytes[sizeof(encodedSize.bytes) - 1 - i] = (static_cast<unsigned char>(size) % 256);
		size >>= 8;
	}
	data->size = encodedSize;
}

static unsigned char lzoWorkMemory[LZO1X_1_MEM_COMPRESS];

int CompressData(int method, int inSize, void* inData, int* outSize, void** outData) // FUNCTION: SHH 0x100a7430
{
	// NOTE: NUM_COMP_TYPES leaves both outputs untouched.
	if (method < 0 || method > NUM_COMP_TYPES)
	{
		return 0;
	}

	switch (method)
	{
	case COMP_NONE:
		{
			int size = inSize + sizeof(TCompressionHeader);
			unsigned char* buffer = new unsigned char[size];
			WriteCompressionHeader(reinterpret_cast<TCompressionHeader*>(buffer), inSize, method);
			memcpy(buffer + sizeof(TCompressionHeader), inData, inSize);
			*outData = buffer;
			*outSize = size;
		}
		break;
	case COMP_LZO:
		{
			int size = inSize + inSize / 16 + 67;
			unsigned char* buffer = new unsigned char[size];
			int numBlocks = inSize / COMPRESSION_BLOCK_SIZE;
			if (numBlocks * COMPRESSION_BLOCK_SIZE < inSize)
			{
				++numBlocks;
			}
			int remaining = inSize;
			int inOffset = 0;
			int outOffset = sizeof(TCompressionHeader);
			for (int block = 0; block < numBlocks; ++block)
			{
				unsigned char* inPtr = static_cast<unsigned char*>(inData) + inOffset;
				unsigned char* dst = buffer + outOffset + sizeof(TCompressionSize);
				int blockSize = remaining > COMPRESSION_BLOCK_SIZE ? COMPRESSION_BLOCK_SIZE : remaining;
				lzo_uint compressedSize = blockSize;
				// NOTE: The original stores and ignores the encoder status.
				int err = lzo1x_1_compress(inPtr, blockSize, dst, &compressedSize, lzoWorkMemory);
				int encoded = compressedSize;
				TCompressionSize encodedSize;
				for (int i = 0; i < static_cast<int>(sizeof(encodedSize.bytes)); ++i)
				{
					encodedSize.bytes[sizeof(encodedSize.bytes) - 1 - i] = (static_cast<unsigned char>(encoded) % 256);
					encoded >>= 8;
				}
				*reinterpret_cast<TCompressionSize*>(buffer + outOffset) = encodedSize;
				outOffset += compressedSize + sizeof(TCompressionSize);
				inOffset += blockSize;
				remaining -= blockSize;
			}
			size = outOffset;
			WriteCompressionHeader(reinterpret_cast<TCompressionHeader*>(buffer), inSize, method);
			// NOTE: The returned size includes the header length twice.
			*outSize = size + sizeof(TCompressionHeader);
			*outData = buffer;
		}
		break;
	}
	return 1;
}
























































int DecompressBlock(int method, int inSize, void* inData, int* outSize, void* outData) // FUNCTION: SHH 0x100a76d0
{
	switch (method)
	{
	case COMP_NONE:
		memcpy(outData, inData, inSize);
		break;
	case COMP_LZO:
		{
			lzo_uint newSize;
			int result = lzo1x_decompress(static_cast<unsigned char*>(inData), inSize, static_cast<unsigned char*>(outData), &newSize, 0);
			if (result != LZO_E_OK)
			{
				return 0;
			}
			*outSize = newSize;
		}
		break;
	}
	return 1;
}
