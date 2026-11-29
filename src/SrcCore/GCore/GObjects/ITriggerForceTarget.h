#ifndef ITRIGGERFORCETARGET_H
#define ITRIGGERFORCETARGET_H

#include "IEntity.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TGTickParams;
struct TInstRenderData;
struct ICharacter;
struct IObject;

struct ITriggerForceTarget : public IEntity
{















	INSTANCE_DECLARE(ITriggerForceTarget, IEntity, true) // FUNCTION: SHH 0x106d4480 // FUNCTION: SHH 0x106d44b0 // FUNCTION: SHH 0x106d4540 // FUNCTION: SHH 0x106d4570 // FUNCTION: SHH 0x106d4590
	ITriggerForceTarget(); // itriggerforcetarget.cpp:30
	virtual bool Init(); // override, itriggerforcetarget.cpp:35
	virtual void Trigger(); // override, itriggerforcetarget.cpp:63
	virtual void UnTrigger(); // override, itriggerforcetarget.cpp:86
	virtual void Prop_Serialize(); // override, itriggerforcetarget.cpp:101
	virtual void Tick(const TGTickParams& params); // override, itriggerforcetarget.cpp:129
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // itriggerforcetarget.cpp:109
	void TriggerCharacter(ICharacter* pCharacter); // itriggerforcetarget.cpp:47
	void UnTriggerCharacter(ICharacter* pCharacter); // itriggerforcetarget.cpp:55
protected:
	IInstancePtr<IObject> m_pForcedTarget;
	TArray<IInstancePtr<ICharacter> > m_dForceTargetForCharacters;

};

#endif
