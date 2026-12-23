#ifndef ISCREENSHAKE_H
#define ISCREENSHAKE_H
#include "VariableOperationNames.h"
#include "IEntity.h"
#include "../GSound.h"
#include "StdMathPerlinNoise.h"










struct IScreenShake : public IEntity
{
	INSTANCE_DECLARE(IScreenShake, IEntity, true)
	IScreenShake();
	virtual ~IScreenShake();
	virtual void Prop_Serialize();
	void Prop_Serialize(TScriptDef* pDef);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual bool UpdateCamera(TMatrix4& matrix);
	virtual bool Init();
	int SlayEd_Tick(float fElapsed);
	void SlayEd_Trigger();
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	static void SetGlobalEnable(bool status);
	static bool m_globalEnable;
	bool m_bSpawnedDynamically;
	float m_fRadius;
	float m_fMagnitude;
	float m_fRollSeverity;
	bool m_bUseDirectionBias;
	TVectorP m_directionBias;
	TVectorP m_directionMagnitude;
	TMatrix3 m_directionBiasRotation;
	float m_fDuration;
	float m_fFallOff;
	bool m_bRumble;
	bool m_bDisableShake;
	float m_maxDist;
	float m_minDist;
	GSound mSound;
	float m_soundVolumeScale;
	bool m_usePerlin;
	TPerlinNoiseSpec m_perlinSpec;
protected:
	void UpdatePlayMagnitude();
	void DoTick(float fElapsed);
	float m_noiseRndSeed;
	bool m_bPlaying;
	float m_fTick;
	float m_fRate;
	float m_fRateTick;
	float m_fPlayRateTick;
	float m_fPlayMagnitude;
	float m_fPlayFallOff;
	float m_fRadiusSquared;
	float m_fPrevRoll;
	float m_fDeltaRoll;
	TVector m_vPrevShakePos;
	TVector m_vDeltaShakePos;
	TPerlinNoise* m_pPerlin1D;
};

#endif
