#ifndef ISECTORINFO_H
#define ISECTORINFO_H
#include "XMLHeader.h"
#include "IEntity.h"
#include "EnvAttackTypes.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.hpp"

struct ISectorInfo;

struct TWaterProcess
{
	IInstancePtr<IObject> pWaterSurface; /* +0x000 */
	IInstancePtr<IObject> pSafeExit; /* +0x004 */
	IInstancePtr<IObject> pNPCTeleport; /* +0x008 */
	bool m_destroyNPCs; /* +0x00C */
	struct TDelayedAction {
		float m_timeRemaining; /* +0x000 */
		int m_id; /* +0x004 */
	};
	TArray<TWaterProcess::TDelayedAction> m_dAction; /* +0x010 */
	TWaterProcess();
	void Prop_Serialize(TScriptDef* pScriptDef);
	virtual void SlayEd_QueryDrawInfo(IObject* pObject, TArray<TInstRenderData *>& dList);
	void ProcessEntry(IObject* pObject, int indexSector, const ISectorInfo* pOldSector);
	void ProcessExit(IObject* pObject, const ISectorInfo* pNewSector);
	void ProcessFootstep(IObject* pObject, int indexSector);
	void Tick(const TGTickParams& params);
};

struct ISectorInfo : public IEntity
{
	INSTANCE_DECLARE(ISectorInfo, IEntity, true) // FUNCTION: SHH 0x1037fbe0 // FUNCTION: SHH 0x1037fc10 // FUNCTION: SHH 0x1037fca0 // FUNCTION: SHH 0x1037fcd0 // FUNCTION: SHH 0x1037fcf0
	TString descOfSector; /* +0x210 */
	TString descOfSkybox; /* +0x214 */
	float scrollSpeedU; /* +0x218 */
	float scrollSpeedV; /* +0x21C */
	bool disableFog; /* +0x220 */
	bool m_bUseAutomaticSectorAssignment; /* +0x221 */
	TEnvironmentalAttackProperty m_aEnvAttack; /* +0x224 */
	unsigned int sound_typeRoom; /* +0x228 */
	float sound_effectFactor; /* +0x22C */
	TArray<IInstancePtr<IObject> > m_dTriggerWhenPlayerEnters; /* +0x230 */
	bool m_triggerOnceOnly; /* +0x250 */
	bool m_alreadyTriggered; /* +0x251 */
	int indexSector; /* +0x254 */
	int indexStreamGroup; /* +0x258 */
	bool m_EnableBloom; /* +0x25C */
	ISectorInfo();
	virtual ~ISectorInfo();
	virtual bool Init();
	virtual void Trigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual void Prop_Serialize();
	virtual bool QueryReactionClassify(TArray<TString>& dList) const;
	virtual void Event_ObjectEntered(IObject* pObject, const ISectorInfo* pOldSectorOfObject);
	virtual void Event_ObjectExited(IObject* pObject, const ISectorInfo* pNewSectorOfObject) {} // FUNCTION: SHH 0x1037fd00
};

#endif
