#ifndef IGROUNDFOGCONTROL_H
#define IGROUNDFOGCONTROL_H

#include "IEntity.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct TRndModel;
struct TRndMeshStatic;
struct IMesh;








struct IGroundFogControl : public IEntity
{
	INSTANCE_DECLARE(IGroundFogControl, IEntity, true) // FUNCTION: SHH 0x1029e2f0 // FUNCTION: SHH 0x1029e320 // FUNCTION: SHH 0x1029e3b0 // FUNCTION: SHH 0x1029e3e0 // FUNCTION: SHH 0x1029e400
protected:
	TResource<TRndModel> m_FogModel;
	TRndMeshStatic* m_pRndMeshStatic;
	TString m_FogModelName;
	IInstancePtr<IMesh> m_pFogObject;
	IInstancePtr<IObject> m_pObjectToCenterOn;
	IInstancePtr<IObject> m_pTriggerWhenDone;
	float m_FogHoleDelayTime;
	float m_FogHoleDelayTimer;
	float m_ForwardTime;
	float m_ReverseTime;
	float m_Timer;
	float m_StartHeight;
	float m_EndHeight;
	float m_StartSize;
	float m_EndSize;
	float m_FadeTimer;
	float m_FadeInTime;
	float m_StartAlpha;
	float m_EndAlpha;
	bool m_IsReversed;
	bool m_IsFading;
	bool m_StartOff;
	bool m_EndOff;
public:
	IGroundFogControl();
	virtual ~IGroundFogControl();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual void Trigger();
	virtual void UnTrigger();
};

#endif
