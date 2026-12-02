#ifndef SCRIPTSEQUENCEEDITOR_H
#define SCRIPTSEQUENCEEDITOR_H

#include "StdString.h"
#include "StdMathVector.h"

struct TLoadedSoundInfo
{
	TString m_refID; /* +0x000 */
	TString m_soundName; /* +0x004 */
}; // sizeof 0x8

struct TXMLPropertyFormatter;
struct TInGameSequenceEditorXMLUserOptions
{
	TVector2 m_timerScrubberPosition; /* +0x000 */
	TVector2 m_timerScrubberExtent; /* +0x008 */
	TVector2 m_sequenceSelectedWindowPosition; /* +0x010 */
	TVector2 m_characterSelectedWindowPosition; /* +0x018 */
	TVector2 m_userInputWindowPosition; /* +0x020 */
	TVector2 m_mainWindowPosition; /* +0x028 */
	TVector2 m_selectedEventsWindowPosition; /* +0x030 */
	float m_timeScrubberTickIncrement; /* +0x038 */
	TVector2 m_userOptionsWindowPosition; /* +0x03C */
	TVector2 m_soundListWindowPosition; /* +0x044 */
	TVector2 m_createTickEventWindowPostition; /* +0x04C */
	int m_eventMoveThrottle; /* +0x054 */
	TVector2 m_createLoadEventWindowPostition; /* +0x058 */
	TVector m_initialCameraOffset; /* +0x060 */ // check alignment
	void XML_Serialize(TXMLPropertyFormatter& f); // scriptsequenceeditor.cpp:2135
	TInGameSequenceEditorXMLUserOptions(); // scriptsequenceeditor.cpp:2170
}; // sizeof 0x70

#endif
