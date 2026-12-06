#ifndef INTERACTIVECONSOLEDEBUGDISPLAY_HPP
#define INTERACTIVECONSOLEDEBUGDISPLAY_HPP

#include "InteractiveConsoleDebugDisplay.h"
#include "StdAssert.h"

inline void TI_C_D_D_Base::SetGoToNextElement(bool bGoToNextElement) const
{
	ASSERT(m_pMaster);
	m_pMaster->SetGoToNextElement(bGoToNextElement);
}

inline bool TI_C_D_D_Base::GoToNextElement() const // FUNCTION: SHH 0x102348e0
{
	ASSERT(m_pMaster);
	return m_pMaster->GoToNextElement();
}

inline void TI_C_D_D_Base::SetGoToPreviousElement(bool bGoToPreviousElement) const
{
	ASSERT(m_pMaster);
	m_pMaster->SetGoToPreviousElement(bGoToPreviousElement);
}

inline bool TI_C_D_D_Base::GoToPreviousElement() const // FUNCTION: SHH 0x10234950
{
	ASSERT(m_pMaster);
	return m_pMaster->GoToPreviousElement();
}

inline const TArray<unsigned char>& TI_C_D_D_Base::GetInputStreams() const
{
	ASSERT(m_pMaster);
	return m_pMaster->GetInputStreams();
}

inline void TI_C_D_D_Base::SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster) // FUNCTION: SHH 0x10232d60
{
	m_pMaster = pMaster;
}












inline void TI_C_D_D_Base::StartDisplayAll() // FUNCTION: SHH 0x10234a40
{
	ASSERT(m_pMaster);
	m_pMaster->StartDisplayAll();
}








inline void TI_C_D_D_Base::SetInputHasBeenUsed(bool bInputUsed) const {
	ASSERT(m_pMaster);
	m_pMaster->SetInputHasBeenUsed(bInputUsed);
}


inline bool TI_C_D_D_Base::HasInputBeenUsed() const {
	ASSERT(m_pMaster);
	return m_pMaster->HasInputBeenUsed();
}







inline void TI_C_D_D_Base::SetIgnoreInput(const bool bIgnoreInput) // FUNCTION: SHH 0x102349c0
{
	ASSERT(m_pMaster);
	m_pMaster->SetIgnoreInput(bIgnoreInput);
}

inline void TInteractiveConsoleDebugDisplay::SetInputHasBeenUsed(const bool bInputUsed)
{
	m_bInputUsed = bInputUsed;
}

inline bool TInteractiveConsoleDebugDisplay::HasInputBeenUsed() const
{
	return m_bInputUsed;
}

inline void TInteractiveConsoleDebugDisplay::AddElementToMainGroup(TI_C_D_D_Element* element) // FUNCTION: SHH 0x1086b8e0
{
	if (!m_pMainGroup)
		CreateMainGroup(0);

	m_pMainGroup->AddElement(element);
}

inline void TI_C_D_D_CommandList::AddCommand(const int key)
{
	m_dKeys.AddUnique(key);
}

inline void TI_C_D_D_ElementEdit::AddUpCommand(const int upCommand) // FUNCTION: SHH 0x10234ab0
{
	m_upCommands.AddCommand(upCommand);
}

inline void TI_C_D_D_ElementEdit::AddDownCommand(const int downCommand) // FUNCTION: SHH 0x10234b10
{
	m_downCommands.AddCommand(downCommand);
}

inline void TI_C_D_D_ElementEdit::AddStartCommand(const int startCommand) // FUNCTION: SHH 0x10234b70
{
	m_startEditCommands.AddCommand(startCommand);
}

inline void TI_C_D_D_ElementEdit::AddEndCommand(const int endCommand) // FUNCTION: SHH 0x10234bd0
{
	m_endEditCommands.AddCommand(endCommand);
}

inline void TI_C_D_D_ElementEdit::AddCancelCommand(const int cancelCommand) // FUNCTION: SHH 0x10234c30
{
	m_cancelEditCommands.AddCommand(cancelCommand);
}

inline void TI_C_D_D_ElementEdit::AddScrollRightCommand(const int rightCommand) // FUNCTION: SHH 0x10234c90
{
	m_inputScrollRightCommands.AddCommand(rightCommand);
}

inline void TI_C_D_D_ElementEdit::AddScrollLeftCommand(const int leftCommand) // FUNCTION: SHH 0x10234cf0
{
	m_inputScrollLeftCommands.AddCommand(leftCommand);
}

inline void TI_C_D_D_ElementEdit::AddSelectInputCommand(const int selectInputCommand) // FUNCTION: SHH 0x10234d50
{
	m_selectInputCommands.AddCommand(selectInputCommand);
}

inline void TI_C_D_D_ElementGroup::AddUpCommand(const int upCommand) // FUNCTION: SHH 0x102351a0
{
	m_upCommands.AddCommand(upCommand);
}

inline void TI_C_D_D_ElementGroup::AddDownCommand(const int downCommand) // FUNCTION: SHH 0x10235200
{
	m_downCommands.AddCommand(downCommand);
}

inline void TI_C_D_D_ElementGroup::AddCollapseCommand(const int collapseCommand) // FUNCTION: SHH 0x10235260
{
	m_collapseCommands.AddCommand(collapseCommand);
}

inline void TI_C_D_D_ElementGroup::AddExpandCommand(const int expandCommand) // FUNCTION: SHH 0x102352c0
{
	m_expandCommands.AddCommand(expandCommand);
}

inline void TI_C_D_D_ElementToggle::AddToggleCommand(const int toggleCommand) // FUNCTION: SHH 0x102354b0
{
	m_toggleCommand.AddCommand(toggleCommand);
}

inline void TI_C_D_D_ElementToggleFlags::AddToggleCommand(const int toggleCommand) // FUNCTION: SHH 0x10235700
{
	m_toggleCommand.AddCommand(toggleCommand);
}

inline void TI_C_D_D_ElementToggleFlags::AddUpCommand(const int upCommand) // FUNCTION: SHH 0x10235760
{
	m_upCommand.AddCommand(upCommand);
}

inline void TI_C_D_D_ElementToggleFlags::AddDownCommand(const int downCommand) // FUNCTION: SHH 0x102357c0
{
	m_downCommand.AddCommand(downCommand);
}

inline void TI_C_D_D_ElementToggleFlagsByte::AddToggleCommand(const int toggleCommand) // FUNCTION: SHH 0x10235a10
{
	m_toggleCommand.AddCommand(toggleCommand);
}

inline void TI_C_D_D_ElementToggleFlagsByte::AddUpCommand(const int upCommand) // FUNCTION: SHH 0x10235a70
{
	m_upCommand.AddCommand(upCommand);
}

inline void TI_C_D_D_ElementToggleFlagsByte::AddDownCommand(const int downCommand) // FUNCTION: SHH 0x10235ad0
{
	m_downCommand.AddCommand(downCommand);
}

inline void TI_C_D_D_ElementToggleEnum::AddToggleCommand(const int toggleCommand) // FUNCTION: SHH 0x10235d10
{
	m_toggleCommand.AddCommand(toggleCommand);
}

inline void TI_C_D_D_ElementToggleEnum::AddUpCommand(const int upCommand) // FUNCTION: SHH 0x10235d70
{
	m_upCommand.AddCommand(upCommand);
}

inline void TI_C_D_D_ElementToggleEnum::AddDownCommand(const int downCommand) // FUNCTION: SHH 0x10235dd0
{
	m_downCommand.AddCommand(downCommand);
}

inline void TI_C_D_D_Element::SetDrawFocusPrefix(bool bDrawFocusPrefix)
{
	m_bDrawFocusPrefix = bDrawFocusPrefix;
}





inline void TI_C_D_D_Element::DrawSameLine() const // FUNCTION: SHH 0x10234fa0
{
	ASSERT(m_pMaster);
	m_pMaster->DrawSameLine();
}

inline void TI_C_D_D_Element::EndDrawSameLine() const // FUNCTION: SHH 0x10235010
{
	ASSERT(m_pMaster);
	m_pMaster->EndDrawSameLine();
}

inline bool TI_C_D_D_Element::DrawLine(const TString& text, const int indent, const TColor& color, bool bDrawSameLine)
{
	ASSERT(m_pMaster);
	return m_pMaster->DrawLine(text, indent, color, bDrawSameLine);
}


inline bool TI_C_D_D_Element::GetDrawThis() const
{
	return m_bDrawThis;
}





inline int TI_C_D_D_Element::GetMaxNumberOfLines() // FUNCTION: SHH 0x10235080
{
	ASSERT(m_pMaster);
	return m_pMaster->GetMaxNumberOfLines();
}

inline void TI_C_D_D_Element::SetDrawThis(bool bDrawThis)
{
	m_bDrawThis = bDrawThis;
}


inline void TI_C_D_D_CommandList::AddCommand(const unsigned char& command)
{
	if (command != 93) // COMMAND_COUNT
		m_dCommands.AddUnique(command);
}


inline void TI_C_D_D_Element::SetFocusPrefix(const TString& focusPrefix)
{
	m_focusPrefix = focusPrefix;
	UpdateIndent();
}
























































































































inline void TI_C_D_D_ElementEdit::AddField(TI_C_D_D_Field* field) // FUNCTION: SHH 0x1011c170
{
	if (m_dUserFields.Length() == 0)
	{
		field->GetFieldToString(m_editText);
	}
	field->AddToGroup();
	m_dUserFields.Add(field);
}
































inline void TI_C_D_D_ElementEdit::SetIndent(int indent) {
	TI_C_D_D_Element::SetIndent(indent);
	UpdateIndent();
}








inline void TI_C_D_D_ElementEdit::ValueTickUpFocusElement() // FUNCTION: SHH 0x1011c700
{
	if (m_dUserFields.Length() > 0)
		m_dUserFields[m_focus]->ValueTickUp();

}


inline void TI_C_D_D_ElementEdit::ValueTickDownFocusElement() // FUNCTION: SHH 0x1011c770
{
	if (m_dUserFields.Length() > 0)
		m_dUserFields[m_focus]->ValueTickDown();

}



















































































inline void TI_C_D_D_ElementGroup::AddElement(TI_C_D_D_Element* element) // FUNCTION: SHH 0x10234eb0
{
	ASSERT(element);
	element->SetIndent(m_elementIndent + m_indent);
	element->AddToGroup();
	m_dpElements.Add(element);
}









inline void TI_C_D_D_ElementGroup::SetElementIndent(int elementIndent) // FUNCTION: SHH 0x102350f0
{
	m_elementIndent = elementIndent;
	for (int i = m_dpElements.Length() - 1; i >= 0; --i)
		m_dpElements[i]->SetIndent(m_elementIndent + m_indent);
}

inline void TI_C_D_D_ElementGroup::SetCollapsable(const bool collapsable)
{
	m_bCollapsable = collapsable;
	UpdateIndent();
}

inline int TI_C_D_D_Element::GetIndent() const
{
	return m_indent;
}

inline bool TI_C_D_D_Element::GetFocus() const
{
	return m_bFocus;
}

inline void TI_C_D_D_ElementEdit::DrawTitle(bool bDrawTitle)
{
	m_bDrawParent = bDrawTitle;
}

inline void TInteractiveConsoleDebugDisplay::SetLockInput(bool bLockInput)
{
	m_bLockInput = bLockInput;
}

inline bool TInteractiveConsoleDebugDisplay::GetDrawText()
{
	return m_bDrawText;
}

inline void TI_C_D_D_ElementGroup::SetFilter(bool (*pFilterByStringFunction)(TI_C_D_D_Element*, const TString&))
{
	m_pFilterByStringFunction = pFilterByStringFunction;
}

inline void TI_C_D_D_ElementGroup::DrawTitle(bool bDrawTitle)
{
	m_bDrawParent = bDrawTitle;
}























































































































































inline void TI_C_D_D_ElementToggle::SetDisplayFieldValue(bool bDisplayFieldValue)
{
	m_bDisplayFieldValue = bDisplayFieldValue;
}

inline void TI_C_D_D_ElementGroup::SetCollapsed(bool collapse)
{
	m_bCollapsed = collapse;
}

inline void TInteractiveConsoleDebugDisplay::SetMainGroupCollapsed(bool bCollapsed)
{
	m_pMainGroup->SetCollapsed(bCollapsed);
}

inline void TInteractiveConsoleDebugDisplay::SetMainGroupCollapsable(bool bCollapsable)
{
	m_pMainGroup->SetCollapsable(bCollapsable);
}

inline void TInteractiveConsoleDebugDisplay::SetDrawSecondaryTitle(bool bDrawSecondaryTitle)
{
	m_bDrawSecondaryTitle = bDrawSecondaryTitle;
}

inline void TInteractiveConsoleDebugDisplay::SetDrawText(bool bDrawText)
{
	m_bDrawText = bDrawText;
}

inline bool TI_C_D_D_ElementEdit::Editing() const
{
	return m_bEditing;
}

inline bool TI_C_D_D_ElementGroup::IsCollabsable() const
{
	return m_bCollapsable;
}

inline int TI_C_D_D_ElementGroup::GetNumberOfElements() const
{
	return m_dpElements.Length();
}

inline TI_C_D_D_Element* TInteractiveConsoleDebugDisplay::GetFocusElement() const
{
	return m_pMainGroup ? m_pMainGroup->GetFocusElement() : NULL;
}

inline const TVector2& TInteractiveConsoleDebugDisplay::GetWindowPosition() const
{
	return m_position;
}

inline void TI_C_D_D_CommandList::SetHoldThrottle(int commandThrottle)
{
	m_commandThrottle = commandThrottle;
}














inline void TI_C_D_D_ElementToggleFlags::AddFlag(const TString& flagName)
{
	ASSERT(m_toggleNames.Length() < 32);
	m_toggleNames.Add(flagName);
}








































































































inline void TI_C_D_D_ElementToggleFlagsByte::AddFlag(const TString& flagName) // FUNCTION: SHH 0x1086ce50
{
	ASSERT(m_toggleNames.Length() < 8);
	m_toggleNames.Add(flagName);
}

#endif
