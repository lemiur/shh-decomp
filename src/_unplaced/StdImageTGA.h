#ifndef STDIMAGETGA_H
#define STDIMAGETGA_H

#include <stdio.h>

struct TFileName;

class TStandardTgaFormat
{
public:
	TStandardTgaFormat();
	~TStandardTgaFormat();
	bool OpenFile(const TFileName& fileName, char* mode);
	void CloseFile();
	bool ReadHeader();
	void WriteHeader(int width, int height);
	bool ReadPalette(unsigned char* palette);
	bool ReadIndexMap(unsigned char* indices);
	bool ReadPalletizedData(unsigned char* pixels, unsigned char* palette);
	bool ReadData(unsigned char* pixels);
	int DecodeScanLine(unsigned char* pixels, int byteCount, int bytesPerPixel);
	int EncodeScanLine(unsigned char* pixels, unsigned char* encoded, int pixelCount, int bytesPerPixel);
	unsigned long GetPixel(unsigned char* pixels, int bytesPerPixel);
	int CountDiffPixels(unsigned char* pixels, int bytesPerPixel, int pixelCount);
	int CountSamePixels(unsigned char* pixels, int bytesPerPixel, int pixelCount);
	void StripAlpha(unsigned char* pixels, int byteCount);
	bool WriteData(unsigned char* pixels, unsigned char* palette);

private:
	enum
	{
		kRawTypeLimit = 4,
		kRleTrueColor = 10,
		kRightOrigin = 0x10,
		kTopOrigin = 0x20,
		kRlePacket = 0x80,
		kPacketSizeMask = 0x7f,
		kMaxPacketPixels = 128,
		kBitsPerByte = 8,
		kRgbBytes = 3,
		kRgbaBytes = 4
	};

	unsigned char m_packet[kMaxPacketPixels * kRgbaBytes];
	FILE* m_pFile;
	unsigned char m_idLength;
	unsigned char m_colorMapType;
	unsigned char m_imageType;
	short m_colorMapOrigin;
	short m_colorMapLength;
	unsigned char m_colorMapDepth;
	short m_xOrigin;
	short m_yOrigin;
	short m_width;
	short m_height;
	unsigned char m_pixelDepth;
	unsigned char m_descriptor;
};

#endif
