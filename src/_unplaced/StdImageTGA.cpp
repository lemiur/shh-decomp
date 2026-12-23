#include "StdImageTGA.h"

#include "../Slayer/Standard/StdFileName.h"
#include "../Slayer/Standard/StdMem_Track.h"

#include <string.h>
#include <exception>
TStandardTgaFormat::TStandardTgaFormat() // FUNCTION: SHH 0x10105ad0
{
	m_pFile = NULL;
}

TStandardTgaFormat::~TStandardTgaFormat() // FUNCTION: SHH 0x10105af0
{
	CloseFile();
}

bool TStandardTgaFormat::OpenFile(const TFileName& fileName, char* mode) // FUNCTION: SHH 0x10105b10
{
	m_pFile = fopen(fileName.GetFullFilePath(), mode);
	if (m_pFile == NULL)
		return false;
	return true;
}

void TStandardTgaFormat::CloseFile() // FUNCTION: SHH 0x10105b50
{
	// Retail leaves the handle value in place after closing it.
	if (m_pFile != NULL)
		fclose(m_pFile);
}

bool TStandardTgaFormat::ReadHeader() // FUNCTION: SHH 0x10105b80
{
	unsigned char colorMapOriginLow, highLength, originHigh, entryCountLow;

	fread(&m_idLength, 1, 1, m_pFile);
	fread(&m_colorMapType, 1, 1, m_pFile);
	fread(&m_imageType, 1, 1, m_pFile);

	fread(&colorMapOriginLow, 1, 1, m_pFile);
	fread(&originHigh, 1, 1, m_pFile);
	m_colorMapOrigin = static_cast<short>((originHigh << kBitsPerByte) | colorMapOriginLow);

	fread(&entryCountLow, 1, 1, m_pFile);
	fread(&highLength, 1, 1, m_pFile);
	m_colorMapLength = static_cast<short>((highLength << kBitsPerByte) | entryCountLow);

	fread(&m_colorMapDepth, 1, 1, m_pFile);
	fread(&m_xOrigin, sizeof(m_xOrigin), 1, m_pFile);
	fread(&m_yOrigin, sizeof(m_yOrigin), 1, m_pFile);
	fread(&m_width, sizeof(m_width), 1, m_pFile);
	fread(&m_height, sizeof(m_height), 1, m_pFile);
	fread(&m_pixelDepth, 1, 1, m_pFile);
	fread(&m_descriptor, 1, 1, m_pFile);
	return true;
}

void TStandardTgaFormat::WriteHeader(int width, int height) // FUNCTION: SHH 0x10105d80
{
	m_idLength = 0;
	m_colorMapType = 0;
	m_imageType = kRleTrueColor;
	m_colorMapOrigin = 0;
	m_colorMapLength = 0;
	m_colorMapDepth = kRgbBytes * kBitsPerByte;
	m_xOrigin = 0;
	m_yOrigin = 0;
	m_width = static_cast<short>(width);
	m_height = static_cast<short>(height);
	m_pixelDepth = kRgbBytes * kBitsPerByte;
	m_descriptor = 0;

	fwrite(&m_idLength, 1, 1, m_pFile);
	fwrite(&m_colorMapType, 1, 1, m_pFile);
	fwrite(&m_imageType, 1, 1, m_pFile);
	fwrite(&m_colorMapOrigin, sizeof(m_colorMapOrigin), 1, m_pFile);
	fwrite(&m_colorMapLength, sizeof(m_colorMapLength), 1, m_pFile);
	fwrite(&m_colorMapDepth, 1, 1, m_pFile);
	fwrite(&m_xOrigin, sizeof(m_xOrigin), 1, m_pFile);
	fwrite(&m_yOrigin, sizeof(m_yOrigin), 1, m_pFile);
	fwrite(&m_width, sizeof(m_width), 1, m_pFile);
	fwrite(&m_height, sizeof(m_height), 1, m_pFile);
	fwrite(&m_pixelDepth, 1, 1, m_pFile);
	fwrite(&m_descriptor, 1, 1, m_pFile);
}

bool TStandardTgaFormat::ReadPalette(unsigned char* palette) // FUNCTION: SHH 0x10105fb0
{
	int bytesPerEntry = m_colorMapDepth / kBitsPerByte;
	fread(palette, bytesPerEntry, m_colorMapLength, m_pFile);
	return true;
}

bool TStandardTgaFormat::ReadIndexMap(unsigned char* indices) // FUNCTION: SHH 0x10106000
{
	char flipX = m_descriptor & kRightOrigin;
	char originTop = m_descriptor & kTopOrigin;
	int pixelBytes = m_pixelDepth / kBitsPerByte;
	unsigned char* image = indices;
	int rowStart, rowStep, lineEnd;
	if (originTop)
	{
		rowStart = 0;
		lineEnd = m_height;
		rowStep = 1;
	}
	else
	{
		rowStart = m_height - 1;
		lineEnd = -1;
		rowStep = -1;
	}

	for (int row = rowStart; row != lineEnd; row += rowStep)
	{
		unsigned char* scanLine = image + m_width * pixelBytes * row;
		if (fread(scanLine, pixelBytes, m_width, m_pFile) != static_cast<size_t>(m_width))
			return false;

		if (flipX)
		{
			for (int column = 0; column < m_width / 2; ++column)
			{
				unsigned char channel;
				for (int byte = 0; byte < pixelBytes; ++byte)
				{
					channel = scanLine[column * pixelBytes + byte];
					scanLine[column * pixelBytes + byte] = scanLine[(m_width - column - 1) * pixelBytes + byte];
					scanLine[(m_width - column - 1) * pixelBytes + byte] = channel;
				}
			}
		}
	}
	return true;
}

bool TStandardTgaFormat::ReadPalletizedData(unsigned char* pixels, unsigned char* palette) // FUNCTION: SHH 0x101061c0
{
	if (!palette)
		return false;

	int nPixels = m_width * m_height;
	if (nPixels <= 0)
		return false;

	int bytesPerIndex = m_pixelDepth / kBitsPerByte;
	unsigned char* indexBuffer = new unsigned char[nPixels * bytesPerIndex];
	if (!ReadIndexMap(indexBuffer))
	{
		delete[] indexBuffer;
		return false;
	}

	unsigned char* index = indexBuffer;
	unsigned char* destination = pixels;
	for (int row = 0; row < m_height; ++row)
	{
		for (int column = 0; column < m_width; ++column)
		{
			unsigned char entry = *index;
			unsigned char* entryData;
			if (m_colorMapDepth == kRgbaBytes * kBitsPerByte)
				entryData = palette + entry * kRgbaBytes;
			else
				entryData = palette + entry * kRgbBytes;

			*destination++ = *entryData++;
			*destination++ = *entryData++;
			*destination++ = *entryData++;
			if (m_colorMapDepth == kRgbaBytes * kBitsPerByte)
				*destination++ = *entryData++;
			else
				*destination++ = 0xff;
			++index;
		}
	}
	m_pixelDepth = kRgbaBytes * kBitsPerByte;
	delete[] indexBuffer;
	return true;
}

bool TStandardTgaFormat::ReadData(unsigned char* pixels) // FUNCTION: SHH 0x101063c0
{
	int pixelSize = m_pixelDepth >> 3;
	int scanLineBytes = m_width * pixelSize;
	unsigned char* image = new unsigned char[m_height * scanLineBytes];
	unsigned char* scanLine = image;
	for (int row = 0; row < m_height; ++row)
	{
		if (m_imageType > 0 && m_imageType < kRawTypeLimit)
			fread(scanLine, 1, scanLineBytes, m_pFile);
		else if (DecodeScanLine(scanLine, scanLineBytes, pixelSize) < 0)
			return false; // Retail leaves the scratch image allocated on this path.
		scanLine += scanLineBytes;
	}

	int rowIndex = 0; // Retail initializes this local before choosing the row order and never reads it.
	char isTop = m_descriptor & kTopOrigin;
	int firstRow, endRow, iRowStep;
	if (isTop)
	{
		firstRow = 0;
		endRow = m_height;
		iRowStep = 1;
	}
	else
	{
		firstRow = m_height - 1;
		endRow = -1;
		iRowStep = -1;
	}

	unsigned char* output = pixels;
	unsigned char* sourcePixel = image;
	if (pixelSize == kRgbaBytes)
	{
		for (int row = firstRow; row != endRow; row += iRowStep)
		{
			output = pixels + m_width * row * kRgbaBytes;
			for (int column = 0; column < m_width; ++column)
			{
				*output++ = *sourcePixel++;
				*output++ = *sourcePixel++;
				*output++ = *sourcePixel++;
				*output++ = *sourcePixel++;
			}
		}
	}
	else if (pixelSize == kRgbBytes)
	{
		for (int row = firstRow; row != endRow; row += iRowStep)
		{
			output = pixels + m_width * row * kRgbaBytes;
			for (int column = 0; column < m_width; ++column)
			{
				*output++ = *sourcePixel++;
				*output++ = *sourcePixel++;
				*output++ = *sourcePixel++;
				*output++ = 0xff;
			}
		}
	}
	else if (pixelSize == 1)
	{
		for (int row = firstRow; row != endRow; row += iRowStep)
		{
			output = pixels + m_width * row * kRgbaBytes;
			for (int column = 0; column < m_width; ++column)
			{
				unsigned char gray = *sourcePixel++;
				*output++ = gray;
				*output++ = gray;
				*output++ = gray;
				*output++ = 0xff;
			}
		}
	}
	delete[] image;
	return true;
}

int TStandardTgaFormat::DecodeScanLine(unsigned char* pixels, int byteCount, int bytesPerPixel) // FUNCTION: SHH 0x10106790
{
	unsigned int count, byteIndex;
	unsigned char* pPacket;
	unsigned char header;
	while (byteCount > 0)
	{
		fread(&header, 1, 1, m_pFile);
		count = header;
		if (count & kRlePacket)
		{
			count &= kPacketSizeMask;
			++count;
			if ((byteCount -= count * bytesPerPixel) < 0)
				return -1;
			if (fread(m_packet, 1, bytesPerPixel, m_pFile) != static_cast<size_t>(bytesPerPixel))
				return -1;
			while (count > 0)
			{
				*pixels++ = m_packet[0];
				if (bytesPerPixel > 1)
					*pixels++ = m_packet[1];
				if (bytesPerPixel > 2)
					*pixels++ = m_packet[2];
				if (bytesPerPixel > 3)
					*pixels++ = m_packet[3];
				--count;
			}
		}
		else
		{
			++count;
			if ((byteCount -= count * bytesPerPixel) < 0)
				return -1;
			if (fread(m_packet, bytesPerPixel, count, m_pFile) != count)
				return -1;
			byteIndex = 0;
			pPacket = m_packet;
			for (; byteIndex < count * bytesPerPixel; ++byteIndex)
				*pixels++ = *pPacket++;
		}
	}
	return 0;
}

int TStandardTgaFormat::EncodeScanLine(unsigned char* pixels, unsigned char* encoded, int pixelCount, int bytesPerPixel) // FUNCTION: SHH 0x10106940
{
	int sameCount, differentCount;
	int encodedSize = 0;
	while (pixelCount > 0)
	{
		differentCount = CountDiffPixels(pixels, bytesPerPixel, pixelCount);
		sameCount = CountSamePixels(pixels, bytesPerPixel, pixelCount);
		if (differentCount > kMaxPacketPixels)
			differentCount = kMaxPacketPixels;
		if (sameCount > kMaxPacketPixels)
			sameCount = kMaxPacketPixels;
		if (differentCount > 0)
		{
			*encoded++ = static_cast<unsigned char>(differentCount - 1);
			pixelCount -= differentCount;
			encodedSize += differentCount * bytesPerPixel + 1;
			while (differentCount > 0)
			{
				*encoded++ = *pixels++;
				if (bytesPerPixel > 1)
					*encoded++ = *pixels++;
				if (bytesPerPixel > 2)
					*encoded++ = *pixels++;
				if (bytesPerPixel > 3)
					*encoded++ = *pixels++;
				--differentCount;
			}
		}
		if (sameCount > 1)
		{
			*encoded++ = static_cast<unsigned char>((sameCount - 1) | kRlePacket);
			pixelCount -= sameCount;
			encodedSize += bytesPerPixel + 1;
			pixels += (sameCount - 1) * bytesPerPixel;
			*encoded++ = *pixels++;
			if (bytesPerPixel > 1)
				*encoded++ = *pixels++;
			if (bytesPerPixel > 2)
				*encoded++ = *pixels++;
			if (bytesPerPixel > 3)
				*encoded++ = *pixels++;
		}
	}
	return encodedSize;
}

unsigned long TStandardTgaFormat::GetPixel(unsigned char* pixels, int bytesPerPixel) // FUNCTION: SHH 0x10106b60
{
	unsigned long pixel = *pixels++;
	while (bytesPerPixel-- > 1)
	{
		pixel <<= kBitsPerByte;
		pixel |= *pixels++;
	}
	return pixel;
}

int TStandardTgaFormat::CountDiffPixels(unsigned char* pixels, int bytesPerPixel, int pixelCount) // FUNCTION: SHH 0x10106bc0
{
	int count = 0;
	if (pixelCount == 1)
		return pixelCount;

	unsigned long previous = GetPixel(pixels, bytesPerPixel);
	unsigned long nextPixel;
	while (pixelCount > 1)
	{
		pixels += bytesPerPixel;
		nextPixel = GetPixel(pixels, bytesPerPixel);
		if (nextPixel == previous)
			break;
		previous = nextPixel;
		++count;
		--pixelCount;
	}
	// Retail emits a one-pixel tail separately when the scan exhausts the input.
	if (nextPixel == previous)
		return count;
	return count + 1;
}

int TStandardTgaFormat::CountSamePixels(unsigned char* pixels, int bytesPerPixel, int pixelCount) // FUNCTION: SHH 0x10106c50
{
	int count = 1;
	unsigned long previous = GetPixel(pixels, bytesPerPixel);
	--pixelCount;
	while (pixelCount > 0)
	{
		pixels += bytesPerPixel;
		unsigned long current = GetPixel(pixels, bytesPerPixel);
		if (current != previous)
			break;
		++count;
		--pixelCount;
	}
	return count;
}

void TStandardTgaFormat::StripAlpha(unsigned char* pixels, int byteCount) // FUNCTION: SHH 0x10106cd0
{
	unsigned char* source = pixels;
	for (int byte = 0; byte < byteCount; ++byte)
	{
		if (byte % kRgbaBytes == kRgbBytes)
			++source;
		else
			*pixels++ = *source++;
	}
}

bool TStandardTgaFormat::WriteData(unsigned char* pixels, unsigned char*) // FUNCTION: SHH 0x10106d40
{
	int encodedSize;
	int bytesPerPixel = kRgbBytes;
	int numBytes = (bytesPerPixel + 1) * m_width * m_height;
	unsigned char* pEncodedLine = new unsigned char[(bytesPerPixel + 1) * m_width];
	unsigned char* pImage = new unsigned char[numBytes];
	memcpy(pImage, pixels, numBytes);
	StripAlpha(pImage, numBytes);
	unsigned char* line = pImage;
	for (int row = 0; row < m_height; ++row)
	{
		encodedSize = EncodeScanLine(line, pEncodedLine, m_width, bytesPerPixel);
		fwrite(pEncodedLine, 1, encodedSize, m_pFile);
		line += m_width * bytesPerPixel;
	}
	delete[] pImage;
	delete[] pEncodedLine;
	return true;
}
