#include "../../StdAudioPlayer.h"
#include "../../StdAudioFilter.h"
















StdAudio::StdAudioStreamPlayer::StdAudioStreamPlayer() // FUNCTION: SHH 0x10c62430
{
	m_Type = SA_ITEM_PLAYER;
	m_Size = sizeof(StdAudioStreamPlayer);
	m_bIsStreaming = true;
}

StdAudio::StdAudioStreamPlayer::~StdAudioStreamPlayer() // FUNCTION: SHH 0x10c62470
{

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c624d0 ??_GStdAudioStreamPlayer@StdAudio@@UAEPAXI@Z
