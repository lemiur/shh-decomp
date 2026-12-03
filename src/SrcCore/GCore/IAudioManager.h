#ifndef IAUDIOMANAGER_H
#define IAUDIOMANAGER_H

#include "StdDynArray.h"

struct IAudio;
struct GSound;
struct IAudioBound;
struct TMatrix4;
struct TCollisionBound;

struct IAudioManager
{
	enum TRIGGERINGITEM
	{
		PLAYER = 0,
		CAMERA = 1,
		NONE = 2
	};

	static IAudioManager* GetSingleton();
	void Register(IAudio* pSound);
	void Register(GSound* pSound);
	void UnRegister(IAudio* pSound);
	void UnRegister(GSound* pSound);
	bool IsRegistered(IAudio* pSound);
	bool IsRegistered(GSound* pSound);
	void Update(float fElapsed);
	bool IsBoundTriggered(IAudioBound* pAudioBound);
	bool IsInBound(const TMatrix4& mat, TCollisionBound& bound) const;
	void SetTriggeringItem(TRIGGERINGITEM item);
	void DisplayDebugInfo();
	void OnMapUnload();
	void OnHeapReset();
	void OnMapLoad();

private:
	IAudioManager();

	TArray<IAudio*> maSounds;
	TArray<GSound*> maGSounds;
	TRIGGERINGITEM mTriggeringItem;
};

#endif
