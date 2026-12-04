#ifndef CONTROLLERCHEATDISPLAY_H
#define CONTROLLERCHEATDISPLAY_H

#include "InteractiveConsoleDebugDisplay.h"
#include "StdString.h"

struct TCheatDisplayEntry;
struct TTypeInfoPrim;
struct TI_C_D_D_ElementGroup;
struct TRectangle;
struct TVector2;

struct TControllerCheatDisplay : public TInteractiveConsoleDebugDisplay
{
private: friend struct TPhysicsCheatDisplay;
	TControllerCheatDisplay(); // controllercheatdisplay.cpp:19
	virtual ~TControllerCheatDisplay(); // override, controllercheatdisplay.cpp:24
	TI_C_D_D_CommandList m_displayCommand; /* +0x0AC */
	static TControllerCheatDisplay* ms_pInstance;
	unsigned int m_cheatModeFlags; /* +0x104 */
	bool m_bIsMutualyExclusiveCheat; /* +0x108 */
	int m_inputTimer; /* +0x10C */
	struct TCheatDisplayEntryWithFlag
	{
		TCheatDisplayEntry* m_pCheat; /* +0x000 */
		unsigned int m_flag; /* +0x004 */
		bool m_bOn; /* +0x008 */
	}; // sizeof 0xC
	TControllerCheatDisplay::TCheatDisplayEntryWithFlag* m_pJustExecutedCheat; /* +0x110 */
	TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag> m_dCheats; /* +0x114 */
	bool m_bCanDisplay; /* +0x134 */
	int m_visibilityLockCount; /* +0x138 */
	bool m_bDoDisplay; /* +0x13C */
	bool m_bPhysicsCheatActive; /* +0x13D */
public:
	RTTI_DECLARE_NO_ID(TControllerCheatDisplay, TInteractiveConsoleDebugDisplay) // controllercheatdisplay.h:159
	static TControllerCheatDisplay* Instance(); // controllercheatdisplay.cpp:126
	static void Tick(); // controllercheatdisplay.cpp:32
	virtual bool Init(); // override, controllercheatdisplay.cpp:99
	virtual void CreateMainGroup(TI_C_D_D_ElementGroup* pMainGroup); // override, controllercheatdisplay.cpp:163
	virtual void DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent); // override, controllercheatdisplay.cpp:172
	void AddCheat(TCheatDisplayEntry* pCheat); // controllercheatdisplay.cpp:136
	void DeleteCheats(); // controllercheatdisplay.cpp:337
	virtual bool CanDisplay(); // override, controllercheatdisplay.cpp:346
	bool IsPhysicsCheatActive(); // controllercheatdisplay.cpp:351
}; // sizeof 0x140

struct TCheatDisplayEntry
{
	TCheatDisplayEntry(); // controllercheatdisplay.cpp:367
	virtual ~TCheatDisplayEntry(); // vtbl slot 0, controllercheatdisplay.cpp:381
	TString m_name; /* +0x004 */
	TI_C_D_D_ElementGroup* m_pCheatDisplay; /* +0x008 */
	bool m_bMutualyExclusive; /* +0x00C */
	bool m_bLockVisibility; /* +0x00D */
	bool m_bTick; /* +0x00E */
	virtual void Tick(); // vtbl slot 1, controllercheatdisplay.cpp:361
	virtual bool Init(); // vtbl slot 2, controllercheatdisplay.cpp:356
	virtual bool ContinueDisplay(); // vtbl slot 3, controllercheatdisplay.cpp:372
	virtual void EndDisplay(); // vtbl slot 4, controllercheatdisplay.cpp:377
}; // sizeof 0x10

enum CAMERA_DEBUG_MODES
{
	CAMERA_DEBUG_MODE_NORMAL = 0,
	CAMERA_DEBUG_MODE_SLAYED = 1,
	CAMERA_DEBUG_MODE_OBJECT_CAM = 2,
	CAMERA_DEBUG_MODE_MAX = 3
};

struct TCameraCheatDisplay : public TCheatDisplayEntry
{
protected:
	CAMERA_DEBUG_MODES m_eDebugMode;
	unsigned int m_flags;
	bool m_bDrawCameraMenu;
	TI_C_D_D_ElementGroup* m_pCameraMenu;
	bool m_bPauseGame;
	bool m_bIncrementLightComplexity;
	TI_C_D_D_ElementEdit* m_pInitEdit;
	int m_cameraObjectIndex;

	struct TCameraCheatDisplayEditElement : public TI_C_D_D_ElementEdit
	{
		RTTI_DECLARE_NO_ID(TCameraCheatDisplayEditElement, TI_C_D_D_ElementEdit) // FUNCTION: SHH 0x1011c350 // FUNCTION: SHH 0x1011c380 // FUNCTION: SHH 0x1011c5a0 // FUNCTION: SHH 0x1011c5d0
		TCameraCheatDisplayEditElement(TInteractiveConsoleDebugDisplay* pMaster);
		virtual void Tick();
	protected:
		TI_C_D_D_CommandList m_valueTickUpCommands;
		TI_C_D_D_CommandList m_valueTickDownCommands;
	};

public:
	TCameraCheatDisplay();
	virtual ~TCameraCheatDisplay();
	virtual bool Init();
	virtual void Tick();
};

struct TPhysicsCheatDisplay : public TCheatDisplayEntry
{
	TPhysicsCheatDisplay(); // controllercheatdisplay.cpp:587
	virtual bool Init(); // override, controllercheatdisplay.cpp:564
	virtual void EndDisplay(); // override, controllercheatdisplay.cpp:576
}; // sizeof 0x10

struct TKillAllCheatDisplay : public TCheatDisplayEntry
{
	TKillAllCheatDisplay(); // controllercheatdisplay.cpp:598
	virtual bool Init(); // override, controllercheatdisplay.cpp:592
}; // sizeof 0x10

struct TKillNearestCheatDisplay : public TCheatDisplayEntry
{
	TKillNearestCheatDisplay(); // controllercheatdisplay.cpp:603
	virtual bool Init(); // override, controllercheatdisplay.cpp:608
}; // sizeof 0x10

struct TKillAllButNearestCheatDisplay : public TCheatDisplayEntry
{
	TKillAllButNearestCheatDisplay(); // controllercheatdisplay.cpp:614
	virtual bool Init(); // override, controllercheatdisplay.cpp:619
}; // sizeof 0x10

struct TGodModeCheatDisplay : public TCheatDisplayEntry
{
	TGodModeCheatDisplay(); // controllercheatdisplay.cpp:625
	virtual bool Init(); // override, controllercheatdisplay.cpp:630
	virtual void EndDisplay(); // override, controllercheatdisplay.cpp:636
}; // sizeof 0x10

struct TPauseCheatDisplay : public TCheatDisplayEntry
{
	TPauseCheatDisplay(); // controllercheatdisplay.cpp:641
	virtual bool Init(); // override, controllercheatdisplay.cpp:646
	virtual void EndDisplay(); // override, controllercheatdisplay.cpp:652
}; // sizeof 0x10

#endif
