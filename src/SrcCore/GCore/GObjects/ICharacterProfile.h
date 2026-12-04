#ifndef ICHARACTERPROFILE_H
#define ICHARACTERPROFILE_H

#include "IEntity.h"
#include "CharScriptProfiler.h"
#include "StdTimer.h"

enum TCharacterProfiler
{
	PROFILER_WATERCHECK = 0,
	PROFILER_DROP = 1,
	PROFILER_SNAPUP = 2,
	PROFILER_LEDGECHECK = 3,
	PROFILER_SLIDEOFF = 4,
	PROFILER_BUMPING = 5,
	PROFILER_COLLIDE = 6,
	PROFILER_MAX = 7,
};

enum EActiveCharacterProfiler
{
	ACTIVEPROF_TICK = 0,
	ACTIVEPROF_FIXEDTICK = 1,
	ACTIVEPROF_CAPSULETICK = 2,
	ACTIVEPROF_RENDER = 3,
	ACTIVEPROF_COUNT = 4,
};

struct ICharacter;

struct TCharacterProfile
{
	friend struct IActiveCharacterProfileManager; friend struct TActiveProfilerGuard;

	TCharacterProfile(ICharacter* pCharacter);
	~TCharacterProfile();
	void Init();
	void NextTick();
	void Begin(TCharacterProfiler idx);
	void End(TCharacterProfiler idx);

	ICharacter* m_pCharacter;
	TProfiler m_dProfiler[PROFILER_MAX];
	TCharScriptProfiler m_scriptProfiler;
	float GetTotalActiveTime();

private:
	void Begin(EActiveCharacterProfiler type);
	void End(EActiveCharacterProfiler type);
	void NextActiveProfilerFrame();

public:
	TProfiler m_activeCharProfilers[ACTIVEPROF_COUNT];
};

struct IActiveCharacterProfileManager : public IEntity
{
	INSTANCE_DECLARE(IActiveCharacterProfileManager, IEntity, false) // FUNCTION: SHH 0x10575f60 // FUNCTION: SHH 0x10575f90 // FUNCTION: SHH 0x10576020 // FUNCTION: SHH 0x10576050 // FUNCTION: SHH 0x10576070

	IActiveCharacterProfileManager();
	void AdvanceFrame();
	void Add(TCharacterProfile* pProfiler);
	void Remove(TCharacterProfile* pProfiler);
	const TArray<TCharacterProfile*>& GetActiveProfilers();

private:
	TArray<TCharacterProfile*> m_profilers;
	TArray<TCharacterProfile*> m_inplayCharacters;
};

struct TActiveProfilerGuard
{
	TActiveProfilerGuard(ICharacter* pCharacter, EActiveCharacterProfiler type);
	~TActiveProfilerGuard();
private:
	ICharacter* m_pCharacter;
	EActiveCharacterProfiler m_type;
};

#endif
