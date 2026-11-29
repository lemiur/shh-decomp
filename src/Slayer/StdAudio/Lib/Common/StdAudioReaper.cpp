#include "StdAudioReaper.h"



















StdAudio::StdAudioReaper::StdAudioReaper() // FUNCTION: SHH 0x10c574c0
{
	m_Type = SA_ITEM_REAPER;
	m_Size = sizeof(StdAudioReaper);
	m_bSerializeInContext = false;
	m_nMaxReap = 4;
}

StdAudio::StdAudioReaper::~StdAudioReaper() // FUNCTION: SHH 0x10c57510
{

}

StdAudio::SA_ERROR StdAudio::StdAudioReaper::Reap() // FUNCTION: SHH 0x10c57530
{
	return StdAudioReaper::ProcessEvents();
}

// bool StdAudio::StdAudioReaper::IsSpeakerTooHungry() // STUB: SHH 0x10c57550
// The context and speaker declarations need their PC layout and virtual slots.






// StdAudio::SA_ERROR StdAudio::StdAudioReaper::ProcessEvents() // STUB: SHH 0x10c57590
// The context event-pool methods need the Standard hash-backed context declaration.








































// StdAudio::SA_ERROR StdAudio::StdAudioReaper::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // STUB: SHH 0x10c57630
// The destructor-event path needs the context and clock declarations.































































// StdAudio::SA_ERROR StdAudio::StdAudioReaper::Destroy(int idItemToDestroy) // STUB: SHH 0x10c577c0
// GetFreeEvent needs the Standard hash-backed context declaration.














// Compiler-generated in this object:
// FUNCTION: SHH 0x10c57900 ??_GStdAudioReaper@StdAudio@@UAEPAXI@Z
