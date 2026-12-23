#ifndef SCRIPTSEQUENCEEDITOR_H
#define SCRIPTSEQUENCEEDITOR_H
#include "XMLHeader.h"
#include "StdString.h"
#include "StdMathVector.h"
#include "InteractiveConsoleDebugDisplay.h"
#include "StdAssert.h"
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

struct ICharacter;
struct TCharEventManager;
struct TCharEventNode;
struct TCharEvent_Sequence;
struct TCharEvent_TickEvent;
struct TCharEvent_PlaySound;
struct TCharEvent_Footstep;
struct TInGameSequenceEditor;
struct TInGameEditEventsGroup;
struct TInGameCharacterSelectedGroup;
struct TInGameSequenceSelectedGroup;
struct TInGameSoundListGroup;
struct TInGameCreateTickEventGroup;
struct TInGameCreateLoadEventGroup;
struct TInGameSequenceEditorEventElement;
namespace scripting { struct TScriptCharacter; struct TSequence; }
namespace StdAudio { struct StdAudioHierarchy; }

enum EInGameSequenceEditorStates
{
	PREINIT_STATE = 0,
	STARTUP_STATE = 1,
	CHARACTERSELECT_STATE = 2,
	CHARACTERSELECTED_STATE = 3,
	SEQUENCESELECTED_STATE = 4,
	EDITALLSEUQENCESSTATE = 5,
	EDITSELECTEDSEQUENCES = 6,
	ERROR_STATE = 7,
	WINDOW_POSITIONING = 8,
	CREATING_TICK_EVENT = 9,
	CREATING_LOAD_EVENT = 10,
	DO_FINAL_OUTPUT = 11,
	SHUTDOWN_SEQUENCE_EDITOR = 12,
	MAXIMUM_STATES = 13,
}; // sizeof 0x4

enum EInGameSequenceEditorWindows
{
	MAIN_WINDOW = 0,
	CHARACTER_SELECTED_WINDOW = 1,
	SEQUENCE_SELECTED_WINDOW = 2,
	ALL_SEQUENCE_EVENTS_WINDOW = 3,
	SELECTED_SEQUENCE_EVENT_WINDOW = 4,
	SOUND_LIST_WINDOW = 5,
	CREATING_TICK_EVENT_WINDOW = 6,
	CREATING_LOAD_EVENT_WINDOW = 7,
	TIME_SCRUBBER = 8,
	MAX_WINDOWS = 9,
}; // sizeof 0x4

enum ECharTickEventTypes
{
	PLAYSOUNDEVENT = 0,
	FOOTSTEPEVENT = 1,
	TICKEVENTTYPESMAX = 2,
}; // sizeof 0x4

enum ECharLoadEventTypes
{
	LOADSOUNDEVENT = 0,
	LOADEVENTTYPESMAX = 1,
}; // sizeof 0x4

struct TI_C_D_D_Creator
{
	static bool CreateTI_C_D_D_Elements(TInGameSequenceEditorEventElement* pParentGroup, TCharEventNode* pEventNode);
};

struct TTimeScrubberSequenceEventBase
{
	friend struct TTimeScrubber; friend struct TInGameSequenceEditor;

	virtual ~TTimeScrubberSequenceEventBase() {} // vtbl slot 0, scriptsequenceeditor.h:85
	virtual void Render() = 0; // vtbl slot 1
	virtual TVector2 GetExtents() const = 0; // vtbl slot 2
	void SetPosition(const TVector2& position) { m_position = position; } // scriptsequenceeditor.h:90
	unsigned short GetTick() const; // scriptsequenceeditor.cpp:2067
	bool IsSelected() const { return m_bSelected; } // scriptsequenceeditor.h:94
	float GetScale() const;
	void SetScale(float scale) { m_scale = scale; } // scriptsequenceeditor.h:98
	TTimeScrubberSequenceEventBase(TCharEvent_Sequence* pParent, TCharEvent_TickEvent* pEvent); // scriptsequenceeditor.cpp:2057
	static int TickSort(TTimeScrubberSequenceEventBase* const* p1, TTimeScrubberSequenceEventBase* const* p2); // scriptsequenceeditor.cpp:2047
	void CreateTI_C_D_D_Elements(TInGameSequenceEditorEventElement* pParentGroup); // scriptsequenceeditor.cpp:2062
	void SetUpdated(); // scriptsequenceeditor.cpp:2072
	virtual void SetCurrentFrame(int currentFrame) {} // vtbl slot 3, scriptsequenceeditor.h:108
protected:
	TCharEvent_Sequence* m_pParent; /* +0x004 */
	TCharEvent_TickEvent* m_pEvent; /* +0x008 */
	void Select() { m_bSelected = true; } // scriptsequenceeditor.h:117
	void Deselect() { m_bSelected = false; } // scriptsequenceeditor.h:119
	void SetTick(unsigned short frame); // scriptsequenceeditor.cpp:2077
	void RequestReSort(); // scriptsequenceeditor.cpp:2082
	TVector2 m_position; /* +0x00C */
	bool m_bSelected; /* +0x014 */
	float m_scale; /* +0x018 */
	bool m_bAltered; /* +0x01C */
}; // sizeof 0x20

struct TTimeScrubberSoundEvent : public TTimeScrubberSequenceEventBase
{
	virtual ~TTimeScrubberSoundEvent() {} // override, scriptsequenceeditor.h:137
	virtual void Render(); // override, scriptsequenceeditor.cpp:2087
	virtual TVector2 GetExtents() const; // override, scriptsequenceeditor.cpp:2093
	TTimeScrubberSoundEvent(TCharEvent_Sequence* pParent, TCharEvent_PlaySound* pSoundEvent); // scriptsequenceeditor.cpp:2099
protected:
	TVector2 m_extents; /* +0x020 */
	TCharEvent_PlaySound* GetEvent();
}; // sizeof 0x28

struct TTimeScrubberFootstepEvent : public TTimeScrubberSequenceEventBase
{
	virtual void Render(); // override, scriptsequenceeditor.cpp:2104
	virtual TVector2 GetExtents() const; // override, scriptsequenceeditor.cpp:2110
	virtual void SetCurrentFrame(int currentFrame); // override, scriptsequenceeditor.cpp:2121
	TTimeScrubberFootstepEvent(TCharEvent_Sequence* pParent, TCharEvent_Footstep* pFootstepEvent); // scriptsequenceeditor.cpp:2116
	virtual ~TTimeScrubberFootstepEvent() {} // override, scriptsequenceeditor.h:155
protected:
	TVector2 m_extents; /* +0x020 */
	TCharEvent_Footstep* GetEvent() { return (TCharEvent_Footstep*)m_pEvent; } // scriptsequenceeditor.h:158
}; // sizeof 0x28

struct TTimeScrubber
{
	friend struct TInGameSequenceEditor;
	friend struct TInGameEditEventsGroup;
	TTimeScrubber(); // scriptsequenceeditor.cpp:1724
	TTimeScrubber(TTimeScrubber& otr); // scriptsequenceeditor.cpp:1729
	virtual ~TTimeScrubber(); // vtbl slot 0, scriptsequenceeditor.cpp:1759
	void Reset(); // scriptsequenceeditor.cpp:1781
	void ResetEvents(); // scriptsequenceeditor.cpp:1764
	void Tick(); // scriptsequenceeditor.cpp:1817
	void AddSequenceEvent(TCharEvent_Sequence* pParent, TCharEvent_TickEvent* pEvent); // scriptsequenceeditor.cpp:1807
	void SetNumberOfFrames(unsigned int numberOfFrames) { m_numberOfFrames = numberOfFrames; } // scriptsequenceeditor.h:185
	void SetStartFrame(unsigned int);
	void SetCurrentFrame(unsigned int currentFrame); // scriptsequenceeditor.cpp:1946
	void SetEndFrame(unsigned int);
	const TVector2& GetExtents() const { return m_extents; } // scriptsequenceeditor.h:193
	void SetExtents(const TVector2& extents) { m_extents = extents; } // scriptsequenceeditor.h:195
	const TVector2& GetPosition() const { return m_position; } // scriptsequenceeditor.h:197
	void SetPosition(const TVector2& position) { m_position = position; } // scriptsequenceeditor.h:199
	const TColor& GetBackgroundColor() const;
	const TColor& GetCursorColor() const;
	const TColor& GetTickMarkColor() const;
	void SetBackgroundColor(const TColor&);
	void SetCursorColor(const TColor&);
	void SetTickMarkColor(const TColor&);
	unsigned int GetCurrentFrame() { return m_currentFrame; } // scriptsequenceeditor.h:213
	void SelectAllEventsAtCurrentFrame(); // scriptsequenceeditor.cpp:1959
	void DeSelectAllEventsAtCurrentFrame(); // scriptsequenceeditor.cpp:1973
	void DeSelectAllEvents(); // scriptsequenceeditor.cpp:1986
	void SelectAllEvents(); // scriptsequenceeditor.cpp:1998
	void SelectEvent(TTimeScrubberSequenceEventBase* pEvent); // scriptsequenceeditor.cpp:2010
	void DeSelectEvent(TTimeScrubberSequenceEventBase* pEvent); // scriptsequenceeditor.cpp:2017
	const TArray<TTimeScrubberSequenceEventBase *>& GetSelectedEvents() const { return m_dpSelectedSequenceEvents; } // scriptsequenceeditor.h:227
	const TArray<TTimeScrubberSequenceEventBase *>& GetEvents() const { return m_dpSequenceEvents; } // scriptsequenceeditor.h:229
	float GetTickTime() { return m_tickIncrement; } // scriptsequenceeditor.h:231
	unsigned int GetNumberOfFrames() { return m_numberOfFrames; } // scriptsequenceeditor.h:233
	void SetMarker(unsigned int frame); // scriptsequenceeditor.h:235
	void RemoveMarker(unsigned int frame); // scriptsequenceeditor.h:237
	const TArray<unsigned int>& MarkerFrames();
	void SetMarkerColor(const TColor&);
protected:
	void MoveSelectedEvents(int frameDelta); // scriptsequenceeditor.cpp:2024
	void UpdateSizeVars(); // scriptsequenceeditor.cpp:1906
	void RenderScrubber(); // scriptsequenceeditor.cpp:1830
	void RenderEvents(); // scriptsequenceeditor.cpp:1863
	void RenderCursor(); // scriptsequenceeditor.cpp:1896
	void SortEvents()
	{
		if (!m_bEventSorted)
		{
			m_dpSequenceEvents.Sort(TTimeScrubberSequenceEventBase::TickSort);
			m_bEventSorted = true;
		}
	}
	static TTimeScrubberSequenceEventBase* CreateTimeScrubberEventFromCharEventNode(TCharEvent_Sequence* pParent, TCharEvent_TickEvent* pEvent); // scriptsequenceeditor.cpp:1792
	TArray<TTimeScrubberSequenceEventBase *> m_dpSequenceEvents; /* +0x004 */
	TArray<TTimeScrubberSequenceEventBase *> m_dpSelectedSequenceEvents; /* +0x024 */
	TArray<unsigned int> m_dMarkers; /* +0x044 */
	TVector2 m_extents; /* +0x064 */
	unsigned int m_numberOfFrames; /* +0x06C */
	unsigned int m_startFrame; /* +0x070 */
	unsigned int m_endFrame; /* +0x074 */
	int m_currentFrame; /* +0x078 */
	unsigned int m_currentStartOfRender; /* +0x07C */
	bool m_bEventSorted; /* +0x080 */
	bool m_bFocus; /* +0x081 */
	float m_tickIncrement; /* +0x084 */
	TVector2 m_position; /* +0x088 */
	TColor m_backgroundColor; /* +0x090 */
	TColor m_cursorColor; /* +0x094 */
	TColor m_tickMarkColor; /* +0x098 */
	TColor m_markerColor; /* +0x09C */
}; // sizeof 0xA0

struct TInGameSequenceEditorCommand : public TI_C_D_D_CommandList
{
	virtual bool HasInputBeenUsed() const; // override, scriptsequenceeditor.cpp:3091
}; // sizeof 0x58

struct TInGameSequenceEditor : public TInteractiveConsoleDebugDisplay
{
	friend struct TInGameSequenceEditorBaseGroup;
	friend struct scripting::TScriptCharacter;
	friend struct TTimeScrubberFootstepEvent; friend struct TInGameSequenceEditorEventEditElement;
	RTTI_DECLARE_NO_ID(TInGameSequenceEditor, TInteractiveConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent); // override, scriptsequenceeditor.cpp:280
	virtual void Show(); // override, scriptsequenceeditor.cpp:925
	virtual void Hide(); // override, scriptsequenceeditor.cpp:945
	static TInGameSequenceEditor* Instance(); // scriptsequenceeditor.cpp:1030
	static void Cleanup(); // scriptsequenceeditor.cpp:1039
	float GetTickTime() { return m_tickTime; } // scriptsequenceeditor.h:606
	int GetCurrentTick() { return m_timeScrubber.GetCurrentFrame(); } // scriptsequenceeditor.h:608
	void SetAcceptingInput(bool);
	void ExecuteConsoleCommand(); // scriptsequenceeditor.cpp:1403
	bool ShouldIgnoreEvent() const { return m_bIgnoreEvents; } // scriptsequenceeditor.h:614
	bool CharacterSelected() const { return m_pSelectedCharacter != NULL; } // scriptsequenceeditor.h:616
	bool InCameraInputLockedState() // FUNCTION: SHH 0x1086ced0
	{
		return m_eState == CHARACTERSELECTED_STATE || m_eState == SEQUENCESELECTED_STATE ||
			m_eState == EDITALLSEUQENCESSTATE || m_eState == CREATING_LOAD_EVENT ||
			m_eState == CREATING_TICK_EVENT || m_eState == DO_FINAL_OUTPUT;
	}
	void CreateError(const TString& errorString, bool fatalError); // scriptsequenceeditor.cpp:911
	bool GetVisible(); // scriptsequenceeditor.cpp:1416
protected:
	static TInGameSequenceEditor* ms_pInstance;
	TInGameSequenceEditor(); // scriptsequenceeditor.cpp:32
	virtual ~TInGameSequenceEditor(); // override, scriptsequenceeditor.cpp:194
	virtual bool Init(); // override, scriptsequenceeditor.cpp:205
	bool SetVariableStateCharacterSelect(); // scriptsequenceeditor.cpp:810
	bool SetVariableStateCharacterSelected(); // scriptsequenceeditor.cpp:833
	bool SetVariableStateSequenceSelected(); // scriptsequenceeditor.cpp:863
	bool SetVariableStateFinalOutput(); // scriptsequenceeditor.cpp:1421
	bool SetSelectRefID(); // scriptsequenceeditor.cpp:1447
	bool SetSelectSoundName(); // scriptsequenceeditor.cpp:1456
	bool SelectionDone(); // scriptsequenceeditor.cpp:1479
	const TString& GetRefID(); // scriptsequenceeditor.cpp:1463
	const TString& GetSoundName(); // scriptsequenceeditor.cpp:1473
	TInGameEditEventsGroup* GetAllEventsGroup(); // scriptsequenceeditor.h:644
	TInGameEditEventsGroup* GetSelectedEventsGroup(); // scriptsequenceeditor.h:645
	TInGameCharacterSelectedGroup* GetCharacterSelectedGroup(); // scriptsequenceeditor.h:646
	TInGameSequenceSelectedGroup* GetSequenceSelectedGroup(); // scriptsequenceeditor.h:647
	TInGameSoundListGroup* GetSoundListGroup(); // scriptsequenceeditor.h:648
	TInGameCreateTickEventGroup* GetCreateTickEventGroup(); // scriptsequenceeditor.h:649
	TInGameCreateLoadEventGroup* GetCreateLoadEventGroup(); // scriptsequenceeditor.h:650
	EInGameSequenceEditorStates GetEditorState();
	ICharacter* GetSelectedCharacter(); // scriptsequenceeditor.h:652
	bool GetNearestCharacter();
	void GetListOfNearCharactersAndHighlightSelected(); // scriptsequenceeditor.cpp:965
	void ReadInUserOptions(bool bResetToDefaults); // scriptsequenceeditor.cpp:1048
	void WriteOutUserOptions(); // scriptsequenceeditor.cpp:1079
	void MoveSelectedEvents(int frameDelta); // scriptsequenceeditor.cpp:1398
	void ChangeState(EInGameSequenceEditorStates eNewState); // scriptsequenceeditor.cpp:1101
	static void ChangeWindowState(bool bAvtive, TInteractiveConsoleDebugDisplay* pDisplay, bool bForWindowPositioning); // scriptsequenceeditor.cpp:1301
	static void AlterWindowVisibility(bool bVisible, TInteractiveConsoleDebugDisplay* pDisplay); // scriptsequenceeditor.cpp:1327
	void DeleteSelectedEvents(); // scriptsequenceeditor.cpp:1489
	ICharacter* m_pSelectedCharacter; /* +0x0AC */
	TInGameSequenceEditorCommand m_forwardCommand; /* +0x0B0 */
	TInGameSequenceEditorCommand m_backCommand; /* +0x108 */
	TI_C_D_D_CommandList m_selectEventCommand; /* +0x160 */
	TI_C_D_D_CommandList m_deselectEventCommand; /* +0x1B8 */
	TI_C_D_D_CommandList m_moveEventBackCommand; /* +0x210 */
	TI_C_D_D_CommandList m_moveEventForwardtCommand; /* +0x268 */
	TI_C_D_D_CommandList m_setCameraOffsetCommand; /* +0x2C0 */
	TI_C_D_D_CommandList m_reloadSoundListCommand; /* +0x318 */
	TI_C_D_D_CommandList m_lockCameraCommand; /* +0x370 */
	TInGameSequenceEditorCommand m_stepFrameForward; /* +0x3C8 */
	TInGameSequenceEditorCommand m_stepFrameBack; /* +0x420 */
	TI_C_D_D_CommandList m_togglePlay; /* +0x478 */
	TI_C_D_D_CommandList m_togglePlayFromCursor; /* +0x4D0 */
	TI_C_D_D_CommandList m_togglePlayToCursor; /* +0x528 */
	TI_C_D_D_CommandList m_toggleCommand; /* +0x580 */
	TI_C_D_D_CommandList m_exitCommand; /* +0x5D8 */
	TI_C_D_D_CommandList m_deleteEventCommand; /* +0x630 */
	EInGameSequenceEditorStates m_eState; /* +0x688 */
	TInGameEditEventsGroup* m_pAllEventsGroup; /* +0x68C */
	TInGameEditEventsGroup* m_pSelectedEventsGroup; /* +0x690 */
	TInGameCharacterSelectedGroup* m_pCharacterSelectedGroup; /* +0x694 */
	TInGameSequenceSelectedGroup* m_pSequenceSelectedGroup; /* +0x698 */
	TInGameSoundListGroup* m_pSoundListGroup; /* +0x69C */
	TInGameCreateTickEventGroup* m_pCreateEventGroup; /* +0x6A0 */
	TInGameCreateLoadEventGroup* m_pCreateLoadEventGroup; /* +0x6A4 */
	float m_tickTime; /* +0x6A8 */
	bool m_bSavedAIValue; /* +0x6AC */
	bool m_bTickOnce; /* +0x6AD */
	bool m_bStepFrame; /* +0x6AE */
	bool m_bTickOnceBack; /* +0x6AF */
	bool m_bStepFrameBack; /* +0x6B0 */
	bool m_bTicking; /* +0x6B1 */
	float m_tickTimeValue; /* +0x6B4 */
	TTimeScrubber m_timeScrubber; /* +0x6B8 */
	bool m_bShowScrubber; /* +0x758 */
	bool m_bCharacterChanged; /* +0x759 */
	bool m_bCreateTickEvent; /* +0x75A */
	bool m_bCreateLoadEvent; /* +0x75B */
	int m_moveThrottle; /* +0x75C */
	bool m_bReloadEvents; /* +0x760 */
	bool m_bPlayFromCursor; /* +0x761 */
	int m_currentPlayFromCursorFrame; /* +0x764 */
	bool m_bPlayToCursor; /* +0x768 */
	int m_currentPlayToCursorFrame; /* +0x76C */
	bool m_bIgnoreEvents; /* +0x770 */
	void PositionWindowByDelta(const TVector2& delta); // scriptsequenceeditor.cpp:1332
	TI_C_D_D_CommandList m_startWindowPositionCommand; /* +0x774 */
	TI_C_D_D_CommandList m_moveWindowUpCommand; /* +0x7CC */
	TI_C_D_D_CommandList m_moveWindowDownCommand; /* +0x824 */
	EInGameSequenceEditorWindows m_ePositioningWindow; /* +0x87C */
	bool m_bPositioningWindow; /* +0x880 */
	TVector m_initialCameraOffset; /* +0x890 */ // check alignment
	const scripting::TScriptCharacter* GetSelectedCharacterScriptCharacter(); // scriptsequenceeditor.cpp:1484
	bool m_bReturnToEditAllSequences; /* +0x8A0 */
}; // sizeof 0x8B0
struct TInGameSequenceEditorBaseGroup : public TInteractiveConsoleDebugDisplay
{
	TInGameSequenceEditorBaseGroup(TInGameSequenceEditor* pMasterDisplay); // scriptsequenceeditor.cpp:3064
	virtual ~TInGameSequenceEditorBaseGroup() {} // override, scriptsequenceeditor.h:387
	RTTI_DECLARE_NO_ID(TInGameSequenceEditorBaseGroup, TInteractiveConsoleDebugDisplay)
	void CreateError(const TString& errorString, bool bFatalError); // scriptsequenceeditor.cpp:3059
	virtual void SetFocus(bool bFocus); // override, scriptsequenceeditor.cpp:3085
protected: friend struct TInGameSequenceEditorEventElement; friend struct TInGameSequenceEditor;
	TI_C_D_D_CommandList m_toggleCommand; /* +0x0AC */
	void SetEditing(bool bEditing); // scriptsequenceeditor.cpp:3039
	bool Toggled(); // scriptsequenceeditor.cpp:3034
	virtual void SetInputHasBeenUsed(const bool bInputUsed); // override, scriptsequenceeditor.cpp:3044
	virtual bool HasInputBeenUsed() const; // override, scriptsequenceeditor.cpp:3049
	ICharacter* GetSelectedCharacter(); // scriptsequenceeditor.cpp:3070
	const scripting::TScriptCharacter* GetSelectedCharacterScriptCharacter(); // scriptsequenceeditor.cpp:3075
	TInGameSequenceEditor* GetMasterDisplay(); // scriptsequenceeditor.cpp:3054
	TInGameCharacterSelectedGroup* GetCharacterSelectedGroup(); // scriptsequenceeditor.cpp:3080
	TInGameSequenceEditor* m_pMaster; /* +0x104 */
}; // sizeof 0x108

struct TInGameEditEventsGroup : public TInGameSequenceEditorBaseGroup
{
	TInGameEditEventsGroup(TInGameSequenceEditor* pMasterDisplay); // scriptsequenceeditor.cpp:1526
	virtual ~TInGameEditEventsGroup() {} // override, scriptsequenceeditor.h:525
	RTTI_DECLARE_NO_ID(TInGameEditEventsGroup, TInGameSequenceEditorBaseGroup)
	virtual bool Init(); // override, scriptsequenceeditor.cpp:1533
	bool StartUp(); // scriptsequenceeditor.cpp:1543
	void ExtractSelectedEvents(const TTimeScrubber& timeScrubber); // scriptsequenceeditor.cpp:1548
	void ExtractEvents(const TTimeScrubber& timeScrubber); // scriptsequenceeditor.cpp:1561
	virtual void DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent); // override, scriptsequenceeditor.cpp:1574
	bool Editing(); // scriptsequenceeditor.cpp:1585
}; // sizeof 0x108

struct TInGameCharacterSelectedGroup : public TInGameSequenceEditorBaseGroup
{
	TInGameCharacterSelectedGroup(TInGameSequenceEditor* pMasterDisplay); // scriptsequenceeditor.cpp:1603
	virtual ~TInGameCharacterSelectedGroup() {} // override, scriptsequenceeditor.h:550
	RTTI_DECLARE_NO_ID(TInGameCharacterSelectedGroup, TInGameSequenceEditorBaseGroup)
	virtual bool Init(); // override, scriptsequenceeditor.cpp:1608
	bool StartUp(); // scriptsequenceeditor.cpp:1618
	virtual void DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent); // override, scriptsequenceeditor.cpp:1657
	const char* GetSequenceName(); // scriptsequenceeditor.cpp:1638
}; // sizeof 0x108

struct TInGameSequenceSelectedGroup : public TInGameSequenceEditorBaseGroup
{
	TInGameSequenceSelectedGroup(TInGameSequenceEditor* pMasterDisplay); // scriptsequenceeditor.cpp:1666
	virtual ~TInGameSequenceSelectedGroup(); // override, scriptsequenceeditor.cpp:1671
	RTTI_DECLARE_NO_ID(TInGameSequenceSelectedGroup, TInGameSequenceEditorBaseGroup)
	virtual bool Init(); // override, scriptsequenceeditor.cpp:1676
	bool StartUp(); // scriptsequenceeditor.cpp:1686
	virtual void DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent); // override, scriptsequenceeditor.cpp:1692
	virtual void Hide(); // override, scriptsequenceeditor.cpp:1715
protected: friend struct TInGameSequenceEditor;
	void GetDataFromSequence(); // scriptsequenceeditor.cpp:1709
	scripting::TSequence* GetSequence() { return m_sequence; } // scriptsequenceeditor.h:583
	scripting::TSequence* m_sequence; /* +0x108 */
	void SetSequence(scripting::TSequence* sequence); // scriptsequenceeditor.h:585
	bool m_bLoopAnim; /* +0x10C */
	TI_C_D_D_Element* m_pCurrentFrameElement; /* +0x110 */
}; // sizeof 0x114

struct TInGameSequenceEditorCharacterElement : public TI_C_D_D_Element
{
	RTTI_DECLARE_NO_ID(TInGameSequenceEditorCharacterElement, TI_C_D_D_Element)
	TInGameSequenceEditorCharacterElement(TInGameSequenceEditor* pMaster, ICharacter* pCharacter); // scriptsequenceeditor.cpp:2130
	virtual ~TInGameSequenceEditorCharacterElement() {} // override, scriptsequenceeditor.h:294
protected: friend struct TInGameSequenceEditor;
	ICharacter* m_pCharacter; /* +0x024 */
}; // sizeof 0x28

struct TInGameSequenceEditorEventElement : public TI_C_D_D_ElementGroup
{
	RTTI_DECLARE_NO_ID(TInGameSequenceEditorEventElement, TI_C_D_D_ElementGroup)
	TInGameSequenceEditorEventElement(TInteractiveConsoleDebugDisplay* pMaster, TTimeScrubberSequenceEventBase* pEvent); // scriptsequenceeditor.cpp:2178
	virtual ~TInGameSequenceEditorEventElement() {} // override, scriptsequenceeditor.h:346
	virtual void Tick(); // override, scriptsequenceeditor.cpp:2183
	static bool FilterByTick(TI_C_D_D_Element* pElement, const TString& tickString); // scriptsequenceeditor.cpp:2215
	static int SortElementsByTick(TI_C_D_D_Element* const* e1, TI_C_D_D_Element* const* e2); // scriptsequenceeditor.cpp:2222
protected: friend struct TInGameSequenceEditor;
	TTimeScrubberSequenceEventBase* m_pEvent; /* +0x1F0 */
}; // sizeof 0x1F4

struct TInGameSoundListGroup : public TInGameSequenceEditorBaseGroup
{
	friend struct TInGameSequenceEditor;
	TInGameSoundListGroup(TInGameSequenceEditor* pMasterDisplay); // scriptsequenceeditor.cpp:2243
	virtual ~TInGameSoundListGroup(); // override, scriptsequenceeditor.cpp:2265
	RTTI_DECLARE_NO_ID(TInGameSoundListGroup, TInGameSequenceEditorBaseGroup)
	virtual bool Init(); // override, scriptsequenceeditor.cpp:2271
	bool StartUp(); // scriptsequenceeditor.cpp:2283
	void LookUpSoundList(); // scriptsequenceeditor.cpp:2317
	virtual void DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent); // override, scriptsequenceeditor.cpp:2345
protected:
	TString m_currentGroup; /* +0x108 */
	TI_C_D_D_ElementGroup* m_pLoadedSoundList; /* +0x10C */
	TI_C_D_D_ElementGroup* m_pSoundList; /* +0x110 */
	TI_C_D_D_CommandList m_selectSoundCommand; /* +0x114 */
	bool m_bCreateNewLoadedSound; /* +0x16C */
	bool m_bSelectLoadedSound; /* +0x16D */
	bool m_bSelectSound; /* +0x16E */
	bool m_bLoad; /* +0x16F */
	TString m_selectedRefID; /* +0x170 */
	TString m_selectedSound; /* +0x174 */
	void GetLoadedSounds(); // scriptsequenceeditor.cpp:2322
	bool SelectionDone() { return !m_bSelectLoadedSound && !m_bSelectSound; }
	void GetChildNames(const StdAudio::StdAudioHierarchy& audioHierarchy, TI_C_D_D_ElementGroup* pGroup); // scriptsequenceeditor.cpp:2288
	virtual bool HasInputBeenUsed() const { return m_bInputUsed; } // override, scriptsequenceeditor.h:448
}; // sizeof 0x178

struct TInGameCreateTickEventGroup : public TInGameSequenceEditorBaseGroup
{
	TInGameCreateTickEventGroup(TInGameSequenceEditor* pMasterDisplay); // scriptsequenceeditor.cpp:2421
	virtual ~TInGameCreateTickEventGroup(); // override, scriptsequenceeditor.cpp:2427
	RTTI_DECLARE_NO_ID(TInGameCreateTickEventGroup, TInGameSequenceEditorBaseGroup) // FUNCTION: SHH 0x1086c760 // FUNCTION: SHH 0x1086c790 // FUNCTION: SHH 0x1086c810 // FUNCTION: SHH 0x1086c840 // Verify the tick-event RTTI macro family and vtable.
	virtual bool Init(); // override, scriptsequenceeditor.cpp:2439
	bool StartUp(); // scriptsequenceeditor.cpp:2462
	bool EventCreationDone(); // scriptsequenceeditor.cpp:2467
	virtual void DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent); // override, scriptsequenceeditor.cpp:2497
protected:
	TCharEvent_TickEvent* CreateTickEventFromEnum(const ECharTickEventTypes& eEventType); // scriptsequenceeditor.cpp:2601
	TInGameSequenceEditorEventElement* m_pEventData; /* +0x108 */
	bool m_bDoneCreatingEvent; /* +0x10C */
	ECharTickEventTypes m_eCreateEventType; /* +0x110 */
	bool m_bCreateEvent; /* +0x114 */
	bool m_bEventCreated; /* +0x115 */
	TArray<TCharEvent_TickEvent *> m_dCreatedEvents; /* +0x118 */
	TCharEvent_TickEvent* m_pLastCreatedEvent; /* +0x138 */
	TCharEventManager* m_pLastEventManager; /* +0x13C */
	TCharEvent_Sequence* m_pLastCharEventSequence; /* +0x140 */
	TI_C_D_D_CommandList m_exitCommand; /* +0x144 */
}; // sizeof 0x19C

struct TInGameCreateLoadEventGroup : public TInGameSequenceEditorBaseGroup
{
	TInGameCreateLoadEventGroup(TInGameSequenceEditor* pMasterDisplay); // scriptsequenceeditor.cpp:2620
	virtual ~TInGameCreateLoadEventGroup(); // override, scriptsequenceeditor.cpp:2626
	RTTI_DECLARE_NO_ID(TInGameCreateLoadEventGroup, TInGameSequenceEditorBaseGroup) // FUNCTION: SHH 0x1086c8a0 // FUNCTION: SHH 0x1086c8d0 // FUNCTION: SHH 0x1086c950 // FUNCTION: SHH 0x1086c980 // Verify the load-event RTTI macro family and vtable.
	virtual bool Init(); // override, scriptsequenceeditor.cpp:2638
	bool StartUp(); // scriptsequenceeditor.cpp:2661
	bool EventCreationDone(); // scriptsequenceeditor.cpp:2666
	virtual void DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent); // override, scriptsequenceeditor.cpp:2698
protected:
	TCharEventNode* CreateLoadEventFromEnum(const ECharLoadEventTypes& eEventType); // scriptsequenceeditor.cpp:2793
	TInGameSequenceEditorEventElement* m_pEventData; /* +0x108 */
	bool m_bDoneCreatingEvent; /* +0x10C */
	ECharLoadEventTypes m_eCreateEventType; /* +0x110 */
	bool m_bCreateEvent; /* +0x114 */
	bool m_bEventCreated; /* +0x115 */
	TCharEventManager* m_pLastEventManager; /* +0x118 */
	TCharEventNode* m_pLastCreatedEvent; /* +0x11C */
	TArray<TCharEventNode *> m_dCreatedEvents; /* +0x120 */
	TI_C_D_D_CommandList m_exitCommand; /* +0x140 */
}; // sizeof 0x198

struct TInGameSequenceEditorEventEditElement : public TI_C_D_D_ElementEdit
{
	RTTI_DECLARE_NO_ID(TInGameSequenceEditorEventEditElement, TI_C_D_D_ElementEdit)
	TInGameSequenceEditorEventEditElement(TInteractiveConsoleDebugDisplay* pMaster); // scriptsequenceeditor.cpp:2957
	virtual ~TInGameSequenceEditorEventEditElement() {} // override, scriptsequenceeditor.h:330
	virtual void Tick(); // override, scriptsequenceeditor.cpp:2906
	bool IsGettingString() { return m_bGettingString; } // scriptsequenceeditor.h:332
protected:
	void SetGettingString(bool);
	bool m_bGettingString; /* +0x3B4 */
}; // sizeof 0x3B8

struct TInGameSequenceEditorSoundListElement : public TI_C_D_D_Element
{
	RTTI_DECLARE_NO_ID(TInGameSequenceEditorSoundListElement, TI_C_D_D_Element)
	TInGameSequenceEditorSoundListElement(TInGameSoundListGroup* pMaster, const TString& refID, const TString& cueName); // scriptsequenceeditor.cpp:2835
	virtual ~TInGameSequenceEditorSoundListElement() {} // override, scriptsequenceeditor.h:307
	static bool FilterByRefID(TI_C_D_D_Element* pElement, const TString& partialRefID); // scriptsequenceeditor.cpp:2840
	static bool FilterBySoundName(TI_C_D_D_Element* pElement, const TString& partialSoundName); // scriptsequenceeditor.cpp:2852
	static int SortByRefID(TI_C_D_D_Element* const* p1, TI_C_D_D_Element* const* p2); // scriptsequenceeditor.cpp:2864
	static int SortBySoundName(TI_C_D_D_Element* const* p1, TI_C_D_D_Element* const* p2); // scriptsequenceeditor.cpp:2885
protected: friend struct TInGameSoundListGroup;
	TString m_refID; /* +0x024 */
	TString m_soundName; /* +0x028 */
}; // sizeof 0x2C

struct TInGameSequenceEditorSoundNameField : public TI_C_D_D_FieldTString
{
protected:
	bool m_bRefID; /* +0x014 */
	bool m_bSoundName; /* +0x015 */
public:
	RTTI_DECLARE_NO_ID(TInGameSequenceEditorSoundNameField, TI_C_D_D_FieldTString)
	TInGameSequenceEditorSoundNameField(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, TString& field); // scriptsequenceeditor.cpp:2808
	TInGameSequenceEditorSoundNameField(TInGameSequenceEditorSoundNameField& other); // scriptsequenceeditor.cpp:2813
	TInGameSequenceEditorSoundNameField& operator=(TInGameSequenceEditorSoundNameField& other); // scriptsequenceeditor.cpp:2818
	virtual ~TInGameSequenceEditorSoundNameField() {} // override, scriptsequenceeditor.h:368
	void SetRefID(bool bRefID) { m_bRefID = bRefID; } // scriptsequenceeditor.h:370
	bool IsRefID() { return m_bRefID; } // scriptsequenceeditor.h:371
	void SetSoundName(bool bSoundName) { m_bSoundName = bSoundName; } // scriptsequenceeditor.h:372
	bool IsSoundName() { return m_bSoundName; } // scriptsequenceeditor.h:373
protected:
	virtual void CopyThis(TI_C_D_D_Base* other); // override, scriptsequenceeditor.cpp:2824
}; // sizeof 0x18






































inline void TInGameSequenceSelectedGroup::SetSequence(scripting::TSequence* sequence) { ASSERT(sequence); m_sequence = sequence; }


























































inline TInGameEditEventsGroup* TInGameSequenceEditor::GetAllEventsGroup() { ASSERT(m_pAllEventsGroup); return m_pAllEventsGroup; }
inline TInGameEditEventsGroup* TInGameSequenceEditor::GetSelectedEventsGroup() { ASSERT(m_pSelectedEventsGroup); return m_pSelectedEventsGroup; }
inline TInGameCharacterSelectedGroup* TInGameSequenceEditor::GetCharacterSelectedGroup() { ASSERT(m_pCharacterSelectedGroup); return m_pCharacterSelectedGroup; }
inline TInGameSequenceSelectedGroup* TInGameSequenceEditor::GetSequenceSelectedGroup() { ASSERT(m_pSequenceSelectedGroup); return m_pSequenceSelectedGroup; }
inline TInGameSoundListGroup* TInGameSequenceEditor::GetSoundListGroup() { ASSERT(m_pSoundListGroup); return m_pSoundListGroup; }
inline TInGameCreateTickEventGroup* TInGameSequenceEditor::GetCreateTickEventGroup() { ASSERT(m_pCreateEventGroup); return m_pCreateEventGroup; }
inline TInGameCreateLoadEventGroup* TInGameSequenceEditor::GetCreateLoadEventGroup() { ASSERT(m_pCreateLoadEventGroup); return m_pCreateLoadEventGroup; }

inline ICharacter* TInGameSequenceEditor::GetSelectedCharacter() { ASSERT(m_pSelectedCharacter); return m_pSelectedCharacter; }

#endif
