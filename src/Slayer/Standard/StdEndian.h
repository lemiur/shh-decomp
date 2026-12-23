#ifndef STDENDIAN_H
#define STDENDIAN_H

// Byte order conversion for serialized scalar fields.
inline void SwapEndian16(unsigned char* bytes)
{
	unsigned char first = bytes[0];
	bytes[0] = bytes[1];
	bytes[1] = first;
}

// Retail keeps the four below inline in stdfile.h (X360 PDB: lines 361..387), and StdFile.cpp emits them. Declared
// in StdFile.h they change /O2 code in its includers (ExecuteGame, MXML::ReadNodes), so they live here.
inline void SwapEndian2(void* pData) // FUNCTION: SHH 0x100a80c0
{
	unsigned char* data = static_cast<unsigned char*>(pData);
	unsigned char first = data[0];
	data[0] = data[1];
	data[1] = first;
}
// Reverses the byte order of a 4-byte value in place.
inline void SwapEndian4(void* pData) // FUNCTION: SHH 0x100a80e0
{
	unsigned char* data = static_cast<unsigned char*>(pData);
	unsigned char first = data[0];
	data[0] = data[3];
	data[3] = first;
	unsigned char second = data[1];
	data[1] = data[2];
	data[2] = second;
}
// Reverses the byte order of an unsigned integer in place.
inline void SwapEndian(unsigned int& data) // FUNCTION: SHH 0x100a8110
{
	SwapEndian4(&data);
}
// Reverses the byte order of a signed integer in place.
inline void SwapEndian(int& data) // FUNCTION: SHH 0x100a8140
{
	SwapEndian4(&data);
}

#endif
