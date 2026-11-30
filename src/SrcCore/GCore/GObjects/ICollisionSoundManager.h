#ifndef ICOLLISIONSOUNDMANAGER_H
#define ICOLLISIONSOUNDMANAGER_H

#include "StdString.h"

struct TXMLPropertyFormatter;
struct TCollisionSound {
	void XML_Serialize(TXMLPropertyFormatter& f); // icollisionsoundmanager.cpp:54
	void DetermineSoundName(TString& soundBankName, TString& soundCueName); // icollisionsoundmanager.cpp:60
private:
	TString m_soundBankName; /* +0x000 */
	TString m_soundCueName; /* +0x004 */
}; // sizeof 0x8

#endif
