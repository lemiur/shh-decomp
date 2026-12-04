#ifndef GAMEUI_H
#define GAMEUI_H

#include "StdColor.h"
#include "StdDynArray.h"
#include "StdString.h"
#include "GObjects/GOTypes.h"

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

struct TTimer;
struct TStatusBarColorSet;

struct TGameInterface
{
	struct TOverlay
	{
		float w;
		float h;
		float leftY;
		float rightY;
	};

	struct TWatch
	{
		enum
		{
			type_string = 0,
			type_int = 1,
			type_float = 2
		};

		TWatch* pNext;
		TString desc;
		void* pAddress;
		int type;
	};

	TGameInterface();
	~TGameInterface();
	void Message_Timed(const char* message, float time, const TRGBA& color, bool treatAsGameplay);
	void Message_Warning(const char* message);
	void DrawOverlay_Gameplay(const char* string, TGameInterface::TOverlay& overlay);
	void DrawOverlayInfo();
	void BeginFrame(float elapsed);
	void Render(bool drawHUD);
	void AddWatch(const TString&, const TString&);
	void AddWatch(const int&, const TString&);
	void AddWatch(const float&, const TString&);
	bool RemoveWatch(const void* pAddress);
	void AddReaction(const TReactionDesc& desc);
	void AddComboDisplay(const TString&);
	void ClearComboDisplays();
	TReactionDescDetailed& GetDetailedReaction() { return m_detailedReaction; } // gameui.h:124
	void Reset();
	void OnMapUnload();

protected:
	bool InsertWatch(const void* address, int type, const TString& desc);
	void Render_Messages(bool onlyGameplay);
	void Render_Watches();
	void Render_HUD();
	void DrawStatusBar(const char* label, int position, float current, float max, const TStatusBarColorSet& color);
	void DrawOverlay_Misc(bool left, const TRGBA& color, TGameInterface::TOverlay& overlay);
	void DrawOverlay_String(const char* value, const TRGBA& color, bool leftSide, TGameInterface::TOverlay& overlay, int indent, bool large);
	void DeleteList(TMessage*& pList);
	void DrawSpikeWarnings();
	void DrawBudgetWarnings();

	TGameInterface::TWatch* pWatch;
	TMessage* pTimed;
	TMessage* pImmediate;

	struct TGUIMemRecord
	{
		unsigned int nAllocs;
		unsigned int nDeallocs;
		float aps;
		float dps;
		void CalcRates(const TGameInterface::TGUIMemRecord&, float);
	};

	float m_fMemElapsed;
	TGameInterface::TGUIMemRecord m_aMemRecordOld;
	TArray<TString> m_dComboDisplays;

public:
	TReactionDescDetailed m_detailedReaction;
	TReactionDesc dReaction[3];
	int nReaction;
	float frameQueue_Novsync[16];
	float frameQueue_Full[16];
	int frameQueueCount;
	int frameQueueMax;
	float frameQueueDisplayElapse;
	float frameQueueDisplay_Full;
	float frameQueueDisplay_Novsync;
	int timerElapseFrameDisplay;
	int timerElapseFrameCount;
	unsigned __int64 clocksAtLastFrame;
	TTimer* m_pSlowestTimers[4];
	float m_pSlowestValues[4];
	float m_showLowFPSTimer;
	float m_showLowFPSDisplaySwap;
	float m_frozenFPS;
	int m_numberOfElementsToShow;
	float m_lowFPSTimeTotal;
	float m_lowFPSRootTimer;
	TTimer* m_pSpikeTimers[4];
	float m_pSpikeValues[4];
	float m_pSpikeDisplayTimes[4];
};

#endif
