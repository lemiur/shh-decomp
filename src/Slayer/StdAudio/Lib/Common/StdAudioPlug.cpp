#include "../../StdAudioPlug.h"

















// int StdAudio::StdAudioPlug::MoveToContext(StdAudio::StdAudioContext& context, THashMulti<int>& idHash) // STUB: SHH 0x10c50710
// The context remapping call needs the Standard hash-backed audio context declaration.


















// StdAudio::SA_ERROR StdAudio::StdAudioPlug::CanConnectTo(const StdAudio::StdAudioPlug* otherPlug) const // STUB: SHH 0x10c50780
// Locking the output process requires the complete PC audio context declaration.






























// StdAudio::SA_ERROR StdAudio::StdAudioPlug::ConnectTo(StdAudio::StdAudioPlug* otherPlug) // STUB: SHH 0x10c50860
// The plug and impedance update requires the complete PC audio context declaration.

// GLOBAL: SHH 0x118f37e0
const char* StdAudio::g_MajorPatchTypeMap[] =
{
	"SA_PATCH_NONE",
	"SA_PATCH_AUDIO",
	"SA_PATCH_SERIAL",
	"SA_PATCH_FILE_SYSTEM",
	0
};

// GLOBAL: SHH 0x118f37f4
const char* StdAudio::g_MinorPatchFormatTypeMap[] =
{
	"SA_PATCH_RAW",
	"SA_PATCH_WAV",
	"SA_PATCH_ADPCM",
	"SA_PATCH_OGG",
	"SA_PATCH_XMA",
	"SA_PATCH_ATRAC3",
	"SA_PATCH_DOLBY_PRO_LOGIC_II",
	"SA_PATCH_DOLBY_AC3",
	"SA_PATCH_XML",
	"SA_PATCH_MEMORY_IMAGE",
	0
};

// GLOBAL: SHH 0x118f3820
const char* StdAudio::g_IntrinsicTypeMap[] =
{
	"SA_INTRINSIC_NONE",
	"SA_INTRINSIC_PVOID",
	"SA_INTRINSIC_PBYTE",
	"SA_INTRINSIC_BYTE",
	"SA_INTRINSIC_UINT16",
	"SA_INTRINSIC_INT32",
	"SA_INTRINSIC_UINT32",
	"SA_INTRINSIC_INT64",
	"SA_INTRINSIC_UINT64",
	"SA_INTRINSIC_STRING",
	"SA_INTRINSIC_FLOAT",
	"SA_INTRINSIC_FLOAT32",
	"SA_INTRINSIC_FLOAT64",
	"SA_INTRINSIC_VECTOR4",
	0
};
