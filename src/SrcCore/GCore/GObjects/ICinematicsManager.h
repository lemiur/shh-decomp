#ifndef ICINEMATICSMANAGER_H
#define ICINEMATICSMANAGER_H

#include "IEntity.h"
#include "StdSortedArray.h"

struct TCineEventInfo
{
	enum EVENTTYPE
	{
		CE_Cutscene = 0,
		CE_Start = 1,
		CE_Stop = 2,
		CE_Event = 3,
		CE_Adjust = 4
	};

	EVENTTYPE nType;
	TString strDesc;
	float fTimeSince;

	TCineEventInfo() : fTimeSince(0.0f) {}
};

struct ICutscene;
struct IStreamedCinematicManager;
struct TCine_Event;
struct TCineElapse;

struct TCinematicInfo
{
	bool bRunningBeforeCurrentCutscene;

	TCinematicInfo() : bRunningBeforeCurrentCutscene(false) {}
};

enum CM_FADESTATE
{
	FS_None = 0,
	FS_Out = 1,
	FS_In = 2,
	FS_Hold = 3
};

struct TFullScreenFade
{
protected:
	TRGBA m_fadeToColor;
	float m_fadeTime;
	TRGBA m_fadeFromColor;
	float m_time;
public:
	TFullScreenFade()
		: m_fadeToColor(TColor(TRGBA(0.0f, 0.0f, 0.0f, 0.0f))), m_fadeTime(0.0f),
		  m_fadeFromColor(TColor(TRGBA(0.0f, 0.0f, 0.0f, 0.0f))), m_time(0.0f)
	{}
	void Tick(float elapsed);
	void SetUpFade(float fadeTime, const TRGBA& fadeToColor);
	bool IsFading() { return m_time < m_fadeTime; }
	// PC-only: the fade has finished on an opaque colour. Name invented.
	bool IsFadedOut() { return m_time >= m_fadeTime && m_fadeToColor.a != 0.0f; }
	TRGBA FadeToColor() const;
	float FadeTime() const;
	TRGBA FadeFromColor() const;
	float GetTimeRemaining() const;
	void Reset();
};

struct ICinematicsManager : public IEntity
{
	INSTANCE_DECLARE(ICinematicsManager, IEntity, false)
	ICinematicsManager();
	virtual bool Init();
	virtual void CleanupSingleton();
	virtual void Tick(const TGTickParams& params);
	virtual void AddObject(IObject* pNew);
	virtual void RemoveObject(IObject* pObject);
	void AddStreamedCinematic(IStreamedCinematicManager* pCine);
	void RemoveStreamedCinematic(IStreamedCinematicManager* pCine);
	const TArray<IStreamedCinematicManager *>& GetPlayingStreamedCinematics() const;
	virtual void RegisterCutscene(ICutscene* pCutscene);
	virtual bool GetCutsceneList(TArray<ICutscene *>& dCutscene);
	virtual void GetCinematicsInfo(TArraySorted<TCinematicInfo, IObject*>& dInfo) { dInfo.Add(m_dInfo); }
	virtual void GetActiveCinematicObjects(TArray<IObject *>& dObjects);
	virtual void AddCutsceneUntriggerItems(TArray<IInstancePtr<IObject> >& dObjects);
	virtual void Event_CutsceneStart(ICutscene* pCutscene);
	virtual void Event_CutsceneStop(ICutscene* pCutscene);
	virtual bool Pause(bool bPause);
	virtual bool IsPaused() { return m_bPaused; }
	virtual bool IsPaused(IObject* pObject);
	virtual void _LogEvent(TCine_Event* pEvent, const TCineElapse* pElapse);
	virtual void _LogObjEvent(const char* pszDesc, IObject* pObject, TCineEventInfo::EVENTTYPE nType);
	virtual void GetEventList(const TArray<TCineEventInfo>*& pdEvent);
	virtual bool DoesUserWantToSkip();
	virtual bool IsSkipCommandOn();
	virtual unsigned char GetSkipCommand();
	virtual CM_FADESTATE GetFadeState() { return m_nFadeState; }
	virtual void ResetFadeState() { m_nFadeState = FS_None; }
	TFullScreenFade& GetFader() { return m_fader; }
protected:
	virtual void AddEvent(TCineEventInfo& aEvent);
	TFullScreenFade m_fader;
private:
	TArray<ICutscene *> m_dCutscene;
	TArray<IStreamedCinematicManager *> m_playingStreamedCinematics;
	TArraySorted<TCinematicInfo,IObject *> m_dInfo;
	bool m_bPaused;
	TArray<IInstancePtr<IObject> > m_dUntriggerAtEndOfCutscene;
	TArray<TCineEventInfo> m_dEvent;
	CM_FADESTATE m_nFadeState;
	float m_fCurrentCutsceneElapsed;
	float m_fFadeTimeLeft;
	int m_holdFadeTicks;
	TRGBA m_fadeColor;
	float m_fadeTime;
	bool m_bSkipCommandOnLastTick;
};

#endif
