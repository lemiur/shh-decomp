#ifndef ITRIGGERINTERACT_H
#define ITRIGGERINTERACT_H

#include "ITriggerActivate.h"
#include "StdMathMatrix.h"

class ITriggerInteract : public ITriggerActivate
{
public:













	INSTANCE_DECLARE(ITriggerInteract, ITriggerActivate, true)
	ITriggerInteract();
	virtual ~ITriggerInteract();
	virtual bool Init();
	virtual void Prop_Serialize();
	virtual void UnTrigger();
	virtual bool CanApplyTo(ICharacter* pCharacter);
	virtual void Start(ICharacter* pCharacter);
	virtual void Event_Delete();
	virtual bool SerializeSaveGame(TArchive& aArchive);
	virtual void RenderSetup(const TGTickParams& params);
protected:
	virtual TMatrix4 GetDesiredCharacterMatrix(ICharacter* pCharacter, float fElapsed);
	virtual bool InitAnimation() { return true; }
	virtual const char* GetAnimationName() { return 0; }
	virtual void SlideCharacter(float elapsed);
	virtual TMatrix4 GetMeshMatrix();
	virtual float GetPingPongSwitchTime() { return 0.0f; }
	virtual void StartAnimation();
	TVector m_vMeshOffset;
	bool m_bPingpongMode;
	bool m_bStartAtPong;
	enum PingpongState {
		STAY_PING = 0,
		MOVE_TO_PONG = 1,
		STAY_PONG = 2,
		MOVE_TO_PING = 3,
	};
	ITriggerInteract::PingpongState m_pingpongState;
	bool m_bHasCollision;
	IObject* m_pCollisionContainer;
	float m_SlideTime;
	float m_fSlideTimer;
	float m_fSlideDelayTimer;
	TMatrix4 m_targetCharacterMat;
};

#endif
