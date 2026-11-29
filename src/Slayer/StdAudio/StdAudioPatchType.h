#ifndef STDAUDIOPATCHTYPE_H
#define STDAUDIOPATCHTYPE_H

#include "Lib/Common/StdAudioObject.h"

namespace StdAudio
{
enum SA_PATCH_MAJOR_TYPE
{
	SA_PATCH_NONE = 0,
	SA_PATCH_AUDIO = 1,
	SA_PATCH_SERIAL = 2,
	SA_PATCH_FILE_SYSTEM = 3,
};

enum SA_PATCH_FORMAT_TYPE
{
	SA_PATCH_RAW = 0,
	SA_PATCH_WAV = 1,
	SA_PATCH_ADPCM = 2,
	SA_PATCH_OGG = 3,
	SA_PATCH_XMA = 4,
	SA_PATCH_ATRAC3 = 5,
	SA_PATCH_DOLBY_PRO_LOGIC_II = 6,
	SA_PATCH_DOLBY_AC3 = 7,
	SA_PATCH_XML = 8,
	SA_PATCH_MEMORY_IMAGE = 9,
};

enum SA_INTRINSIC_TYPE
{
	SA_INTRINSIC_NONE = 0,
	SA_INTRINSIC_PVOID = 1,
	SA_INTRINSIC_PBYTE = 2,
	SA_INTRINSIC_BYTE = 3,
	SA_INTRINSIC_INT16 = 4,
	SA_INTRINSIC_UINT16 = 5,
	SA_INTRINSIC_INT32 = 6,
	SA_INTRINSIC_UINT32 = 7,
	SA_INTRINSIC_INT64 = 8,
	SA_INTRINSIC_UINT64 = 9,
	SA_INTRINSIC_STRING = 10,
	SA_INTRINSIC_FLOAT = 11,
	SA_INTRINSIC_FLOAT32 = 12,
	SA_INTRINSIC_FLOAT64 = 13,
	SA_INTRINSIC_VECTOR4 = 14,
};

struct StdAudioPatchMinorType : public StdAudioObject
{
	bool operator!=(const StdAudioPatchMinorType& other) const;
	bool operator==(const StdAudioPatchMinorType&) const;
	SA_PATCH_FORMAT_TYPE m_Format;
	SA_INTRINSIC_TYPE m_Intrinsic;
	unsigned char m_NumChannels;
	unsigned char m_BitsPerSample;
	unsigned short m_SampleRate;
};

extern const char* g_MajorPatchTypeMap[];
extern const char* g_MinorPatchFormatTypeMap[];
extern const char* g_IntrinsicTypeMap[];
inline bool StdAudioPatchMinorType::operator!=(const StdAudioPatchMinorType& other) const // FUNCTION: SHH 0x10c49d70
{
	return m_Format != other.m_Format || m_Intrinsic != other.m_Intrinsic
		|| m_NumChannels != other.m_NumChannels || m_BitsPerSample != other.m_BitsPerSample
		|| m_SampleRate != other.m_SampleRate;
}
}

#endif
