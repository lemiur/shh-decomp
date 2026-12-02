#ifndef SHV_SHELL_GAMESCRIPT_H
#define SHV_SHELL_GAMESCRIPT_H

#include "StdIDString.hpp"

enum EPopupType
{
	PopupType_Automatic,
	PopupType_Confirmation,
	PopupType_Decision,
	PopupType_Count
};

enum EPopupState
{
	PopupState_Confirmed,
	PopupState_Denied,
	PopupState_Count
};

struct TPopupMessageData
{
	TPopupMessageData();
	TPopupMessageData(TIDString, float, EPopupType);

	TIDString textTag;
	TIDString triggerOnConfirmed;
	TIDString triggerOnDenied;
	TIDString triggerScriptOnConfirmed;
	TIDString triggerScriptOnDenied;
	TIDString triggerScriptMessageOnConfirmed;
	TIDString triggerScriptMessageOnDenied;
	float activeTime;
	EPopupType eType;
	EPopupState eState;
	bool bDisableInput;
	bool bPauseGame;
};





















































































inline TPopupMessageData::TPopupMessageData() // STUB: SHH 0x10db4310 (requires the options script caller to emit)
	: eType(PopupType_Decision), eState(PopupState_Denied), bDisableInput(true), bPauseGame(true)
{
}


struct TUIHelpButtonData
{
	TUIHelpButtonData(int eCommand, TIDString textTag);

	int m_eCommand;
	TIDString m_textTag;
};
























inline TUIHelpButtonData::TUIHelpButtonData(int eCommand, TIDString textTag)
	: m_eCommand(eCommand), m_textTag(textTag)
{
}

#endif
