#ifndef ICHARACTERMANAGER_H
#define ICHARACTERMANAGER_H

#include "IEntity.h"

// The instance callers use its run-time type and its spawned character IDs.
// Its data members still need the spawn and trigger throttle types.
struct ICharacterManager : public IEntity
{
	INSTANCE_DECLARE(ICharacterManager, IEntity, true)
	ICharacterManager();
	virtual ~ICharacterManager();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void PreCache();
	virtual void Tick(const TGTickParams& params);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Prop_Serialize();
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void ReceiveMessage(TTriggerMessage* pMessage);
	virtual void QueryMessages(TArray<TString>& dMessageList);
	virtual void GatherSequences(TSequenceUsageTracker* pSequences);
	void GetSpawnedCharacters(TArray<unsigned int>& dChars);
	virtual void Ghost();
	virtual void UnGhost();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList); // PC only.
};

#endif
