#ifndef SHV_AISILENTHILL_H
#define SHV_AISILENTHILL_H

#include "../../SrcCore/GCore/GObjects/AI.h"
#include "../../SrcCore/GCore/AITriggers.h"
#include "../../SrcCore/GCore/AIEvents.h"
#include "SHV_AIBrainSHV.h"
#include "SHV_AIAttributesSHV.h"

struct ICharacter;
struct TScriptDef;
struct TVector;
struct ICharacterSilentHill;

struct TAISilentHill : public TAI
{
	TAISilentHill();
	~TAISilentHill() {}

	TAIBrainSHV m_AIBrain;
	TAIAttributesSHV m_AIAttributes;
	TAIEvents m_AIEvents;

	virtual bool Initialize(ICharacter* pCharacter);
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual float GetSightRange() const;
	virtual float GetHearingRange() const;
	void NotifyScript_NearMiss(const TVector& pos);
	void NotifyScript_FirstEnemySighted();
	void NotifyScript_NoiseHeard(const TVector& pos, int severity, float fVolume);
	TAIBrainSHV* GetBrain() const { return (TAIBrainSHV*)m_pBrain; }
	TAIEvents* GetEvents() const;
	ICharacterSilentHill* GetCharacter() const;
	static void Script_Setup();
};

#endif
