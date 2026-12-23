#ifndef GAMECONSOLEDEBUGDISPLAYS_H
#define GAMECONSOLEDEBUGDISPLAYS_H
#include "CameraPriorityNames.h"
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../Slayer/Standard/StdColor.h"
#include "StdDynArray.hpp"
#include "../../Slayer/Standard/StdSimple.h"
#include "../../Slayer/Standard/StdFuncProfiler.h"
#include "../../Slayer/Standard/StdStatistics.h"
#include "GObjects/GOTypes.h"
#include "TCameraInterp.h"
#include "StdMem_Track.h"
struct TCharacterProfile;
struct TProfRecord {
	TCharacterProfile* prof; /* +0x000 */
	float totalTime; /* +0x004 */
	static int Sort(const TProfRecord* p1, const TProfRecord* p2); // gameconsoledebugdisplays.cpp:738
}; // sizeof 0x8
#include "CameraDebugModes.h"
struct TFXHandleRecord {
	TFXHandleRecord(); // gameconsoledebugdisplays.cpp:847
	const char* fxName; /* +0x000 */
	const char* ownerName; /* +0x004 */
	int active; /* +0x008 */
	int inactive; /* +0x00C */
	static int SortTotal(const TFXHandleRecord* p1, const TFXHandleRecord* p2); // gameconsoledebugdisplays.cpp:854
	static int SortInactive(const TFXHandleRecord* p1, const TFXHandleRecord* p2); // gameconsoledebugdisplays.cpp:864
	static int SortActive(const TFXHandleRecord* p1, const TFXHandleRecord* p2); // gameconsoledebugdisplays.cpp:872
}; // sizeof 0x10
#include "AIDebugStateNames.h"
struct TShowInfo
{
	const char* pClassName; /* +0x000 */
	int sortOrder; /* +0x004 */
	int depth; /* +0x008 */
	int count; /* +0x00C */
	int spikeID; /* +0x010 */
	float time; /* +0x014 */
	float spikeTime; /* +0x018 */
}; // sizeof 0x1C

struct ICharacter;
struct TScriptTimer
{
	const char* pName; /* +0x000 */
	float playerTime; /* +0x004 */
	float sumTime; /* +0x008 */
	ICharacter* pHighChar; /* +0x00C */
	float highVal; /* +0x010 */
	int numChars; /* +0x014 */
}; // sizeof 0x18

struct TCharTypeRecord
{
	const char* name; /* +0x000 */
	int count; /* +0x004 */
}; // sizeof 0x8

namespace StdAudio { struct StdAudioHierarchy; }
struct ICharacter;
struct IObject;
struct TAIDebugMsg;
struct TColor;
struct TConsoleDebugDisplay;
struct TFunctionProfiler;
struct TGDamage;
struct TNetworkInfo;
struct TRGB;
struct TRGBA;
struct TRectangle;
struct TShowInfo;
struct TStreamingBucketSizeMeter;
struct TString;
struct TTimer;
struct TTriggerInfo;
struct TTypeInfoPrim;
struct TVector2;

struct TConsoleDebugDisplayActiveCharacters : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayActiveCharacters, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayActiveFX : public TConsoleDebugDisplay
{
	enum
	{
		sortAll = 0,
		sortInactive = 1,
		sortActive = 2,
		sortTotal = 3,
	};
	RTTI_DECLARE(TConsoleDebugDisplayActiveFX, TConsoleDebugDisplay)
	TConsoleDebugDisplayActiveFX();
	virtual void DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent); // override
	static void Tick(float elapsed);
	static TConsoleDebugDisplayActiveFX* s_pGlobal;
	static int s_nSortOrder;

}; // sizeof 0x10

struct TConsoleDebugDisplayAIInfo : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayAIInfo, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayAnimation : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayAnimation, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayBoneUpdateInfo : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayBoneUpdateInfo, TConsoleDebugDisplay)
	struct TBoneUpdatesPerCharacter
	{
		const char* const m_pCharacterName; /* +0x000 */
		int m_NumberOfBonesUpdated_Pickups; /* +0x004 */
		int m_NumberOfBonesUpdated_Capsules; /* +0x008 */
		TBoneUpdatesPerCharacter(const char* pName)
			: m_pCharacterName(pName), m_NumberOfBonesUpdated_Pickups(0), m_NumberOfBonesUpdated_Capsules(0)
		{
		}
	}; // sizeof 0xC
	int m_NumberOfBonesUpdated_Pickups; /* +0x010 */
	int m_NumberOfBonesUpdated_Capsules; /* +0x014 */
	TArray<TConsoleDebugDisplayBoneUpdateInfo::TBoneUpdatesPerCharacter *> m_dBoneUpdatesPerCharacter; /* +0x018 */
private:
	bool m_InTimeFreezeMode; /* +0x038 */
	int m_Saved_Pickups; /* +0x03C */
	int m_Saved_Capsules; /* +0x040 */
	TArray<TConsoleDebugDisplayBoneUpdateInfo::TBoneUpdatesPerCharacter *> m_dSavedBoneUpdatesPerCharacter; /* +0x044 */
public:
	TConsoleDebugDisplayBoneUpdateInfo();
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override
	virtual void PostRender(); // override
	void ResetWorkingData();
	void UpdateSavedData();
	bool BoneUpdatesPerCharacterContains(const char* pName);
	TConsoleDebugDisplayBoneUpdateInfo::TBoneUpdatesPerCharacter* AddBoneUpdatesPerCharacter(const char* pName);
	TConsoleDebugDisplayBoneUpdateInfo::TBoneUpdatesPerCharacter* GetBoneUpdatesPerCharacter(const char* pName);
}; // sizeof 0x64

struct TConsoleDebugDisplayCamera : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayCamera, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayCameraControl : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayCameraControl, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayCharacterManager : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayCharacterManager, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayCharPhysics : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayCharPhysics, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayChunks : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayChunks, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayCinematicEvents : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayCinematicEvents, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayCinematics : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayCinematics, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayCollision : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayCollision, TConsoleDebugDisplay)
	TConsoleDebugDisplayCollision();
	virtual void DrawDebugInfo(const TRectangle& rect, const TVector2& vTextExtent); // override
	virtual void Hide(); // override
	virtual void Show(); // override
	enum ESection
	{
		SECTION_WorldCollision = 0,
		SECTION_Static = 1,
		SECTION_Dynamic = 2,
		SECTION_Phantoms = 3,
		SECTION_NavMesh = 4,
		SECTION_NavMesh_ShowNodeIDs = 5,
		SECTION_NavMesh_ShowFaceIDs = 6,
		SECTION_NavMesh_ShowBlockedFaces = 7,
		SECTION_NavMesh_ShowSectors = 8,
		SECTION_Meshes = 9,
		SECTION_MAX = 10,
	}; // sizeof 0x4
protected:
	int m_eSection; /* +0x010 */
	bool m_bSectionEnabled[SECTION_MAX]; /* +0x014 */

}; // sizeof 0x20

struct TConsoleDebugDisplayDamage : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayDamage, TConsoleDebugDisplay)
	struct TDamageInfo
	{
		float fTimeSinceEvent; /* +0x000 */
		char* pszDesc1; /* +0x004 */
		char* pszDesc2; /* +0x008 */
		TDamageInfo() : fTimeSinceEvent(0.0f), pszDesc1(NULL), pszDesc2(NULL) {} // gameconsoledebugdisplays.h:547
		void Free() { delete[] pszDesc1; delete[] pszDesc2; }
	}; // sizeof 0xC
	virtual ~TConsoleDebugDisplayDamage() { m_dInfo.Reset(); } // override
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override
	virtual void OnMapUnload(); // override
	static void Tick(float fElapsed);
	static void AddDamageInfo(const TGDamage& aDamage);
	static TArray<TConsoleDebugDisplayDamage::TDamageInfo> m_dInfo;

}; // sizeof 0x10

struct TConsoleDebugDisplayDebugInfo : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayDebugInfo, TConsoleDebugDisplay)
	void DrawCharDebug(TVector2& vOffset, ICharacter* lpCharacter, bool isPrimary, const TVector2& vTextExtent);
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayDialogLoad : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayDialogLoad, TConsoleDebugDisplay)
	struct TTrackLine
	{
		bool valid; /* +0x000 */
		char charClass[32]; /* +0x001 */
		int id; /* +0x024 */
		float miliseconds; /* +0x028 */
		char filename[16]; /* +0x02C */
		char text[60]; /* +0x03C */
		TTrackLine() { MemSet(this, 0, sizeof(TTrackLine)); }
	}; // sizeof 0x78
	static TConsoleDebugDisplayDialogLoad::TTrackLine dTrack[16];
	static int nTrack;
	static unsigned __int64 timerClocks;
	static void BeginAddLine(IObject* pObject);
	static void EndAddLine();
	static void Line_SetFileName(const char* pName);
	static void Line_SetText(const char* pText);
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayDialogue : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayDialogue, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayFacialAnimation : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayFacialAnimation, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayFuncTime : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayFuncTime, TConsoleDebugDisplay)
	virtual void Show(); // override
	virtual void Hide(); // override
	virtual void DrawDebugInfo(const TRectangle& rect, const TVector2& vTextExtent); // override
protected:
	TConsoleDebugDisplayFuncTime();
	TFunctionProfiler* m_pProfiler; /* +0x010 */
private:
	bool m_frozenList; /* +0x014 */
	bool m_frameFuncsOnly; /* +0x015 */
	TArray<TFunctionProfiler::TEntry *> m_sortedList; /* +0x018 */

}; // sizeof 0x38

struct TConsoleDebugDisplayGamma : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayGamma, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent); // override
	virtual void PostRender(); // override
	virtual void Hide(); // override
	TRectangle m_windowRect; /* +0x010 */

}; // sizeof 0x20

struct TConsoleDebugDisplayGOAP : public TConsoleDebugDisplay
{
	enum EDebugState
	{
		Minimal = 0,
		ShowTrace = 1,
		Plan = 2,
		Target = 3,
		Senses = 4,
		Trans = 5,
		Nav = 6,
		StateCount = 7,
	}; // sizeof 0x4
	int m_eState; /* +0x010 */
	int m_nTraceOffset; /* +0x014 */
	unsigned int m_nPrevTraceCount; /* +0x018 */
	RTTI_DECLARE(TConsoleDebugDisplayGOAP, TConsoleDebugDisplay)
	TConsoleDebugDisplayGOAP() : m_eState(0), m_nTraceOffset(0), m_nPrevTraceCount(0) {}
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override
	static ICharacter* GetCharacterClosestToCamera();
	static int MessageSortFunction(const TAIDebugMsg** p1, const TAIDebugMsg** p2);
}; // sizeof 0x1C

struct TConsoleDebugDisplayHeadTracking : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayHeadTracking, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayInventory : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayInventory, TConsoleDebugDisplay)
	TConsoleDebugDisplayInventory();
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayLightTime : public TConsoleDebugDisplay
{
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayMemory : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayMemory, TConsoleDebugDisplay)
	TConsoleDebugDisplayMemory();
	virtual ~TConsoleDebugDisplayMemory() { s_pGlobal = 0; }
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override
	virtual void PostRender(); // override
	virtual void Show(); // override
	typedef void (*TReportLine)(const char*, bool, bool);
	static void Report(void (*output)(const char*, bool, bool), int groupIndex);
	static void ReportLog(const char* pBuffer, bool flagerror, bool rsxMemory);
	static void Tick(float elapsed);
	unsigned int news; /* +0x010 */
	unsigned int deletes; /* +0x014 */
	TVector2 vOffset; /* +0x018 */
	TVector2 vTextExtent; /* +0x020 */
	TRectangle windowArea; /* +0x028 */
	TRectangle percentageBar[2]; /* +0x038 */
	float percentage[2]; /* +0x058 */
	int groupIndex; /* +0x060 */
	bool showAll; /* +0x064 */
	struct TAllocTrack
	{
		int nString; /* +0x000 */
		int nTotal; /* +0x004 */
	}; // sizeof 0x8
	int m_alloc_queue; /* +0x068 */
	int m_alloc_count; /* +0x06C */
	TConsoleDebugDisplayMemory::TAllocTrack m_dAlloc[32]; /* +0x070 */
	static TConsoleDebugDisplayMemory* s_pGlobal;

}; // sizeof 0x170

struct TConsoleDebugDisplayMusic : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayMusic, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayNetwork : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayNetwork, TConsoleDebugDisplay)
	TConsoleDebugDisplayNetwork();
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override
	static void Tick(float elapsed);
	static void AddNewNetworkEvent(const int playerId, const TString& msg, const bool isImportant);
private:
	static TConsoleDebugDisplayNetwork* s_pGlobal;
	int m_expandIndex; /* +0x010 */
	bool m_showSub; /* +0x014 */
	static TArray<TNetworkInfo> m_dNetworkInfo;

}; // sizeof 0x18

struct TConsoleDebugDisplayParticleProfile : public TConsoleDebugDisplay
{
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayPhysicsEngine : public TConsoleDebugDisplay
{
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayProfileMeshes : public TConsoleDebugDisplay
{
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayReaction : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayReaction, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayRenderTime : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayRenderTime, TConsoleDebugDisplay)
	bool initialized; /* +0x010 */
	TArray<TShowInfo> dInfo; /* +0x014 */
	TConsoleDebugDisplayRenderTime() { initialized = false; }
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x34

struct TConsoleDebugDisplayScriptTime : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayScriptTime, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplaySleep : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplaySleep, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override
	static void Tick(float elapsed);
	static bool s_bShowAwake;

}; // sizeof 0x10

struct TConsoleDebugDisplaySound : public TConsoleDebugDisplay
{
	struct TSoundDebugKeyRepeater
	{
		TSoundDebugKeyRepeater(unsigned int nKey, unsigned int nAlternateKey);
		void Reset();
		void Update(float fTime);
		unsigned int m_nKey; /* +0x000 */
		unsigned int m_nAlternateKey; /* +0x004 */
		bool m_bKeyPress; /* +0x008 */
		float m_fNextRepeatTime; /* +0x00C */
	}; // sizeof 0x10
	struct TSoundDebugTextElement
	{
		// vfptr /* +0x000 */, 8-slot vtable
		TSoundDebugTextElement(const char* lpszText);
		virtual ~TSoundDebugTextElement() {}
		virtual void OnIncrement() {} // FUNCTION: SHH 0x1019a500 // Verify the emitted default callback.
		virtual void OnDecrement() {} // FUNCTION: SHH 0x1019a510 // Verify the emitted default callback.
		virtual void OnSelected(bool bFromAbove); // vtbl slot 3
		virtual void OnDeselected(); // vtbl slot 4
		virtual void OnSelectedItemNotVisible(bool bIsAbove); // vtbl slot 5
		virtual void ProcessInput(); // vtbl slot 6
		virtual void Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents); // vtbl slot 7
		TString m_Text; /* +0x004 */
		TString m_Prefix; /* +0x008 */
		TConsoleDebugDisplaySound::TSoundDebugTextElement* m_pParentElement; /* +0x00C */
		bool m_bSelected; /* +0x010 */
		bool m_bIsCue; /* +0x011 */
		static TConsoleDebugDisplaySound::TSoundDebugKeyRepeater ms_UpKeyRepeater;
		static TConsoleDebugDisplaySound::TSoundDebugKeyRepeater ms_DownKeyRepeater;

	}; // sizeof 0x14
	struct TSoundDebugListElement : public TConsoleDebugDisplaySound::TSoundDebugTextElement
	{
		TSoundDebugListElement(const char* lpszText);
		virtual ~TSoundDebugListElement() {}
		virtual void Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents); // override
		virtual void GetList(TArray<TString>&) const {} // FUNCTION: SHH 0x1019a5b0 // Verify the emitted default callback.

	}; // sizeof 0x14
	struct TSoundDebugGroupElement : public TConsoleDebugDisplaySound::TSoundDebugTextElement
	{
		TSoundDebugGroupElement(const char* lpszText);
		virtual ~TSoundDebugGroupElement(); // override
		virtual void OnIncrement(); // override
		virtual void OnDecrement(); // override
		virtual void ProcessInput(); // override
		virtual void Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents); // override
		virtual void AddElement(TConsoleDebugDisplaySound::TSoundDebugTextElement* pElement); // vtbl slot 8
		void DeleteElements();
		void SortElements();
		TArray<TConsoleDebugDisplaySound::TSoundDebugTextElement *> m_ElementList; /* +0x014 */
		int m_nCurrentElement; /* +0x034 */

	}; // sizeof 0x38
	struct TSoundDebugScrollableGroupElement : public TConsoleDebugDisplaySound::TSoundDebugGroupElement
	{
		TSoundDebugScrollableGroupElement();
		virtual ~TSoundDebugScrollableGroupElement() {}
		virtual void OnIncrement(); // override
		virtual void OnDecrement(); // override
		virtual void OnSelectedItemNotVisible(bool bIsAbove); // override
		virtual void Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents); // override
		int m_nLineOffset; /* +0x038 */
		int m_nProcessedLines; /* +0x03C */
		int m_nMaxProcessableLines; /* +0x040 */
		int m_nSkipLines; /* +0x044 */
		int m_nExtraLines; /* +0x048 */

	}; // sizeof 0x4C
	struct TSoundDebugCollapsibleGroupElement : public TConsoleDebugDisplaySound::TSoundDebugGroupElement
	{
		TSoundDebugCollapsibleGroupElement(const char* lpszName);
		virtual ~TSoundDebugCollapsibleGroupElement() {}
		virtual void OnDecrement(); // override
		virtual void OnSelected(bool bFromAbove); // override
		virtual void ProcessInput(); // override
		virtual void Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents); // override
		virtual void AddElement(TConsoleDebugDisplaySound::TSoundDebugTextElement* pElement); // override
		bool m_bExpanded; /* +0x038 */

	}; // sizeof 0x3C
	struct TSoundDebugGeneralElement : public TConsoleDebugDisplaySound::TSoundDebugTextElement
	{
		TSoundDebugGeneralElement();
		virtual ~TSoundDebugGeneralElement() {}
		virtual void OnSelected(bool bFromAbove); // override

	}; // sizeof 0x14
	struct TSoundDebugPreviewElement : public TConsoleDebugDisplaySound::TSoundDebugTextElement
	{
		TSoundDebugPreviewElement();
		virtual ~TSoundDebugPreviewElement() {}
		virtual void OnSelected(bool bFromAbove); // override

	}; // sizeof 0x14
	struct TSoundDebugReverbElement : public TConsoleDebugDisplaySound::TSoundDebugTextElement
	{
		TSoundDebugReverbElement();
		virtual void OnSelected(bool bFromAbove); // override

	}; // sizeof 0x14
	struct TSoundDebugVUMeterElement : public TConsoleDebugDisplaySound::TSoundDebugTextElement
	{
		TSoundDebugVUMeterElement();
		virtual void OnSelected(bool bFromAbove); // override
		virtual void Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents); // override
	protected:
		virtual void DrawLevels(); // vtbl slot 8
		virtual void DrawFullCircle(const TVector2& center, float width, float height, int lineSegsTimes4, const TRGBA& color); // vtbl slot 9
		virtual void DrawVU(float x, float y, const TRGBA& backgroundColor, const TRGBA& lineColor, float volume, const TString& label); // vtbl slot 10

	}; // sizeof 0x14
	struct TSoundDebugHierarchyElement : public TConsoleDebugDisplaySound::TSoundDebugCollapsibleGroupElement
	{
		TSoundDebugHierarchyElement(const StdAudio::StdAudioHierarchy* pHierarchy);
		virtual ~TSoundDebugHierarchyElement() {}
		virtual void OnDecrement(); // override
		virtual void OnSelected(bool bFromAbove); // override
		const StdAudio::StdAudioHierarchy* m_pHierarchy; /* +0x03C */

	}; // sizeof 0x40
	struct TSoundDebugCueElement : public TConsoleDebugDisplaySound::TSoundDebugTextElement
	{
		TSoundDebugCueElement(const StdAudio::StdAudioHierarchy* pHierarchy);
		virtual ~TSoundDebugCueElement() {}
		virtual void ProcessInput(); // override
		const StdAudio::StdAudioHierarchy* m_pHierarchy; /* +0x014 */

	}; // sizeof 0x18
	struct TSoundDebugReverbPresetElement : public TConsoleDebugDisplaySound::TSoundDebugTextElement
	{
		TSoundDebugReverbPresetElement(const char* lpszName);
		virtual void ProcessInput(); // override

	}; // sizeof 0x14
	struct TSoundDebugCurrentReverbPresetElement : public TConsoleDebugDisplaySound::TSoundDebugTextElement
	{
		TSoundDebugCurrentReverbPresetElement();
		virtual void Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents); // override

	}; // sizeof 0x14
	struct TSoundDebugSettingsElement : public TConsoleDebugDisplaySound::TSoundDebugListElement
	{
		TSoundDebugSettingsElement(const char* lpszName);
		virtual ~TSoundDebugSettingsElement() {}
		virtual void GetList(TArray<TString>& dList) const; // override

	}; // sizeof 0x14
	struct TSoundDebugConfigurationsElement : public TConsoleDebugDisplaySound::TSoundDebugListElement
	{
		TSoundDebugConfigurationsElement(const char* lpszName);
		virtual ~TSoundDebugConfigurationsElement() {}
		virtual void GetList(TArray<TString>& dList) const; // override

	}; // sizeof 0x14
	struct TSoundDebugActiveSoundsElement : public TConsoleDebugDisplaySound::TSoundDebugListElement
	{
		TSoundDebugActiveSoundsElement(const char* lpszName);
		virtual ~TSoundDebugActiveSoundsElement() {}
		virtual void GetList(TArray<TString>& dList) const; // override

	}; // sizeof 0x14
	RTTI_DECLARE(TConsoleDebugDisplaySound, TConsoleDebugDisplay)
	TConsoleDebugDisplaySound();
	virtual void Show(); // override
	virtual void Hide(); // override
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override
	void InitMainMenu();
	void ShutdownMainMenu();
	void InitGeneralMenu();
	void ShutdownGeneralMenu();
	void ActivateGeneralMenu();
	void InitPreviewMenu();
	void ShutdownPreviewMenu();
	void ActivatePreviewMenu();
	void InitVUMeterMenu();
	void ShutdownVUMeterMenu();
	void ActivateVUMeterMenu();
	void SetPreviewHierarchy(const StdAudio::StdAudioHierarchy* pHierarchy);
	void PreviewSound(const TString& strCueName);
	void InitReverbMenu();
	void ShutdownReverbMenu();
	void ActivateReverbMenu();
	virtual void OnMapUnload(); // override
	static TConsoleDebugDisplaySound* m_pInstance;
	static bool m_bShowMeters;
private:
	void AddHierarchy(TConsoleDebugDisplaySound::TSoundDebugGroupElement* pGroup, const StdAudio::StdAudioHierarchy* pHierarchy);
	void StopSound();
	void Init();
	void Shutdown();
	TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement* m_pMainGroup; /* +0x010 */
	TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement* m_pGeneralGroup; /* +0x014 */
	TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement* m_pHierarchyGroup; /* +0x018 */
	TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement* m_pSoundGroup; /* +0x01C */
	TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement* m_pReverbListGroup; /* +0x020 */
	TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement* m_pReverbGroup; /* +0x024 */
	TArray<TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement *> m_ActiveGroups; /* +0x028 */
	int m_nSubMenuColumn; /* +0x048 */
	unsigned int m_SoundHandle; /* +0x04C */

}; // sizeof 0x50

struct TConsoleDebugDisplaySpawner : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplaySpawner, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override
	struct TObject
	{
		int id; /* +0x000 */
		float elapsed; /* +0x004 */
	}; // sizeof 0x8
	TArray<TConsoleDebugDisplaySpawner::TObject> m_dObject; /* +0x010 */

}; // sizeof 0x30

struct TConsoleDebugDisplayStandard : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayStandard, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayStatistics : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayStatistics, TConsoleDebugDisplay)
	TConsoleDebugDisplayStatistics();
	virtual ~TConsoleDebugDisplayStatistics() { s_pGlobal = 0; }
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override
	void ShowGroup(EStatCategory cat, TVector2& vOffset, const TVector2& vTextExtent);
	static void Tick(float elapsed);
	int groupIndex; /* +0x010 */
	static TConsoleDebugDisplayStatistics* s_pGlobal;

}; // sizeof 0x14

struct TConsoleDebugDisplayStreamCinematic : public TConsoleDebugDisplay
{
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugDisplayStreaming : public TConsoleDebugDisplay
{
	static void* displayHandle;
	static bool s_forceRender;
	static bool s_bExpand;
	static int s_groupFocus;
	static TConsoleDebugDisplayStreaming* s_pGlobalInst;
	static TStreamingBucketSizeMeter s_SizeMeters[16];
	TConsoleDebugDisplayStreaming() { s_pGlobalInst = this; m_pMessage = NULL; m_nMessage = 0; s_bExpand = false; s_groupFocus = 0; }
	virtual void DrawDebugInfo(const TRectangle& rect, const TVector2& vTextExtent); // override
	void DisplayWarning(const TString& str);
	static void AddSizeMeter(int index, float x, float y, float percent, bool bIsTotal);
	void Frame(float elapsed);
	static void Tick(float elapsed);
	virtual void PostRender(); // override
protected:
	void DrawLineString(TVector2& vOffset, const TVector2& vTextExtent, const TRGBA& color, const TString& str);
	struct TMessage
	{
		TConsoleDebugDisplayStreaming::TMessage* pNext; /* +0x000 */
		TString message; /* +0x004 */
		float timeShown; /* +0x008 */

	}; // sizeof 0xC
	TConsoleDebugDisplayStreaming::TMessage* m_pMessage; /* +0x010 */
	int m_nMessage; /* +0x014 */

}; // sizeof 0x18

struct TConsoleDebugDisplayTickTime : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayTickTime, TConsoleDebugDisplay)
	bool initialized; /* +0x010 */
	TArray<TShowInfo> dInfo; /* +0x014 */
	TConsoleDebugDisplayTickTime() { initialized = false; }
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x34

struct TConsoleDebugDisplayTimer : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayTimer, TConsoleDebugDisplay)
	TConsoleDebugDisplayTimer();
	void AccumulateTimerValue(TTimer* pMgr, TArray<float>& dTime);
	void LoadBudgets();
	void DrawTimer(const TRectangle& rcArea, TVector2& vOffset, int depth, TTimer* pMgr, const TVector2& vTextExtent, float minTime, int maxDepth, TTimer* pHighlight);
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override
	virtual void PostRender(); // override
	static void Tick(float elapsed);
	static bool s_bLogNextFrame;
	static TConsoleDebugDisplayTimer* s_pGlobal;
	int m_expandIndex; /* +0x010 */
	int m_timerContextIndex; /* +0x014 */
	bool m_showSub; /* +0x018 */
	bool m_hasShown; /* +0x019 */
private:
	float m_lastDisplayTime; /* +0x01C */
	int m_minDisplayTimeComputeIndex; /* +0x020 */
	bool m_budgetLoaded; /* +0x024 */
	float m_budget[16]; /* +0x028 */
	TArray<TTimer*> m_dTimer; /* +0x068 */
	TArray<TRectangle> m_dBarRect; /* +0x088 */
	TArray<TColor> m_dBarColor; /* +0x0A8 */
}; // sizeof 0xC8

struct TConsoleDebugDisplayTrace : public TConsoleDebugDisplay
{
	struct TTraceInfo
	{
		float elapsedZero; /* +0x000 */
		int id; /* +0x004 */
		int count[3]; /* +0x008 */
	}; // sizeof 0x14
	TArray<TConsoleDebugDisplayTrace::TTraceInfo> dInfo; /* +0x010 */
	virtual void DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent); // override

}; // sizeof 0x30

struct TConsoleDebugDisplayTrigger : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayTrigger, TConsoleDebugDisplay)
	TConsoleDebugDisplayTrigger();
	virtual ~TConsoleDebugDisplayTrigger() { m_dTriggers.Reset(); }
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override
	static unsigned int AddNewTriggerEvent(const TTriggerInfo& aInfo);
	static TTriggerInfo* GetTriggerEvent(unsigned int nEventID);
	static void Tick(float fElapsed);
	static void GetTriggerInfoString(const TTriggerInfo& aInfo, TString& strInfo);
	static int GetIndexFromEventID(unsigned int nEventID);
	static void Clear() { m_dTriggers.Clear(); }
private:
	static int m_FilterToDisplay;
	static unsigned int m_nLastEventID;
	static TArray<TTriggerInfo> m_dTriggers;

}; // sizeof 0x10

struct TConsoleDebugDisplayUserInterface : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugDisplayUserInterface, TConsoleDebugDisplay)
	TConsoleDebugDisplayUserInterface();
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugInput : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugInput, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleDebugSKUMemory : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugSKUMemory, TConsoleDebugDisplay)
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TConsoleLayeredAnimationDebugInfo : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleLayeredAnimationDebugInfo, TConsoleDebugDisplay)
	static void Tick(float fElapsed);
	void DrawCharDebug(TVector2& vOffset, ICharacter* lpCharacter, bool isPrimary, const TVector2& vTextExtent, bool showDetails);
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override
	enum
	{
		DUMP_SLOT_ENTRIES = 0,
		DUMP_FADE_ENTRIES = 1,
	};
	static int expandIndex;
	static int dumpMode;

}; // sizeof 0x10

struct TConsoleSimpleDebugDisplayDebugInfo : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleSimpleDebugDisplayDebugInfo, TConsoleDebugDisplay)
	void DrawCharDebug(TVector2& vOffset, ICharacter* lpCharacter, bool isPrimary, const TVector2& vTextExtent);
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent); // override

}; // sizeof 0x10

struct TInteractiveConsoleDisplay : public TConsoleDebugDisplay
{
	struct TElement
	{
		// vfptr /* +0x000 */, 3-slot vtable
		TElement() : m_canHaveFocus(false) {}
		virtual ~TElement() {} // FUNCTION: SHH 0x10198ed0
		virtual void TickAndDraw(bool hasFocus); // vtbl slot 1
		virtual void GainedFocus(bool fromTop) {} // FUNCTION: SHH 0x10198ef0
		void AddLine(const TString& line, const TColor& color, DBGALIGN align);
		bool m_canHaveFocus; /* +0x004 */
		static bool ms_curElementHasFocus;
		static unsigned int ms_indent;

	}; // sizeof 0x8
	struct TElementText : public TInteractiveConsoleDisplay::TElement
	{
		TElementText(const TString& title, const TString& text);
		virtual ~TElementText() {} // override
		virtual void TickAndDraw(bool hasFocus); // override
		TString m_title; /* +0x008 */
		TString m_text; /* +0x00C */
		TColor m_color; /* +0x010 */
		DBGALIGN m_align; /* +0x014 */

	}; // sizeof 0x18
	struct TElementTextEdit : public TInteractiveConsoleDisplay::TElementText
	{
		TElementTextEdit(const TString& title, const TString& text)
			: TElementText(title, text), m_userChangedText(false)
		{
			m_editedText = text;
			m_canHaveFocus = true;
		}
		virtual ~TElementTextEdit() {} // override
		virtual void TickAndDraw(bool hasFocus); // override
		TString m_editedText; /* +0x018 */
		bool m_userChangedText; /* +0x01C */

	}; // sizeof 0x20
	struct TElementVarEdit_Bool : public TInteractiveConsoleDisplay::TElementTextEdit
	{
		TElementVarEdit_Bool(TString& title, bool& var);
		virtual ~TElementVarEdit_Bool() {} // override
		virtual void TickAndDraw(bool hasFocus); // override
		bool& m_var; /* +0x020 */

	}; // sizeof 0x24
	struct TElementVarEdit_Float : public TInteractiveConsoleDisplay::TElementTextEdit
	{
		TElementVarEdit_Float(const TString& title, float& var);
		virtual ~TElementVarEdit_Float() {} // override
		virtual void TickAndDraw(bool hasFocus); // override
		float& m_var; /* +0x020 */

	}; // sizeof 0x24
	struct TElementVarEdit_Slong : public TInteractiveConsoleDisplay::TElementTextEdit
	{
		TElementVarEdit_Slong(const TString& title, int& var);
		virtual ~TElementVarEdit_Slong() {} // override
		virtual void TickAndDraw(bool hasFocus); // override
		int& m_var; /* +0x020 */

	}; // sizeof 0x24
	struct TElementVarEdit_Ulong : public TInteractiveConsoleDisplay::TElementTextEdit
	{
		TElementVarEdit_Ulong(const TString& title, unsigned int& var);
		virtual ~TElementVarEdit_Ulong() {} // override
		virtual void TickAndDraw(bool hasFocus); // override
		unsigned int& m_var; /* +0x020 */

	}; // sizeof 0x24
	struct TElementVarEdit_TString : public TInteractiveConsoleDisplay::TElementTextEdit
	{
		TElementVarEdit_TString(const TString& title, TString& var);
		virtual ~TElementVarEdit_TString() {} // override
		virtual void TickAndDraw(bool hasFocus); // override
		TString& m_var; /* +0x020 */

	}; // sizeof 0x24
	struct TElementList : public TInteractiveConsoleDisplay::TElementText
	{
		TElementList(const TString& title, TArray<TString>& list);
		virtual ~TElementList() {} // override
		virtual void TickAndDraw(bool hasFocus); // override
		TArray<TString> m_list; /* +0x018 */
		int m_selected; /* +0x038 */

	}; // sizeof 0x3C
	struct TElementGroup : public TInteractiveConsoleDisplay::TElement
	{
		TElementGroup() : m_focus(0), m_indentAfterFirst(false) {}
		virtual ~TElementGroup() { DeleteElements(); } // override
		void AddElement(TInteractiveConsoleDisplay::TElement* element);
		virtual void DeleteElements(); // vtbl slot 3
		virtual void TickAndDraw(bool hasFocus); // override
		virtual void GainedFocus(bool fromTop); // override
		TArray<TInteractiveConsoleDisplay::TElement *> m_elements; /* +0x008 */
		unsigned int m_focus; /* +0x028 */
		bool m_indentAfterFirst; /* +0x02C */
		static bool ms_inputUsed;

	}; // sizeof 0x30
	struct TElementVarEdit_TRGB : public TInteractiveConsoleDisplay::TElementGroup
	{
		TElementVarEdit_TRGB(TString& title, TRGB& var);
		virtual ~TElementVarEdit_TRGB() {} // override
		virtual void TickAndDraw(bool hasFocus); // override
		TRGB& m_var; /* +0x030 */
		bool m_userChangedText; /* +0x034 */

	}; // sizeof 0x38
	struct TElementCollapsibleGroup : public TInteractiveConsoleDisplay::TElementGroup
	{
		TElementCollapsibleGroup(const TString& title);
		virtual ~TElementCollapsibleGroup() {} // override
		virtual void TickAndDraw(bool hasFocus); // override
		bool m_collapsed; /* +0x030 */

	}; // sizeof 0x34
	virtual void DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent); // override
	TInteractiveConsoleDisplay::TElementGroup m_mainGroup; /* +0x010 */
	static void* ms_hDbgWnd;
	static TVector2 ms_textPosition;
	static TVector2 ms_textExtent;
	static bool ms_bUseControllerInput;

}; // sizeof 0x40

struct TExampleConsoleDisplay : public TInteractiveConsoleDisplay
{
	TExampleConsoleDisplay();
	void CreateElements();
}; // sizeof 0x40

struct TConsoleDebugDisplayScriptFuncTime : public TConsoleDebugDisplayFuncTime
{
	RTTI_DECLARE(TConsoleDebugDisplayScriptFuncTime, TConsoleDebugDisplay)
	TConsoleDebugDisplayScriptFuncTime();
}; // sizeof 0x38

struct TConsoleDebugDisplayGenericFuncTime : public TConsoleDebugDisplayFuncTime
{
	RTTI_DECLARE(TConsoleDebugDisplayGenericFuncTime, TConsoleDebugDisplay)
	TConsoleDebugDisplayGenericFuncTime();
}; // sizeof 0x38

enum eAnimCamPlayAttemptResult
{
	ANIMCAM_RESULT_NOTATTEMPTED = 0,
	ANIMCAM_RESULT_PLAYING = 1,
	ANIMCAM_RESULT_COLLIDED = 2,
	ANIMCAM_RESULT_OUTOFRANGE = 3
};

struct TAnimCamTraceCollPt
{
	TVector m_CameraPosition;
	TVector m_CharacterPosition;
	float m_time;
	bool m_hasCollided;
};

struct TAnimCamPlayAttempt
{
	TAnimCamPlayAttempt() : m_path(0), m_blendIn(0.0f), m_blendOut(0.0f), m_startQuad(0), m_endQuad(0),
		m_bMoveWhileTweening(true), m_interpType(ITP_LINEAR), m_result(ANIMCAM_RESULT_NOTATTEMPTED),
		m_nextCollPt(0), m_collShown(false)
	{
	}

	int m_path;
	float m_blendIn;
	float m_blendOut;
	int m_startQuad;
	int m_endQuad;
	bool m_bMoveWhileTweening;
	TINTERPTYPE m_interpType;
	eAnimCamPlayAttemptResult m_result;
	enum { NUM_COLL_POINTS = 256 };
	TAnimCamTraceCollPt m_collPts[NUM_COLL_POINTS];
	int m_nextCollPt;
	bool m_collShown;
};

struct TConsoleDebugDisplayAnimatedCamera : public TConsoleDebugDisplay
{
	TConsoleDebugDisplayAnimatedCamera();
	virtual void DrawDebugInfo(const TRectangle& rect, const TVector2& vTextExtent);
	static void Tick(float elapsed);
	static void LogPlayAttempt(const TString&);
	static void SetNumAttempts(int n) { if (m_isForcingPlay) return; m_numAttempts = n; }
	virtual void Show() { m_isShown = true; } // FUNCTION: SHH 0x10198e40 // Verify the emitted visibility setter.
	virtual void Hide() { m_isShown = false; } // FUNCTION: SHH 0x10198e60 // Verify the emitted visibility setter.
	static void SetAttempt(int attempt, int path, float blendIn, float blendOut, bool bMoveWhileTweening,
		TINTERPTYPE interpType, int startQuad, int endQuad, eAnimCamPlayAttemptResult r)
	{
		if (m_isForcingPlay) return;
		m_attempts[attempt].m_bMoveWhileTweening = bMoveWhileTweening;
		m_attempts[attempt].m_path = path;
		m_attempts[attempt].m_blendIn = blendIn;
		m_attempts[attempt].m_blendOut = blendOut;
		m_attempts[attempt].m_interpType = interpType;
		if (startQuad != -1) m_attempts[attempt].m_startQuad = startQuad;
		if (endQuad != -1) m_attempts[attempt].m_endQuad = endQuad;
		m_attempts[attempt].m_result = r;
		m_atLeastOneCameraPlayed = true;
	}
	static TAnimCamTraceCollPt& GetNextTraceCollPt();
	static void SetCurAttempt(int a) { if (m_isForcingPlay) return; m_curAttempt = a; m_attempts[a].m_nextCollPt = 0; }
private:
	static const char* QuadrantToRomanNumeral(int quadrant);
	enum { MAX_ATTEMPTS = 8 };
	static TAnimCamPlayAttempt m_attempts[MAX_ATTEMPTS];
	static TAnimCamTraceCollPt m_dummyPt;
	static bool m_atLeastOneCameraPlayed;
	static int m_arrowNdx;
	static bool m_isForcingPlay;
	static int m_curAttempt;
	static int m_numAttempts;
	static float m_messageAge;
	static bool m_isShown;
};

struct TConsoleDebugGPUPerfTracking : public TConsoleDebugDisplay
{
	RTTI_DECLARE(TConsoleDebugGPUPerfTracking, TConsoleDebugDisplay)
	virtual void Show();
	virtual void Hide();
	virtual void DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent);
};

#endif
