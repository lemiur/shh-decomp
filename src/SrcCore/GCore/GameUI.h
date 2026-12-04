#ifndef GAMEUI_H
#define GAMEUI_H

#include "StdColor.h"
#include "StdDynArray.h"
#include "StdString.h"

struct TMessage
{
	TMessage(const char* pMessage);
	~TMessage();
	int Format();

	TMessage* pNext;
	char message[256];
	TString display;
	int nLines;
	float timeRemaining;
	TRGBA color;
	bool treatAsGameplayText;
	TArray<TString> dDisplay;
};

#endif
