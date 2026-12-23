#include "XMLHeader.h"
#include "StdAudioButtons360.h"
#include <windows.h>
#include "../../StdAudioFilter.h"
// GLOBAL: SHH 0x11b7d34c
StdAudio::StdAudioButtons* StdAudio::StdAudioButtons::m_pInstance_ = 0;
























































// Reports which of 32 keys, from '0' up to the letter 'O' in key code order, were pressed or released since the
// last call. Each bit of the results stands for one key, starting with '0' in bit 0.
StdAudio::SA_ERROR StdAudio::StdAudioButtons::Get(unsigned long& buttonsChanged, unsigned long& buttonsPressed, unsigned long& buttonsReleased) // FUNCTION: SHH 0x10c7d800
{
	enum { NUM_BUTTONS = 32 };
	static short previousKeyState[NUM_BUTTONS];
	short buttonState;

	buttonsChanged = buttonsPressed = buttonsReleased = 0;

	for (int iButton = 0; iButton < NUM_BUTTONS; ++iButton)
	{
		buttonState = GetAsyncKeyState('0' + iButton);
		buttonState &= ~1;
		if (buttonState != previousKeyState[iButton])
		{
			buttonsChanged |= 1u << iButton;
			if (buttonState)
				buttonsPressed |= 1u << iButton;
			else
				buttonsReleased |= 1u << iButton;
		}
		previousKeyState[iButton] = buttonState;
	}
	return StdAudio::SA_ERROR_OK;














}
