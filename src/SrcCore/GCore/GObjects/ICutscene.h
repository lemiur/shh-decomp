#ifndef ICUTSCENE_H
#define ICUTSCENE_H

#include "IEntity.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "StdColor.h"

struct IStreamGroup;
struct IMapTrigger;
struct ICharacter;

enum CUTSCENE_STATE
{
	CUTSCENE_STOPPED = 0,
	CUTSCENE_PLAYING = 1,
	CUTSCENE_SKIPPING = 2
};

struct ICutscene : public IEntity
{
	static void SetLastCutSceneWasSkipped(bool bState) { s_bLastCutsceneWasSkipped = bState; }
	static bool SkipCutscene();
	static ICutscene* GetCurrent() { return s_pCurrent; }
	static bool IsCurrentSkipping();
	static bool IsCurrentFastForwarding();
	static bool WasLastCutsceneSkipped() { return s_bLastCutsceneWasSkipped; }
	static unsigned int GetCurrentSkipMode();
	static const char* GetSkipModeName(unsigned int nSkipMode);
	static void UpdateAfterInventorySerialization();
	static bool IsCurrentAllowCombat() { return s_bAllowCombat; }
	static bool StopCutsceneButDontStopCin();
	static void SetCurrentNoStop(ICutscene*);
protected:
	static bool SetCurrent(ICutscene* pNew);
	static ICutscene* s_pCurrent;
	static bool s_bLastCutsceneWasSkipped;
	static bool s_bAllowCombat;
public:
	INSTANCE_DECLARE(ICutscene, IEntity, true) // FUNCTION: SHH 0x10761420 // FUNCTION: SHH 0x10761450 // FUNCTION: SHH 0x107614e0 // FUNCTION: SHH 0x10761510 // FUNCTION: SHH 0x10761530
	ICutscene();
	virtual ~ICutscene();
	virtual void Prop_Serialize();
	virtual bool Cine_IsEventTypeSupported(int nType) { return false; } // FUNCTION: SHH 0x10761540
	virtual bool Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void Tick(const TGTickParams& params);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual bool StreamingEnabledSkip();
	virtual unsigned int GetSkipMode() { return m_nSkipMode; } // FUNCTION: SHH 0x10761560
	virtual bool FadeUponSkip() { return m_bFadeUponSkip; } // FUNCTION: SHH 0x10761580
	virtual float FadeTime() { return m_fadeTime; } // FUNCTION: SHH 0x107615a0
	virtual TRGB FadeColor() { return m_fadeColor; } // FUNCTION: SHH 0x107615c0
	virtual int FadeHoldTicks() { return m_numHoldFadeTicks; } // FUNCTION: SHH 0x10761610
	virtual void SetFadeUponSkip(bool bFade) { m_bFadeUponSkip = bFade; } // FUNCTION: SHH 0x10761630
	virtual void SetFlags(unsigned int nFlags) { m_aFlags = nFlags; } // FUNCTION: SHH 0x10761650
	virtual void Pause();
	virtual void UnPause();
	float GetClosePercentage() const { return m_fLetterBoxClosePercentage; }
protected:
	virtual void DoStart();
	virtual void DoStop(bool bStopUnderlyingCinematic);
	virtual bool DoSkip();
	virtual void HaltCinematics();
	virtual void UpdateHeldItem(bool bFadeDown);
	CUTSCENE_STATE m_nState; /* +0x210 */
	float m_fElapsed; /* +0x214 */
	float m_fLetterBoxCloseTime; /* +0x218 */
	float m_fLetterBoxOpenTime; /* +0x21C */
	float m_fLetterBoxClosePercentage; /* +0x220 */
	unsigned int m_aFlags; /* +0x224 */
	bool m_bAllowCombat; /* +0x228 */
	bool m_bStopWhenTriggered; /* +0x229 */
	TArray<IInstancePtr<IObject> > m_dTriggerUponSkip; /* +0x22C */
	IInstancePtr<IStreamGroup> m_pAllowSkipWhenStreamGroupIsLoaded; /* +0x24C */
	unsigned int m_nSkipMode; /* +0x250 */
	unsigned int m_playerItemFadeMode; /* +0x254 */
	bool m_bRestoreHeldItem; /* +0x258 */
	IInstancePtr<IMapTrigger> m_pMapTrigger; /* +0x25C */
	IInstancePtr<IObject> m_pSetupObject; /* +0x260 */
	TString m_strSetupSequence; /* +0x264 */
	int m_nTicksUntilStop; /* +0x268 */
	bool m_bFadeUponSkip; /* +0x26C */
	float m_fadeTime; /* +0x270 */
	TRGB m_fadeColor; /* +0x274 */
	int m_numHoldFadeTicks; /* +0x280 */
	bool m_bDelayStop; /* +0x284 */
	bool m_bPendingTrigger; /* PC only, +0x295 */
	IInstancePtr<ICharacter> m_pCharWithItemForPlayer; /* +0x288 */
};

#endif
