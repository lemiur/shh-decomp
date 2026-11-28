#include "IObjectDeleter.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "ICharacterManager.h"
#include "GO.h"












enum EObjectDeleterTraceSource
{
	OD_Camera = 0,
	OD_Player = 1,
	OD_IObjectDeleter = 2
};



const char* g_dObjectDeleterTraceSourceDesc[] = { "Camera", "Player", "IObjectDeleter", 0 }; // GLOBAL: SHH 0x118e4f38
const unsigned int TRIGGERFLAG_UNK2 = 0x2;


INSTANCE_IMPLEMENT(IObjectDeleter, IEntity) // FUNCTION: SHH 0x104d2e40 // FUNCTION: SHH 0x104d2e50 // FUNCTION: SHH 0x104d2e60 // FUNCTION: SHH 0x104d2e70 // FUNCTION: SHH 0x104d2e80

IObjectDeleter::IObjectDeleter() // FUNCTION: SHH 0x104d2ec0
{
	m_triggerFlags |= TRIGGERFLAG_UNK2;
	m_bDestroyDelayed = false;
	m_destroyDelayTime = 2.0f;
	m_minRange = 0.0f;
	m_maxRange = 1e38f;
	m_visibilityTraceSource = OD_Camera;
	m_bCheckVisibility = false;
	m_bDeleteWhenInvisible = true;
	m_bClassTypesAffectGhosted = false;
}

IObjectDeleter::~IObjectDeleter() // FUNCTION: SHH 0x104d2fe0
{

}

void IObjectDeleter::Prop_Serialize() // FUNCTION: SHH 0x104d3070
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddInstPtrList("Object", m_aObjectList, 100, 0)->SetHelpText("A list of objects to be deleted.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Do Death", m_bDestroyDelayed, 0)->SetHelpText("Should we play character fx, or other death fx for this object.");
	GetClassScriptDef()->Prop_AddFlt("Death Delay Time", m_destroyDelayTime, 0, 0.0f, 1e38f)->SetHelpText("How long to delay destroy call.");
	GetClassScriptDef()->Prop_AddFlt("Min Range", m_minRange, 0, -1e38f, 1e38f)->SetHelpText("Objects closer than min range from the player are not deleted.");
	GetClassScriptDef()->Prop_AddFlt("Max Range", m_maxRange, 0, -1e38f, 1e38f)->SetHelpText("Objects further than max range are not deleted.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Check Visibility?", m_bCheckVisibility, 0)->SetHelpText("Do Line Trace Check?");
	GetClassScriptDef()->Prop_AddBool("Delete When Invisible?", m_bDeleteWhenInvisible, 0)->SetHelpText("If TRUE delete when invisible, otherwise delete when visible. Check Visibility must be TRUE.");
	GetClassScriptDef()->Prop_AddDrp("Source Of Visibility Trace", m_visibilityTraceSource, 0, g_dObjectDeleterTraceSourceDesc, 3)->SetHelpText("Can AI pick this up? Or can AI pick up after player picks it up.");
	GetClassScriptDef()->Prop_AddClassList("Class Types", m_dClassTypes, 64, 0, ICharacter::GetRTTI())->SetHelpText("If you add class types here, the IObjectDeleter will delete all of these class types that exist.");
	GetClassScriptDef()->Prop_AddBool("Class Types Affects Ghosted", m_bClassTypesAffectGhosted, 0)->SetHelpText("If you add class types, this determines whether or not ghosted objects of that type should be affected.");
	GetClassScriptDef()->Prop_AddInstPtrList("Delete Associated With This Object", m_dpDeleteAssociatedObjects, 64, 0)->SetHelpText("This can be linked to either an ICreatureFactory or ICharacterManager ( destroyed all creatures spawned by the factory/manager ) or to a formation member ( destroying everyone in the formation ).");
}

bool IObjectDeleter::Init() // FUNCTION: SHH 0x104d3390
{
	for (int i = 0; i < m_dpDeleteAssociatedObjects.Length(); i++)
		m_dDeleteAssociatedObjectsID.Add(m_dpDeleteAssociatedObjects.At(i)->GetID());

	return Parent::Init();
}

void IObjectDeleter::Trigger() // FUNCTION: SHH 0x104d3420
{
	if (!EnablerEnabled())
		return;

	for (int i = 0, nObjectCount = m_aObjectList.Length(); i < nObjectCount; i++)
	{
		IObject* pObject = m_aObjectList[i];

		if (pObject && !pObject->Disabled())

			ApplyTrigger(pObject);
	}




	if (m_dClassTypes.Length())
	{
		TArray<IObject*> dObjects;
		TGO::List_GetNearObject(dObjects, TProximity(), IObject::GetClassScriptDef(), true, -1, m_bClassTypesAffectGhosted);

		for (int i = 0; i < dObjects.Length(); i++)
		{
			for (int j = 0; j < m_dClassTypes.Length(); j++)
			{
				if (dObjects[i]->IsTypeOf(m_dClassTypes[j]))
				{
					ApplyTrigger(dObjects[i]);
					break;
				}
			}
		}
	}


	for (int i = 0; i < m_dDeleteAssociatedObjectsID.Length(); i++)
	{
		IObject* pObject = TGO::GetObject(m_dDeleteAssociatedObjectsID[i], false);

		if (pObject)
		{
			TArray<unsigned int> dDeleteObjects;







			ICharacterManager* pCharManager = rtti_cast<ICharacterManager>(pObject);
			if (pCharManager)
				pCharManager->GetSpawnedCharacters(dDeleteObjects);









			for (int j = 0; j < dDeleteObjects.Length(); j++)
			{
				IObject* pDeleteObject = TGO::GetObject(dDeleteObjects[j], false);
				if (pDeleteObject)
					ApplyTrigger(pDeleteObject);

			}
		}
	}
}

void IObjectDeleter::ApplyTrigger(IObject* pObject) // STUB: SHH 0x104d3810
{
	if (pObject->m_isDeathInitiated && m_bDestroyDelayed)
		return;
	// The visibility trace and range checks require TCollision and the vector helpers.
























































}




void IObjectDeleter::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104d3e60
{
	for (int i = 0, count = m_aObjectList.Length(); i < count; i++)
		dList.Add(new TInstRenderDataLink(this, m_aObjectList[i], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));

	for (int i = 0; i < m_dpDeleteAssociatedObjects.Length(); i++)
		dList.Add(new TInstRenderDataLink(this, m_dpDeleteAssociatedObjects[i], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));

	dList.Add(new TInstRenderDataSprite("ObjectDeleter", 32.0f));
	Parent::SlayEd_QueryDrawInfo(dList);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104d48c0 ??_GIObjectDeleter@@UAEPAXI@Z
// FUNCTION: SHH 0x104d4c50 ??_E?$TScriptDefTemplate@UIObjectDeleter@@@@UAEPAXI@Z
