#ifndef STDAUDIOERROR_H
#define STDAUDIOERROR_H

namespace StdAudio
{
enum SA_ERROR
{
	SA_ERROR_OK = 0,
	SA_INFORMATION_PATCH_FULL = static_cast<int>(0xDEAF0000u),
	SA_INFORMATION_NOT_ATTACHED = static_cast<int>(0xDEAF0001u),
	SA_INFORMATION_NO_MORE_EVENTS = static_cast<int>(0xDEAF0002u),
	SA_INFORMATION_IMPEDANCE_CHANGED = static_cast<int>(0xDEAF0003u),
	SA_INFORMATION_OGG_END_OF_SOURCE = static_cast<int>(0xDEAF0004u),
	SA_INFORMATION_PROCESSING_DELAYED = static_cast<int>(0xDEAF0005u),
	SA_INFORMATION_ALREADY_INITIALIZED = static_cast<int>(0xDEAF0007u),
	SA_WARNING_NOT_LOCKED = static_cast<int>(0xDEAF0008u),
	SA_WARNING_NOT_IMPLEMENTED = static_cast<int>(0xDEAF0009u),
	SA_WARNING_NO_FREE_ITEMS = static_cast<int>(0xDEAF000Au),
	SA_WARNING_OGG_HOLE = static_cast<int>(0xDEAF000Bu),
	SA_WARNING_NOT_ATTACHED = static_cast<int>(0xDEAF000Cu),
	SA_WARNING_KNOB_CLAMPED = static_cast<int>(0xDEAF000Du),
	SA_WARNING_BAD_STEP = static_cast<int>(0xDEAF000Eu),
	SA_WARNING_TOO_MANY_INPUTS = static_cast<int>(0xDEAF000Fu),
	SA_WARNING_TOO_MANY_OUTPUTS = static_cast<int>(0xDEAF0010u),
	SA_WARNING_UNKNOWN_EVENT_TYPE = static_cast<int>(0xDEAF0011u),
	SA_WARNING_DAC_REFUSED_SHUTDOWN = static_cast<int>(0xDEAF0012u),
	SA_WARNING_EVENT_GROUP_BUSY = static_cast<int>(0xDEAF0013u),
	SA_WARNING_ZOMBIE_PROCESS = static_cast<int>(0xDEAF0014u),
	SA_WARNING_POSSESSIONS_ALREADY_CREATED = static_cast<int>(0xDEAF0015u),
	SA_ERROR_PATCH_EMPTY = static_cast<int>(0xDEAF0016u),
	SA_ERROR_OUT_OF_MEMORY = static_cast<int>(0xDEAF0017u),
	SA_ERROR_OUT_OF_RANGE = static_cast<int>(0xDEAF0018u),
	SA_ERROR_WRONG_BUFFER = static_cast<int>(0xDEAF0019u),
	SA_ERROR_BUFFER_TOO_BIG = static_cast<int>(0xDEAF001Au),
	SA_ERROR_NULL_POINTER = static_cast<int>(0xDEAF001Bu),
	SA_ERROR_CANNOT_ATTACH = static_cast<int>(0xDEAF001Cu),
	SA_ERROR_CANNOT_DETACH = static_cast<int>(0xDEAF001Du),
	SA_ERROR_OUT_OF_TIME = static_cast<int>(0xDEAF001Eu),
	SA_ERROR_CANNOT_LOCK = static_cast<int>(0xDEAF001Fu),
	SA_ERROR_MISSED_A_HEARTBEAT = static_cast<int>(0xDEAF0020u),
	SA_ERROR_GROUP_FULL = static_cast<int>(0xDEAF0021u),
	SA_ERROR_GROUP_EMPTY = static_cast<int>(0xDEAF0022u),
	SA_ERROR_CHECKSUM_FAILED = static_cast<int>(0xDEAF0023u),
	SA_ERROR_NOT_FOUND = static_cast<int>(0xDEAF0024u),
	SA_ERROR_EVENT_GROUP_FULL = static_cast<int>(0xDEAF0025u),
	SA_ERROR_EVENT_IN_USE = static_cast<int>(0xDEAF0026u),
	SA_ERROR_OUT_OF_EVENTS = static_cast<int>(0xDEAF0027u),
	SA_ERROR_OUT_OF_POOL = static_cast<int>(0xDEAF0028u),
	SA_ERROR_SPEAKER_OUT_OF_BUFFERS = static_cast<int>(0xDEAF0029u),
	SA_ERROR_INDEX_OUT_OF_BOUNDS = static_cast<int>(0xDEAF002Au),
	SA_ERROR_UNDEAD = static_cast<int>(0xDEAF002Bu),
	SA_ERROR_STREAM_CORRUPT = static_cast<int>(0xDEAF002Cu),
	SA_ERROR_INCORRECT_TYPE = static_cast<int>(0xDEAF002Du),
	SA_ERROR_NOT_AN_ITEM = static_cast<int>(0xDEAF002Eu),
	SA_ERROR_NOT_A_PROCESS = static_cast<int>(0xDEAF002Fu),
	SA_ERROR_NO_CONTEXT = static_cast<int>(0xDEAF0030u),
	SA_ERROR_DAC_REFUSED_PACKET = static_cast<int>(0xDEAF0031u),
	SA_ERROR_DAC_REFUSED_START = static_cast<int>(0xDEAF0032u),
	SA_ERROR_BUFFER_NOT_IN_USE = static_cast<int>(0xDEAF0033u),
	SA_ERROR_ITEM_NOT_IN_USE = static_cast<int>(0xDEAF0034u),
	SA_ERROR_UNKNOWN_LENGTH = static_cast<int>(0xDEAF0035u),
	SA_ERROR_SERIALIZATION_FAILED = static_cast<int>(0xDEAF0036u),
	SA_ERROR_PAD_INIT_FAILED = static_cast<int>(0xDEAF0037u),
	SA_ERROR_QUEUE_CREATION_FAILED = static_cast<int>(0xDEAF0038u),
	SA_ERROR_QUEUE_TIMER_CONNECTION_FAILED = static_cast<int>(0xDEAF0039u),
	SA_ERROR_TIMER_CREATE_FAILED = static_cast<int>(0xDEAF003Au),
	SA_ERROR_TIMER_START_FAILED = static_cast<int>(0xDEAF003Bu),
	SA_ERROR_LIBAUDIO_INIT_FAILED = static_cast<int>(0xDEAF003Cu),
	SA_ERROR_PORT_OPEN_FAILED = static_cast<int>(0xDEAF003Du),
	SA_ERROR_RETRIEVING_PORT_DATA_FAILED = static_cast<int>(0xDEAF003Eu),
	SA_ERROR_LIBAUDIO_QUIT_FAILURE = static_cast<int>(0xDEAF003Fu),
	SA_ERROR_INVALID_SIGNAL = static_cast<int>(0xDEAF0040u),
	SA_ERROR_FINAL = static_cast<int>(0xDEAF0041u),
};

bool IsError(void* ptr);
bool IsError(int id);
bool IsError(unsigned int id);
bool IsError(float fSignal);
bool IsOK(void* ptr);
bool IsOK(int id);
bool IsOK(unsigned int id);
bool IsOK(float fSignal);
}

#endif
