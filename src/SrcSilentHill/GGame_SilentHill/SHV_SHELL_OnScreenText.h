#ifndef SHV_SHELL_ONSCREENTEXT_H
#define SHV_SHELL_ONSCREENTEXT_H

#include "StdIDString.hpp"
#include "../../Slayer/StdGlobal/StdGlobalLocalizedText.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
enum TextMessageLocation
{
	TML_Middle,
	TML_Bottom,
	TML_Count
};
namespace _UI
{
struct TUISilentHillScriptInterface;
struct TSubtitleData
{
	TSubtitleData();
	localization::TText speakerTag;
	localization::TText dialogueTag;
	float timeToDisplay;
	float elapsedDisplay;
	int soundHandle;
};
struct TTextMessageData
{
	TTextMessageData();
	TIDString textTag;
	TIDString colorName;
	float timeToDisplay;
	float elapsedDisplay;
	TextMessageLocation eLocation;
	UIJustification eJustification;
};
struct TResponseData
{
	TResponseData(TUISilentHillScriptInterface* pScriptInterface, TIDString, TIDString, TIDString, TIDString, int);
	TUISilentHillScriptInterface* GetScriptInterface();
	TUITextScreenItem* GetResponseText();
	TUISilentHillScriptInterface* m_pScriptInterface;
	TUIScreenItem* m_pContainer;
	TUIController* m_pActivateController;
	TUIController* m_pDeactivateController;
	TUIController* m_pAnimateController;
	bool m_bActive;
	int m_eCommand;
};
inline TSubtitleData::TSubtitleData() // STUB: SHH 0x10da7fe0 // The inline constructor needs the subtitle queue caller to emit it.
	: timeToDisplay(0.0f), elapsedDisplay(0.0f), soundHandle(0)
{
}






























inline TTextMessageData::TTextMessageData() // STUB: SHH 0x10da8250 // The inline constructor needs the text-message queue caller to emit it.
	: timeToDisplay(0.0f), elapsedDisplay(0.0f), eLocation(TML_Middle)
{
}
}

#endif
