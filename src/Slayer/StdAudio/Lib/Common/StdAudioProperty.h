#ifndef STDAUDIOPROPERTY_H
#define STDAUDIOPROPERTY_H

// Inferred name for the 32-bit byte swap used by the property writers.
#define SA_SWAP_PROPERTY_ENDIAN(pBytes) \
	{ \
		char c = (pBytes)[0]; \
		(pBytes)[0] = (pBytes)[3]; \
		(pBytes)[3] = c; \
		c = (pBytes)[1]; \
		(pBytes)[1] = (pBytes)[2]; \
		(pBytes)[2] = c; \
	}

namespace StdAudio
{
inline void SwapPropertyEndian(char* pBytes)
{
	SA_SWAP_PROPERTY_ENDIAN(pBytes);
}
}

#endif
