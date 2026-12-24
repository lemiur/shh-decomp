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
// A pop-up message: its text, its type, how long it stays, and what to trigger on each answer.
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



















































































// Defaults to a yes or no question that counts as "no" until answered, pauses the game and blocks other input.
// The time to stay is not set.
inline TPopupMessageData::TPopupMessageData() // FUNCTION: SHH 0x10db4310
	: eType(PopupType_Decision), eState(PopupState_Denied), bDisableInput(true), bPauseGame(true)
{
}

// A button hint: the command whose button is shown, and the text next to it.
struct TUIHelpButtonData
{
	TUIHelpButtonData(int eCommand, TIDString textTag);

	int m_eCommand;
	TIDString m_textTag;
};























// Creates a hint that shows the button for this command, with this text.
inline TUIHelpButtonData::TUIHelpButtonData(int eCommand, TIDString textTag)
{
	m_eCommand = eCommand;
	m_textTag = textTag;
}

#endif
