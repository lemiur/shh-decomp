#ifndef SHV_TBOSSGLASS_H
#define SHV_TBOSSGLASS_H

#include "IObject.h"
#include "StdMathVector.h"

struct TGMMesh;
struct TBossGlass : public IObject
{
	INSTANCE_DECLARE(TBossGlass, IObject, true) // FUNCTION: SHH 0x10e4b270 // FUNCTION: SHH 0x10e4b2a0 // FUNCTION: SHH 0x10e4b320 // FUNCTION: SHH 0x10e4b350 // FUNCTION: SHH 0x10e4b370
private:
	TGMMesh* m_pGlassMesh;
	TVector m_direction;
	TVector m_targetPos;
	float m_projectileRadius;
	float m_velocity;
	float m_curDuration;
	float m_fallDuration;
	bool m_bHitTarget;

public:
	TBossGlass();
	virtual void PreCache();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void Event_Delete();
	void SetDropDirection(const TVector& direction, float velocity);
	void SetTargetPos(const TVector& targetPos);
	void SetProjectileRadius(float radius);
	bool GetHitTarget() const;
	void SetHitTarget(bool hit);
};

#endif
