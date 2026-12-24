#ifndef INTERACTIVECONSOLEDEBUGDISPLAY_HPP
#define INTERACTIVECONSOLEDEBUGDISPLAY_HPP

#include "InteractiveConsoleDebugDisplay.h"
#include "StdAssert.h"
// Asks the group around this one to move its focus to the next element, or cancels that request.
inline void TI_C_D_D_Base::SetGoToNextElement(bool bGoToNextElement) const
{
	ASSERT(m_pMaster);
	m_pMaster->SetGoToNextElement(bGoToNextElement);
}
// Returns true if the part with the focus has reached its end, so that the focus should move on.
inline bool TI_C_D_D_Base::GoToNextElement() const // FUNCTION: SHH 0x102348e0
{
	ASSERT(m_pMaster);
	return m_pMaster->GoToNextElement();
}
// Asks the group around this one to move its focus to the previous element, or cancels that request.
inline void TI_C_D_D_Base::SetGoToPreviousElement(bool bGoToPreviousElement) const
{
	ASSERT(m_pMaster);
	m_pMaster->SetGoToPreviousElement(bGoToPreviousElement);
}
// Returns true if the part with the focus has reached its start, so that the focus should move back.
inline bool TI_C_D_D_Base::GoToPreviousElement() const // FUNCTION: SHH 0x10234950
{
	ASSERT(m_pMaster);
	return m_pMaster->GoToPreviousElement();
}
// Returns the input streams that the display listens to.
inline const TArray<unsigned char>& TI_C_D_D_Base::GetInputStreams() const
{
	ASSERT(m_pMaster);
	return m_pMaster->GetInputStreams();
}
// Changes the display that draws this part and gives it input.
inline void TI_C_D_D_Base::SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster) // FUNCTION: SHH 0x10232d60
{
	m_pMaster = pMaster;
}











// Marks the next line as the one to keep in view when the display scrolls.
inline void TI_C_D_D_Base::StartDisplayAll() // FUNCTION: SHH 0x10234a40
{
	ASSERT(m_pMaster);
	m_pMaster->StartDisplayAll();
}







// Marks the input of this frame as used, or as free again, for all parts of the display.
inline void TI_C_D_D_Base::SetInputHasBeenUsed(bool bInputUsed) const {
	ASSERT(m_pMaster);
	m_pMaster->SetInputHasBeenUsed(bInputUsed);
}

// Returns true if another part has already used the input of this frame.
inline bool TI_C_D_D_Base::HasInputBeenUsed() const {
	ASSERT(m_pMaster);
	return m_pMaster->HasInputBeenUsed();
}






// Turns the input for the display off or on. While it is off, the input of every frame counts as used.
inline void TI_C_D_D_Base::SetIgnoreInput(const bool bIgnoreInput) // FUNCTION: SHH 0x102349c0
{
	ASSERT(m_pMaster);
	m_pMaster->SetIgnoreInput(bIgnoreInput);
}
// Marks the input of this frame as used, or as free again.
inline void TInteractiveConsoleDebugDisplay::SetInputHasBeenUsed(const bool bInputUsed)
{
	m_bInputUsed = bInputUsed;
}
// Returns true if a part of the display has already used the input of this frame.
inline bool TInteractiveConsoleDebugDisplay::HasInputBeenUsed() const
{
	return m_bInputUsed;
}
// Adds an element to the main group, and creates a standard main group if there is none.
inline void TInteractiveConsoleDebugDisplay::AddElementToMainGroup(TI_C_D_D_Element* element) // FUNCTION: SHH 0x1086b8e0
{
	if (!m_pMainGroup)
		CreateMainGroup(0);

	m_pMainGroup->AddElement(element);
}
// Adds a keyboard key (DIK_ code) to the list, unless it is there already.
inline void TI_C_D_D_CommandList::AddCommand(const int key)
{
	m_dKeys.AddUnique(key);
}
// Adds a key that moves the focus to the field above.
inline void TI_C_D_D_ElementEdit::AddUpCommand(const int upCommand) // FUNCTION: SHH 0x10234ab0
{
	m_upCommands.AddCommand(upCommand);
}
// Adds a key that moves the focus to the field below.
inline void TI_C_D_D_ElementEdit::AddDownCommand(const int downCommand) // FUNCTION: SHH 0x10234b10
{
	m_downCommands.AddCommand(downCommand);
}
// Adds a key that starts editing the focused field.
inline void TI_C_D_D_ElementEdit::AddStartCommand(const int startCommand) // FUNCTION: SHH 0x10234b70
{
	m_startEditCommands.AddCommand(startCommand);
}
// Adds a key that ends editing and stores the typed text.
inline void TI_C_D_D_ElementEdit::AddEndCommand(const int endCommand) // FUNCTION: SHH 0x10234bd0
{
	m_endEditCommands.AddCommand(endCommand);
}
// Adds a key that ends editing without storing the typed text.
inline void TI_C_D_D_ElementEdit::AddCancelCommand(const int cancelCommand) // FUNCTION: SHH 0x10234c30
{
	m_cancelEditCommands.AddCommand(cancelCommand);
}
// Adds a key that moves the text cursor to the right.
inline void TI_C_D_D_ElementEdit::AddScrollRightCommand(const int rightCommand) // FUNCTION: SHH 0x10234c90
{
	m_inputScrollRightCommands.AddCommand(rightCommand);
}
// Adds a key that moves the text cursor to the left.
inline void TI_C_D_D_ElementEdit::AddScrollLeftCommand(const int leftCommand) // FUNCTION: SHH 0x10234cf0
{
	m_inputScrollLeftCommands.AddCommand(leftCommand);
}
// Adds a key that starts or ends the selection of text.
inline void TI_C_D_D_ElementEdit::AddSelectInputCommand(const int selectInputCommand) // FUNCTION: SHH 0x10234d50
{
	m_selectInputCommands.AddCommand(selectInputCommand);
}
// Adds a key that moves the focus to the element above.
inline void TI_C_D_D_ElementGroup::AddUpCommand(const int upCommand) // FUNCTION: SHH 0x102351a0
{
	m_upCommands.AddCommand(upCommand);
}
// Adds a key that moves the focus to the element below.
inline void TI_C_D_D_ElementGroup::AddDownCommand(const int downCommand) // FUNCTION: SHH 0x10235200
{
	m_downCommands.AddCommand(downCommand);
}
// Adds a key that collapses the group.
inline void TI_C_D_D_ElementGroup::AddCollapseCommand(const int collapseCommand) // FUNCTION: SHH 0x10235260
{
	m_collapseCommands.AddCommand(collapseCommand);
}
// Adds a key that expands the group.
inline void TI_C_D_D_ElementGroup::AddExpandCommand(const int expandCommand) // FUNCTION: SHH 0x102352c0
{
	m_expandCommands.AddCommand(expandCommand);
}
// Adds a key that switches the bool.
inline void TI_C_D_D_ElementToggle::AddToggleCommand(const int toggleCommand) // FUNCTION: SHH 0x102354b0
{
	m_toggleCommand.AddCommand(toggleCommand);
}
// Adds a key that switches the focused flag.
inline void TI_C_D_D_ElementToggleFlags::AddToggleCommand(const int toggleCommand) // FUNCTION: SHH 0x10235700
{
	m_toggleCommand.AddCommand(toggleCommand);
}
// Adds a key that moves the focus to the flag above.
inline void TI_C_D_D_ElementToggleFlags::AddUpCommand(const int upCommand) // FUNCTION: SHH 0x10235760
{
	m_upCommand.AddCommand(upCommand);
}
// Adds a key that moves the focus to the flag below.
inline void TI_C_D_D_ElementToggleFlags::AddDownCommand(const int downCommand) // FUNCTION: SHH 0x102357c0
{
	m_downCommand.AddCommand(downCommand);
}
// Adds a key that switches the focused flag of the byte.
inline void TI_C_D_D_ElementToggleFlagsByte::AddToggleCommand(const int toggleCommand) // FUNCTION: SHH 0x10235a10
{
	m_toggleCommand.AddCommand(toggleCommand);
}
// Adds a key that moves the focus to the previous flag of the byte.
inline void TI_C_D_D_ElementToggleFlagsByte::AddUpCommand(const int upCommand) // FUNCTION: SHH 0x10235a70
{
	m_upCommand.AddCommand(upCommand);
}
// Adds a key that moves the focus to the next flag of the byte.
inline void TI_C_D_D_ElementToggleFlagsByte::AddDownCommand(const int downCommand) // FUNCTION: SHH 0x10235ad0
{
	m_downCommand.AddCommand(downCommand);
}
// Adds a key that makes the focused name the current value.
inline void TI_C_D_D_ElementToggleEnum::AddToggleCommand(const int toggleCommand) // FUNCTION: SHH 0x10235d10
{
	m_toggleCommand.AddCommand(toggleCommand);
}
// Adds a key that moves the focus to the name above.
inline void TI_C_D_D_ElementToggleEnum::AddUpCommand(const int upCommand) // FUNCTION: SHH 0x10235d70
{
	m_upCommand.AddCommand(upCommand);
}
// Adds a key that moves the focus to the name below.
inline void TI_C_D_D_ElementToggleEnum::AddDownCommand(const int downCommand) // FUNCTION: SHH 0x10235dd0
{
	m_downCommand.AddCommand(downCommand);
}
// Turns the prefix that marks the focus on or off.
inline void TI_C_D_D_Element::SetDrawFocusPrefix(bool bDrawFocusPrefix)
{
	m_bDrawFocusPrefix = bDrawFocusPrefix;
}




// Makes the lines that follow continue the last line, until EndDrawSameLine().
inline void TI_C_D_D_Element::DrawSameLine() const // FUNCTION: SHH 0x10234fa0
{
	ASSERT(m_pMaster);
	m_pMaster->DrawSameLine();
}
// Lets the next text start on a new line again.
inline void TI_C_D_D_Element::EndDrawSameLine() const // FUNCTION: SHH 0x10235010
{
	ASSERT(m_pMaster);
	m_pMaster->EndDrawSameLine();
}
// Adds text to the lines that the display draws this frame.
inline bool TI_C_D_D_Element::DrawLine(const TString& text, const int indent, const TColor& color, bool bDrawSameLine)
{
	ASSERT(m_pMaster);
	return m_pMaster->DrawLine(text, indent, color, bDrawSameLine);
}

// Returns whether the element is drawn. Filters hide elements this way.
inline bool TI_C_D_D_Element::GetDrawThis() const
{
	return m_bDrawThis;
}




// Returns how many lines fit in the display's window.
inline int TI_C_D_D_Element::GetMaxNumberOfLines() // FUNCTION: SHH 0x10235080
{
	ASSERT(m_pMaster);
	return m_pMaster->GetMaxNumberOfLines();
}
// Shows or hides the element. A hidden element doesn't take input either.
inline void TI_C_D_D_Element::SetDrawThis(bool bDrawThis)
{
	m_bDrawThis = bDrawThis;
}

// Adds a controller command to the list, unless it is there already. COMMAND_COUNT is ignored.
inline void TI_C_D_D_CommandList::AddCommand(const unsigned char& command)
{
	if (command != 93) // COMMAND_COUNT
		m_dCommands.AddUnique(command);
}

// Sets the text that marks the focus, and widens the indent if needed.
inline void TI_C_D_D_Element::SetFocusPrefix(const TString& focusPrefix)
{
	m_focusPrefix = focusPrefix;
	UpdateIndent();
}























































































































// Adds a field, which the element will delete. A field can only be added once.
inline void TI_C_D_D_ElementEdit::AddField(TI_C_D_D_Field* field) // FUNCTION: SHH 0x1011c170
{
	if (m_dUserFields.Length() == 0)
	{
		field->GetFieldToString(m_editText);
	}
	field->AddToGroup();
	m_dUserFields.Add(field);
}































// Sets the indent, but keeps room for the focus and edit prefixes.
inline void TI_C_D_D_ElementEdit::SetIndent(int indent) {
	TI_C_D_D_Element::SetIndent(indent);
	UpdateIndent();
}







// Adds one step to the value of the focused field.
inline void TI_C_D_D_ElementEdit::ValueTickUpFocusElement() // FUNCTION: SHH 0x1011c700
{
	if (m_dUserFields.Length() > 0)
		m_dUserFields[m_focus]->ValueTickUp();

}

// Takes one step off the value of the focused field.
inline void TI_C_D_D_ElementEdit::ValueTickDownFocusElement() // FUNCTION: SHH 0x1011c770
{
	if (m_dUserFields.Length() > 0)
		m_dUserFields[m_focus]->ValueTickDown();

}


















































































// Adds an element, which the group will delete, and indents it. An element can only be in one group.
inline void TI_C_D_D_ElementGroup::AddElement(TI_C_D_D_Element* element) // FUNCTION: SHH 0x10234eb0
{
	ASSERT(element);
	element->SetIndent(m_elementIndent + m_indent);
	element->AddToGroup();
	m_dpElements.Add(element);
}








// Sets how much further than the group its elements are indented.
inline void TI_C_D_D_ElementGroup::SetElementIndent(int elementIndent) // FUNCTION: SHH 0x102350f0
{
	m_elementIndent = elementIndent;
	for (int i = m_dpElements.Length() - 1; i >= 0; --i)
		m_dpElements[i]->SetIndent(m_elementIndent + m_indent);
}
// Sets whether the group can be collapsed, and makes room for the prefixes that go with it.
inline void TI_C_D_D_ElementGroup::SetCollapsable(const bool collapsable)
{
	m_bCollapsable = collapsable;
	UpdateIndent();
}
// Returns the indent in characters.
inline int TI_C_D_D_Element::GetIndent() const
{
	return m_indent;
}
// Returns true if the element has the focus.
inline bool TI_C_D_D_Element::GetFocus() const
{
	return m_bFocus;
}
// Turns the title line above the fields on or off.
inline void TI_C_D_D_ElementEdit::DrawTitle(bool bDrawTitle)
{
	m_bDrawParent = bDrawTitle;
}
// Sets whether Show() takes the controls away from the player.
inline void TInteractiveConsoleDebugDisplay::SetLockInput(bool bLockInput)
{
	m_bLockInput = bLockInput;
}
// Returns whether the display draws its lines and error messages.
inline bool TInteractiveConsoleDebugDisplay::GetDrawText()
{
	return m_bDrawText;
}
// Sets the function that hides elements which don't fit the typed filter text, or 0 for no filter.
inline void TI_C_D_D_ElementGroup::SetFilter(bool (*pFilterByStringFunction)(TI_C_D_D_Element*, const TString&))
{
	m_pFilterByStringFunction = pFilterByStringFunction;
}
// Turns the title line above the elements on or off.
inline void TI_C_D_D_ElementGroup::DrawTitle(bool bDrawTitle)
{
	m_bDrawParent = bDrawTitle;
}






















































































































































// Turns the text TRUE or FALSE after the name on or off.
inline void TI_C_D_D_ElementToggle::SetDisplayFieldValue(bool bDisplayFieldValue)
{
	m_bDisplayFieldValue = bDisplayFieldValue;
}
// Collapses or expands the group. Only has an effect on a group that can be collapsed.
inline void TI_C_D_D_ElementGroup::SetCollapsed(bool collapse)
{
	m_bCollapsed = collapse;
}
// Collapses or expands the main group, which must exist.
inline void TInteractiveConsoleDebugDisplay::SetMainGroupCollapsed(bool bCollapsed)
{
	m_pMainGroup->SetCollapsed(bCollapsed);
}
// Sets whether the main group can be collapsed. There must be a main group.
inline void TInteractiveConsoleDebugDisplay::SetMainGroupCollapsable(bool bCollapsable)
{
	m_pMainGroup->SetCollapsable(bCollapsable);
}
// Turns the second title on or off.
inline void TInteractiveConsoleDebugDisplay::SetDrawSecondaryTitle(bool bDrawSecondaryTitle)
{
	m_bDrawSecondaryTitle = bDrawSecondaryTitle;
}
// Turns drawing on or off. The elements are still updated and still take input.
inline void TInteractiveConsoleDebugDisplay::SetDrawText(bool bDrawText)
{
	m_bDrawText = bDrawText;
}
// Returns true while the user is typing a new value.
inline bool TI_C_D_D_ElementEdit::Editing() const
{
	return m_bEditing;
}
// Returns true if the group can be collapsed.
inline bool TI_C_D_D_ElementGroup::IsCollabsable() const
{
	return m_bCollapsable;
}
// Returns the number of elements directly in the group, hidden ones included.
inline int TI_C_D_D_ElementGroup::GetNumberOfElements() const
{
	return m_dpElements.Length();
}
// Returns the main group's element with the focus, or 0 if there is none.
inline TI_C_D_D_Element* TInteractiveConsoleDebugDisplay::GetFocusElement() const
{
	return m_pMainGroup ? m_pMainGroup->GetFocusElement() : NULL;
}
// Returns the position of the window.
inline const TVector2& TInteractiveConsoleDebugDisplay::GetWindowPosition() const
{
	return m_position;
}
// Sets how many calls of Held() return false between two that return true while a command is held.
inline void TI_C_D_D_CommandList::SetHoldThrottle(int commandThrottle)
{
	m_commandThrottle = commandThrottle;
}













// Names the next flag. There can be 32 of them.
inline void TI_C_D_D_ElementToggleFlags::AddFlag(const TString& flagName)
{
	ASSERT(m_toggleNames.Length() < 32);
	m_toggleNames.Add(flagName);
}







































































































// Names the next flag of the byte. There can be 8 of them.
inline void TI_C_D_D_ElementToggleFlagsByte::AddFlag(const TString& flagName) // FUNCTION: SHH 0x1086ce50
{
	ASSERT(m_toggleNames.Length() < 8);
	m_toggleNames.Add(flagName);
}

#endif
