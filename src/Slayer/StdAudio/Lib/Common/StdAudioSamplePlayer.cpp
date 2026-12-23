#include "../../StdAudioPlayer.h"
#include "../../StdAudioFilter.h"















// Starts as a player that loads its whole file into memory instead of streaming it.
StdAudio::StdAudioSamplePlayer::StdAudioSamplePlayer() // FUNCTION: SHH 0x10c5cda0
{
	m_Size = sizeof(StdAudioSamplePlayer);
	m_bIsStreaming = false;
}
// Nothing to release beyond the members.
StdAudio::StdAudioSamplePlayer::~StdAudioSamplePlayer() // FUNCTION: SHH 0x10c5cde0
{

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5ce40 ??_EStdAudioSamplePlayer@StdAudio@@UAEPAXI@Z
