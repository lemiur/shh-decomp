#ifndef CAMCOMOMNINAVIGATION_H
#define CAMCOMOMNINAVIGATION_H

#include "StdMathVector.h"

struct ICharacter;
struct TProximity;

struct TCosAccel
{
	float t;
	float durRecip;
	TCosAccel();
	TCosAccel(float duration);
	void Init(float duration);
	float GetValue();
	bool TweenIn(float elapsed);
	bool TweenOut(float elapsed);
};

struct TEnemyFocus
{
	int charId;
	bool bTracking;
	TVector location;
	TVector focus;
	float oldDistance;
	TCosAccel accel;
	TEnemyFocus();
	TEnemyFocus(ICharacter* pCharacter, const TVector& hub, float trackSpeed);
	float GetRelDistance(const TVector& hub);
	void DumpDebug();
	void UpdateLocation(ICharacter* pCharacter, float latency);
	void TurnOnTracking();
	bool Update(float elapsed, const TVector& hub, bool bTrack, bool bBossFight, bool bCombatArena);
	ICharacter* GetChar();
	TVector GetFocusOffset(const TVector& center);
	bool InLOS(const TVector& target);
	bool ShouldCameraTrack(ICharacter* pPlayer, const TProximity& range, const TProximity& bossRange, bool bCombatArena);
};

#endif
