#ifndef STDENDIAN_H
#define STDENDIAN_H

// Byte order conversion for serialized scalar fields.
inline void SwapEndian16(unsigned char* bytes)
{
	unsigned char first = bytes[0];
	bytes[0] = bytes[1];
	bytes[1] = first;
}

inline void SwapEndian(unsigned int& value)
{
	unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
	unsigned char first = bytes[0];
	bytes[0] = bytes[3];
	bytes[3] = first;
	unsigned char second = bytes[1];
	bytes[1] = bytes[2];
	bytes[2] = second;
}

#endif
