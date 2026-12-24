// include: c:\slayer\pc\srccore\gcore
#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include "InteractiveConsoleDebugDisplay.h"
#include "StdRtti.h"
#include "SceneBoneAnimAPI.h"
#include "StdSequenceOptimizers.hpp"
#include <InteractiveConsoleDebugDisplay.hpp>
#include "StdAssert.h"
#include "StdIDString.hpp"
#include "StdMathTrig.h"
#include <limits.h>
#include <dinput.h>
#include "../../Slayer/Engine/eShellManager/console/consolewindows.h"
#include "GObjects/IObject.h"
template <class T> struct IInstancePtr;
#include "GObjects/GO.h"
bool TI_C_D_D_Base::sm_fieldUpdated;
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
// The default controller key identifiers used by the console display.
namespace
{
	enum
	{
		STANDARD_CONTROLLER_TOGGLE = 5,
		STANDARD_CONTROLLER_LEFT = 38,
		STANDARD_CONTROLLER_RIGHT = 39,
		STANDARD_CONTROLLER_UP = 40,
		STANDARD_CONTROLLER_DOWN = 41
	};
}
































































































































#include "GObjects/CommandManager.h"
#include "IUIManager.h"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"











// DirectInput scan code (DIK_*) to character, without and with shift; names invented.
static char s_dikToChar[84] =
{
	0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', 0, '\t',
	'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', 0, 0,
	'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
	'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' ',
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	'7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.'
};
static char s_dikToCharShifted[84] =
{
	0, 0, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', 0, '\t',
	'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', 0, 0,
	'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~', 0, '|',
	'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*', 0, ' ',
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	'7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.'
};

// Appends indent spaces to the end of text.
void AddIndent(TString& text, int indent) // FUNCTION: SHH 0x10224c50
{
	for (int i = 0; i < indent; ++i)
		text.Append(' ');
}


// Puts indent spaces in front of text.
void Indent(TString& text, int indent) // FUNCTION: SHH 0x10224c80
{
	TString tempText(text);
	text.Empty();
	for (int i = 0; i < indent; ++i)
		text.Append(' ');
	text.Append(tempText);
}





// Starts as a part of the display pMaster that no group has taken in yet.
TI_C_D_D_Base::TI_C_D_D_Base(TInteractiveConsoleDebugDisplay* pMaster) : m_pMaster(pMaster), m_bAllreadyAddedToGroup(false) // FUNCTION: SHH 0x10224d10
{

}
// Joins the same display as other.
TI_C_D_D_Base::TI_C_D_D_Base(TI_C_D_D_Base& other) // FUNCTION: SHH 0x10224d50
{
	CopyThis(&other);
}
// Nothing to release beyond the members.
TI_C_D_D_Base::~TI_C_D_D_Base() // FUNCTION: SHH 0x10224db0
{

}
// Copies other through the virtual CopyThis(), so that the derived class copies its own members too.
TI_C_D_D_Base& TI_C_D_D_Base::operator=(TI_C_D_D_Base& other) // FUNCTION: SHH 0x10224dd0
{
	CopyThis(&other);
	return *this;
}
// Takes over the display, and whether the part has already been added to a group.
void TI_C_D_D_Base::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10224e00
{
	TI_C_D_D_Base::SetMasterDisplay(other->GetMasterDisplay());
	m_bAllreadyAddedToGroup = other->m_bAllreadyAddedToGroup;
}




// Starts enabled, without keys or commands. Any one of them will do, and held keys are not slowed down.
TI_C_D_D_CommandList::TI_C_D_D_CommandList(TInteractiveConsoleDebugDisplay* pMaster) : TI_C_D_D_Base(pMaster), m_bEnabled(true), m_bAndCommands(false), m_commandThrottle(0), m_commandThrottleTimer(0) // FUNCTION: SHH 0x10224e30
{
	m_dKeys.Clear();
	m_dCommands.Clear();
}

// Copies the keys and commands of other. Whether the new list is enabled stays undefined.
TI_C_D_D_CommandList::TI_C_D_D_CommandList(TI_C_D_D_CommandList& other) : TI_C_D_D_Base(other.m_pMaster) // FUNCTION: SHH 0x10224ee0
{
	CopyThis(&other);
}
// Nothing to release beyond the members.
TI_C_D_D_CommandList::~TI_C_D_D_CommandList() // FUNCTION: SHH 0x10224f60
{

}
// True if a key or command (AND mode: all) was just pressed. Uses up the input if bInputUsed or in AND mode.
bool TI_C_D_D_CommandList::On(bool bInputUsed) // FUNCTION: SHH 0x10224fd0
{
	if (HasInputBeenUsed() || (m_dCommands.Length() == 0 && m_dKeys.Length() == 0) || !m_bEnabled)
		return false;

	bool bResult = GetInputStreams().Length() > 0;
	for (int i = GetInputStreams().Length() - 1; i >= 0; --i)
	{
		for (int j = m_dCommands.Length() - 1; j >= 0 && GetInputStreams()[i] < INPUT_STREAM_COUNT; --j)
		{
			if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(GetInputStreams()[i], m_dCommands[j], false, 0))
			{
				if (!m_bAndCommands)
				{
					SetInputHasBeenUsed(bInputUsed);
					return true;
				}
			}
			else
			{
				bResult = false;
			}
		}
	}

	for (int k = m_dKeys.Length() - 1; k >= 0; --k)
	{
		if (IEngine()->Input()->DebugKeyState(m_dKeys[k]) == 1)
		{
			if (!m_bAndCommands)
			{
				SetInputHasBeenUsed(bInputUsed);
				return true;
			}
		}
		else
		{
			bResult = false;
		}
	}

	SetInputHasBeenUsed(bResult);
	return bResult;
}
// Like On(), for held commands, as often as the throttle allows. Keys count only in their 2nd frame down.
bool TI_C_D_D_CommandList::Held(bool bInputUsed) // FUNCTION: SHH 0x102252e0
{
	if (HasInputBeenUsed() || (m_dCommands.Length() == 0 && m_dKeys.Length() == 0) || !m_bEnabled)
		return false;

	bool bResult = GetInputStreams().Length() > 0;
	for (int i = GetInputStreams().Length() - 1; i >= 0; --i)
	{
		for (int j = m_dCommands.Length() - 1; j >= 0 && GetInputStreams()[i] < INPUT_STREAM_COUNT; --j)
		{
			if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandOn(GetInputStreams()[i], m_dCommands[j], true, 1))
			{
				if (!m_bAndCommands)
				{
					SetInputHasBeenUsed(bInputUsed);
					if (m_commandThrottleTimer <= 0)
					{
						m_commandThrottleTimer = m_commandThrottle;
						return true;
					}
					else
					{
						--m_commandThrottleTimer;
					}
				}
			}
			else
			{
				bResult = false;
			}
		}
	}

	for (int k = m_dKeys.Length() - 1; k >= 0; --k)
	{
		if (IEngine()->Input()->DebugKeyState(m_dKeys[k]) == 2)
		{
			if (!m_bAndCommands)
			{
				SetInputHasBeenUsed(bInputUsed);
				if (m_commandThrottleTimer <= 0)
				{
					m_commandThrottleTimer = m_commandThrottle;
					return true;
				}
				else
				{
					--m_commandThrottleTimer;
				}
			}
		}
		else
		{
			bResult = false;
		}
	}

	if (bResult)
	{
		SetInputHasBeenUsed(bInputUsed);
		if (m_commandThrottleTimer <= 0)
		{
			m_commandThrottleTimer = m_commandThrottle;
			return true;
		}
		else
		{
			--m_commandThrottleTimer;
		}
	}
	return false;
}





// Copies the keys, the commands and how they combine.
TI_C_D_D_CommandList& TI_C_D_D_CommandList::operator=(TI_C_D_D_CommandList& other) // FUNCTION: SHH 0x10225670
{
	CopyThis(&other);
	return *this;
}
// Copies the keys, commands, AND mode and hold throttle, but not whether the list is enabled.
void TI_C_D_D_CommandList::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x102256a0
{
	TI_C_D_D_Base::CopyThis(other);
	m_dKeys.Clear();
	m_dCommands.Clear();
	const TI_C_D_D_CommandList* otr = rtti_cast<TI_C_D_D_CommandList>(other);


	ASSERT(otr);
	for (int i = otr->m_dKeys.Length() - 1; i >= 0; --i)
		m_dKeys.Add(otr->m_dKeys[i]);
	for (int j = otr->m_dCommands.Length() - 1; j >= 0; --j)
		m_dCommands.Add(otr->m_dCommands[j]);
	m_bAndCommands = otr->m_bAndCommands;
	m_commandThrottle = otr->m_commandThrottle;
}










// Starts without excluded keys, so that every printable key counts as text.
TI_C_D_D_KeyboardInput::TI_C_D_D_KeyboardInput(TInteractiveConsoleDebugDisplay* pMaster) : TI_C_D_D_Base(pMaster) // FUNCTION: SHH 0x102257b0
{
	m_dExcludedKeys.Clear();
}

// Copies the excluded keys of other.
TI_C_D_D_KeyboardInput::TI_C_D_D_KeyboardInput(TI_C_D_D_KeyboardInput& other) : TI_C_D_D_Base(other.m_pMaster) // FUNCTION: SHH 0x10225820
{
	CopyThis(&other);
}
// Copies the display and the excluded keys.
TI_C_D_D_KeyboardInput& TI_C_D_D_KeyboardInput::operator=(TI_C_D_D_KeyboardInput& other) // FUNCTION: SHH 0x10225890
{
	CopyThis(&other);
	return *this;
}
// Nothing to release beyond the members.
TI_C_D_D_KeyboardInput::~TI_C_D_D_KeyboardInput() // FUNCTION: SHH 0x102258c0
{

}
// Replaces the excluded keys by those of other.
void TI_C_D_D_KeyboardInput::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10225920
{
	TI_C_D_D_Base::CopyThis(other);
	m_dExcludedKeys.Clear();
	TI_C_D_D_KeyboardInput* otr = rtti_cast<TI_C_D_D_KeyboardInput>(other);

	ASSERT(otr);
	for (int i = otr->m_dExcludedKeys.Length() - 1; i >= 0; --i)
		m_dExcludedKeys.Add(otr->m_dExcludedKeys[i]);
}
bool TI_C_D_D_KeyboardInput::GetInput(TString& input, int inputPlacement, bool bUseInput) // FUNCTION: SHH 0x102259d0
{
	if (HasInputBeenUsed())
		return false;
	if (IEngine()->Input()->DebugKeyState(DIK_BACK) == 1 && input.Length() > 0)
	{
		if (inputPlacement > 0)
			input.Remove(inputPlacement - 1, 1);
		SetInputHasBeenUsed(bUseInput);
		return true;
	}
	bool bShift = IEngine()->Input()->DebugKeyState(DIK_CAPITAL) != 0;
	if (IEngine()->Input()->DebugKeyState(DIK_LSHIFT) != 0 || IEngine()->Input()->DebugKeyState(DIK_RSHIFT) != 0)
		bShift = !bShift;
	for (int i = 1; i < sizeof(s_dikToChar); ++i)
	{
		if (s_dikToChar[i] != 0 && IEngine()->Input()->DebugKeyState(i) == 1 && !m_dExcludedKeys.Contains(i))
		{
			char insertChar[2] = { 0, 0 };
			if (bShift)
				insertChar[0] = s_dikToCharShifted[i];
			else
				insertChar[0] = s_dikToChar[i];
			if (input.Length() > 0)
			{
				if (inputPlacement >= input.Length())
					input.Append(insertChar[0]);
				else
					input.Insert(inputPlacement, TString(insertChar));
			}
			else
			{
				input.Set(insertChar);
			}
			SetInputHasBeenUsed(bUseInput);
			return true;
		}
	}
	return false;
}






























// Makes GetInput() ignore the key that types this character, with or without shift. Only the first key that
// matches is excluded, so the numeric keypad may still type it.
void TI_C_D_D_KeyboardInput::ExcludeKey(char key) // FUNCTION: SHH 0x10225dc0
{

	for (int i = 0; i < sizeof(s_dikToChar); i++)
	{
		if (key == s_dikToCharShifted[i] || key == s_dikToChar[i])
		{
			m_dExcludedKeys.AddUnique(i); break;
		}
	}
}
void TI_C_D_D_KeyboardInput::Reset() // FUNCTION: SHH 0x10225e50
{
	m_dExcludedKeys.Clear();
}





// Starts as visible white text that can't have the focus. The text is empty.
TI_C_D_D_Element::TI_C_D_D_Element(TInteractiveConsoleDebugDisplay* pMaster) : TI_C_D_D_Base(pMaster), m_indent(0), m_bCanHaveFocus(false), m_bFocus(false), 	  m_text(""), m_color(255, 255, 255, 255), m_bDrawFocusPrefix(true), m_bDrawThis(true) // FUNCTION: SHH 0x10225e70
{

}

// Copies other. Whether the new element is visible stays undefined.
TI_C_D_D_Element::TI_C_D_D_Element(TI_C_D_D_Element& other) : TI_C_D_D_Base(other.m_pMaster) // FUNCTION: SHH 0x10225f30
{
	CopyThis(&other);
}
// Copies the text and the looks of other.
TI_C_D_D_Element& TI_C_D_D_Element::operator=(TI_C_D_D_Element& other) // FUNCTION: SHH 0x10225fb0
{
	CopyThis(&other);
	return *this;
}
// Nothing to release beyond the members.
TI_C_D_D_Element::~TI_C_D_D_Element() // FUNCTION: SHH 0x10225fe0
{

}
// Copies the text, color, indent and focus state, but not the focus prefix or whether the element is visible.
void TI_C_D_D_Element::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10226050
{
	TI_C_D_D_Base::CopyThis(other);
	TI_C_D_D_Element* otr = rtti_cast<TI_C_D_D_Element>(other);

	ASSERT(otr);
	m_bCanHaveFocus = otr->m_bCanHaveFocus;
	m_indent = otr->m_indent;
	m_bFocus = otr->m_bFocus;
	m_text = otr->m_text;
	m_color = otr->m_color;
	m_bDrawFocusPrefix = otr->m_bDrawFocusPrefix;
}

// Has nothing to set up. Always returns true.
bool TI_C_D_D_Element::Init() // FUNCTION: SHH 0x10226100
{
	return true;
}

// Draws the text on a line of its own, with the focus prefix before it if the element has the focus.
void TI_C_D_D_Element::Tick() // FUNCTION: SHH 0x10226110
{
	if (GetDrawThis())
	{

		if (m_bDrawFocusPrefix && m_focusPrefix.Length() > 0 && m_bFocus)
		{
			DrawLine(m_focusPrefix + TString(" ") + m_text, m_indent - m_focusPrefix.Length() - 1, m_color, false);
		}
		else
		{
			DrawLine(m_text, m_indent, m_color, false);
		}
	}
}
// Widens the indent when the focus prefix would not fit in it.
void TI_C_D_D_Element::UpdateIndent() // FUNCTION: SHH 0x102262d0
{
	if (m_bDrawFocusPrefix)
		m_indent = MMax(m_indent, m_focusPrefix.Length());
}


// Returns 1, or 0 for an element without text. Hidden elements count too.
int TI_C_D_D_Element::GetNumberOfLines() const // FUNCTION: SHH 0x10226320
{
	if (m_text.Length() > 0)
		return 1;
	else
		return 0;
}




// Returns the element itself. Groups return the element inside them that has the focus.
TI_C_D_D_Element* TI_C_D_D_Element::GetFocusElement() // FUNCTION: SHH 0x10226350
{
	return this;
}
// Does nothing: a plain element has no keys.
void TI_C_D_D_Element::SetStandardKeyboardInput(TI_C_D_D_Element* group) // FUNCTION: SHH 0x10226360
{

}
// Does nothing: a plain element has no controller commands.
void TI_C_D_D_Element::SetStandardControllerInput(TI_C_D_D_Element* group) // FUNCTION: SHH 0x10226370
{

}
// Makes the element white, lets it have the focus and marks the focus with "->".
void TI_C_D_D_Element::SetStandardPrefixAndColor(TI_C_D_D_Element* group) // FUNCTION: SHH 0x10226380
{
	group->SetFocusPrefix(TString("->"));
	group->SetCanHaveFocus(true);
	group->SetColor(TColor(255, 255, 255, 255));
}
// Gives the element the standard looks. A plain element gets no input, whatever bUseController says.
void TI_C_D_D_Element::SetStandard(TI_C_D_D_Element* group, bool bUseController) // FUNCTION: SHH 0x10226410
{
	if (bUseController)
		SetStandardControllerInput(group);
	SetStandardPrefixAndColor(group);
	SetStandardKeyboardInput(group);



}


// Starts a named value that an ElementEdit can show and change. Derived classes know its type.
TI_C_D_D_Field::TI_C_D_D_Field(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName) : TI_C_D_D_Base(pMaster), m_fieldName(fieldName) // FUNCTION: SHH 0x10226450
{

}

// Copies the name of other.
TI_C_D_D_Field::TI_C_D_D_Field(TI_C_D_D_Field& other) : TI_C_D_D_Base(other.m_pMaster) // FUNCTION: SHH 0x102264c0
{
	CopyThis(&other);
}
// Copies the name of other; derived classes also copy the value.
TI_C_D_D_Field& TI_C_D_D_Field::operator=(TI_C_D_D_Field& other) // FUNCTION: SHH 0x10226530
{
	CopyThis(&other);
	return *this;
}
// Nothing to release beyond the name.
TI_C_D_D_Field::~TI_C_D_D_Field() // FUNCTION: SHH 0x10226560
{

}
// Copies the field's name.
void TI_C_D_D_Field::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x102265c0
{
	TI_C_D_D_Base::CopyThis(other);
	TI_C_D_D_Field* otr = rtti_cast<TI_C_D_D_Field>(other);
	ASSERT(otr);
	m_fieldName = otr->m_fieldName;
}

// Cuts zeros off the end, but keeps one after a decimal point. Without a point too, so "100" becomes "1".
void TI_C_D_D_Field::RemoveTrailingZeros(TString& number) // FUNCTION: SHH 0x10226630
{
	// Trailing zeros go. After a point, one zero stays, as the original kept it.
	int i;
	for (i = number.Length() - 1; i > 0; --i)
	{
		if (number[i] != '0')
		{
			if (number[i] == '.')
				++i;
			break;
		}
	}


	number.Remove(i + 1, number.Length() - i - 1);
}
// Does nothing: a field has no step unless its class adds one.
void TI_C_D_D_Field::ValueTickUp() // FUNCTION: SHH 0x102266b0
{

}
// Does nothing, like ValueTickUp().
void TI_C_D_D_Field::ValueTickDown() // FUNCTION: SHH 0x102266c0
{

}




// Edits the byte variable field in place. valueTick is the step for ValueTickUp() and ValueTickDown().
TI_C_D_D_FieldByte::TI_C_D_D_FieldByte(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned char& field, unsigned char valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x102266d0
{

}

// Edits the same byte as other, with the same step.
TI_C_D_D_FieldByte::TI_C_D_D_FieldByte(TI_C_D_D_FieldByte& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10226710
{
	CopyThis(&other);
}
// Leaves the edited byte as it is.
TI_C_D_D_FieldByte::~TI_C_D_D_FieldByte() // FUNCTION: SHH 0x10226790
{

}
// Copies the value of other's byte into the byte that this field edits.
TI_C_D_D_FieldByte& TI_C_D_D_FieldByte::operator=(TI_C_D_D_FieldByte& other) // FUNCTION: SHH 0x102267b0
{
	CopyThis(&other);
	return *this;
}
// Copies the name, the step and the current value; the field stays tied to its own byte.
void TI_C_D_D_FieldByte::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x102267e0
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldByte* otr = rtti_cast<TI_C_D_D_FieldByte>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Writes the byte as a decimal number.
void TI_C_D_D_FieldByte::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10226860
{
	fieldValue = TString("%i", m_field);
}
// Reads a decimal number into the byte. Values outside 0 to 255 wrap around.
void TI_C_D_D_FieldByte::SetField(const TString& fieldValue) // FUNCTION: SHH 0x102268e0
{
	m_field = fieldValue.ToInt();
}
// Adds one step to the byte, wrapping around past 255.
void TI_C_D_D_FieldByte::ValueTickUp() // FUNCTION: SHH 0x10226900
{
	m_field += m_valueTick;
}
// Takes one step off the byte, wrapping around below 0.
void TI_C_D_D_FieldByte::ValueTickDown() // FUNCTION: SHH 0x10226930
{
	m_field -= m_valueTick;
}




// Edits a single character in place. Characters have no step.
TI_C_D_D_FieldChar::TI_C_D_D_FieldChar(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, signed char& field) : TI_C_D_D_Field(pMaster, fieldName), m_field(field) // FUNCTION: SHH 0x10226960
{

}

// Edits the same character as other.
TI_C_D_D_FieldChar::TI_C_D_D_FieldChar(TI_C_D_D_FieldChar& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x102269a0
{
	CopyThis(&other);
}
// Leaves the edited character as it is.
TI_C_D_D_FieldChar::~TI_C_D_D_FieldChar() // FUNCTION: SHH 0x10226a20
{

}
// Writes the character itself, not its number.
void TI_C_D_D_FieldChar::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10226a40
{
	fieldValue.Set("%c", m_field);
}
// Takes the first character of the text. Empty text changes nothing.
void TI_C_D_D_FieldChar::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10226a70
{
	if (fieldValue.Length() > 0)
		m_field = fieldValue[0];


}
// Copies the value of other's character into the character that this field edits.
TI_C_D_D_FieldChar& TI_C_D_D_FieldChar::operator=(TI_C_D_D_FieldChar& other) // FUNCTION: SHH 0x10226aa0
{
	CopyThis(&other);
	return *this;
}
// Copies the name and the current character; the field stays tied to its own variable.
void TI_C_D_D_FieldChar::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10226ad0
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldChar* otr = rtti_cast<TI_C_D_D_FieldChar>(other);
	ASSERT(otr);
	m_field = otr->m_field;
}




// Edits an unsigned 16-bit variable in place, in steps of valueTick.
TI_C_D_D_FieldUshort::TI_C_D_D_FieldUshort(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned short& field, unsigned short valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x10226b40
{

}

// Edits the same unsigned 16-bit variable as other, with the same step.
TI_C_D_D_FieldUshort::TI_C_D_D_FieldUshort(TI_C_D_D_FieldUshort& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10226b80
{
	CopyThis(&other);
}
// Leaves the edited unsigned 16-bit variable as it is.
TI_C_D_D_FieldUshort::~TI_C_D_D_FieldUshort() // FUNCTION: SHH 0x10226c00
{

}
// Writes the unsigned 16-bit value as a decimal number.
void TI_C_D_D_FieldUshort::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10226c20
{
	fieldValue.Set("%i", m_field);
}
// Reads a decimal number into the unsigned 16-bit variable. A minus sign is dropped.
void TI_C_D_D_FieldUshort::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10226c50
{
	int value = fieldValue.ToInt();
	if (value < 0)
		value *= -1;
	m_field = value;




}
TI_C_D_D_FieldUshort& TI_C_D_D_FieldUshort::operator=(TI_C_D_D_FieldUshort& other) // FUNCTION: SHH 0x10226c90
{
	CopyThis(&other);
	return *this;
}
void TI_C_D_D_FieldUshort::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10226cc0
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldUshort* otr = rtti_cast<TI_C_D_D_FieldUshort>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Takes one step off the unsigned 16-bit value, wrapping around below 0.
void TI_C_D_D_FieldUshort::ValueTickDown() // FUNCTION: SHH 0x10226d40
{
	m_field -= m_valueTick;
}
// Adds one step to the unsigned 16-bit value, wrapping around past 65535.
void TI_C_D_D_FieldUshort::ValueTickUp() // FUNCTION: SHH 0x10226d70
{
	m_field += m_valueTick;
}




// Edits a signed 16-bit variable in place, in steps of valueTick.
TI_C_D_D_FieldSshort::TI_C_D_D_FieldSshort(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, short& field, short valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x10226da0
{

}

// Edits the same signed 16-bit variable as other, with the same step.
TI_C_D_D_FieldSshort::TI_C_D_D_FieldSshort(TI_C_D_D_FieldSshort& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10226de0
{
	CopyThis(&other);
}
void TI_C_D_D_FieldSshort::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10226e60
{
	fieldValue.Set("%i", m_field);
}
// Leaves the edited signed 16-bit variable as it is.
TI_C_D_D_FieldSshort::~TI_C_D_D_FieldSshort() // FUNCTION: SHH 0x10226e90
{

}
// Reads a decimal number into the signed 16-bit variable, without a range check.
void TI_C_D_D_FieldSshort::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10226eb0
{
	m_field = fieldValue.ToInt();
}
// Copies the value of other's 16-bit variable into the one that this field edits.
TI_C_D_D_FieldSshort& TI_C_D_D_FieldSshort::operator=(TI_C_D_D_FieldSshort& other) // FUNCTION: SHH 0x10226ed0
{
	CopyThis(&other);
	return *this;
}
// Copies the name, the step and the current signed 16-bit value, but not which variable is edited.
void TI_C_D_D_FieldSshort::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10226f00
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldSshort* otr = rtti_cast<TI_C_D_D_FieldSshort>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Adds one step to the signed 16-bit value.
void TI_C_D_D_FieldSshort::ValueTickUp() // FUNCTION: SHH 0x10226f80
{
	m_field += m_valueTick;
}
// Takes one step off the signed 16-bit value.
void TI_C_D_D_FieldSshort::ValueTickDown() // FUNCTION: SHH 0x10226fb0
{
	m_field -= m_valueTick;
}




// Edits an unsigned long (32-bit) variable in place, in steps of valueTick.
TI_C_D_D_FieldUlong::TI_C_D_D_FieldUlong(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned int& field, unsigned int valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x10226fe0
{

}

// Edits the same unsigned long as other, with the same step.
TI_C_D_D_FieldUlong::TI_C_D_D_FieldUlong(TI_C_D_D_FieldUlong& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10227020
{
	CopyThis(&other);
}
// Leaves the edited unsigned long as it is.
TI_C_D_D_FieldUlong::~TI_C_D_D_FieldUlong() // FUNCTION: SHH 0x102270a0
{

}
// Writes the unsigned long as a decimal number.
void TI_C_D_D_FieldUlong::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x102270c0
{
	fieldValue.Set("%u", m_field);
}
// Reads a decimal number into the unsigned long, by way of a signed int.
void TI_C_D_D_FieldUlong::SetField(const TString& fieldValue) // FUNCTION: SHH 0x102270f0
{
	m_field = fieldValue.ToInt();
}
// Copies the value of other's unsigned long into the one that this field edits.
TI_C_D_D_FieldUlong& TI_C_D_D_FieldUlong::operator=(TI_C_D_D_FieldUlong& other) // FUNCTION: SHH 0x10227110
{
	CopyThis(&other);
	return *this;
}
// Copies the name, the step and the current unsigned long, but not which variable is edited.
void TI_C_D_D_FieldUlong::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10227140
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldUlong* otr = rtti_cast<TI_C_D_D_FieldUlong>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Takes one step off the unsigned long, wrapping around below 0.
void TI_C_D_D_FieldUlong::ValueTickDown() // FUNCTION: SHH 0x102271c0
{
	m_field -= m_valueTick;
}
// Adds one step to the unsigned long.
void TI_C_D_D_FieldUlong::ValueTickUp() // FUNCTION: SHH 0x102271f0
{
	m_field += m_valueTick;
}




// Edits a signed long (32-bit) variable in place, in steps of valueTick.
TI_C_D_D_FieldSlong::TI_C_D_D_FieldSlong(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, int& field, int valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x10227220
{

}

// Edits the same signed long as other, with the same step.
TI_C_D_D_FieldSlong::TI_C_D_D_FieldSlong(TI_C_D_D_FieldSlong& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10227260
{
	CopyThis(&other);
}
// Leaves the edited signed long as it is.
TI_C_D_D_FieldSlong::~TI_C_D_D_FieldSlong() // FUNCTION: SHH 0x102272e0
{

}
// Writes the signed long as a decimal number.
void TI_C_D_D_FieldSlong::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10227300
{
	fieldValue.Set("%i", m_field);
}
// Reads a decimal number into the signed long.
void TI_C_D_D_FieldSlong::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10227330
{
	m_field = fieldValue.ToInt();
}
// Copies the value of other's signed long into the one that this field edits.
TI_C_D_D_FieldSlong& TI_C_D_D_FieldSlong::operator=(TI_C_D_D_FieldSlong& other) // FUNCTION: SHH 0x10227350
{
	CopyThis(&other);
	return *this;
}
// Copies the name, the step and the current signed long, but not which variable is edited.
void TI_C_D_D_FieldSlong::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10227380
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldSlong* otr = rtti_cast<TI_C_D_D_FieldSlong>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Adds one step to the signed long.
void TI_C_D_D_FieldSlong::ValueTickUp() // FUNCTION: SHH 0x10227400
{
	m_field += m_valueTick;
}
// Takes one step off the signed long.
void TI_C_D_D_FieldSlong::ValueTickDown() // FUNCTION: SHH 0x10227430
{
	m_field -= m_valueTick;
}




// Edits an unsigned int in place, in steps of valueTick. Works just like the unsigned long field.
TI_C_D_D_FieldUint::TI_C_D_D_FieldUint(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned int& field, unsigned int valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x10227460
{

}

// Edits the same unsigned int as other, with the same step.
TI_C_D_D_FieldUint::TI_C_D_D_FieldUint(TI_C_D_D_FieldUint& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x102274a0
{
	CopyThis(&other);
}
// Leaves the edited unsigned int as it is.
TI_C_D_D_FieldUint::~TI_C_D_D_FieldUint() // FUNCTION: SHH 0x10227520
{

}
// Writes the unsigned int as a decimal number.
void TI_C_D_D_FieldUint::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10227540
{
	fieldValue.Set("%u", m_field);
}
// Reads a decimal number into the unsigned int, by way of a signed int.
void TI_C_D_D_FieldUint::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10227570
{
	m_field = fieldValue.ToInt();
}
// Copies the value of other's unsigned int into the one that this field edits.
TI_C_D_D_FieldUint& TI_C_D_D_FieldUint::operator=(TI_C_D_D_FieldUint& other) // FUNCTION: SHH 0x10227590
{
	CopyThis(&other);
	return *this;
}
// Copies the name, the step and the current unsigned int, but not which variable is edited.
void TI_C_D_D_FieldUint::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x102275c0
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldUint* otr = rtti_cast<TI_C_D_D_FieldUint>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Adds one step to the unsigned int.
void TI_C_D_D_FieldUint::ValueTickUp() // FUNCTION: SHH 0x10227640
{
	m_field += m_valueTick;
}
// Takes one step off the unsigned int, wrapping around below 0.
void TI_C_D_D_FieldUint::ValueTickDown() // FUNCTION: SHH 0x10227670
{
	m_field -= m_valueTick;
}




// Edits a signed int in place, in steps of valueTick. Works just like the signed long field.
TI_C_D_D_FieldSint::TI_C_D_D_FieldSint(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, int& field, int valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x102276a0
{

}

// Edits the same signed int as other, with the same step.
TI_C_D_D_FieldSint::TI_C_D_D_FieldSint(TI_C_D_D_FieldSint& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x102276e0
{
	CopyThis(&other);
}
void TI_C_D_D_FieldSint::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10227760
{
	fieldValue.Set("%i", m_field);
}
// Reads a decimal number into the signed int.
void TI_C_D_D_FieldSint::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10227790
{
	m_field = fieldValue.ToInt();
}
// Copies the value of other's signed int into the one that this field edits.
TI_C_D_D_FieldSint& TI_C_D_D_FieldSint::operator=(TI_C_D_D_FieldSint& other) // FUNCTION: SHH 0x102277b0
{
	CopyThis(&other);
	return *this;
}
// Copies the name, the step and the current signed int, but not which variable is edited.
void TI_C_D_D_FieldSint::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x102277e0
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldSint* otr = rtti_cast<TI_C_D_D_FieldSint>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Adds one step to the signed int.
void TI_C_D_D_FieldSint::ValueTickUp() // FUNCTION: SHH 0x10227860
{
	m_field += m_valueTick;
}
// Takes one step off the signed int.
void TI_C_D_D_FieldSint::ValueTickDown() // FUNCTION: SHH 0x10227890
{
	m_field -= m_valueTick;
}




// Edits an int in place, in steps of valueTick. Works just like the FieldSint class.
TI_C_D_D_FieldInt::TI_C_D_D_FieldInt(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, int& field, int valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x102278c0
{

}

// Edits the same int as other, with the same step.
TI_C_D_D_FieldInt::TI_C_D_D_FieldInt(TI_C_D_D_FieldInt& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10227900
{
	CopyThis(&other);
}
// Writes the int as a decimal number.
void TI_C_D_D_FieldInt::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10227980
{
	fieldValue.Set("%i", m_field);
}
// Reads a decimal number into the int.
void TI_C_D_D_FieldInt::SetField(const TString& fieldValue) // FUNCTION: SHH 0x102279b0
{
	m_field = fieldValue.ToInt();
}
// Copies the value of other's int into the one that this field edits.
TI_C_D_D_FieldInt& TI_C_D_D_FieldInt::operator=(TI_C_D_D_FieldInt& other) // FUNCTION: SHH 0x102279d0
{
	CopyThis(&other);
	return *this;
}
// Copies the name, the step and the current int, but not which variable is edited.
void TI_C_D_D_FieldInt::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10227a00
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldInt* otr = rtti_cast<TI_C_D_D_FieldInt>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Adds one step to the int.
void TI_C_D_D_FieldInt::ValueTickUp() // FUNCTION: SHH 0x10227a80
{
	m_field += m_valueTick;
}
// Takes one step off the int.
void TI_C_D_D_FieldInt::ValueTickDown() // FUNCTION: SHH 0x10227ab0
{
	m_field -= m_valueTick;
}




// Shows a set of flags. The flags can't be changed through this field.
TI_C_D_D_FieldTFlags::TI_C_D_D_FieldTFlags(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned int& field) : TI_C_D_D_Field(pMaster, fieldName), m_field(field) // FUNCTION: SHH 0x10227ae0
{

}

// Shows the same flags as other.
TI_C_D_D_FieldTFlags::TI_C_D_D_FieldTFlags(TI_C_D_D_FieldTFlags& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10227b20
{
	CopyThis(&other);
}
void TI_C_D_D_FieldTFlags::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10227ba0
{
	fieldValue.Set("%X", m_field);
}
// Does nothing: flags can't be typed in here.
void TI_C_D_D_FieldTFlags::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10227bd0
{

}
// Copies the value of other's flags into the flags that this field shows.
TI_C_D_D_FieldTFlags& TI_C_D_D_FieldTFlags::operator=(TI_C_D_D_FieldTFlags& other) // FUNCTION: SHH 0x10227be0
{
	CopyThis(&other);
	return *this;
}
// Copies the name and the current flags; the field stays tied to its own variable.
void TI_C_D_D_FieldTFlags::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10227c10
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldTFlags* otr = rtti_cast<TI_C_D_D_FieldTFlags>(other);
	ASSERT(otr);
	m_field = otr->m_field;
}




// Shows a pointer. The pointer can't be changed through this field.
TI_C_D_D_FieldPlong::TI_C_D_D_FieldPlong(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned char*& field) : TI_C_D_D_Field(pMaster, fieldName), m_field(field) // FUNCTION: SHH 0x10227c80
{

}

// Shows the same pointer as other.
TI_C_D_D_FieldPlong::TI_C_D_D_FieldPlong(TI_C_D_D_FieldPlong& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10227cc0
{
	CopyThis(&other);
}
// Writes the address as a signed decimal number.
void TI_C_D_D_FieldPlong::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10227d40
{
	fieldValue.Set("%i", m_field);
}
// Does nothing: a pointer can't be typed in.
void TI_C_D_D_FieldPlong::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10227d70
{

}
// Copies the value of other's pointer into the pointer that this field shows.
TI_C_D_D_FieldPlong& TI_C_D_D_FieldPlong::operator=(TI_C_D_D_FieldPlong& other) // FUNCTION: SHH 0x10227d80
{
	CopyThis(&other);
	return *this;
}
// Copies the name and the current pointer; the field stays tied to its own variable.
void TI_C_D_D_FieldPlong::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10227db0
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldPlong* otr = rtti_cast<TI_C_D_D_FieldPlong>(other);
	ASSERT(otr);
	m_field = otr->m_field;
}




// Edits a float in place, in steps of valueTick.
TI_C_D_D_FieldFloat::TI_C_D_D_FieldFloat(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, float& field, float valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x10227e20
{

}

// Edits the same float as other, with the same step.
TI_C_D_D_FieldFloat::TI_C_D_D_FieldFloat(TI_C_D_D_FieldFloat& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10227e60
{
	CopyThis(&other);
}
// Writes the float without needless zeros at the end, such as "1.5" or "2.0".
void TI_C_D_D_FieldFloat::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10227ee0
{
	fieldValue.Set("%f", m_field);
	RemoveTrailingZeros(fieldValue);
}
// Reads a number into the float and sets sm_fieldUpdated to show that a value was entered.
void TI_C_D_D_FieldFloat::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10227f20
{
	m_field = fieldValue.ToFloat();
	sm_fieldUpdated = true;

}
TI_C_D_D_FieldFloat& TI_C_D_D_FieldFloat::operator=(TI_C_D_D_FieldFloat& other) // FUNCTION: SHH 0x10227f50
{
	CopyThis(&other);
	return *this;
}
// Copies the name, the step and the current float, but not which variable is edited.
void TI_C_D_D_FieldFloat::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10227f80
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldFloat* otr = rtti_cast<TI_C_D_D_FieldFloat>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Adds one step to the float. Unlike SetField(), this doesn't set sm_fieldUpdated.
void TI_C_D_D_FieldFloat::ValueTickUp() // FUNCTION: SHH 0x10228000
{
	m_field += m_valueTick;
}
// Takes one step off the float, also without setting sm_fieldUpdated.
void TI_C_D_D_FieldFloat::ValueTickDown() // FUNCTION: SHH 0x10228030
{
	m_field -= m_valueTick;
}




// Edits a double in place, but only in steps of valueTick; typed values are ignored.
TI_C_D_D_FieldDouble::TI_C_D_D_FieldDouble(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, double& field, double valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x10228060
{

}

// Edits the same double as other, with the same step.
TI_C_D_D_FieldDouble::TI_C_D_D_FieldDouble(TI_C_D_D_FieldDouble& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x102280a0
{
	CopyThis(&other);
}
void TI_C_D_D_FieldDouble::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10228120
{
	fieldValue.Set("%G", m_field);
	RemoveTrailingZeros(fieldValue);
}
// Does nothing, so a value typed into a double field is lost.
void TI_C_D_D_FieldDouble::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10228160
{

}
// Copies the value of other's double into the one that this field edits.
TI_C_D_D_FieldDouble& TI_C_D_D_FieldDouble::operator=(TI_C_D_D_FieldDouble& other) // FUNCTION: SHH 0x10228170
{
	CopyThis(&other);
	return *this;
}
// Copies the name, the step and the current double, but not which variable is edited.
void TI_C_D_D_FieldDouble::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x102281a0
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldDouble* otr = rtti_cast<TI_C_D_D_FieldDouble>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Adds one step to the double.
void TI_C_D_D_FieldDouble::ValueTickUp() // FUNCTION: SHH 0x10228220
{
	m_field += m_valueTick;
}
// Takes one step off the double.
void TI_C_D_D_FieldDouble::ValueTickDown() // FUNCTION: SHH 0x10228250
{
	m_field -= m_valueTick;
}




// Edits a float that is kept between 0 and 1, in steps of valueTick.
TI_C_D_D_FieldUnit::TI_C_D_D_FieldUnit(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, float& field, float valueTick) : TI_C_D_D_Field(pMaster, fieldName), m_field(field), m_valueTick(valueTick) // FUNCTION: SHH 0x10228280
{

}

// Edits the same 0 to 1 float as other, with the same step.
TI_C_D_D_FieldUnit::TI_C_D_D_FieldUnit(TI_C_D_D_FieldUnit& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x102282c0
{
	CopyThis(&other);
}
void TI_C_D_D_FieldUnit::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10228340
{
	fieldValue.Set("%f", m_field);
	RemoveTrailingZeros(fieldValue);
}
// Reads a number into the float and limits it to 0 to 1.
void TI_C_D_D_FieldUnit::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10228380
{
	m_field = fieldValue.ToFloat();
	m_field = MClamp(m_field, 0.0f, 1.0f);
}
// Copies the value of other's 0 to 1 float into the one that this field edits.
TI_C_D_D_FieldUnit& TI_C_D_D_FieldUnit::operator=(TI_C_D_D_FieldUnit& other) // FUNCTION: SHH 0x10228420
{
	CopyThis(&other);
	return *this;
}
// Copies the name, the step and the current value, without limiting it to 0 to 1.
void TI_C_D_D_FieldUnit::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10228450
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldUnit* otr = rtti_cast<TI_C_D_D_FieldUnit>(other);
	ASSERT(otr);
	m_field = otr->m_field;
	m_valueTick = otr->m_valueTick;
}
// Adds one step, up to 1 at most.
void TI_C_D_D_FieldUnit::ValueTickUp() // FUNCTION: SHH 0x102284d0
{
	m_field += m_valueTick;
	m_field = MClamp(m_field, 0.0f, 1.0f);
}
// Takes one step off, down to 0 at least.
void TI_C_D_D_FieldUnit::ValueTickDown() // FUNCTION: SHH 0x10228580
{
	m_field -= m_valueTick;
	m_field = MClamp(m_field, 0.0f, 1.0f);
}




// Edits a bool in place, as the text TRUE or FALSE.
TI_C_D_D_FieldBool::TI_C_D_D_FieldBool(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, bool& field) : TI_C_D_D_Field(pMaster, fieldName), m_field(field) // FUNCTION: SHH 0x10228630
{

}

// Edits the same bool as other.
TI_C_D_D_FieldBool::TI_C_D_D_FieldBool(TI_C_D_D_FieldBool& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10228670
{
	CopyThis(&other);
}
// Writes TRUE or FALSE.
void TI_C_D_D_FieldBool::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x102286f0
{
	if (m_field)
		fieldValue.Set("TRUE");
	else
		fieldValue.Set("FALSE");


}


// Sets the bool to true if the text starts with t or T, and to false for anything else, empty text included.
void TI_C_D_D_FieldBool::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10228730
{
	if (fieldValue.Length() > 0 && (fieldValue[0] == 't' || fieldValue[0] == 'T'))
		m_field = true;
	else
		m_field = false;






}
TI_C_D_D_FieldBool& TI_C_D_D_FieldBool::operator=(TI_C_D_D_FieldBool& other) // FUNCTION: SHH 0x10228790
{
	CopyThis(&other);
	return *this;
}
void TI_C_D_D_FieldBool::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x102287c0
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldBool* otr = rtti_cast<TI_C_D_D_FieldBool>(other);
	ASSERT(otr);
	m_field = otr->m_field;
}




// Edits a string in place.
TI_C_D_D_FieldTString::TI_C_D_D_FieldTString(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, TString& field) : TI_C_D_D_Field(pMaster, fieldName), m_field(field) // FUNCTION: SHH 0x10228830
{

}

// Edits the same string as other.
TI_C_D_D_FieldTString::TI_C_D_D_FieldTString(TI_C_D_D_FieldTString& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10228870
{
	CopyThis(&other);
}
void TI_C_D_D_FieldTString::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x102288f0
{
	if (!m_field.IsEmpty())
		fieldValue = m_field;
	else
		fieldValue.Empty();




}
// Replaces the string by the typed text.
void TI_C_D_D_FieldTString::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10228960
{
	m_field = fieldValue;
}
// Copies other's string into the string that this field edits.
TI_C_D_D_FieldTString& TI_C_D_D_FieldTString::operator=(TI_C_D_D_FieldTString& other) // FUNCTION: SHH 0x10228980
{
	CopyThis(&other);
	return *this;
}
// Copies the name and the current text; the field stays tied to its own string.
void TI_C_D_D_FieldTString::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x102289b0
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldTString* otr = rtti_cast<TI_C_D_D_FieldTString>(other);
	ASSERT(otr);
	m_field = otr->m_field;
}




// Edits an ID string in place.
TI_C_D_D_FieldTIDString::TI_C_D_D_FieldTIDString(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, TIDString& field) : TI_C_D_D_Field(pMaster, fieldName), m_field(field) // FUNCTION: SHH 0x10228a20
{

}

// Edits the same ID string as other.
TI_C_D_D_FieldTIDString::TI_C_D_D_FieldTIDString(TI_C_D_D_FieldTIDString& other) : TI_C_D_D_Field(other.m_pMaster, other.m_fieldName), m_field(other.m_field) // FUNCTION: SHH 0x10228a60
{
	CopyThis(&other);
}
void TI_C_D_D_FieldTIDString::GetFieldToString(TString& fieldValue) const // FUNCTION: SHH 0x10228ae0
{
	if (!m_field.IsEmpty())
		fieldValue = m_field.ToString();
	else
		fieldValue.Empty();




}
// Turns the typed text into an ID string and stores it.
void TI_C_D_D_FieldTIDString::SetField(const TString& fieldValue) // FUNCTION: SHH 0x10228b90
{
	m_field = TIDString(fieldValue);
}
// Copies other's ID string into the one that this field edits.
TI_C_D_D_FieldTIDString& TI_C_D_D_FieldTIDString::operator=(TI_C_D_D_FieldTIDString& other) // FUNCTION: SHH 0x10228c00
{
	CopyThis(&other);
	return *this;
}
// Copies the name and the current ID; the field stays tied to its own variable.
void TI_C_D_D_FieldTIDString::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10228c30
{
	TI_C_D_D_Field::CopyThis(other);
	TI_C_D_D_FieldTIDString* otr = rtti_cast<TI_C_D_D_FieldTIDString>(other);
	ASSERT(otr);
	m_field = otr->m_field;
}


// Starts without fields. Backspace is the only key set up; SetStandard() adds the rest.
TI_C_D_D_ElementEdit::TI_C_D_D_ElementEdit(TInteractiveConsoleDebugDisplay* pMaster)
	: TI_C_D_D_Element(pMaster), m_bEditing(false), m_startEditCommands(pMaster), m_endEditCommands(pMaster),
	  m_cancelEditCommands(pMaster), m_upCommands(pMaster), m_downCommands(pMaster),
	  m_inputScrollRightCommands(pMaster), m_inputScrollLeftCommands(pMaster), m_selectInputCommands(pMaster),
	  m_keyboard(pMaster), m_spacing(0), m_focus(0), m_editColor(255, 255, 255, 255), m_editPrefix(""),
	  m_cursor(""), m_cursorPosition(0), m_beginningOfUserSelection(0), m_bUserSelectedText(false),
	  m_backspace(pMaster), m_bDrawParent(true) // FUNCTION: SHH 0x10228ca0
{
	m_bCanHaveFocus = true;
	m_dUserFields.Clear();
	m_backspace.AddCommand(DIK_BACK);
}





// Copies the looks, keys and edit state of other, but not its fields.
TI_C_D_D_ElementEdit::TI_C_D_D_ElementEdit(TI_C_D_D_ElementEdit& other) : TI_C_D_D_Element(other.m_pMaster), m_startEditCommands(other.m_pMaster), m_endEditCommands(other.m_pMaster), m_cancelEditCommands(other.m_pMaster), m_upCommands(other.m_pMaster), m_downCommands(other.m_pMaster), m_inputScrollRightCommands(other.m_pMaster), m_inputScrollLeftCommands(other.m_pMaster), m_selectInputCommands(other.m_pMaster), m_keyboard(other.m_pMaster), m_backspace(other.m_pMaster) // FUNCTION: SHH 0x10228ef0
{	CopyThis(&other);
	m_backspace.AddCommand(DIK_BACK);
}
// Deletes the fields.
TI_C_D_D_ElementEdit::~TI_C_D_D_ElementEdit() // FUNCTION: SHH 0x102290d0
{
	DeleteAllFields();
}

// Starts, edits and ends the text input for the focused field, or moves the focus between the fields.
void TI_C_D_D_ElementEdit::TickDoInput() // FUNCTION: SHH 0x10229220
{	ASSERTMSG(!m_bEditing || (m_bFocus && m_bEditing), TErrorString("TI_C_D_D_ElementEdit was editing and now doesn't have focus this should not happen"));
	ASSERT(!(m_bEditing && GoToNextElement()));

	if (m_bEditing)
	{
		SetIgnoreInput(false);

		if (m_endEditCommands.On(true))
		{
			m_dUserFields[m_focus]->SetField(m_editText);
			m_dUserFields[m_focus]->GetFieldToString(m_editText);
			m_bEditing = false;
		}
		else if (m_cancelEditCommands.On(true))
		{
			m_bEditing = false;
			m_dUserFields[m_focus]->GetFieldToString(m_editText);
		}
		else if (m_inputScrollLeftCommands.On(false))
		{
			if (m_cursorPosition > 0)
			{
				--m_cursorPosition;
			}
		}
		else if (m_inputScrollRightCommands.On(false))
		{
			if (m_cursorPosition < m_editText.Length())
			{
				++m_cursorPosition;
			}
		}
		else if (m_selectInputCommands.On(true))
		{
			m_bUserSelectedText = !m_bUserSelectedText;
			if (m_bUserSelectedText)
			{
				m_beginningOfUserSelection = m_cursorPosition;
			}
		}
		else if (m_backspace.On(false) && m_bUserSelectedText)
		{
			SetInputHasBeenUsed(true);
			m_bUserSelectedText = false;
			if (m_beginningOfUserSelection < m_cursorPosition)
			{
				m_editText.Remove(m_beginningOfUserSelection, m_cursorPosition - m_beginningOfUserSelection + 1);
				m_cursorPosition = m_beginningOfUserSelection;
			}
			else
			{
				m_editText.Remove(m_cursorPosition, m_beginningOfUserSelection - m_cursorPosition + 1);
			}
		}
		else
		{
			int oldEditTextLength = m_editText.Length();
			int inputPos;
			if (m_bUserSelectedText && m_beginningOfUserSelection < m_cursorPosition)
			{
				inputPos = m_beginningOfUserSelection;
			}
			else
			{
				inputPos = m_cursorPosition;
			}
			if (m_keyboard.GetInput(m_editText, inputPos, true))
			{
				if (m_beginningOfUserSelection < m_cursorPosition)
				{
					if (m_bUserSelectedText)
					{
						m_bUserSelectedText = false;
						++m_beginningOfUserSelection;
						if (m_cursorPosition < m_editText.Length() - 1)
						{
							m_editText.Remove(m_beginningOfUserSelection, m_cursorPosition - m_beginningOfUserSelection + 2);
						}
						else
						{
							m_editText.Remove(m_beginningOfUserSelection, m_cursorPosition - m_beginningOfUserSelection + 1);
						}
						m_cursorPosition = m_beginningOfUserSelection;
					}
					else if (oldEditTextLength < m_editText.Length())
					{
						++m_cursorPosition;
					}
					else if (m_cursorPosition > 0)
					{
						--m_cursorPosition;
					}
				}
				else
				{
					if (m_bUserSelectedText)
					{
						m_bUserSelectedText = false;
						m_editText.Remove(m_cursorPosition + 1, m_beginningOfUserSelection - m_cursorPosition + 1);
						++m_cursorPosition;
					}
					else if (oldEditTextLength < m_editText.Length())
					{
						++m_cursorPosition;
					}
					else if (m_cursorPosition > 0)
					{
						--m_cursorPosition;
					}
				}
				m_cursorPosition = MMin(m_cursorPosition, m_editText.Length());
			}
		}
		if (m_bEditing)
		{
			SetIgnoreInput(true);
		}
		else
		{
			SetInputHasBeenUsed(true);
		}
	}
	else if (m_dUserFields.Length() > 0 && m_bFocus)
	{
		if (m_startEditCommands.On(true))
		{
			m_editText.Empty();
			m_dUserFields[m_focus]->GetFieldToString(m_editText);
			m_bEditing = true;
			m_bUserSelectedText = true;
			m_beginningOfUserSelection = 0;
			m_cursorPosition = m_editText.Length();
			SetIgnoreInput(true);
		}
		else if (m_upCommands.On(true) || GoToPreviousElement())
		{
			if (m_focus > 0)
			{
				--m_focus;
				SetGoToPreviousElement(false);
			}
			else
			{
				SetGoToPreviousElement(true);
			}
		}
		else if (m_downCommands.On(true) || GoToNextElement())
		{
			if (m_focus < m_dUserFields.Length() - 1)
			{
				++m_focus;
				SetGoToNextElement(false);
			}
			else
			{
				SetGoToNextElement(true);
			}
		}
	}



















	ASSERT(!m_bEditing || (m_bFocus && m_bEditing));
	ASSERT(!(m_bEditing && GoToNextElement()));
}
// Draws the title and one line per field. While editing, also shows the cursor or the selected text.
void TI_C_D_D_ElementEdit::TickDrawFields() // FUNCTION: SHH 0x10229d70
{
	if (!GetDrawThis())
		return;
	if (m_bDrawParent)
		TI_C_D_D_Element::Tick();
	for (int i = 0; i < m_dUserFields.Length(); ++i)
	{
		TString text;
		text.Empty();
		int indentMinus = 0;
		if (i == m_focus && m_bFocus)
		{
			StartDisplayAll();
			if (m_bEditing)
			{
				if (m_editPrefix.Length() > 0)
				{
					text = m_editPrefix;
					indentMinus = m_editPrefix.Length();
				}
				text.Append(m_dUserFields[i]->GetFieldName());
				AddIndent(text, m_spacing);
				if (m_bUserSelectedText)
				{
					if (m_beginningOfUserSelection > m_cursorPosition)
					{
						for (int j = 0; j < m_cursorPosition && j < m_editText.Length(); ++j)
						{
							text.Append(m_editText[j]);
						}
						DrawLine(text, m_indent - indentMinus, m_editColor, false);
						text.Empty();
						for (int j = m_cursorPosition; j <= m_beginningOfUserSelection && j < m_editText.Length(); ++j)
						{
							text.Append(m_editText[j]);
						}
						DrawLine(text, 0, m_color, true);
						text.Empty();
						for (int j = m_beginningOfUserSelection + 1; j < m_editText.Length(); ++j)
						{
							text.Append(m_editText[j]);
						}
						DrawLine(text, 0, m_editColor, true);
					}
					else
					{
						for (int j = 0; j < m_beginningOfUserSelection && j < m_editText.Length(); ++j)
						{
							text.Append(m_editText[j]);
						}
						DrawLine(text, m_indent - indentMinus, m_editColor, false);
						text.Empty();
						for (int j = m_beginningOfUserSelection; j <= m_cursorPosition && j < m_editText.Length(); ++j)
						{
							text.Append(m_editText[j]);
						}
						DrawLine(text, 0, m_color, true);
						text.Empty();
						for (int j = m_cursorPosition + 1; j < m_editText.Length(); ++j)
						{
							text.Append(m_editText[j]);
						}
						DrawLine(text, 0, m_editColor, true);
					}
				}
				else
				{
					if (m_cursorPosition >= m_editText.Length())
					{
						text.Append(m_editText);
						text.Append(m_cursor);
					}
					else
					{
						int offset = text.Length() + m_cursorPosition;
						text.Append(m_editText);
						text.Insert(offset, m_cursor);
					}
					DrawLine(text, m_indent - indentMinus, m_editColor, false);
				}
			}
			else
			{
				if (m_focusPrefix.Length() > 0)
				{
					text = m_focusPrefix;
					indentMinus = m_focusPrefix.Length();
				}
				text.Append(m_dUserFields[i]->GetFieldName());
				AddIndent(text, m_spacing);
				m_dUserFields[i]->GetFieldToString(m_editText);
				text.Append(m_editText);
				DrawLine(text, m_indent - indentMinus, m_color, false);
			}
		}
		else
		{
			text = m_dUserFields[i]->GetFieldName();
			AddIndent(text, m_spacing);
			TString fieldValue;
			m_dUserFields[i]->GetFieldToString(fieldValue);
			text.Append(fieldValue);
			DrawLine(text, m_indent, m_color, false);
		}
	}
}


















// Handles input and then draws the fields. A hidden element does neither.
void TI_C_D_D_ElementEdit::Tick() // FUNCTION: SHH 0x1022a700
{
	if (!m_bDrawThis)
		return;
	TickDoInput();
	TickDrawFields();

}
// Deletes the last field with this name. An unknown name changes nothing.
void TI_C_D_D_ElementEdit::DeleteField(const TString& fieldName) // FUNCTION: SHH 0x1022a740
{
	for (int i = m_dUserFields.Length() - 1; i >= 0; --i)
	{
		if (fieldName == m_dUserFields[i]->GetFieldName())
		{
			delete m_dUserFields.At(i);
			m_dUserFields.Remove(i);
			break;
		}
	}
}
// Deletes this field. A field that belongs to another element is left alone.
void TI_C_D_D_ElementEdit::DeleteField(TI_C_D_D_Field* field) // FUNCTION: SHH 0x1022a830
{
	for (int i = m_dUserFields.Length() - 1; i >= 0; --i)
	{
		if (field == m_dUserFields[i])
		{
			delete m_dUserFields.At(i);
			m_dUserFields.Remove(i);
			break;
		}
	}
}
// Deletes the fields, which belong to this element.
void TI_C_D_D_ElementEdit::DeleteAllFields() // FUNCTION: SHH 0x1022a8d0
{
	for (int i = m_dUserFields.Length() - 1; i >= 0; --i)
	{
		delete m_dUserFields.At(i);
	}
	m_dUserFields.Clear();
}

// Gives the element the standard keys and looks. bUseController only adds the keyboard keys ' and ` to them.
void TI_C_D_D_ElementEdit::SetStandard(TI_C_D_D_ElementEdit* group, bool bUseController) // FUNCTION: SHH 0x1022a950
{
	if (bUseController)
		SetStandardControllerInput(group);
	SetStandardKeyboardInput(group);
	SetStandardPrefixAndColor(group);

}
// Sets the standard looks: white text, red while editing, "->" for the focus and "_" as the cursor.
void TI_C_D_D_ElementEdit::SetStandardPrefixAndColor(TI_C_D_D_ElementEdit* group) // FUNCTION: SHH 0x1022a990
{
	group->SetColor(TColor(255, 255, 255, 255));
	group->SetEditColor(TColor(255, 255, 0, 0));
	group->SetEditPrefix(TString("~"));
	group->SetFocusPrefix(TString("->"));
	group->SetSpacing(5);
	group->SetIndent(5);
	group->SetCursor(TString("_"));
}

// Means to add controller commands, but really adds two keyboard keys: ' for up and ` for down.
void TI_C_D_D_ElementEdit::SetStandardControllerInput(TI_C_D_D_ElementEdit* group) // FUNCTION: SHH 0x1022aad0
{
	group->AddUpCommand(STANDARD_CONTROLLER_UP);
	group->AddDownCommand(STANDARD_CONTROLLER_DOWN);
}
// Sets Enter to start and end editing, Escape to cancel, the arrows to move and shift to select.
void TI_C_D_D_ElementEdit::SetStandardKeyboardInput(TI_C_D_D_ElementEdit* group) // FUNCTION: SHH 0x1022aaf0
{
	group->AddCancelCommand(DIK_ESCAPE);
	group->AddEndCommand(DIK_RETURN);
	group->AddDownCommand(DIK_DOWN);
	group->AddUpCommand(DIK_UP);
	group->AddStartCommand(DIK_RETURN);
	group->AddStartCommand(DIK_NUMPADENTER);
	group->AddScrollLeftCommand(DIK_LEFT);
	group->AddScrollRightCommand(DIK_RIGHT);
	group->AddSelectInputCommand(DIK_RSHIFT);
	group->AddSelectInputCommand(DIK_LSHIFT);
}
// Widens the indent when the focus prefix or the edit prefix would not fit in it.
void TI_C_D_D_ElementEdit::UpdateIndent() // FUNCTION: SHH 0x1022ab70
{
	m_indent = MMax(m_focusPrefix.Length(), m_indent);
	m_indent = MMax(m_editPrefix.Length(), m_indent);
}
// Turns the keys for moving and editing on or off. The keys for selecting and deleting stay as they are.
void TI_C_D_D_ElementEdit::EnableEdit(bool enable) // FUNCTION: SHH 0x1022abf0
{
	m_upCommands.SetEnabled(enable);
	m_downCommands.SetEnabled(enable);
	m_startEditCommands.SetEnabled(enable);
	m_endEditCommands.SetEnabled(enable);
	m_cancelEditCommands.SetEnabled(enable);
	m_inputScrollRightCommands.SetEnabled(enable);
	m_inputScrollLeftCommands.SetEnabled(enable);
}
// Moves the element, its main keys and its fields to another display. Must not happen while editing.
void TI_C_D_D_ElementEdit::SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster) // FUNCTION: SHH 0x1022ac60
{
	ASSERT(!m_bEditing);
	m_pMaster = pMaster;
	m_upCommands.SetMasterDisplay(pMaster);
	m_downCommands.SetMasterDisplay(pMaster);
	m_startEditCommands.SetMasterDisplay(pMaster);
	m_endEditCommands.SetMasterDisplay(pMaster);
	m_cancelEditCommands.SetMasterDisplay(pMaster);
	for (int i = m_dUserFields.Length() - 1; i >= 0; --i)
		m_dUserFields[i]->SetMasterDisplay(pMaster);
}

// Returns the number of fields, plus one if the element has a title.
int TI_C_D_D_ElementEdit::GetNumberOfLines() const // FUNCTION: SHH 0x1022ad80
{
	return m_dUserFields.Length() + TI_C_D_D_Element::GetNumberOfLines();
}
// Copies the looks and keys of other. The fields of this element are deleted.
TI_C_D_D_ElementEdit& TI_C_D_D_ElementEdit::operator=(TI_C_D_D_ElementEdit& other) // FUNCTION: SHH 0x1022adb0
{
	CopyThis(&other);
	return *this;
}

// Copies the looks, keys and edit state of other. Deletes the fields of this element and does not copy those of
// other, so the element has none afterwards.
void TI_C_D_D_ElementEdit::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x1022ade0
{	TI_C_D_D_Element::CopyThis(other);
	DeleteAllFields();
	TI_C_D_D_ElementEdit* otr = rtti_cast<TI_C_D_D_ElementEdit>(other);
	ASSERT(otr);
	m_bEditing = otr->m_bEditing;
	m_startEditCommands = otr->m_startEditCommands;
	m_endEditCommands = otr->m_endEditCommands;
	m_cancelEditCommands = otr->m_cancelEditCommands;
	m_upCommands = otr->m_upCommands;
	m_downCommands = otr->m_downCommands;
	m_keyboard = otr->m_keyboard;
	m_spacing = otr->m_spacing;
	m_focus = otr->m_focus;
	m_editText = otr->m_editText;
	m_editColor = otr->m_editColor;
	m_editPrefix = otr->m_editPrefix;
	m_inputScrollRightCommands = otr->m_inputScrollRightCommands;
	m_inputScrollLeftCommands = otr->m_inputScrollLeftCommands;
	m_selectInputCommands = otr->m_selectInputCommands;
	m_beginningOfUserSelection = otr->m_beginningOfUserSelection;
	m_cursorPosition = otr->m_cursorPosition;
	m_bUserSelectedText = otr->m_bUserSelectedText;
	m_cursor = otr->m_cursor; m_bDrawParent = otr->m_bDrawParent;
}


// Starts empty, with title as its first line. It can't be collapsed until SetCollapsable() allows it.
TI_C_D_D_ElementGroup::TI_C_D_D_ElementGroup(TInteractiveConsoleDebugDisplay* pMaster, const TString& title)
	: TI_C_D_D_Element(pMaster), m_focus(0),
	  m_upCommands(pMaster), m_downCommands(pMaster), m_collapseCommands(pMaster), m_expandCommands(pMaster),
	  m_elementIndent(0), m_collapsedPrefix(""), m_expandedPrefix(""), m_bCollapsable(false),
	  m_bCollapsed(true), m_bDrawParent(true), m_pFilterByStringFunction(0), m_pFilterByFunction(0), m_keyboard(m_pMaster) // FUNCTION: SHH 0x1022aff0
{
	m_dpElements.Clear();
	m_bCanHaveFocus = true;
	m_text = title;
}
// Copies other, and shares its elements instead of copying them.
TI_C_D_D_ElementGroup::TI_C_D_D_ElementGroup(TI_C_D_D_ElementGroup& other)
	: TI_C_D_D_Element(other.m_pMaster), m_upCommands(other.m_pMaster), m_downCommands(other.m_pMaster),
	  m_collapseCommands(other.m_pMaster), m_expandCommands(other.m_pMaster), m_keyboard(other.m_pMaster) // FUNCTION: SHH 0x1022b180
{
	CopyThis(&other);
}
// Deletes the elements.
TI_C_D_D_ElementGroup::~TI_C_D_D_ElementGroup() // FUNCTION: SHH 0x1022b2a0
{
	DeleteAllElements();
}
// Sets up the elements, from last to first. Returns false as soon as one fails.
bool TI_C_D_D_ElementGroup::Init() // FUNCTION: SHH 0x1022b390
{
	for (int i = m_dpElements.Length() - 1; i >= 0; --i)
	{
		if (!m_dpElements[i]->Init())
			return false;
	}
	return true;
}


// Deletes the elements, puts the focus back on the first place and clears the filter text.
void TI_C_D_D_ElementGroup::DeleteAllElements() // FUNCTION: SHH 0x1022b400
{
	for (int i = m_dpElements.Length() - 1; i >= 0; --i)
		delete m_dpElements[i];
	m_dpElements.Clear();
	m_focus = 0;
	m_filterString.Empty();
}
// If the group is collapsed or empty, draws only its title, handles expanding it and returns true.
bool TI_C_D_D_ElementGroup::TickCollapsedOrNoElementsInput() // FUNCTION: SHH 0x1022b490
{
	if (m_dpElements.Length() == 0 || (m_bCollapsed && m_bCollapsable))
	{
		if (m_bFocus)
		{
			TString prefix;
			prefix.Empty();
			if (m_focusPrefix.Length() > 0 && m_bCollapsable)
				prefix.Append(m_focusPrefix);
			if (m_collapsedPrefix.Length() > 0 && m_bCollapsable && m_bCollapsed)
				prefix.Append(m_collapsedPrefix);
			else if (m_expandedPrefix.Length() > 0 && m_bCollapsable && !m_bCollapsed)
				prefix.Append(m_expandedPrefix);

			DrawLine(prefix, m_indent - prefix.Length(), m_color, false);
			DrawSameLine();
			m_bDrawFocusPrefix = false;
			if (m_bDrawParent)
				TI_C_D_D_Element::Tick();
			m_bDrawFocusPrefix = true;
			EndDrawSameLine();

			if (m_expandCommands.On(false) && m_bCollapsed)
			{
				SetInputHasBeenUsed(true);
				m_bCollapsed = false;
			}
			else if (m_collapseCommands.On(false) && !m_bCollapsed)
			{
				SetInputHasBeenUsed(true);
				m_bCollapsed = true;
			}
		}
		else
		{
			TString prefix;
			prefix.Empty();
			if (m_collapsedPrefix.Length() > 0 && m_bCollapsable && m_bCollapsed)
				prefix.Append(m_collapsedPrefix);
			else if (m_expandedPrefix.Length() > 0 && m_bCollapsable && !m_bCollapsed)
				prefix.Append(m_expandedPrefix);

			DrawLine(prefix, m_indent - prefix.Length(), m_color, false);
			DrawSameLine();
			if (m_bDrawParent)
				TI_C_D_D_Element::Tick();
			EndDrawSameLine();
		}
		return true;
	}
	return false;
}
// Draws the title, the filter text and the elements, and passes the group's focus on to one of them.
void TI_C_D_D_ElementGroup::TickDrawElements() // FUNCTION: SHH 0x1022b820
{
	TString prefix;
	prefix.Empty();
	if (m_expandedPrefix.Length() > 0 && m_bCollapsable)
	{
		prefix.Append(m_expandedPrefix);
		DrawLine(prefix, m_indent - prefix.Length(), m_color, false);
		DrawSameLine();
	}
	if (m_bDrawParent)
		TI_C_D_D_Element::Tick();
	EndDrawSameLine();

	if (m_pFilterByStringFunction)
	{
		prefix.Set("Filter String = ");
		prefix.Append(m_filterString);
		DrawLine(prefix, m_indent + m_elementIndent, m_color, false);
	}

	for (int i = 0; i < m_dpElements.Length(); ++i)
	{
		if (i == m_focus && m_bFocus)
		{
			StartDisplayAll();
			m_dpElements[i]->SetFocus(true);
			m_dpElements[i]->Tick();
		}
		else
		{
			m_dpElements[i]->SetFocus(false);
			m_dpElements[i]->Tick();
		}
	}
}


































// If the group has the focus, collapses it or moves the focus to the next or previous element that can have it.
// At either end the request stays set on the display, so that the group around this one can move on.
void TI_C_D_D_ElementGroup::TickDoInput() // FUNCTION: SHH 0x1022baf0
{
	if (m_bFocus)
	{
		if (!m_bCollapsed && m_collapseCommands.On(true))
		{
			m_bCollapsed = true;
			return;
		}
		else if (m_upCommands.On(true) || GoToPreviousElement())
		{
			int i;
			for (i = m_focus - 1; i >= 0 && !(m_dpElements[i]->GetCanHaveFocus() && m_dpElements[i]->GetDrawThis()); --i)
			{


			}
			if (i < 0)
			{
				SetGoToPreviousElement(true);
				int count = 0;
				m_focus = 0;
				for (int j = m_focus; j >= 0; --j)
				{
					count += m_dpElements[j]->GetNumberOfLines();
					if (count > GetMaxNumberOfLines())
					{
						SetGoToPreviousElement(false);
						m_focus = j;
						break;
					}
				}
			}
			else
			{
				m_focus = i;
				SetGoToPreviousElement(false);
			}
		}
		else if (m_downCommands.On(true) || GoToNextElement())
		{
			int i;
			for (i = m_focus + 1; i < m_dpElements.Length() && !(m_dpElements[i]->GetCanHaveFocus() && m_dpElements[i]->GetDrawThis()); ++i)
			{


			}
			if (i == m_dpElements.Length())
			{
				SetGoToNextElement(true);
				int count = 0;
				m_focus = m_dpElements.Length() - 1;
				for (int j = m_focus; j < m_dpElements.Length(); ++j)
				{
					count += m_dpElements[j]->GetNumberOfLines();
					if (count > GetMaxNumberOfLines())
					{
						SetGoToNextElement(false);
						m_focus = j;
						break;
					}
				}
			}
			else
			{
				m_focus = i;
				SetGoToNextElement(false);
			}
		}
	}
}







// Hides the elements that the filter functions reject and shows the others. Typed text goes into the filter
// text while the group has the focus. With both kinds of filter, the one without text decides.
void TI_C_D_D_ElementGroup::TickDoFilter() // FUNCTION: SHH 0x1022bf60
{	if (m_pFilterByStringFunction)
	{
		if (m_bFocus)
		{
			m_keyboard.GetInput(m_filterString, m_filterString.Length(), true);
		}
		for (int i = m_dpElements.Length() - 1; i >= 0; i--)
		{
			if (m_filterString.Length() && !m_pFilterByStringFunction(m_dpElements[i], m_filterString))
			{
				m_dpElements[i]->SetDrawThis(false);
			}
			else
			{
				m_dpElements[i]->SetDrawThis(true);
			}
		}
	}

	if (m_pFilterByFunction)
	{
		for (int i = m_dpElements.Length() - 1; i >= 0; i--)
		{
			if (!m_pFilterByFunction(m_dpElements[i]))
			{
				m_dpElements[i]->SetDrawThis(false);
			}
			else
			{
				m_dpElements[i]->SetDrawThis(true);
			}
		}
	}
}
// Draws the group, then handles input and filtering if it is expanded. A hidden group does nothing.
void TI_C_D_D_ElementGroup::Tick() // FUNCTION: SHH 0x1022c120
{
	if (!m_bDrawThis || TickCollapsedOrNoElementsInput())
		return;

	TickDrawElements();
	TickDoInput();
	TickDoFilter();
}
// Gives the group the standard keys and looks. bUseController only adds the keyboard keys ' ` ; and L.
void TI_C_D_D_ElementGroup::SetStandard(TI_C_D_D_ElementGroup* group, bool bUseController) // FUNCTION: SHH 0x1022c180
{
	if (bUseController)
		SetStandardControllerInput(group);
	SetStandardKeyboardInput(group);
	SetStandardPrefixAndColor(group);

}
// Sets the standard looks: white, "->" for the focus, "-" when expanded, "+" when collapsed.
void TI_C_D_D_ElementGroup::SetStandardPrefixAndColor(TI_C_D_D_ElementGroup* group) // FUNCTION: SHH 0x1022c1c0
{
	group->SetUseFocusPrefixForAll(true);
	group->SetFocusPrefix(TString("->"));
	group->SetColor(TColor(255, 255, 255, 255));
	group->SetExpandedPrefix(TString("-"));
	group->SetCollapsedPrefix(TString("+"));
	group->SetElementIndent(5);
}

// Means to add controller commands, but adds keyboard keys: ' up, ` down, ; expands and L collapses.
void TI_C_D_D_ElementGroup::SetStandardControllerInput(TI_C_D_D_ElementGroup* group) // FUNCTION: SHH 0x1022c2f0
{
	group->AddUpCommand(STANDARD_CONTROLLER_UP);
	group->AddDownCommand(STANDARD_CONTROLLER_DOWN);
	group->AddExpandCommand(STANDARD_CONTROLLER_RIGHT);
	group->AddCollapseCommand(STANDARD_CONTROLLER_LEFT);
}
// Sets the arrow keys: up and down move the focus, right expands and left collapses.
void TI_C_D_D_ElementGroup::SetStandardKeyboardInput(TI_C_D_D_ElementGroup* group) // FUNCTION: SHH 0x1022c330
{
	group->AddUpCommand(DIK_UP);
	group->AddDownCommand(DIK_DOWN);
	group->AddExpandCommand(DIK_RIGHT);
	group->AddCollapseCommand(DIK_LEFT);
}
// Widens the indent to fit the prefixes, and passes the indent and focus prefix on to the elements.
void TI_C_D_D_ElementGroup::UpdateIndent() // FUNCTION: SHH 0x1022c370
{
	if (m_bCollapsable)
	{
		m_indent = MMax(m_expandedPrefix.Length() + m_focusPrefix.Length(), m_indent);
		m_indent = MMax(m_collapsedPrefix.Length() + m_focusPrefix.Length(), m_indent);
	}
	else
	{
		TI_C_D_D_Element::UpdateIndent();
	}
	for (int i = m_dpElements.Length() - 1; i >= 0; --i)
	{
		m_dpElements[i]->SetIndent(m_indent + m_elementIndent);
		if (m_bUseFocusPrefixForAll)
			m_dpElements[i]->SetFocusPrefix(m_focusPrefix);
	}
}
// Moves the group, its keys and its elements to another display.
void TI_C_D_D_ElementGroup::SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster) // FUNCTION: SHH 0x1022c4e0
{
	m_pMaster = pMaster;
	m_upCommands.SetMasterDisplay(pMaster);
	m_downCommands.SetMasterDisplay(pMaster);
	m_expandCommands.SetMasterDisplay(pMaster);
	m_collapseCommands.SetMasterDisplay(pMaster);
	m_keyboard.SetMasterDisplay(pMaster);
	for (int i = m_dpElements.Length() - 1; i >= 0; --i)
		m_dpElements[i]->SetMasterDisplay(pMaster);
}
// Sets the color of the group and its elements, including those of the groups inside it.
void TI_C_D_D_ElementGroup::SetColorForAllElement(const TColor& color) // FUNCTION: SHH 0x1022c5d0
{
	SetColor(color);
	for (int i = m_dpElements.Length() - 1; i >= 0; --i)
	{
		TI_C_D_D_ElementGroup* pGroup = rtti_cast<TI_C_D_D_ElementGroup>(m_dpElements[i]);
		if (pGroup)
			pGroup->SetColorForAllElement(color);
		else
			m_dpElements[i]->SetColor(color);
	}
}
// Sets the focus prefix of the group and its elements. Groups with the standard looks pass it on to theirs.
void TI_C_D_D_ElementGroup::SetFocusPrefixForAll(const TString& focusPrefix) // FUNCTION: SHH 0x1022c670
{
	SetFocusPrefix(focusPrefix);
	for (int i = m_dpElements.Length() - 1; i >= 0; --i)
		m_dpElements[i]->SetFocusPrefix(focusPrefix);
}










// Returns the number of elements, plus one if there is a title. Lines inside the elements don't count.
int TI_C_D_D_ElementGroup::GetNumberOfLines() const // FUNCTION: SHH 0x1022c6e0
{
	return m_dpElements.Length() + TI_C_D_D_Element::GetNumberOfLines();
}
// Deletes the elements of this group and shares those of other.
TI_C_D_D_ElementGroup& TI_C_D_D_ElementGroup::operator=(TI_C_D_D_ElementGroup& other) // FUNCTION: SHH 0x1022c710
{
	CopyThis(&other);
	return *this;
}

// Copies the settings of other. The elements are shared, not copied, although both groups delete them in the
// end. The filter text is not copied.
void TI_C_D_D_ElementGroup::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x1022c740
{	TI_C_D_D_Element::CopyThis(other);
	DeleteAllElements();
	TI_C_D_D_ElementGroup* otr = rtti_cast<TI_C_D_D_ElementGroup>(other);
	ASSERT(otr);
	m_dpElements = otr->m_dpElements;

	m_focus = otr->m_focus;
	m_upCommands = otr->m_upCommands;
	m_downCommands = otr->m_downCommands;
	m_collapseCommands = otr->m_collapseCommands;
	m_expandCommands = otr->m_expandCommands;
	m_elementIndent = otr->m_elementIndent;
	m_collapsedPrefix = otr->m_collapsedPrefix;
	m_expandedPrefix = otr->m_expandedPrefix;
	m_bCollapsable = otr->m_bCollapsable;
	m_bCollapsed = otr->m_bCollapsed;
	m_bUseFocusPrefixForAll = otr->m_bUseFocusPrefixForAll;
	m_bDrawParent = otr->m_bDrawParent;
	m_pFilterByFunction = otr->m_pFilterByFunction; m_pFilterByStringFunction = otr->m_pFilterByStringFunction;
	m_keyboard = otr->m_keyboard;
}
// Returns the element that has the focus, or 0 if the group is collapsed or empty.
TI_C_D_D_Element* TI_C_D_D_ElementGroup::GetFocusElement() // FUNCTION: SHH 0x1022c8e0
{
	if (m_dpElements.Length() > 0 && ((m_bCollapsable && !m_bCollapsed) || !m_bCollapsable))
		return m_dpElements[m_focus];

	return 0;
}
// Gives the focus to pElement. Does nothing if it is not in the group.
void TI_C_D_D_ElementGroup::SetFocusElement(const TI_C_D_D_Element* pElement) // FUNCTION: SHH 0x1022c950
{
	for (int i = m_dpElements.Length() - 1; i >= 0; --i)
	{
		if (m_dpElements[i] == pElement)
			m_focus = i;
	}
}


// Sorts the elements with the given comparison function. The focus stays at the same place in the list.
void TI_C_D_D_ElementGroup::SortElements(int (*pComparisionFunction)(TI_C_D_D_Element* const*, TI_C_D_D_Element* const*)) // FUNCTION: SHH 0x1022c9b0
{
	m_dpElements.Sort(pComparisionFunction);
}
// Compares two elements by their text, ignoring case, for SortElements().
int TI_C_D_D_ElementGroup::SortElementsByTextField(TI_C_D_D_Element* const* e1, TI_C_D_D_Element* const* e2) // FUNCTION: SHH 0x1022c9d0
{
	return StrICmp(*(*e1)->GetText(), *(*e2)->GetText());
}
// Returns true if the element's text contains partialString, ignoring case. Used as a filter by text.
bool TI_C_D_D_ElementGroup::FilterElementsByTextField(TI_C_D_D_Element* pElement, const TString& partialString) // FUNCTION: SHH 0x1022ca10
{
	if (pElement->GetText().Length() >= partialString.Length())
	{
		return pElement->GetText().FindNext(partialString, 0, false) >= 0;
	}
	return false;
}



// Shows a named bool that a key can switch. The key is added by SetStandard().
TI_C_D_D_ElementToggle::TI_C_D_D_ElementToggle(TInteractiveConsoleDebugDisplay* pMaster, const TString& name, bool& toggle)
	: TI_C_D_D_Element(pMaster), m_toggleCommand(pMaster), m_on(toggle), m_bDisplayFieldValue(true) // FUNCTION: SHH 0x1022ca50
{
	m_text = name;
	m_bCanHaveFocus = true;
}

// Draws the name and TRUE or FALSE, and switches the bool when the toggle key is pressed and the element has
// the focus.
void TI_C_D_D_ElementToggle::Tick() // FUNCTION: SHH 0x1022cae0
{	if (!m_bDrawThis)
		return;


	TI_C_D_D_Element::Tick();
	if (m_toggleCommand.On(false) && m_bFocus)
	{
		SetInputHasBeenUsed(true);
		m_on = !m_on;
	}
	DrawSameLine();
	if (m_on && m_bDisplayFieldValue)

		DrawLine(TString(" TRUE"), 0, m_color, false);

	else if (m_bDisplayFieldValue)

		DrawLine(TString(" FALSE"), 0, m_color, false);

	EndDrawSameLine();
}
void TI_C_D_D_ElementToggle::SetStandardKeyboardInput(TI_C_D_D_ElementToggle* toggle) // FUNCTION: SHH 0x1022cca0
{
	toggle->AddToggleCommand(DIK_RETURN);
	toggle->AddToggleCommand(DIK_NUMPADENTER);
}
// Means to add a controller command, but really adds the keyboard key 4.
void TI_C_D_D_ElementToggle::SetStandardControllerInput(TI_C_D_D_ElementToggle* toggle) // FUNCTION: SHH 0x1022ccd0
{
	toggle->AddToggleCommand(STANDARD_CONTROLLER_TOGGLE);
}
// Makes the toggle white and marks the focus with "->".
void TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(TI_C_D_D_ElementToggle* toggle) // FUNCTION: SHH 0x1022ccf0
{
	toggle->SetColor(TColor(255, 255, 255, 255));
	toggle->SetFocusPrefix(TString("->"));
}
// Gives the toggle Enter as its key and the standard looks. bUseController only adds the keyboard key 4.
void TI_C_D_D_ElementToggle::SetStandard(TI_C_D_D_ElementToggle* toggle, bool bUseController) // FUNCTION: SHH 0x1022cd70
{
	if (bUseController)
		SetStandardControllerInput(toggle);
	SetStandardKeyboardInput(toggle);
	SetStandardPrefixAndColor(toggle);

}

// Moves the toggle and its key to another display.
void TI_C_D_D_ElementToggle::SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster) // FUNCTION: SHH 0x1022cdb0
{
	TI_C_D_D_Element::SetMasterDisplay(pMaster);
	m_toggleCommand.SetMasterDisplay(pMaster);
}



// Shows up to 32 named flags that keys can switch. AddFlag() names them, starting at bit 0.
TI_C_D_D_ElementToggleFlags::TI_C_D_D_ElementToggleFlags(TInteractiveConsoleDebugDisplay* pMaster, const TString& toggleGroupName, unsigned int& flags)
	: TI_C_D_D_Element(pMaster), m_toggleCommand(pMaster), m_upCommand(pMaster), m_downCommand(pMaster),
	  m_flags(flags), m_focus(0), m_flagIndent(0), m_bMutuallyExclusive(false), m_bDisplayFieldValue(true) // FUNCTION: SHH 0x1022cde0
{
	m_bCanHaveFocus = true;
	m_text = toggleGroupName;
}
// Draws the flags as TRUE or FALSE, switches the one with the focus and moves the focus between them.
void TI_C_D_D_ElementToggleFlags::Tick() // FUNCTION: SHH 0x1022ced0
{
	if (!m_bDrawThis)
		return;
	TI_C_D_D_Element::Tick();
	if (m_bFocus)
	{
		if (m_toggleCommand.On(true))
		{
			if (m_bMutuallyExclusive)
				m_flags = 0;
			m_flags = (1 << m_focus) ^ m_flags;
		}
		else if (m_upCommand.On(true))
		{
			if (m_focus > 0)
				--m_focus;
			else
				SetGoToPreviousElement(true);
		}
		else if (m_downCommand.On(true))
		{
			if (m_focus < m_toggleNames.Length() - 1)
				++m_focus;
			else
				SetGoToNextElement(true);
		}
	}

	for (int i = 0, size = m_toggleNames.Length(); i < size; ++i)
	{
		if (i == m_focus && m_bFocus)
		{
			TString text;
			AddIndent(text, m_flagIndent);
			text.Append(m_focusPrefix);
			text.Append(m_toggleNames.At(i));
			if ((m_flags & (1 << i)) && m_bDisplayFieldValue)
				text.Append(TString(" TRUE"));
			else if (m_bDisplayFieldValue)
				text.Append(TString(" FALSE"));
			DrawLine(text, m_indent - m_focusPrefix.Length(), m_color, false);
		}
		else if (m_bDisplayFieldValue)
		{
			TString text;
			AddIndent(text, m_flagIndent);
			text.Append(m_toggleNames.At(i));
			if ((m_flags & (1 << i)) && m_bDisplayFieldValue)
				text.Append(TString(" TRUE"));
			else
				text.Append(TString(" FALSE"));
			DrawLine(text, m_indent, m_color, false);
		}
	}
}





















// Sets the up and down arrows to choose a flag, and Enter to switch it.
void TI_C_D_D_ElementToggleFlags::SetStandardKeyboardInput(TI_C_D_D_ElementToggleFlags* toggle) // FUNCTION: SHH 0x1022d380
{
	toggle->AddDownCommand(DIK_DOWN);
	toggle->AddUpCommand(DIK_UP);
	toggle->AddToggleCommand(DIK_RETURN);
	toggle->AddToggleCommand(DIK_NUMPADENTER);
}
// Means to add controller commands, but adds keyboard keys: ' for up, ` for down and 4 to switch a flag.
void TI_C_D_D_ElementToggleFlags::SetStandardControllerInput(TI_C_D_D_ElementToggleFlags* toggle) // FUNCTION: SHH 0x1022d3c0
{
	toggle->AddDownCommand(STANDARD_CONTROLLER_DOWN);
	toggle->AddUpCommand(STANDARD_CONTROLLER_UP);
	toggle->AddToggleCommand(STANDARD_CONTROLLER_TOGGLE);
}
// Makes the flag list white, indents the flags by 5 and marks the focus with "->".
void TI_C_D_D_ElementToggleFlags::SetStandardPrefixAndColor(TI_C_D_D_ElementToggleFlags* toggle) // FUNCTION: SHH 0x1022d3f0
{
	toggle->SetColor(TColor(255, 255, 255, 255));
	toggle->SetFlagIndent(5);
	toggle->SetFocusPrefix(TString("->"));
}
// Gives the flag list the standard keys and looks. bUseController only adds the keyboard keys ', ` and 4.
void TI_C_D_D_ElementToggleFlags::SetStandard(TI_C_D_D_ElementToggleFlags* toggle, bool bUseController) // FUNCTION: SHH 0x1022d480
{
	if (bUseController)
		SetStandardControllerInput(toggle);
	SetStandardKeyboardInput(toggle);
	SetStandardPrefixAndColor(toggle);

}


// Moves the flag list and its keys to another display.
void TI_C_D_D_ElementToggleFlags::SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster) // FUNCTION: SHH 0x1022d4c0
{
	TI_C_D_D_Element::SetMasterDisplay(pMaster);
	m_downCommand.SetMasterDisplay(pMaster);
	m_upCommand.SetMasterDisplay(pMaster);
	m_toggleCommand.SetMasterDisplay(pMaster);
}



// Shows up to 8 named flags stored in a byte. AddFlag() names them, starting at bit 0.
TI_C_D_D_ElementToggleFlagsByte::TI_C_D_D_ElementToggleFlagsByte(TInteractiveConsoleDebugDisplay* pMaster, const TString& toggleGroupName, unsigned char& flags)
	: TI_C_D_D_Element(pMaster), m_toggleCommand(pMaster), m_upCommand(pMaster), m_downCommand(pMaster),
	  m_flags(flags), m_focus(0), m_flagIndent(0), m_bMutuallyExclusive(false), m_bDisplayFieldValue(true) // FUNCTION: SHH 0x1022d520
{
	m_bCanHaveFocus = true;
	m_text = toggleGroupName;
}
// Draws the byte's flags, switches the one with the focus and moves the focus between them.
void TI_C_D_D_ElementToggleFlagsByte::Tick() // FUNCTION: SHH 0x1022d610
{
	if (!m_bDrawThis)
		return;
	TI_C_D_D_Element::Tick();
	if (m_bFocus)
	{
		if (m_toggleCommand.On(true))
		{
			if (m_bMutuallyExclusive)
				m_flags = 0;
			m_flags = (1 << m_focus) ^ m_flags;
		}
		else if (m_upCommand.On(true))
		{
			if (m_focus > 0)
				--m_focus;
			else
				SetGoToPreviousElement(true);
		}
		else if (m_downCommand.On(true))
		{
			if (m_focus < m_toggleNames.Length() - 1)
				++m_focus;
			else
				SetGoToNextElement(true);
		}
	}

	for (int i = 0, size = m_toggleNames.Length(); i < size; ++i)
	{
		if (i == m_focus && m_bFocus)
		{
			TString text;
			AddIndent(text, m_flagIndent);
			text.Append(m_focusPrefix);
			text.Append(m_toggleNames.At(i));
			if ((m_flags & (1 << i)) && m_bDisplayFieldValue)
				text.Append(TString(" TRUE"));
			else if (m_bDisplayFieldValue)
				text.Append(TString(" FALSE"));
			DrawLine(text, m_indent - m_focusPrefix.Length(), m_color, false);
		}
		else if (m_bDisplayFieldValue)
		{
			TString text;
			AddIndent(text, m_flagIndent);
			text.Append(m_toggleNames.At(i));
			if ((m_flags & (1 << i)) && m_bDisplayFieldValue)
				text.Append(TString(" TRUE"));
			else
				text.Append(TString(" FALSE"));
			DrawLine(text, m_indent, m_color, false);
		}
	}
}





















// Sets the up and down arrows to choose a flag of the byte, and Enter to switch it.
void TI_C_D_D_ElementToggleFlagsByte::SetStandardKeyboardInput(TI_C_D_D_ElementToggleFlagsByte* toggle) // FUNCTION: SHH 0x1022dad0
{
	toggle->AddDownCommand(DIK_DOWN);
	toggle->AddUpCommand(DIK_UP);
	toggle->AddToggleCommand(DIK_RETURN);
	toggle->AddToggleCommand(DIK_NUMPADENTER);
}
// Adds the keyboard keys ', ` and 4, although controller commands are meant.
void TI_C_D_D_ElementToggleFlagsByte::SetStandardControllerInput(TI_C_D_D_ElementToggleFlagsByte* toggle) // FUNCTION: SHH 0x1022db10
{
	toggle->AddDownCommand(STANDARD_CONTROLLER_DOWN);
	toggle->AddUpCommand(STANDARD_CONTROLLER_UP);
	toggle->AddToggleCommand(STANDARD_CONTROLLER_TOGGLE);
}
// Makes the byte's flag list white, indents the flags by 5 and marks the focus with "->".
void TI_C_D_D_ElementToggleFlagsByte::SetStandardPrefixAndColor(TI_C_D_D_ElementToggleFlagsByte* toggle) // FUNCTION: SHH 0x1022db40
{
	toggle->SetColor(TColor(255, 255, 255, 255));
	toggle->SetFlagIndent(5);
	toggle->SetFocusPrefix(TString("->"));
}
// Gives the byte's flags the standard keys and looks. bUseController only adds the keyboard keys ', ` and 4.
void TI_C_D_D_ElementToggleFlagsByte::SetStandard(TI_C_D_D_ElementToggleFlagsByte* toggle, bool bUseController) // FUNCTION: SHH 0x1022dbd0
{
	if (bUseController)
		SetStandardControllerInput(toggle);
	SetStandardKeyboardInput(toggle);
	SetStandardPrefixAndColor(toggle);

}


// Moves the byte's flag list and its keys to another display.
void TI_C_D_D_ElementToggleFlagsByte::SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster) // FUNCTION: SHH 0x1022dc10
{
	TI_C_D_D_Element::SetMasterDisplay(pMaster);
	m_downCommand.SetMasterDisplay(pMaster);
	m_upCommand.SetMasterDisplay(pMaster);
	m_toggleCommand.SetMasterDisplay(pMaster);
}


// Shows the names of an enumeration, one of which can be chosen. enumNames ends with 0; the first name stands
// for the value enumBase.
TI_C_D_D_ElementToggleEnum::TI_C_D_D_ElementToggleEnum(TInteractiveConsoleDebugDisplay* pMaster, const TString& toggleGroupName, unsigned int& flags, const char** enumNames, unsigned int enumBase)
	: TI_C_D_D_Element(pMaster), m_toggleCommand(pMaster), m_upCommand(pMaster), m_downCommand(pMaster),
	  m_enum(flags), m_enumBase(enumBase), m_enumNames(enumNames), m_focus(0),
	  m_enumIndent(0), m_selectedColor(255, 255, 255, 255) // FUNCTION: SHH 0x1022dc70
{
	ASSERT(m_enumNames);
	m_bCanHaveFocus = true;
	m_text = toggleGroupName;
	for (m_numberOfEnums = 0; m_enumNames[m_numberOfEnums]; ++m_numberOfEnums)
	{
	}
}
// Draws the names, stores the one with the focus as the value on command, and moves the focus.
void TI_C_D_D_ElementToggleEnum::Tick() // FUNCTION: SHH 0x1022ddf0
{
	if (!m_bDrawThis)
		return;
	TI_C_D_D_Element::Tick();
	if (m_bFocus)
	{
		if (m_toggleCommand.On(true))
		{
			m_enum = m_enumBase + m_focus;
		}
		else if (m_upCommand.On(true))
		{
			if (m_focus > 0)
				--m_focus;
			else
				SetGoToPreviousElement(true);
		}
		else if (m_downCommand.On(true))
		{
			if (m_focus < m_numberOfEnums - 1)
				++m_focus;
			else
				SetGoToNextElement(true);
		}
	}

	for (int i = 0; i < m_numberOfEnums; ++i)
	{
		if (i == m_focus && m_bFocus)
		{
			TString text;
			AddIndent(text, m_enumIndent);
			text.Append(m_focusPrefix);
			text.Append(TString(m_enumNames[i]));
			if (m_enum == i + m_enumBase)
				DrawLine(text, m_indent - m_focusPrefix.Length(), m_selectedColor, false);
			else
				DrawLine(text, m_indent - m_focusPrefix.Length(), m_color, false);
		}
		else
		{
			TString text;
			AddIndent(text, m_enumIndent);
			text.Append(TString(m_enumNames[i]));
			if (m_enum == i + m_enumBase)
				DrawLine(text, m_indent, m_selectedColor, false);
			else
				DrawLine(text, m_indent, m_color, false);
		}
	}
}

















// Sets the up and down arrows to move between the names, and Enter to choose one.
void TI_C_D_D_ElementToggleEnum::SetStandardKeyboardInput(TI_C_D_D_ElementToggleEnum* toggle) // FUNCTION: SHH 0x1022e270
{
	toggle->AddDownCommand(DIK_DOWN);
	toggle->AddUpCommand(DIK_UP);
	toggle->AddToggleCommand(DIK_RETURN);
	toggle->AddToggleCommand(DIK_NUMPADENTER);
}
// Adds the keyboard keys ', ` and 4 for up, down and choose, although controller commands are meant.
void TI_C_D_D_ElementToggleEnum::SetStandardControllerInput(TI_C_D_D_ElementToggleEnum* toggle) // FUNCTION: SHH 0x1022e2b0
{
	toggle->AddDownCommand(STANDARD_CONTROLLER_DOWN);
	toggle->AddUpCommand(STANDARD_CONTROLLER_UP);
	toggle->AddToggleCommand(STANDARD_CONTROLLER_TOGGLE);
}
// Makes the names white and the current value yellow, and marks the focus with "->".
void TI_C_D_D_ElementToggleEnum::SetStandardPrefixAndColor(TI_C_D_D_ElementToggleEnum* toggle) // FUNCTION: SHH 0x1022e2e0
{
	toggle->SetColor(TColor(255, 255, 255, 255));
	toggle->SetEnumIndent(5);
	toggle->SetFocusPrefix(TString("->"));
	toggle->SetSelectedColor(TColor(255, 255, 255, 0));
}
// Gives the enumeration the standard keys and looks. bUseController only adds the keyboard keys ', ` and 4.
void TI_C_D_D_ElementToggleEnum::SetStandard(TI_C_D_D_ElementToggleEnum* toggle, bool bUseController) // FUNCTION: SHH 0x1022e390
{
	if (bUseController)
		SetStandardControllerInput(toggle);
	SetStandardKeyboardInput(toggle);
	SetStandardPrefixAndColor(toggle);

}


// Moves the enumeration and its keys to another display.
void TI_C_D_D_ElementToggleEnum::SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster) // FUNCTION: SHH 0x1022e3d0
{
	TI_C_D_D_Element::SetMasterDisplay(pMaster);
	m_downCommand.SetMasterDisplay(pMaster);
	m_upCommand.SetMasterDisplay(pMaster);
	m_toggleCommand.SetMasterDisplay(pMaster);
}



// Deletes the main group and with it all elements of the display.
TInteractiveConsoleDebugDisplay::~TInteractiveConsoleDebugDisplay() // FUNCTION: SHH 0x1022e430
{
	if (m_pMainGroup)
		delete m_pMainGroup;
	m_pMainGroup = 0;



}
// Creates and sets up the main group. With locked input, also takes the controls away from the player.
void TInteractiveConsoleDebugDisplay::Show() // FUNCTION: SHH 0x1022e510
{

	if (!m_pMainGroup)
	{
		CreateMainGroup(0);
	}

	if (!m_bInited)
	{
		m_bInited = Init();
	}

	if (!m_bInited)
	{

		delete m_pMainGroup;
	}

	if (m_bLockInput && m_playerInputStream < INPUT_STREAM_COUNT)
	{
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(m_playerInputStream, true, true);
		_UI::IUIManager::Instance()->SetManagerEnabled(false);
	}
	else if (m_bLockInput && m_playerInputStream >= INPUT_STREAM_COUNT)
	{
		ErrorMessage(TString("PLAYER INPUT STREAM IS INVALID PLEASE TRY CLOSING AND REOPENING THE DEBUG WINDOW FOR INPUT TO FUNCTION CORRECTLY"), 180);
	}

	if (!m_pMainGroup->Init())
	{
		ErrorMessage(TString("MAIN GROUP INIT FALILED"), 180);
		delete m_pMainGroup;
		m_pMainGroup = 0;
	}
}

// Gives the controls and the interface back to the player, if Show() took them away.
void TInteractiveConsoleDebugDisplay::Hide() // FUNCTION: SHH 0x1022e6f0
{

	if (m_bLockInput && m_playerInputStream < INPUT_STREAM_COUNT)
	{
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(m_playerInputStream, false, true);
		_UI::IUIManager::Instance()->SetManagerEnabled(true);
	}
}




// Starts without a main group, which Show() creates. The display fits itself to the canvas and does not take
// the controls away from the player.
TInteractiveConsoleDebugDisplay::TInteractiveConsoleDebugDisplay() : m_pMainGroup(0), m_position(0.0f, 0.0f), m_maxNumberOfLines(54), 	  m_maxLineLength(INT_MAX), m_currentLine(0), m_align(DBGALIGN_LEFT), m_playerInputStream(INPUT_STREAM_COUNT), 	  m_bInited(false), m_bLockInput(false), m_bInputUsed(false), m_startScroll(0), 	  m_bGoToNextElement(false), m_bGoToPreviousElement(false), m_bDrawSameLine(false), 	  m_bIgnoreInput(false), m_bUseControllerInput(false), m_bDrawSecondaryTitle(true), 	  m_bDrawText(true), m_bDynamicResize(true) // FUNCTION: SHH 0x1022e740
{
	m_dErrorMessages.Clear();
	m_dLines.Clear();
	m_secondaryTitle.m_text.Set(" ");
}

// Adds text to this frame, as a new line or at the end of the last one. Always returns true.
bool TInteractiveConsoleDebugDisplay::DrawLine(const TString& text, const int indent, const TColor& color, bool bDrawSameLine) // FUNCTION: SHH 0x1022e920
{
	TI_C_D_D_LineEntry newEntry;
	newEntry.m_text = text;
	if (!m_bDrawSameLine || (m_bDrawSameLine && bDrawSameLine))

		Indent(newEntry.m_text, indent);


	newEntry.m_color = color;
	if (bDrawSameLine || m_bDrawSameLine)
	{
		m_dLines.At(m_dLines.Length() - 1).m_dEntries.Add(newEntry);
	}
	else
	{

		TI_C_D_D_Line newLine;
		newLine.m_dEntries.Add(newEntry);
		m_dLines.Add(newLine);
	}
	return true;
}

// Makes pMainGroup the root of the display, or creates a standard group if it is 0. Only allowed once.
void TInteractiveConsoleDebugDisplay::CreateMainGroup(TI_C_D_D_ElementGroup* pMainGroup) // FUNCTION: SHH 0x1022ea30
{	ASSERTMSG(!m_pMainGroup, TErrorString("Error TInteractiveConsoleDebugDisplay trying to create a main group when one is already created"));

	m_pMainGroup = pMainGroup;
	if (!m_pMainGroup)
	{
		m_pMainGroup = new TI_C_D_D_ElementGroup(this, TString(""));
		TI_C_D_D_ElementGroup::SetStandard(m_pMainGroup, m_bUseControllerInput);
	}

	m_pMainGroup->SetDrawFocusPrefix(false);



	m_pMainGroup->SetFocus(true);
	m_pMainGroup->SetIndent(0);
	m_pMainGroup->SetElementIndent(0);
	m_pMainGroup->DrawTitle(false);
}
// Listens to the player's input stream, if there is a player. Always returns true.
bool TInteractiveConsoleDebugDisplay::Init() // FUNCTION: SHH 0x1022ec30
{
	m_bInited = true;
	m_dInputStreams.Clear();

	if (TGO::GetPlayer())
	{
		m_playerInputStream = TGO::GetPlayer()->QueryInputStreamId();
		m_dInputStreams.Add(m_playerInputStream);
	}
	return true;
}
// Queues a message that is drawn in red for the given number of frames.
void TInteractiveConsoleDebugDisplay::ErrorMessage(const TString& errorMessage, int numberOfTicks) // FUNCTION: SHH 0x1022ec90
{
	TI_C_D_D_ErrorMessage newError;
	newError.m_counter = 0;
	newError.m_message = errorMessage;
	newError.m_numberOfTicks = numberOfTicks;
	m_dErrorMessages.Add(newError);
}

// Works out how many lines and characters fit on the canvas, unless resizing is turned off.
void TInteractiveConsoleDebugDisplay::DrawDebugInfoResizeThis(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x1022ed10
{	if (!m_bDynamicResize)
		return;

	float height;
	float width;
	TRndDeviceManager::GetCanvasResolution(width, height, 0);
	m_maxNumberOfLines = Floor((height - m_position.y - 24.0 - 1.0 - 20.0) / textExtent.y) - 1;
	m_maxLineLength = Floor((width - m_position.x - 20.0 - 1.0) / textExtent.x) - 1;
}

// Clears the lines and focus requests of the last frame. Ignored input counts as already used.
void TInteractiveConsoleDebugDisplay::DrawDebugInfoResetParams() // FUNCTION: SHH 0x1022ee30
{	ASSERT(!m_bDrawSameLine);
	m_bInputUsed = false || m_bIgnoreInput; // R36: retail tests a constant false ahead of m_bIgnoreInput
	m_bGoToNextElement = false;
	m_bGoToPreviousElement = false;
	m_startScroll = 0;
	m_dLines.Clear();
}
// Draws the second title and the lines that fit, scrolled so that the focused line stays in view.
void TInteractiveConsoleDebugDisplay::DrawDebugInfoLines(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x1022eed0
{
	int numberOfLinesPrinted = 0;
	if (!m_secondaryTitle.m_text.IsEmpty() && m_bDrawSecondaryTitle != false)
	{
		++numberOfLinesPrinted;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *m_secondaryTitle.m_text, TVector2(0.0f, 0.0f), m_secondaryTitle.m_color, m_align);
	}
	if (m_dLines.Length() + numberOfLinesPrinted < m_maxNumberOfLines)
	{
		m_currentLine = 0;
	}
	else if (m_dLines.Length() + numberOfLinesPrinted - m_currentLine < m_maxNumberOfLines)
	{
		m_currentLine = m_dLines.Length() - m_maxNumberOfLines;
	}
	else if (m_startScroll <= m_currentLine - numberOfLinesPrinted)
	{
		m_currentLine = m_startScroll + numberOfLinesPrinted - 1;
		if (m_currentLine < 0)
			m_currentLine = 0;
	}
	else if (m_startScroll - m_currentLine > m_maxNumberOfLines - numberOfLinesPrinted)
	{
		m_currentLine = m_startScroll - (m_maxNumberOfLines - numberOfLinesPrinted);
	}
	if (m_bDrawText == false)
		return;
	for (int i = m_currentLine; numberOfLinesPrinted <= m_maxNumberOfLines && i < m_dLines.Length(); ++i, ++numberOfLinesPrinted)
	{
		int charatersPrinted = 0;
		for (int j = 0; j < m_dLines[i].m_dEntries.Length() && charatersPrinted <= m_maxLineLength; ++j)
		{
			if (m_dLines[i].m_dEntries[j].m_text.Length() + charatersPrinted > m_maxLineLength)
			{
				int numberOfCharsToRemove = m_dLines[i].m_dEntries[j].m_text.Length() - (m_maxLineLength - charatersPrinted);
				m_dLines[i].m_dEntries[j].m_text.Remove(m_dLines[i].m_dEntries[j].m_text.Length() - numberOfCharsToRemove, numberOfCharsToRemove);
			}
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *m_dLines[i].m_dEntries[j].m_text, TVector2(charatersPrinted * textExtent.x, numberOfLinesPrinted * textExtent.y), m_dLines[i].m_dEntries[j].m_color, m_align);
			charatersPrinted += m_dLines[i].m_dEntries[j].m_text.Length();
		}
	}
}
// Updates the main group, which handles input and adds the lines to draw.
void TInteractiveConsoleDebugDisplay::DrawDebugInfoTickMainGroup() // FUNCTION: SHH 0x1022f3c0
{
	if (m_pMainGroup)
		m_pMainGroup->Tick();
}
// Draws the waiting error messages in red and drops those that have been shown long enough.
void TInteractiveConsoleDebugDisplay::DrawDebugInfoErrorMessages(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x1022f3f0
{	if (!m_bDrawText)
		return;


	TString errorText;

	for (int i = 0; i < m_dErrorMessages.Length(); i++)
	{
		errorText.Set("ERROR MESSAGE: %s", m_dErrorMessages[i].m_message.GetBufPtr());
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *errorText, TVector2(0.0f, i * textExtent.y), TColor(255, 255, 0, 0), m_align);
		m_dErrorMessages[i].m_counter = m_dErrorMessages[i].m_counter + 1;
		if (m_dErrorMessages[i].m_counter > m_dErrorMessages[i].m_numberOfTicks)
		{

			m_dErrorMessages.Remove(i);
			i--;
		}
	}
}
// Updates and draws the whole display. Does nothing until there is a main group.
void TInteractiveConsoleDebugDisplay::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x1022f5b0
{
	if (!m_pMainGroup)
		return;
	DrawDebugInfoResizeThis(rectangle, textExtent);
	DrawDebugInfoResetParams();
	DrawDebugInfoTickMainGroup();
	DrawDebugInfoLines(rectangle, textExtent);
	DrawDebugInfoErrorMessages(rectangle, textExtent);

}
// Deletes the main group and lines, and resets the position and size. The console window itself does not move.
void TInteractiveConsoleDebugDisplay::Reset() // FUNCTION: SHH 0x1022f630
{	if (m_pMainGroup)
	{
		delete m_pMainGroup;
		m_pMainGroup = 0;
	}
	m_dLines.Clear();
	m_bInputUsed = false;
	m_position = TVector2(0.0f, 0.0f);
	m_maxNumberOfLines = 56;
	m_maxLineLength = INT_MAX;
	m_startScroll = 0;
	m_currentLine = 0;
	m_align = DBGALIGN_LEFT;
}
// Moves the window without changing its size. It can't go past the left or top edge.
void TInteractiveConsoleDebugDisplay::SetWindowPosition(const TVector2& windowPosition) // FUNCTION: SHH 0x1022f700
{	m_position = windowPosition;
	m_position.x = MMax(m_position.x, 0.0);
	m_position.y = MMax(m_position.y, 0.0);
	TConsoleWindow* pWindow = static_cast<TConsoleWindow*>(m_hDbgWnd);
	pWindow->ResizeWindow((int)m_position.x, (int)m_position.y, (int)pWindow->GetExtent().x, (int)pWindow->GetExtent().y);
}
// Returns the title of the console window that shows the display.
const TString& TInteractiveConsoleDebugDisplay::GetDisplayName() // FUNCTION: SHH 0x1022f800
{
	TConsoleWindow* pWindow = static_cast<TConsoleWindow*>(m_hDbgWnd);
	return pWindow->GetDisplayName();
}
// Changes the title of the console window that shows the display.
void TInteractiveConsoleDebugDisplay::SetDisplayName(const TString& name) // FUNCTION: SHH 0x1022f820
{
	static_cast<TConsoleWindow*>(m_hDbgWnd)->SetDisplayName(name);
}
// Replaces the second title, the line of text above the elements.
void TInteractiveConsoleDebugDisplay::AddSecondaryTitle(const TString& secondaryTitle, const TColor& color) // FUNCTION: SHH 0x1022f850
{
	m_secondaryTitle.m_text = secondaryTitle;
	m_secondaryTitle.m_color = color;
}
// Returns the text of the second title.
const TString& TInteractiveConsoleDebugDisplay::GetSecondaryTitle() // FUNCTION: SHH 0x1022f880
{
	return m_secondaryTitle.m_text;
}
// Sets the style flags of the console window that shows the display.
void TInteractiveConsoleDebugDisplay::SetStyle(unsigned int ulStyle) // FUNCTION: SHH 0x1022f8a0
{
	TConsoleWindow* pWindow = static_cast<TConsoleWindow*>(m_hDbgWnd);
	pWindow->SetStyle(ulStyle);
}
// Gives the focus to the main group or takes it away. There must be a main group.
void TInteractiveConsoleDebugDisplay::SetFocus(bool bFocus) // FUNCTION: SHH 0x1022f8d0
{
	m_pMainGroup->SetFocus(bFocus);
}
// Lists the bone groups of each skeleton and the bones in them, in groups that can be collapsed.
void TBoneGroupConsoleDisplay::Show() // FUNCTION: SHH 0x1022f920
{
	TInteractiveConsoleDebugDisplay::Show();
	if (!m_pMainGroup)
		return;

	m_pMainGroup->DeleteAllElements();
	TArray<TSkeletonBoneGroupsDebugInfo> dInfo;
	TAnimationAPI::GetBoneGroupDebugInfo(dInfo);

	for (int i = dInfo.Length() - 1; i >= 0; --i)
	{
		TI_C_D_D_ElementGroup* pSkelGroup = new TI_C_D_D_ElementGroup(this, dInfo[i].m_name);
		for (int j = dInfo[i].m_dBoneGroups.Length() - 1; j >= 0; --j)
		{
			TI_C_D_D_ElementGroup* pBoneGroup = new TI_C_D_D_ElementGroup(this, dInfo[i].m_dBoneGroups[j].m_name);
			for (int k = dInfo[i].m_dBoneGroups[j].m_dBones.Length() - 1; k >= 0; --k)
			{
				TI_C_D_D_Element* pBone = new TI_C_D_D_Element(this);
				pBone->SetText(dInfo[i].m_dBoneGroups[j].m_dBones[k].m_name + TString(" %d", dInfo[i].m_dBoneGroups[j].m_dBones[k].m_index));
				pBoneGroup->AddElement(pBone);
			}
			TI_C_D_D_ElementGroup::SetStandard(pBoneGroup, false);
			pBoneGroup->SetCollapsable(true);
			pSkelGroup->AddElement(pBoneGroup);
		}
		TI_C_D_D_ElementGroup::SetStandard(pSkelGroup, false);
		pSkelGroup->SetCollapsable(true);
		m_pMainGroup->AddElement(pSkelGroup);
	}
}
// Fills the test display with one toggle and five flags, all switched off.
bool TTestDisplay::Init() // FUNCTION: SHH 0x1022fd50
{
	m_flag = false; m_flags = 0;

	TI_C_D_D_ElementToggle* pToggle = new TI_C_D_D_ElementToggle(this, TString("TEST"), m_flag);
	TI_C_D_D_ElementToggleFlags* pFlags = new TI_C_D_D_ElementToggleFlags(this, TString("TEST"), m_flags);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, false);
	TI_C_D_D_ElementToggleFlags::SetStandard(pFlags, false);
	m_pMainGroup->AddElement(pToggle);
	m_pMainGroup->AddElement(pFlags);
	for (int i = 0; i < 5; i++)
	{
		pFlags->AddFlag(TString("%d", i));
	}
	return true;
}
// Draws the test display. A changed value has no effect; the checks only give a place for a breakpoint.
void TTestDisplay::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x1022ff80
{	bool oldFlag = m_flag; unsigned int oldFlags = m_flags; TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);
	if (oldFlag != m_flag) { int breakHere = 54; breakHere++; } // R36: test display, a place for a breakpoint
	if (oldFlags != m_flags) { int breakHere = 54; breakHere++; }
}

































// Explicit template instances
struct TRTTI;
struct TSkeletonBoneGroupsDebugInfo;
struct TBoneGroupDebugInfo;
struct TBoneDebugInfo;

struct TI_C_D_D_Field;
struct TI_C_D_D_Element;

// FUNCTION: SHH 0x10235f50 ?Clear@?$TArray@E@@QAEXXZ
// FUNCTION: SHH 0x10235fd0 ??0?$TArray@PAUTI_C_D_D_Field@@@@QAE@XZ
// FUNCTION: SHH 0x10236050 ??1?$TArray@PAUTI_C_D_D_Field@@@@UAE@XZ
// FUNCTION: SHH 0x10236140 ?Clear@?$TArray@PAUTI_C_D_D_Field@@@@QAEXXZ
// FUNCTION: SHH 0x102361c0 ?OnHeapSwitch@?$TArray@PAUTI_C_D_D_Field@@@@UAEXXZ
// FUNCTION: SHH 0x10236200 ?OnHeapReset@?$TArray@PAUTI_C_D_D_Field@@@@UAEXXZ
// FUNCTION: SHH 0x102362c0 ?Remove@?$TArray@PAUTI_C_D_D_Field@@@@QAE_NH@Z
// FUNCTION: SHH 0x10236330 ??0?$TArray@PAUTI_C_D_D_Element@@@@QAE@XZ
// FUNCTION: SHH 0x102363b0 ??1?$TArray@PAUTI_C_D_D_Element@@@@UAE@XZ
// FUNCTION: SHH 0x10236580 ?Clear@?$TArray@PAUTI_C_D_D_Element@@@@QAEXXZ
// FUNCTION: SHH 0x10236600 ?OnHeapSwitch@?$TArray@PAUTI_C_D_D_Element@@@@UAEXXZ
// FUNCTION: SHH 0x10236640 ?OnHeapReset@?$TArray@PAUTI_C_D_D_Element@@@@UAEXXZ
// FUNCTION: SHH 0x10236700 ?Add@?$TArray@PAUTI_C_D_D_Element@@@@QAEHABQAUTI_C_D_D_Element@@@Z
// FUNCTION: SHH 0x10236860 ?Sort@?$TArray@PAUTI_C_D_D_Element@@@@QAEXP6AHPBQAUTI_C_D_D_Element@@0@Z@Z
// FUNCTION: SHH 0x10238410 ??_G?$TArray@PAUTI_C_D_D_Field@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10238450 ??_G?$TArray@PAUTI_C_D_D_Element@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10238590 ?At@?$TArray@E@@QBEABEH@Z
// FUNCTION: SHH 0x10238680 ?Reset@?$TArray@PAUTI_C_D_D_Element@@@@QAEXXZ
// FUNCTION: SHH 0x10238730 ?At@?$TArray@PAUTI_C_D_D_Element@@@@QAEAAPAUTI_C_D_D_Element@@H@Z
// FUNCTION: SHH 0x102388b0 ?Erase@?$TArray@PAUTI_C_D_D_Element@@@@QAEXPAPAUTI_C_D_D_Element@@0@Z
// FUNCTION: SHH 0x10238990 ?Sort@?$TArray@PAUTI_C_D_D_Element@@@@QAEXHHP6AHPBQAUTI_C_D_D_Element@@0@Z@Z
// FUNCTION: SHH 0x10238aa0 ?Expand@?$TArray@PAUTI_C_D_D_Element@@@@AAEXH@Z
// FUNCTION: SHH 0x10238b40 ?MoveToNewBuffer@?$TArray@PAUTI_C_D_D_Element@@@@AAEXXZ
// FUNCTION: SHH 0x10239e60 ?SetAllocLength@?$TArray@PAUTI_C_D_D_Element@@@@QAEXH@Z
// FUNCTION: SHH 0x1023a010 ?Allocate@?$TArray@PAUTI_C_D_D_Element@@@@CAPAPAUTI_C_D_D_Element@@H@Z
// FUNCTION: SHH 0x1023a060 ??$Add@PBQAUTI_C_D_D_Element@@@?$TArray@PAUTI_C_D_D_Element@@@@QAEXPBQAUTI_C_D_D_Element@@0@Z

























// FUNCTION: SHH 0x10238820 ?Add@?$TArray@PAUTI_C_D_D_Element@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x102364a0 ??4?$TArray@PAUTI_C_D_D_Element@@@@QAEAAU0@ABU0@@Z


// FUNCTION: SHH 0x10236890 ??0?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@QAE@XZ

// FUNCTION: SHH 0x10236910 ??1?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@UAE@XZ

// FUNCTION: SHH 0x10236a10 ?OnHeapSwitch@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@UAEXXZ

// FUNCTION: SHH 0x10236a50 ?OnHeapReset@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@UAEXXZ

// FUNCTION: SHH 0x10236b20 ?Add@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@QAEHABUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@Z

// FUNCTION: SHH 0x10236d50 ??0?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@QAE@XZ

// FUNCTION: SHH 0x10236dd0 ??1?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@UAE@XZ

// FUNCTION: SHH 0x10236ed0 ?Clear@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@QAEXXZ

// FUNCTION: SHH 0x10236f60 ?OnHeapSwitch@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@UAEXXZ

// FUNCTION: SHH 0x10236fa0 ?OnHeapReset@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@UAEXXZ

// FUNCTION: SHH 0x10237070 ?Add@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@QAEHABUTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@Z

// FUNCTION: SHH 0x10237290 ?Remove@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@QAE_NH@Z

// FUNCTION: SHH 0x10237300 ??0?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@QAE@XZ

// FUNCTION: SHH 0x10237380 ??1?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@UAE@XZ

// FUNCTION: SHH 0x10237480 ?Clear@?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@QAEXXZ

// FUNCTION: SHH 0x10237510 ?OnHeapSwitch@?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@UAEXXZ

// FUNCTION: SHH 0x10237550 ?OnHeapReset@?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@UAEXXZ

// FUNCTION: SHH 0x10237620 ?Add@?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@QAEHABUTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@Z

// FUNCTION: SHH 0x102377f0 ??$rtti_cast@UTI_C_D_D_CommandList@@@@YAPAUTI_C_D_D_CommandList@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237860 ??$rtti_cast@UTI_C_D_D_KeyboardInput@@@@YAPAUTI_C_D_D_KeyboardInput@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x102378d0 ??$rtti_cast@UTI_C_D_D_Element@@@@YAPAUTI_C_D_D_Element@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237940 ??$rtti_cast@UTI_C_D_D_Field@@@@YAPAUTI_C_D_D_Field@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x102379b0 ??$rtti_cast@UTI_C_D_D_FieldByte@@@@YAPAUTI_C_D_D_FieldByte@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237a20 ??$rtti_cast@UTI_C_D_D_FieldChar@@@@YAPAUTI_C_D_D_FieldChar@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237a90 ??$rtti_cast@UTI_C_D_D_FieldUshort@@@@YAPAUTI_C_D_D_FieldUshort@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237b00 ??$rtti_cast@UTI_C_D_D_FieldSshort@@@@YAPAUTI_C_D_D_FieldSshort@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237b70 ??$rtti_cast@UTI_C_D_D_FieldUlong@@@@YAPAUTI_C_D_D_FieldUlong@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237be0 ??$rtti_cast@UTI_C_D_D_FieldSlong@@@@YAPAUTI_C_D_D_FieldSlong@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237c50 ??$rtti_cast@UTI_C_D_D_FieldUint@@@@YAPAUTI_C_D_D_FieldUint@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237cc0 ??$rtti_cast@UTI_C_D_D_FieldSint@@@@YAPAUTI_C_D_D_FieldSint@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237d30 ??$rtti_cast@UTI_C_D_D_FieldInt@@@@YAPAUTI_C_D_D_FieldInt@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237da0 ??$rtti_cast@UTI_C_D_D_FieldTFlags@@@@YAPAUTI_C_D_D_FieldTFlags@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237e10 ??$rtti_cast@UTI_C_D_D_FieldPlong@@@@YAPAUTI_C_D_D_FieldPlong@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237e80 ??$rtti_cast@UTI_C_D_D_FieldFloat@@@@YAPAUTI_C_D_D_FieldFloat@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237ef0 ??$rtti_cast@UTI_C_D_D_FieldDouble@@@@YAPAUTI_C_D_D_FieldDouble@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237f60 ??$rtti_cast@UTI_C_D_D_FieldUnit@@@@YAPAUTI_C_D_D_FieldUnit@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10237fd0 ??$rtti_cast@UTI_C_D_D_FieldBool@@@@YAPAUTI_C_D_D_FieldBool@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10238040 ??$rtti_cast@UTI_C_D_D_FieldTString@@@@YAPAUTI_C_D_D_FieldTString@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x102380b0 ??$rtti_cast@UTI_C_D_D_FieldTIDString@@@@YAPAUTI_C_D_D_FieldTIDString@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10238120 ??$rtti_cast@UTI_C_D_D_ElementEdit@@@@YAPAUTI_C_D_D_ElementEdit@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10238190 ??$rtti_cast@UTI_C_D_D_ElementGroup@@@@YAPAUTI_C_D_D_ElementGroup@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10238200 ??1?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@UAE@XZ

// FUNCTION: SHH 0x10238300 ?OnHeapSwitch@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@UAEXXZ

// FUNCTION: SHH 0x10238340 ?OnHeapReset@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@UAEXXZ

// FUNCTION: SHH 0x10238bf0 ??0?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10238cc0 ?At@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@QAEAAUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@H@Z

// FUNCTION: SHH 0x10238db0 ?Expand@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@AAEXH@Z

// FUNCTION: SHH 0x10238e50 ?MoveToNewBuffer@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@AAEXXZ

// FUNCTION: SHH 0x10238ed0 ??$Destroy@PAUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@opt@@YAXPAUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@0@Z

// FUNCTION: SHH 0x10238f30 ?At@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@QAEAAUTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@H@Z

// FUNCTION: SHH 0x10239020 ?Erase@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@QAEXPAUTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@0@Z

// FUNCTION: SHH 0x10239130 ?Expand@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@AAEXH@Z

// FUNCTION: SHH 0x102391d0 ?MoveToNewBuffer@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@AAEXXZ

// FUNCTION: SHH 0x10239250 ??$Destroy@PAUTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@opt@@YAXPAUTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@0@Z

// FUNCTION: SHH 0x102392c0 ?At@?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@QAEAAUTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@H@Z

// FUNCTION: SHH 0x102393b0 ?Expand@?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@AAEXH@Z

// FUNCTION: SHH 0x10239450 ?MoveToNewBuffer@?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@AAEXXZ

// FUNCTION: SHH 0x102394d0 ??$Destroy@PAUTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@opt@@YAXPAUTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@0@Z

// FUNCTION: SHH 0x10239530 ?At@?$TArray@UTBoneDebugInfo@@@@QAEAAUTBoneDebugInfo@@H@Z

// FUNCTION: SHH 0x10239620 ?At@?$TArray@UTBoneGroupDebugInfo@@@@QAEAAUTBoneGroupDebugInfo@@H@Z

// FUNCTION: SHH 0x10239710 ?At@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAEAAUTSkeletonBoneGroupsDebugInfo@@H@Z

// FUNCTION: SHH 0x10239800 ??$Destroy@PAUTSkeletonBoneGroupsDebugInfo@@@opt@@YAXPAUTSkeletonBoneGroupsDebugInfo@@0@Z

// FUNCTION: SHH 0x102398b0 ??1?$TArray@UTBoneGroupDebugInfo@@@@UAE@XZ

// FUNCTION: SHH 0x102399b0 ?OnHeapSwitch@?$TArray@UTBoneGroupDebugInfo@@@@UAEXXZ

// FUNCTION: SHH 0x102399f0 ?OnHeapReset@?$TArray@UTBoneGroupDebugInfo@@@@UAEXXZ

// FUNCTION: SHH 0x10239b00 ??$Destroy@PAUTBoneGroupDebugInfo@@@opt@@YAXPAUTBoneGroupDebugInfo@@0@Z

// FUNCTION: SHH 0x10239bb0 ??1?$TArray@UTBoneDebugInfo@@@@UAE@XZ

// FUNCTION: SHH 0x10239cb0 ?OnHeapSwitch@?$TArray@UTBoneDebugInfo@@@@UAEXXZ

// FUNCTION: SHH 0x10239cf0 ?OnHeapReset@?$TArray@UTBoneDebugInfo@@@@UAEXXZ

// FUNCTION: SHH 0x10239e00 ??$Destroy@PAUTBoneDebugInfo@@@opt@@YAXPAUTBoneDebugInfo@@0@Z

// FUNCTION: SHH 0x1023a0a0 ?Add@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1023a130 ?SetAllocLength@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@QAEXH@Z

// FUNCTION: SHH 0x1023a2a0 ?Allocate@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@CAPAUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@H@Z

// FUNCTION: SHH 0x1023a3d0 ?SetAllocLength@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@QAEXH@Z

// FUNCTION: SHH 0x1023a540 ?Allocate@?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@CAPAUTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@H@Z

// FUNCTION: SHH 0x1023a680 ?SetAllocLength@?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@QAEXH@Z

// FUNCTION: SHH 0x1023a7f0 ?Allocate@?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@CAPAUTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@H@Z

// FUNCTION: SHH 0x1023a900 ?Erase@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@QAEXPAUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@0@Z

// FUNCTION: SHH 0x1023a9f0 ??$Add@PBUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@QAEXPBUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@0@Z

// FUNCTION: SHH 0x1023aa30 ?Erase@?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@QAEXPAUTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@0@Z

// FUNCTION: SHH 0x1023ab10 ??4?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1023aea0 ?Reset@?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@QAEXXZ

// FUNCTION: SHH 0x10238490 ??_G?$TArray@UTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102384d0 ??_G?$TArray@UTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10238510 ??_E?$TArray@UTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10238550 ??_G?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10239ac0 ??_G?$TArray@UTBoneGroupDebugInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10239dc0 ??_E?$TArray@UTBoneDebugInfo@@@@UAEPAXI@Z

















































































































































































































































































































































































































































// FUNCTION: SHH 0x10232ce0 ?GetTypeInfo@TI_C_D_D_Base@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10232d10 ?GetParentTypeInfo@TI_C_D_D_Base@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10232d40 ?GetTypeName@TI_C_D_D_Base@@UAEPBDXZ
// FUNCTION: SHH 0x10232d80 ??_ETI_C_D_D_Base@@UAEPAXI@Z
// FUNCTION: SHH 0x10232dc0 ?GetTypeInfo@TI_C_D_D_CommandList@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10232df0 ?IsTypeOf@TI_C_D_D_CommandList@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10232e70 ?GetParentTypeInfo@TI_C_D_D_CommandList@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10232ea0 ?GetTypeName@TI_C_D_D_CommandList@@UAEPBDXZ
// FUNCTION: SHH 0x10232ec0 ??_GTI_C_D_D_CommandList@@UAEPAXI@Z
// FUNCTION: SHH 0x10232f00 ?GetTypeInfo@TI_C_D_D_KeyboardInput@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10232f30 ?IsTypeOf@TI_C_D_D_KeyboardInput@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10232fb0 ?GetParentTypeInfo@TI_C_D_D_KeyboardInput@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10232fe0 ?GetTypeName@TI_C_D_D_KeyboardInput@@UAEPBDXZ
// FUNCTION: SHH 0x10233000 ??_GTI_C_D_D_KeyboardInput@@UAEPAXI@Z
// FUNCTION: SHH 0x10233040 ?GetTypeInfo@TI_C_D_D_Element@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233070 ?GetParentTypeInfo@TI_C_D_D_Element@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102330a0 ?GetTypeName@TI_C_D_D_Element@@UAEPBDXZ
// FUNCTION: SHH 0x102330c0 ??_ETI_C_D_D_Element@@UAEPAXI@Z
// FUNCTION: SHH 0x10233100 ?GetTypeInfo@TI_C_D_D_Field@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233130 ?IsTypeOf@TI_C_D_D_Field@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102331b0 ?GetParentTypeInfo@TI_C_D_D_Field@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102331e0 ?GetTypeName@TI_C_D_D_Field@@UAEPBDXZ
// FUNCTION: SHH 0x10233200 ??_ETI_C_D_D_Field@@UAEPAXI@Z
// FUNCTION: SHH 0x10233240 ?GetTypeInfo@TI_C_D_D_FieldByte@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233270 ?IsTypeOf@TI_C_D_D_FieldByte@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102332f0 ?GetParentTypeInfo@TI_C_D_D_FieldByte@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233320 ?GetTypeName@TI_C_D_D_FieldByte@@UAEPBDXZ
// FUNCTION: SHH 0x10233340 ??_GTI_C_D_D_FieldByte@@UAEPAXI@Z
// FUNCTION: SHH 0x10233380 ?GetTypeInfo@TI_C_D_D_FieldChar@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102333b0 ?IsTypeOf@TI_C_D_D_FieldChar@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10233430 ?GetParentTypeInfo@TI_C_D_D_FieldChar@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233460 ?GetTypeName@TI_C_D_D_FieldChar@@UAEPBDXZ
// FUNCTION: SHH 0x10233480 ??_ETI_C_D_D_FieldChar@@UAEPAXI@Z
// FUNCTION: SHH 0x102334c0 ?GetTypeInfo@TI_C_D_D_FieldUshort@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102334f0 ?IsTypeOf@TI_C_D_D_FieldUshort@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10233570 ?GetParentTypeInfo@TI_C_D_D_FieldUshort@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102335a0 ?GetTypeName@TI_C_D_D_FieldUshort@@UAEPBDXZ
// FUNCTION: SHH 0x102335c0 ??_GTI_C_D_D_FieldUshort@@UAEPAXI@Z
// FUNCTION: SHH 0x10233600 ?GetTypeInfo@TI_C_D_D_FieldSshort@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233630 ?IsTypeOf@TI_C_D_D_FieldSshort@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102336b0 ?GetParentTypeInfo@TI_C_D_D_FieldSshort@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102336e0 ?GetTypeName@TI_C_D_D_FieldSshort@@UAEPBDXZ
// FUNCTION: SHH 0x10233700 ??_GTI_C_D_D_FieldSshort@@UAEPAXI@Z
// FUNCTION: SHH 0x10233740 ?GetTypeInfo@TI_C_D_D_FieldUlong@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233770 ?IsTypeOf@TI_C_D_D_FieldUlong@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102337f0 ?GetParentTypeInfo@TI_C_D_D_FieldUlong@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233820 ?GetTypeName@TI_C_D_D_FieldUlong@@UAEPBDXZ
// FUNCTION: SHH 0x10233840 ??_ETI_C_D_D_FieldUlong@@UAEPAXI@Z
// FUNCTION: SHH 0x10233880 ?GetTypeInfo@TI_C_D_D_FieldSlong@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102338b0 ?IsTypeOf@TI_C_D_D_FieldSlong@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10233930 ?GetParentTypeInfo@TI_C_D_D_FieldSlong@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233960 ?GetTypeName@TI_C_D_D_FieldSlong@@UAEPBDXZ
// FUNCTION: SHH 0x10233980 ??_ETI_C_D_D_FieldSlong@@UAEPAXI@Z
// FUNCTION: SHH 0x102339c0 ?GetTypeInfo@TI_C_D_D_FieldUint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102339f0 ?IsTypeOf@TI_C_D_D_FieldUint@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10233a70 ?GetParentTypeInfo@TI_C_D_D_FieldUint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233aa0 ?GetTypeName@TI_C_D_D_FieldUint@@UAEPBDXZ
// FUNCTION: SHH 0x10233ac0 ??_GTI_C_D_D_FieldUint@@UAEPAXI@Z
// FUNCTION: SHH 0x10233b00 ?GetTypeInfo@TI_C_D_D_FieldSint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233b30 ?IsTypeOf@TI_C_D_D_FieldSint@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10233bb0 ?GetParentTypeInfo@TI_C_D_D_FieldSint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233be0 ?GetTypeName@TI_C_D_D_FieldSint@@UAEPBDXZ
// FUNCTION: SHH 0x10233c00 ??_ETI_C_D_D_FieldSint@@UAEPAXI@Z
// FUNCTION: SHH 0x10233c50 ?GetTypeInfo@TI_C_D_D_FieldInt@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233c80 ?IsTypeOf@TI_C_D_D_FieldInt@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10233d00 ?GetParentTypeInfo@TI_C_D_D_FieldInt@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233d30 ?GetTypeName@TI_C_D_D_FieldInt@@UAEPBDXZ
// FUNCTION: SHH 0x10233d50 ??_GTI_C_D_D_FieldInt@@UAEPAXI@Z
// FUNCTION: SHH 0x10233da0 ?GetTypeInfo@TI_C_D_D_FieldTFlags@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233dd0 ?IsTypeOf@TI_C_D_D_FieldTFlags@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10233e50 ?GetParentTypeInfo@TI_C_D_D_FieldTFlags@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233e80 ?GetTypeName@TI_C_D_D_FieldTFlags@@UAEPBDXZ
// FUNCTION: SHH 0x10233ea0 ??_GTI_C_D_D_FieldTFlags@@UAEPAXI@Z
// FUNCTION: SHH 0x10233ef0 ?GetTypeInfo@TI_C_D_D_FieldPlong@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233f20 ?IsTypeOf@TI_C_D_D_FieldPlong@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10233fa0 ?GetParentTypeInfo@TI_C_D_D_FieldPlong@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10233fd0 ?GetTypeName@TI_C_D_D_FieldPlong@@UAEPBDXZ
// FUNCTION: SHH 0x10233ff0 ??_GTI_C_D_D_FieldPlong@@UAEPAXI@Z
// FUNCTION: SHH 0x10234040 ?GetTypeInfo@TI_C_D_D_FieldFloat@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234070 ?IsTypeOf@TI_C_D_D_FieldFloat@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102340f0 ?GetParentTypeInfo@TI_C_D_D_FieldFloat@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234120 ?GetTypeName@TI_C_D_D_FieldFloat@@UAEPBDXZ
// FUNCTION: SHH 0x10234140 ??_GTI_C_D_D_FieldFloat@@UAEPAXI@Z
// FUNCTION: SHH 0x10234190 ?GetTypeInfo@TI_C_D_D_FieldDouble@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102341c0 ?IsTypeOf@TI_C_D_D_FieldDouble@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10234240 ?GetParentTypeInfo@TI_C_D_D_FieldDouble@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234270 ?GetTypeName@TI_C_D_D_FieldDouble@@UAEPBDXZ
// FUNCTION: SHH 0x10234290 ??_GTI_C_D_D_FieldDouble@@UAEPAXI@Z
// FUNCTION: SHH 0x102342e0 ?GetTypeInfo@TI_C_D_D_FieldUnit@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234310 ?IsTypeOf@TI_C_D_D_FieldUnit@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10234390 ?GetParentTypeInfo@TI_C_D_D_FieldUnit@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102343c0 ?GetTypeName@TI_C_D_D_FieldUnit@@UAEPBDXZ
// FUNCTION: SHH 0x102343e0 ??_GTI_C_D_D_FieldUnit@@UAEPAXI@Z
// FUNCTION: SHH 0x10234430 ?GetTypeInfo@TI_C_D_D_FieldBool@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234460 ?IsTypeOf@TI_C_D_D_FieldBool@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102344e0 ?GetParentTypeInfo@TI_C_D_D_FieldBool@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234510 ?GetTypeName@TI_C_D_D_FieldBool@@UAEPBDXZ
// FUNCTION: SHH 0x10234530 ??_GTI_C_D_D_FieldBool@@UAEPAXI@Z
// FUNCTION: SHH 0x10234580 ?GetTypeInfo@TI_C_D_D_FieldTString@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102345b0 ?IsTypeOf@TI_C_D_D_FieldTString@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10234630 ?GetParentTypeInfo@TI_C_D_D_FieldTString@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234660 ?GetTypeName@TI_C_D_D_FieldTString@@UAEPBDXZ
// FUNCTION: SHH 0x10234680 ??_ETI_C_D_D_FieldTString@@UAEPAXI@Z
// FUNCTION: SHH 0x102346d0 ?GetTypeInfo@TI_C_D_D_FieldTIDString@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234700 ?IsTypeOf@TI_C_D_D_FieldTIDString@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10234780 ?GetParentTypeInfo@TI_C_D_D_FieldTIDString@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102347b0 ?GetTypeName@TI_C_D_D_FieldTIDString@@UAEPBDXZ
// FUNCTION: SHH 0x102347d0 ??_ETI_C_D_D_FieldTIDString@@UAEPAXI@Z
// FUNCTION: SHH 0x10234820 ?GetTypeInfo@TI_C_D_D_ElementEdit@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234850 ?GetParentTypeInfo@TI_C_D_D_ElementEdit@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234880 ?GetTypeName@TI_C_D_D_ElementEdit@@UAEPBDXZ
// FUNCTION: SHH 0x102348a0 ??_GTI_C_D_D_ElementEdit@@UAEPAXI@Z
// FUNCTION: SHH 0x10234db0 ?GetTypeInfo@TI_C_D_D_ElementGroup@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234de0 ?IsTypeOf@TI_C_D_D_ElementGroup@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10234e60 ?GetParentTypeInfo@TI_C_D_D_ElementGroup@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10234e90 ?GetTypeName@TI_C_D_D_ElementGroup@@UAEPBDXZ
// FUNCTION: SHH 0x10234f60 ??_GTI_C_D_D_ElementGroup@@UAEPAXI@Z
// FUNCTION: SHH 0x10235320 ?GetTypeInfo@TI_C_D_D_ElementToggle@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10235350 ?IsTypeOf@TI_C_D_D_ElementToggle@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102353d0 ?GetParentTypeInfo@TI_C_D_D_ElementToggle@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10235400 ?GetTypeName@TI_C_D_D_ElementToggle@@UAEPBDXZ
// FUNCTION: SHH 0x10235420 ??_ETI_C_D_D_ElementToggle@@UAEPAXI@Z
// FUNCTION: SHH 0x10235510 ?GetTypeInfo@TI_C_D_D_ElementToggleFlags@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10235540 ?IsTypeOf@TI_C_D_D_ElementToggleFlags@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102355c0 ?GetParentTypeInfo@TI_C_D_D_ElementToggleFlags@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102355f0 ?GetTypeName@TI_C_D_D_ElementToggleFlags@@UAEPBDXZ
// FUNCTION: SHH 0x10235610 ??_GTI_C_D_D_ElementToggleFlags@@UAEPAXI@Z
// FUNCTION: SHH 0x10235650 ??1TI_C_D_D_ElementToggleFlags@@UAE@XZ
// FUNCTION: SHH 0x10235820 ?GetTypeInfo@TI_C_D_D_ElementToggleFlagsByte@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10235850 ?IsTypeOf@TI_C_D_D_ElementToggleFlagsByte@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102358d0 ?GetParentTypeInfo@TI_C_D_D_ElementToggleFlagsByte@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10235900 ?GetTypeName@TI_C_D_D_ElementToggleFlagsByte@@UAEPBDXZ
// FUNCTION: SHH 0x10235920 ??_GTI_C_D_D_ElementToggleFlagsByte@@UAEPAXI@Z
// FUNCTION: SHH 0x10235960 ??1TI_C_D_D_ElementToggleFlagsByte@@UAE@XZ
// FUNCTION: SHH 0x10235b30 ?GetTypeInfo@TI_C_D_D_ElementToggleEnum@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10235b60 ?IsTypeOf@TI_C_D_D_ElementToggleEnum@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10235be0 ?GetParentTypeInfo@TI_C_D_D_ElementToggleEnum@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10235c10 ?GetTypeName@TI_C_D_D_ElementToggleEnum@@UAEPBDXZ
// FUNCTION: SHH 0x10235c30 ??_GTI_C_D_D_ElementToggleEnum@@UAEPAXI@Z
// FUNCTION: SHH 0x10235c70 ??1TI_C_D_D_ElementToggleEnum@@UAE@XZ
// FUNCTION: SHH 0x10235e30 ?GetTypeInfo@TInteractiveConsoleDebugDisplay@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10235e60 ?GetParentTypeInfo@TInteractiveConsoleDebugDisplay@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10235e90 ?GetTypeName@TInteractiveConsoleDebugDisplay@@UAEPBDXZ
// FUNCTION: SHH 0x10235eb0 ??_GTInteractiveConsoleDebugDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x10235ef0 ??1TI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@QAE@XZ
// FUNCTION: SHH 0x10235f10 ??1TI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@QAE@XZ
// FUNCTION: SHH 0x10235f30 ??1TI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@QAE@XZ

// FUNCTION: SHH 0x1023a2f0 ??$UninitializedCopy@PAUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@PAU12@@opt@@YAXPAUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@00@Z
// FUNCTION: SHH 0x1023a590 ??$UninitializedCopy@PAUTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@PAU12@@opt@@YAXPAUTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@00@Z
// FUNCTION: SHH 0x1023a840 ??$UninitializedCopy@PAUTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@PAU12@@opt@@YAXPAUTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@00@Z
// FUNCTION: SHH 0x1023abf0 ??$MoveOpt@PAUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@PAU12@@detail@opt@@YAXPAUTI_C_D_D_LineEntry@TInteractiveConsoleDebugDisplay@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1023ace0 ??$MoveOpt@PAUTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@PAU12@@detail@opt@@YAXPAUTI_C_D_D_ErrorMessage@TInteractiveConsoleDebugDisplay@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1023add0 ??$MoveOpt@PAUTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@PAU12@@detail@opt@@YAXPAUTI_C_D_D_Line@TInteractiveConsoleDebugDisplay@@00U?$IsPODTag@$0A@@01@@Z
