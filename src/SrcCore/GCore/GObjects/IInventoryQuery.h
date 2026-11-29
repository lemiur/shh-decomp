#ifndef IINVENTORYQUERY_H
#define IINVENTORYQUERY_H

#include "IEntity.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct ICharacter;
struct IPickup;
struct IObject;
struct TInstRenderData;

struct IInventoryQuery : public IEntity
{





	INSTANCE_DECLARE(IInventoryQuery, IEntity, true) // FUNCTION: SHH 0x1084be90 // FUNCTION: SHH 0x1084bec0 // FUNCTION: SHH 0x1084bf50 // FUNCTION: SHH 0x1084bf80 // FUNCTION: SHH 0x1084bfa0
protected:
	bool m_ShouldEquip;
	int m_VariableQueryType;
	int m_ItemCount;
	IInstancePtr<ICharacter> m_pCharacter;
	IInstancePtr<IPickup> m_pPickup;
	IInstancePtr<IPickup> m_pStoredPickup;
	bool m_bPickupInteractive;
	TString m_ItemName;
	TArray<IInstancePtr<IObject> > m_dTriggerListOnTrue;
	TArray<IInstancePtr<IObject> > m_dTriggerListOnFalse;
public:
	IInventoryQuery(); // iinventoryquery.cpp:54
	virtual ~IInventoryQuery(); // override, iinventoryquery.cpp:62
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // iinventoryquery.cpp:70
	virtual void Prop_Serialize(); // override, iinventoryquery.cpp:106
	virtual void PreCache(); // override, iinventoryquery.cpp:218
	virtual void Trigger(); // override, iinventoryquery.cpp:233

};

#endif
