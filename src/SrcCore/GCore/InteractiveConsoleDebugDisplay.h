#ifndef INTERACTIVECONSOLEDEBUGDISPLAY_H
#define INTERACTIVECONSOLEDEBUGDISPLAY_H

#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../Slayer/Standard/StdColor.h"
#include "../../Slayer/Standard/StdDynArray.h"

struct TColor;
struct TIDString;
struct TI_C_D_D_Base;
struct TI_C_D_D_Element;
struct TI_C_D_D_ElementGroup;
struct TI_C_D_D_Field;
struct TInteractiveConsoleDebugDisplay;
struct TRectangle;
struct TString;
struct TTypeInfoPrim;
struct TVector2;













struct TI_C_D_D_Base : public TRTTI
{
protected:
	TInteractiveConsoleDebugDisplay* m_pMaster; /* +0x004 */
	bool m_bAllreadyAddedToGroup; /* +0x008 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_Base, TRTTI)
	TI_C_D_D_Base(TInteractiveConsoleDebugDisplay* pMaster);
	TI_C_D_D_Base(TI_C_D_D_Base& other);
	TI_C_D_D_Base& operator=(TI_C_D_D_Base& other);
	virtual ~TI_C_D_D_Base(); // override
	TInteractiveConsoleDebugDisplay* GetMasterDisplay() const { return m_pMaster; }
	virtual void SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster); // vtbl slot 5
	void AddToGroup() { ASSERT(!m_bAllreadyAddedToGroup); m_bAllreadyAddedToGroup = true; }
	static bool sm_fieldUpdated;
protected:
	void SetGoToNextElement(bool bGoToNextElement) const;
	bool GoToNextElement() const;
	void SetGoToPreviousElement(bool bGoToPreviousElement) const;
	bool GoToPreviousElement() const;
	const TArray<unsigned char>& GetInputStreams() const;
	void SetInputHasBeenUsed(bool bInputUsed) const;
	virtual bool HasInputBeenUsed() const; // vtbl slot 6
	void SetIgnoreInput(const bool bIgnoreInput);
	bool GetIgnoreInput() const;
	TI_C_D_D_Element* GetMasterDisplayFocusElement() const;
	void StartDisplayAll();
	void ErrorMessage(const TString&, int);
	virtual void CopyThis(TI_C_D_D_Base* other); // vtbl slot 7

}; // sizeof 0xC

struct TI_C_D_D_CommandList : public TI_C_D_D_Base
{
protected:
	TArray<unsigned char> m_dCommands; /* +0x00C */
	TArray<int> m_dKeys; /* +0x02C */
	bool m_bEnabled; /* +0x04C */
	bool m_bAndCommands; /* +0x04D */
	int m_commandThrottle; /* +0x050 */
	int m_commandThrottleTimer; /* +0x054 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_CommandList, TI_C_D_D_Base)
	TI_C_D_D_CommandList(TInteractiveConsoleDebugDisplay* pMaster = NULL);
	TI_C_D_D_CommandList(TI_C_D_D_CommandList& other);
	virtual ~TI_C_D_D_CommandList(); // override
	TI_C_D_D_CommandList& operator=(TI_C_D_D_CommandList& other);
	bool On(bool bInputUsed);
	bool Held(bool bInputUsed);
	void AddCommand(const unsigned char& command);
	void AddCommand(const int key);
	void RemoveCommand(const unsigned char&);
	void RemoveCommand(const int);
	void Reset();
	void SetEnabled(bool enabled) { m_bEnabled = enabled; }
	bool Enabled() const;
	void SetAndCommands(bool bAndCommand) { m_bAndCommands = bAndCommand; }
	bool GetAndCommands() const;
	void SetHoldThrottle(int commandThrottle);
	int GetHoldThrottle();
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x58

struct TI_C_D_D_KeyboardInput : public TI_C_D_D_Base
{
protected:
	TArray<int> m_dExcludedKeys; /* +0x00C */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_KeyboardInput, TI_C_D_D_Base)
	TI_C_D_D_KeyboardInput(TInteractiveConsoleDebugDisplay* pMaster);
	TI_C_D_D_KeyboardInput(TI_C_D_D_KeyboardInput& other);
	TI_C_D_D_KeyboardInput& operator=(TI_C_D_D_KeyboardInput& other);
	virtual ~TI_C_D_D_KeyboardInput(); // override
	bool GetInput(TString& input, int inputPlacement, bool bUseInput);
	void ExcludeKey(int);
	void ExcludeKey(const char key);
	void Reset();
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x2C

struct TI_C_D_D_Element : public TI_C_D_D_Base
{
protected:
	int m_indent; /* +0x00C */
	bool m_bCanHaveFocus; /* +0x010 */
	bool m_bFocus; /* +0x011 */
	TString m_text; /* +0x014 */
	TString m_focusPrefix; /* +0x018 */
	TColor m_color; /* +0x01C */
	bool m_bDrawFocusPrefix; /* +0x020 */
	bool m_bDrawThis; /* +0x021 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_Element, TI_C_D_D_Base)
	TI_C_D_D_Element(TInteractiveConsoleDebugDisplay* pMaster);
	TI_C_D_D_Element(TI_C_D_D_Element& other);
	TI_C_D_D_Element& operator=(TI_C_D_D_Element& other);
	virtual ~TI_C_D_D_Element(); // override
	virtual bool Init(); // vtbl slot 8
	virtual void Tick(); // vtbl slot 9
	void SetFocus(bool bFocus) { m_bFocus = bFocus && m_bCanHaveFocus; }
	bool GetFocus() const;
	void SetIndent(int indent) { m_indent = indent; UpdateIndent(); }
	int GetIndent() const;
	void SetText(const char* text) { m_text.Set(text); }
	void SetText(const TString& text) { m_text = text; }
	const TString& GetText() const { return m_text; }
	void SetColor(const TColor& color) { m_color = color; }
	const TColor& GetColor() const;
	virtual void SetFocusPrefix(const TString& focusPrefix); // vtbl slot 10
	const TString& GetFocusPrefix() const;
	bool GetDrawFocusPrefix() const;
	void SetDrawFocusPrefix(bool bDrawFocusPrefix);
	bool GetCanHaveFocus() const { return m_bCanHaveFocus; }
	void SetCanHaveFocus(bool bCanHaveFocus) { m_bCanHaveFocus = bCanHaveFocus; }
	bool GetDrawThis() const;
	void SetDrawThis(bool bDrawThis);
	virtual int GetNumberOfLines() const; // vtbl slot 11
	virtual TI_C_D_D_Element* GetFocusElement(); // vtbl slot 12
	static void SetStandardKeyboardInput(TI_C_D_D_Element* group);
	static void SetStandardControllerInput(TI_C_D_D_Element* group);
	static void SetStandardPrefixAndColor(TI_C_D_D_Element* group);
	static void SetStandard(TI_C_D_D_Element* group, bool bUseController);
protected:
	virtual void UpdateIndent(); // vtbl slot 13
	virtual void CopyThis(TI_C_D_D_Base* other); // override
	void DrawSameLine() const;
	void EndDrawSameLine() const;
	bool DrawLine(const TString& text, const int indent, const TColor& color, bool bDrawSameLine);
	int GetMaxNumberOfLines();
}; // sizeof 0x24

struct TI_C_D_D_Field : public TI_C_D_D_Base
{
protected:
	TString m_fieldName; /* +0x00C */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_Field, TI_C_D_D_Base)
	TI_C_D_D_Field(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName);
	TI_C_D_D_Field(TI_C_D_D_Field& other);
	TI_C_D_D_Field& operator=(TI_C_D_D_Field& other);
	virtual ~TI_C_D_D_Field(); // override
	virtual void GetFieldToString(TString&) const = 0; // vtbl slot 8
	virtual void SetField(const TString&) = 0; // vtbl slot 9
	virtual void ValueTickUp(); // vtbl slot 10
	virtual void ValueTickDown(); // vtbl slot 11
	const TString& GetFieldName() const { return m_fieldName; }
	static void RemoveTrailingZeros(TString& number);
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x10

struct TInteractiveConsoleDebugDisplay : public TConsoleDebugDisplay
{
	friend struct TI_C_D_D_Base;
	friend struct TI_C_D_D_Element;
	struct TI_C_D_D_ErrorMessage
	{
		int m_numberOfTicks; /* +0x000 */
		int m_counter; /* +0x004 */
		TString m_message; /* +0x008 */

	}; // sizeof 0xC
	struct TI_C_D_D_LineEntry
	{
		TString m_text; /* +0x000 */
		TColor m_color; /* +0x004 */

	}; // sizeof 0x8
	struct TI_C_D_D_Line
	{
		TArray<TInteractiveConsoleDebugDisplay::TI_C_D_D_LineEntry> m_dEntries; /* +0x000 */

	}; // sizeof 0x20
protected:
	TI_C_D_D_ElementGroup* m_pMainGroup; /* +0x010 */
	TVector2 m_position; /* +0x014 */
	int m_maxNumberOfLines; /* +0x01C */
	int m_maxLineLength; /* +0x020 */
	TArray<TInteractiveConsoleDebugDisplay::TI_C_D_D_ErrorMessage> m_dErrorMessages; /* +0x024 */
	TArray<TInteractiveConsoleDebugDisplay::TI_C_D_D_Line> m_dLines; /* +0x044 */
	int m_currentLine; /* +0x064 */
	DBGALIGN m_align; /* +0x068 */
	unsigned char m_playerInputStream; /* +0x06C */
	TArray<unsigned char> m_dInputStreams; /* +0x070 */
	bool m_bInited; /* +0x090 */
	bool m_bLockInput; /* +0x091 */
	bool m_bInputUsed; /* +0x092 */
	int m_startScroll; /* +0x094 */
	bool m_bGoToNextElement; /* +0x098 */
	bool m_bGoToPreviousElement; /* +0x099 */
	bool m_bDrawSameLine; /* +0x09A */
	bool m_bIgnoreInput; /* +0x09B */
	bool m_bUseControllerInput; /* +0x09C */
	TInteractiveConsoleDebugDisplay::TI_C_D_D_LineEntry m_secondaryTitle; /* +0x0A0 */
	bool m_bDrawSecondaryTitle; /* +0x0A8 */
	bool m_bDrawText; /* +0x0A9 */
	bool m_bDynamicResize; /* +0x0AA */
public:
	RTTI_DECLARE_NO_ID(TInteractiveConsoleDebugDisplay, TConsoleDebugDisplay)
	TInteractiveConsoleDebugDisplay();
	virtual ~TInteractiveConsoleDebugDisplay(); // override
	virtual void Show(); // override
	virtual void Hide(); // override
	virtual void CreateMainGroup(TI_C_D_D_ElementGroup* pMainGroup); // vtbl slot 12
	virtual void DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent); // override
	virtual void Reset(); // vtbl slot 13
	void SetLockInput(bool bLockInput);
	bool GetLockInput() const;
	int GetMaxNumberOfLines() const { return m_maxNumberOfLines; }
	void SetMaxNumberOfLines(int maxNumberOfLines);
	int GetMaxCharactersPerLine() const;
	void SetMaxCharactersPerLine(int maxCharactersPerLine);
	const TVector2& GetWindowPosition() const;
	void SetWindowPosition(const TVector2& windowPosition);
	const DBGALIGN& GetWindowAlignment() const;
	void SetWindowAlignment(const DBGALIGN&);
	void AddElementToMainGroup(TI_C_D_D_Element* element);
	void ErrorMessage(const TString& errorMessage, int numberOfTicks);
	bool DisplayingError() { return m_dErrorMessages.Length() > 0; }
	virtual void SetFocus(bool bFocus); // vtbl slot 14
	void SetMainGroupCollapsed(bool bCollapsed);
	void SetMainGroupCollapsable(bool bCollapsable);
	const TString& GetDisplayName();
	void SetDisplayName(const TString& name);
	void AddSecondaryTitle(const TString& secondaryTitle, const TColor& color);
	const TString& GetSecondaryTitle();
	void SetDrawSecondaryTitle(bool bDrawSecondaryTitle);
	bool GetDrawSecondaryTitle();
	void SetDrawText(bool bDrawText);
	bool GetDrawText();
	void SetStyle(unsigned int ulStyle);
	void SetDynamicResize(bool);
	bool GetDynamicResize();
protected:
	bool DrawLine(const TString& text, const int indent, const TColor& color, bool bDrawSameLine);
	void StartDisplayAll() { m_startScroll = m_dLines.Length(); }
	void DrawSameLine() { m_bDrawSameLine = true; }
	void EndDrawSameLine() { m_bDrawSameLine = false; }
	virtual bool Init(); // vtbl slot 15
	virtual void SetInputHasBeenUsed(const bool bInputUsed); // vtbl slot 16
	virtual bool HasInputBeenUsed() const; // vtbl slot 17
	void SetIgnoreInput(const bool bIgnoreInput) { m_bIgnoreInput = bIgnoreInput; m_bInputUsed = bIgnoreInput; }
	bool GetIgnoreInput() const;
	void SetGoToNextElement(bool bGoToNextElement) { m_bGoToNextElement = bGoToNextElement; }
	bool GoToNextElement() const { return m_bGoToNextElement; }
	void SetGoToPreviousElement(bool bGoToPreviousElement) { m_bGoToPreviousElement = bGoToPreviousElement; }
	bool GoToPreviousElement() const { return m_bGoToPreviousElement; }
	TI_C_D_D_Element* GetFocusElement() const;
	virtual void DrawDebugInfoResizeThis(const TRectangle& rectangle, const TVector2& textExtent); // vtbl slot 18
	virtual void DrawDebugInfoResetParams(); // vtbl slot 19
	virtual void DrawDebugInfoTickMainGroup(); // vtbl slot 20
	virtual void DrawDebugInfoLines(const TRectangle& rectangle, const TVector2& textExtent); // vtbl slot 21
	virtual void DrawDebugInfoErrorMessages(const TRectangle& rectangle, const TVector2& textExtent); // vtbl slot 22
	const TArray<unsigned char>& GetInputStreams() const { return m_dInputStreams; }
}; // sizeof 0xAC

struct TBoneGroupConsoleDisplay : public TInteractiveConsoleDebugDisplay
{
	RTTI_DECLARE_NO_ID(TBoneGroupConsoleDisplay, TInteractiveConsoleDebugDisplay)
	virtual void Show(); // override

}; // sizeof 0xAC

struct TI_C_D_D_ElementEdit : public TI_C_D_D_Element
{
protected: friend struct TInGameSequenceEditor;
	TArray<TI_C_D_D_Field *> m_dUserFields; /* +0x024 */
	bool m_bEditing; /* +0x044 */
	TI_C_D_D_CommandList m_startEditCommands; /* +0x048 */
	TI_C_D_D_CommandList m_endEditCommands; /* +0x0A0 */
	TI_C_D_D_CommandList m_cancelEditCommands; /* +0x0F8 */
	TI_C_D_D_CommandList m_upCommands; /* +0x150 */
	TI_C_D_D_CommandList m_downCommands; /* +0x1A8 */
	TI_C_D_D_CommandList m_inputScrollRightCommands; /* +0x200 */
	TI_C_D_D_CommandList m_inputScrollLeftCommands; /* +0x258 */
	TI_C_D_D_CommandList m_selectInputCommands; /* +0x2B0 */
	TI_C_D_D_KeyboardInput m_keyboard; /* +0x308 */
	int m_spacing; /* +0x334 */
	int m_focus; /* +0x338 */
	TString m_editText; /* +0x33C */
	TColor m_editColor; /* +0x340 */
	TString m_editPrefix; /* +0x344 */
	TString m_cursor; /* +0x348 */
	int m_cursorPosition; /* +0x34C */
	int m_beginningOfUserSelection; /* +0x350 */
	bool m_bUserSelectedText; /* +0x354 */
	TI_C_D_D_CommandList m_backspace; /* +0x358 */
	bool m_bDrawParent; /* +0x3B0 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_ElementEdit, TI_C_D_D_Element)
	TI_C_D_D_ElementEdit(TInteractiveConsoleDebugDisplay* pMaster);
	TI_C_D_D_ElementEdit(TI_C_D_D_ElementEdit& other);
	TI_C_D_D_ElementEdit& operator=(TI_C_D_D_ElementEdit& other);
	virtual ~TI_C_D_D_ElementEdit(); // override
	virtual void Tick(); // override
	void AddStartCommand(const unsigned char& startCommand);
	void AddStartCommand(const int startCommand);
	void AddEndCommand(const unsigned char&);
	void AddEndCommand(const int endCommand);
	void AddCancelCommand(const unsigned char&);
	void AddCancelCommand(const int cancelCommand);
	void AddUpCommand(const unsigned char& upCommand);
	void AddUpCommand(const int upCommand);
	void AddDownCommand(const unsigned char& downCommand);
	void AddDownCommand(const int downCommand);
	void AddScrollRightCommand(const unsigned char&);
	void AddScrollRightCommand(const int rightCommand);
	void AddScrollLeftCommand(const unsigned char&);
	void AddScrollLeftCommand(const int leftCommand);
	void AddSelectInputCommand(const unsigned char&);
	void AddSelectInputCommand(const int selectInputCommand);
	void RemoveStartCommand(const unsigned char&);
	void RemoveStartCommand(const int);
	void RemoveEndCommand(const unsigned char&);
	void RemoveEndCommand(const int);
	void RemoveCancelCommand(const unsigned char&);
	void RemoveCancelCommand(const int);
	void RemoveUpCommand(const unsigned char&);
	void RemoveUpCommand(const int);
	void RemoveDownCommand(const unsigned char&);
	void RemoveDownCommand(const int);
	void RemoveScrollRightCommand(const unsigned char&);
	void RemoveScrollRightCommand(const int);
	void RemoveScrollLeftCommand(const unsigned char&);
	void RemoveScrollLeftCommand(const int);
	void RemoveSelectInputCommand(const unsigned char&);
	void RemoveSelectInputCommand(const int);
	void ExcludeKey(int);
	void ExcludeKey(const char);
	bool Editing() const;
	void AddField(TI_C_D_D_Field* field);
	void DeleteField(const TString& fieldName);
	void DeleteField(TI_C_D_D_Field* field);
	void DeleteAllFields();
	int GetNumberOfFields();
	void SetSpacing(int spacing) { m_spacing = spacing; }
	int GetSpacing() const;
	const TColor& GetEditColor() const;
	void SetEditColor(const TColor& editColor) { m_editColor = editColor; }
	const TString& GetEditPrefix() const;
	void SetEditPrefix(const TString& editPrefix) { m_editPrefix = editPrefix; UpdateIndent(); }
	virtual void SetIndent(int indent); // vtbl slot 14
	void SetCursor(const TString& cursor) { m_cursor = cursor; }
	const TString& GetCursor() const;
	void EnableEdit(bool enable);
	bool EditEnabled() const;
	virtual void SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster); // override
	virtual int GetNumberOfLines() const; // override
	void ValueTickUpFocusElement();
	void ValueTickDownFocusElement();
	static void SetStandardKeyboardInput(TI_C_D_D_ElementEdit* group);
	static void SetStandardControllerInput(TI_C_D_D_ElementEdit* group);
	static void SetStandardPrefixAndColor(TI_C_D_D_ElementEdit* group);
	static void SetStandard(TI_C_D_D_ElementEdit* group, bool bUseController);
	void DrawTitle(bool bDrawTitle);
	bool GetDrawTitle();
protected:
	virtual void UpdateIndent(); // override
	virtual void CopyThis(TI_C_D_D_Base* other); // override
	virtual void TickDoInput(); // vtbl slot 15
	virtual void TickDrawFields(); // vtbl slot 16

}; // sizeof 0x3B4

struct TI_C_D_D_ElementGroup : public TI_C_D_D_Element
{
protected:
	TArray<TI_C_D_D_Element *> m_dpElements; /* +0x024 */
	int m_focus; /* +0x044 */
	TI_C_D_D_CommandList m_upCommands; /* +0x048 */
	TI_C_D_D_CommandList m_downCommands; /* +0x0A0 */
	TI_C_D_D_CommandList m_collapseCommands; /* +0x0F8 */
	TI_C_D_D_CommandList m_expandCommands; /* +0x150 */
	int m_elementIndent; /* +0x1A8 */
	TString m_collapsedPrefix; /* +0x1AC */
	TString m_expandedPrefix; /* +0x1B0 */
	bool m_bCollapsable; /* +0x1B4 */
	bool m_bCollapsed; /* +0x1B5 */
	bool m_bUseFocusPrefixForAll; /* +0x1B6 */
	bool m_bDrawParent; /* +0x1B7 */
	TString m_filterString; /* +0x1B8 */
	bool (*m_pFilterByStringFunction)(TI_C_D_D_Element*, const TString&); /* +0x1BC */
	bool (*m_pFilterByFunction)(TI_C_D_D_Element*); /* +0x1C0 */
	TI_C_D_D_KeyboardInput m_keyboard; /* +0x1C4 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_ElementGroup, TI_C_D_D_Element)
	TI_C_D_D_ElementGroup(TInteractiveConsoleDebugDisplay* pMaster, const TString& title);
	TI_C_D_D_ElementGroup(TI_C_D_D_ElementGroup& other);
	TI_C_D_D_ElementGroup& operator=(TI_C_D_D_ElementGroup& other);
	virtual ~TI_C_D_D_ElementGroup(); // override
	virtual bool Init(); // override
	virtual void AddElement(TI_C_D_D_Element* element); // vtbl slot 14
	void DeleteElement(TI_C_D_D_Element*);
	void DeleteAllElements();
	virtual void Tick(); // override
	void SetElementIndent(int elementIndent);
	int GetElementIndent() const;
	const TString& GetCollapsedPrefix() const;
	void SetCollapsedPrefix(const TString& collapsedPrefix) { m_collapsedPrefix = collapsedPrefix; UpdateIndent(); }
	const TString& GetExpandedPrefix() const;
	void SetExpandedPrefix(const TString& expandedPrefix) { m_expandedPrefix = expandedPrefix; UpdateIndent(); }
	bool IsCollabsable() const;
	void SetCollapsable(const bool collapsable);
	bool IsCollapsed() const;
	void SetCollapsed(bool collapse);
	void SetColorForAllElement(const TColor& color);
	void SetFocusPrefixForAll(const TString& focusPrefix);
	void SetUseFocusPrefixForAll(bool bUseFocusPrefixForAll) { m_bUseFocusPrefixForAll = bUseFocusPrefixForAll; }
	bool GetUseFocusPrefixForAll() const;
	void AddUpCommand(const unsigned char& upCommand);
	void AddUpCommand(const int upCommand);
	void AddDownCommand(const unsigned char& downCommand);
	void AddDownCommand(const int downCommand);
	void AddCollapseCommand(const unsigned char& collapseCommand);
	void AddCollapseCommand(const int collapseCommand);
	void AddExpandCommand(const unsigned char& expandCommand);
	void AddExpandCommand(const int expandCommand);
	void RemoveUpCommand(const unsigned char&);
	void RemoveUpCommand(const int);
	void RemoveDownCommand(const unsigned char&);
	void RemoveDownCommand(const int);
	void RemoveCollapseCommand(const unsigned char&);
	void RemoveCollapseCommand(const int);
	void RemoveExpandCommand(const unsigned char&);
	void RemoveExpandCommand(const int);
	virtual TI_C_D_D_Element* GetFocusElement(); // override
	void SetFocusElement(const TI_C_D_D_Element* pElement);
	virtual void SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster); // override
	virtual int GetNumberOfLines() const; // override
	int GetNumberOfElements() const;
	static void SetStandardKeyboardInput(TI_C_D_D_ElementGroup* group);
	static void SetStandardControllerInput(TI_C_D_D_ElementGroup* group);
	static void SetStandardPrefixAndColor(TI_C_D_D_ElementGroup* group);
	static void SetStandard(TI_C_D_D_ElementGroup* group, bool bUseController);
	void DrawTitle(bool bDrawTitle);
	bool GetDrawTitle();
	void SortElements(int (*pComparisionFunction)(TI_C_D_D_Element* const*, TI_C_D_D_Element* const*));
	void SetFilter(bool (*pFilterByStringFunction)(TI_C_D_D_Element*, const TString&));
	void SetFilter(bool (*)(TI_C_D_D_Element*));
	static int SortElementsByTextField(TI_C_D_D_Element* const* e1, TI_C_D_D_Element* const* e2);
	static bool FilterElementsByTextField(TI_C_D_D_Element* pElement, const TString& partialString);
protected:
	virtual void UpdateIndent(); // override
	virtual void CopyThis(TI_C_D_D_Base* other); // override
	virtual bool TickCollapsedOrNoElementsInput(); // vtbl slot 15
	virtual void TickDoInput(); // vtbl slot 16
	virtual void TickDoFilter(); // vtbl slot 17
	virtual void TickDrawElements(); // vtbl slot 18

}; // sizeof 0x1F0

struct TI_C_D_D_ElementToggle : public TI_C_D_D_Element
{
protected: friend struct TInGameSequenceEditor;
	TI_C_D_D_CommandList m_toggleCommand; /* +0x024 */
	bool& m_on; /* +0x07C */
	bool m_bDisplayFieldValue; /* +0x080 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_ElementToggle, TI_C_D_D_Element)
	TI_C_D_D_ElementToggle(TInteractiveConsoleDebugDisplay* pMaster, const TString& name, bool& toggle);
	virtual ~TI_C_D_D_ElementToggle() {}
	virtual void Tick(); // override
	virtual void SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster); // override
	void AddToggleCommand(const unsigned char& toggleCommand);
	void AddToggleCommand(const int toggleCommand);
	void RemoveToggleCommand(const unsigned char&);
	void RemoveToggleCommand(const int);
	void SetDisplayFieldValue(bool bDisplayFieldValue);
	bool GetDisplayFieldValue() const;
	static void SetStandardKeyboardInput(TI_C_D_D_ElementToggle* toggle);
	static void SetStandardControllerInput(TI_C_D_D_ElementToggle* toggle);
	static void SetStandardPrefixAndColor(TI_C_D_D_ElementToggle* toggle);
	static void SetStandard(TI_C_D_D_ElementToggle* toggle, bool bUseController);
}; // sizeof 0x84

struct TI_C_D_D_ElementToggleEnum : public TI_C_D_D_Element
{
protected:
	TI_C_D_D_CommandList m_toggleCommand; /* +0x024 */
	TI_C_D_D_CommandList m_upCommand; /* +0x07C */
	TI_C_D_D_CommandList m_downCommand; /* +0x0D4 */
	unsigned int& m_enum; /* +0x12C */
	unsigned int m_enumBase; /* +0x130 */
	const char** m_enumNames; /* +0x134 */
	int m_focus; /* +0x138 */
	int m_enumIndent; /* +0x13C */
	TColor m_selectedColor; /* +0x140 */
	int m_numberOfEnums; /* +0x144 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_ElementToggleEnum, TI_C_D_D_Element)
	TI_C_D_D_ElementToggleEnum(TInteractiveConsoleDebugDisplay* pMaster, const TString& toggleGroupName, unsigned int& flags, const char** enumNames, unsigned int enumBase);
	virtual ~TI_C_D_D_ElementToggleEnum() {}
	virtual void Tick(); // override
	virtual void SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster); // override
	void AddToggleCommand(const unsigned char& toggleCommand);
	void AddToggleCommand(const int toggleCommand);
	void AddUpCommand(const unsigned char& upCommand);
	void AddUpCommand(const int upCommand);
	void AddDownCommand(const unsigned char& downCommand);
	void AddDownCommand(const int downCommand);
	void RemoveUpCommand(const unsigned char&);
	void RemoveUpCommand(const int);
	void RemoveToggleCommand(const unsigned char&);
	void RemoveToggleCommand(const int);
	void RemoveDownCommand(const unsigned char&);
	void RemoveDownCommand(const int);
	int GetEnumIndent() const;
	void SetEnumIndent(int flagIndent) { m_enumIndent = flagIndent; }
	const TColor& GetSelectedColor();
	void SetSelectedColor(const TColor& color) { m_selectedColor = color; }
	static void SetStandardKeyboardInput(TI_C_D_D_ElementToggleEnum* toggle);
	static void SetStandardControllerInput(TI_C_D_D_ElementToggleEnum* toggle);
	static void SetStandardPrefixAndColor(TI_C_D_D_ElementToggleEnum* toggle);
	static void SetStandard(TI_C_D_D_ElementToggleEnum* toggle, bool bUseController);
}; // sizeof 0x148

struct TI_C_D_D_ElementToggleFlags : public TI_C_D_D_Element
{
protected:
	TI_C_D_D_CommandList m_toggleCommand; /* +0x024 */
	TI_C_D_D_CommandList m_upCommand; /* +0x07C */
	TI_C_D_D_CommandList m_downCommand; /* +0x0D4 */
	unsigned int& m_flags; /* +0x12C */
	TArray<TString> m_toggleNames; /* +0x130 */
	int m_focus; /* +0x150 */
	int m_flagIndent; /* +0x154 */
	bool m_bMutuallyExclusive; /* +0x158 */
	bool m_bDisplayFieldValue; /* +0x159 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_ElementToggleFlags, TI_C_D_D_Element)
	TI_C_D_D_ElementToggleFlags(TInteractiveConsoleDebugDisplay* pMaster, const TString& toggleGroupName, unsigned int& flags);
	virtual ~TI_C_D_D_ElementToggleFlags() {}
	virtual void Tick(); // override
	virtual void SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster); // override
	void AddToggleCommand(const unsigned char& toggleCommand);
	void AddToggleCommand(const int toggleCommand);
	void AddUpCommand(const unsigned char& upCommand);
	void AddUpCommand(const int upCommand);
	void AddDownCommand(const unsigned char& downCommand);
	void AddDownCommand(const int downCommand);
	void RemoveUpCommand(const unsigned char&);
	void RemoveUpCommand(const int);
	void RemoveToggleCommand(const unsigned char&);
	void RemoveToggleCommand(const int);
	void RemoveDownCommand(const unsigned char&);
	void RemoveDownCommand(const int);
	void AddFlag(const TString& flagName);
	int GetNumberOfFlags() const { return m_toggleNames.Length(); }
	void RemoveFlag(const TString&);
	int GetFlagIndent() const;
	void SetFlagIndent(int flagIndent) { m_flagIndent = flagIndent; }
	void SetMutuallyExclusive(bool bMutuallyExclusive) { m_bMutuallyExclusive = bMutuallyExclusive; }
	bool GetMutuallyExclusive() const;
	void SetDisplayFieldValue(bool);
	bool GetDisplayFieldValue() const;
	static void SetStandardKeyboardInput(TI_C_D_D_ElementToggleFlags* toggle);
	static void SetStandardControllerInput(TI_C_D_D_ElementToggleFlags* toggle);
	static void SetStandardPrefixAndColor(TI_C_D_D_ElementToggleFlags* toggle);
	static void SetStandard(TI_C_D_D_ElementToggleFlags* toggle, bool bUseController);
}; // sizeof 0x15C

struct TI_C_D_D_ElementToggleFlagsByte : public TI_C_D_D_Element
{
protected:
	TI_C_D_D_CommandList m_toggleCommand; /* +0x024 */
	TI_C_D_D_CommandList m_upCommand; /* +0x07C */
	TI_C_D_D_CommandList m_downCommand; /* +0x0D4 */
	unsigned char& m_flags; /* +0x12C */
	TArray<TString> m_toggleNames; /* +0x130 */
	int m_focus; /* +0x150 */
	int m_flagIndent; /* +0x154 */
	bool m_bMutuallyExclusive; /* +0x158 */
	bool m_bDisplayFieldValue; /* +0x159 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_ElementToggleFlagsByte, TI_C_D_D_Element)
	TI_C_D_D_ElementToggleFlagsByte(TInteractiveConsoleDebugDisplay* pMaster, const TString& toggleGroupName, unsigned char& flags);
	virtual ~TI_C_D_D_ElementToggleFlagsByte() {}
	virtual void Tick(); // override
	virtual void SetMasterDisplay(TInteractiveConsoleDebugDisplay* pMaster); // override
	void AddToggleCommand(const unsigned char& toggleCommand);
	void AddToggleCommand(const int toggleCommand);
	void AddUpCommand(const unsigned char& upCommand);
	void AddUpCommand(const int upCommand);
	void AddDownCommand(const unsigned char& downCommand);
	void AddDownCommand(const int downCommand);
	void RemoveUpCommand(const unsigned char&);
	void RemoveUpCommand(const int);
	void RemoveToggleCommand(const unsigned char&);
	void RemoveToggleCommand(const int);
	void RemoveDownCommand(const unsigned char&);
	void RemoveDownCommand(const int);
	void AddFlag(const TString& flagName);
	int GetNumberOfFlags() const;
	void RemoveFlag(const TString&);
	int GetFlagIndent() const;
	void SetFlagIndent(int flagIndent) { m_flagIndent = flagIndent; }
	void SetMutuallyExclusive(bool);
	bool GetMutuallyExclusive() const;
	void SetDisplayFieldValue(bool);
	bool GetDisplayFieldValue() const;
	static void SetStandardKeyboardInput(TI_C_D_D_ElementToggleFlagsByte* toggle);
	static void SetStandardControllerInput(TI_C_D_D_ElementToggleFlagsByte* toggle);
	static void SetStandardPrefixAndColor(TI_C_D_D_ElementToggleFlagsByte* toggle);
	static void SetStandard(TI_C_D_D_ElementToggleFlagsByte* toggle, bool bUseController);
}; // sizeof 0x15C

struct TI_C_D_D_FieldBool : public TI_C_D_D_Field
{
protected:
	bool& m_field; /* +0x010 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldBool, TI_C_D_D_Field)
	TI_C_D_D_FieldBool(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, bool& field);
	TI_C_D_D_FieldBool(TI_C_D_D_FieldBool& other);
	TI_C_D_D_FieldBool& operator=(TI_C_D_D_FieldBool& other);
	virtual ~TI_C_D_D_FieldBool() {}
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x14

struct TI_C_D_D_FieldByte : public TI_C_D_D_Field
{
protected:
	unsigned char& m_field; /* +0x010 */
	unsigned char m_valueTick; /* +0x014 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldByte, TI_C_D_D_Field)
	TI_C_D_D_FieldByte(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned char& field, unsigned char valueTick);
	TI_C_D_D_FieldByte(TI_C_D_D_FieldByte& other);
	TI_C_D_D_FieldByte& operator=(TI_C_D_D_FieldByte& other);
	virtual ~TI_C_D_D_FieldByte(); // override
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x18

struct TI_C_D_D_FieldChar : public TI_C_D_D_Field
{
protected:
	signed char& m_field; /* +0x010 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldChar, TI_C_D_D_Field)
	TI_C_D_D_FieldChar(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, signed char& field);
	TI_C_D_D_FieldChar(TI_C_D_D_FieldChar& other);
	TI_C_D_D_FieldChar& operator=(TI_C_D_D_FieldChar& other);
	virtual ~TI_C_D_D_FieldChar(); // override
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x14

struct TI_C_D_D_FieldDouble : public TI_C_D_D_Field
{
protected:
	double& m_field; /* +0x010 */
	double m_valueTick; /* +0x018 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldDouble, TI_C_D_D_Field)
	TI_C_D_D_FieldDouble(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, double& field, double valueTick);
	TI_C_D_D_FieldDouble(TI_C_D_D_FieldDouble& other);
	TI_C_D_D_FieldDouble& operator=(TI_C_D_D_FieldDouble& other);
	virtual ~TI_C_D_D_FieldDouble() {}
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x20

struct TI_C_D_D_FieldFloat : public TI_C_D_D_Field
{
protected:
	float& m_field; /* +0x010 */
	float m_valueTick; /* +0x014 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldFloat, TI_C_D_D_Field)
	TI_C_D_D_FieldFloat(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, float& field, float valueTick);
	TI_C_D_D_FieldFloat(TI_C_D_D_FieldFloat& other);
	TI_C_D_D_FieldFloat& operator=(TI_C_D_D_FieldFloat& other);
	virtual ~TI_C_D_D_FieldFloat() {}
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x18

struct TI_C_D_D_FieldInt : public TI_C_D_D_Field
{
protected:
	int& m_field; /* +0x010 */
	int m_valueTick; /* +0x014 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldInt, TI_C_D_D_Field)
	TI_C_D_D_FieldInt(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, int& field, int valueTick);
	TI_C_D_D_FieldInt(TI_C_D_D_FieldInt& other);
	TI_C_D_D_FieldInt& operator=(TI_C_D_D_FieldInt& other);
	virtual ~TI_C_D_D_FieldInt() {}
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x18

struct TI_C_D_D_FieldPlong : public TI_C_D_D_Field
{
protected:
	unsigned char*& m_field; /* +0x010 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldPlong, TI_C_D_D_Field)
	TI_C_D_D_FieldPlong(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned char*& field);
	TI_C_D_D_FieldPlong(TI_C_D_D_FieldPlong& other);
	TI_C_D_D_FieldPlong& operator=(TI_C_D_D_FieldPlong& other);
	virtual ~TI_C_D_D_FieldPlong() {}
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x14

struct TI_C_D_D_FieldSint : public TI_C_D_D_Field
{
protected:
	int& m_field; /* +0x010 */
	int m_valueTick; /* +0x014 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldSint, TI_C_D_D_Field)
	TI_C_D_D_FieldSint(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, int& field, int valueTick);
	TI_C_D_D_FieldSint(TI_C_D_D_FieldSint& other);
	TI_C_D_D_FieldSint& operator=(TI_C_D_D_FieldSint& other);
	virtual ~TI_C_D_D_FieldSint() {}
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x18

struct TI_C_D_D_FieldSlong : public TI_C_D_D_Field
{
protected:
	int& m_field; /* +0x010 */
	int m_valueTick; /* +0x014 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldSlong, TI_C_D_D_Field)
	TI_C_D_D_FieldSlong(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, int& field, int valueTick);
	TI_C_D_D_FieldSlong(TI_C_D_D_FieldSlong& other);
	TI_C_D_D_FieldSlong& operator=(TI_C_D_D_FieldSlong& other);
	virtual ~TI_C_D_D_FieldSlong(); // override
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x18

struct TI_C_D_D_FieldSshort : public TI_C_D_D_Field
{
protected:
	short& m_field; /* +0x010 */
	short m_valueTick; /* +0x014 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldSshort, TI_C_D_D_Field)
	TI_C_D_D_FieldSshort(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, short& field, short valueTick);
	TI_C_D_D_FieldSshort(TI_C_D_D_FieldSshort& other);
	TI_C_D_D_FieldSshort& operator=(TI_C_D_D_FieldSshort& other);
	virtual ~TI_C_D_D_FieldSshort(); // override
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x18

struct TI_C_D_D_FieldTFlags : public TI_C_D_D_Field
{
protected:
	unsigned int& m_field; /* +0x010 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldTFlags, TI_C_D_D_Field)
	TI_C_D_D_FieldTFlags(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned int& field);
	TI_C_D_D_FieldTFlags(TI_C_D_D_FieldTFlags& other);
	TI_C_D_D_FieldTFlags& operator=(TI_C_D_D_FieldTFlags& other);
	virtual ~TI_C_D_D_FieldTFlags() {}
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x14

struct TI_C_D_D_FieldTIDString : public TI_C_D_D_Field
{
protected:
	TIDString& m_field; /* +0x010 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldTIDString, TI_C_D_D_Field)
	TI_C_D_D_FieldTIDString(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, TIDString& field);
	TI_C_D_D_FieldTIDString(TI_C_D_D_FieldTIDString& other);
	TI_C_D_D_FieldTIDString& operator=(TI_C_D_D_FieldTIDString& other);
	virtual ~TI_C_D_D_FieldTIDString() {}
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x14

struct TI_C_D_D_FieldTString : public TI_C_D_D_Field
{
protected:
	TString& m_field; /* +0x010 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldTString, TI_C_D_D_Field)
	TI_C_D_D_FieldTString(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, TString& field);
	TI_C_D_D_FieldTString(TI_C_D_D_FieldTString& other);
	TI_C_D_D_FieldTString& operator=(TI_C_D_D_FieldTString& other);
	virtual ~TI_C_D_D_FieldTString() {}
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x14

struct TI_C_D_D_FieldUint : public TI_C_D_D_Field
{
protected:
	unsigned int& m_field; /* +0x010 */
	unsigned int m_valueTick; /* +0x014 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldUint, TI_C_D_D_Field)
	TI_C_D_D_FieldUint(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned int& field, unsigned int valueTick);
	TI_C_D_D_FieldUint(TI_C_D_D_FieldUint& other);
	TI_C_D_D_FieldUint& operator=(TI_C_D_D_FieldUint& other);
	virtual ~TI_C_D_D_FieldUint(); // override
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x18

struct TI_C_D_D_FieldUlong : public TI_C_D_D_Field
{
protected:
	unsigned int& m_field; /* +0x010 */
	unsigned int m_valueTick; /* +0x014 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldUlong, TI_C_D_D_Field)
	TI_C_D_D_FieldUlong(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned int& field, unsigned int valueTick);
	TI_C_D_D_FieldUlong(TI_C_D_D_FieldUlong& other);
	TI_C_D_D_FieldUlong& operator=(TI_C_D_D_FieldUlong& other);
	virtual ~TI_C_D_D_FieldUlong(); // override
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x18

struct TI_C_D_D_FieldUnit : public TI_C_D_D_Field
{
protected:
	float& m_field; /* +0x010 */
	float m_valueTick; /* +0x014 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldUnit, TI_C_D_D_Field)
	TI_C_D_D_FieldUnit(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, float& field, float valueTick);
	TI_C_D_D_FieldUnit(TI_C_D_D_FieldUnit& other);
	TI_C_D_D_FieldUnit& operator=(TI_C_D_D_FieldUnit& other);
	virtual ~TI_C_D_D_FieldUnit() {}
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x18

struct TI_C_D_D_FieldUshort : public TI_C_D_D_Field
{
protected:
	unsigned short& m_field; /* +0x010 */
	unsigned short m_valueTick; /* +0x014 */
public:
	RTTI_DECLARE_NO_ID(TI_C_D_D_FieldUshort, TI_C_D_D_Field)
	TI_C_D_D_FieldUshort(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, unsigned short& field, unsigned short valueTick);
	TI_C_D_D_FieldUshort(TI_C_D_D_FieldUshort& other);
	TI_C_D_D_FieldUshort& operator=(TI_C_D_D_FieldUshort& other);
	virtual ~TI_C_D_D_FieldUshort(); // override
	virtual void GetFieldToString(TString& fieldValue) const; // override
	virtual void SetField(const TString& fieldValue); // override
	virtual void ValueTickUp(); // override
	virtual void ValueTickDown(); // override
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override

}; // sizeof 0x18

struct TTestDisplay : public TInteractiveConsoleDebugDisplay
{
protected:
	unsigned int m_flags; /* +0x0AC */
	bool m_flag; /* +0x0B0 */
public:
	RTTI_DECLARE_NO_ID(TTestDisplay, TInteractiveConsoleDebugDisplay)
	virtual bool Init(); // override
	virtual void DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent); // override

}; // sizeof 0xB4

#endif
