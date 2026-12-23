#include "IObjectDeleter.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "ICharacterManager.h"
#include "IMesh.h"
#undef GetObject
#include "GO.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"









enum EObjectDeleterTraceSource
{
	OD_Camera = 0,
	OD_Player = 1,
	OD_IObjectDeleter = 2
};



const char* g_dObjectDeleterTraceSourceDesc[] = { "Camera", "Player", "IObjectDeleter", 0 }; // GLOBAL: SHH 0x118e4f38
const unsigned int TRIGGERFLAG_UNK2 = 0x2;


INSTANCE_IMPLEMENT(IObjectDeleter, IEntity) // FUNCTION: SHH 0x104d2e40 // FUNCTION: SHH 0x104d2e50 // FUNCTION: SHH 0x104d2e60 // FUNCTION: SHH 0x104d2e70 // FUNCTION: SHH 0x104d2e80
// Starts as a deleter that works only once, at any distance and without a visibility check.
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
// Nothing to release beyond the members.
IObjectDeleter::~IObjectDeleter() // FUNCTION: SHH 0x104d2fe0
{

}
// Exposes what to delete, the range and visibility conditions, and the delayed death option.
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
	GetClassScriptDef()->Prop_AddDrp("Source Of Visibility Trace", m_visibilityTraceSource, 0, g_dObjectDeleterTraceSourceDesc, 3)->SetHelpText("Can AI pick this up? Or can AI pick this up after player picks it up.");
	GetClassScriptDef()->Prop_AddClassList("Class Types", m_dClassTypes, 64, 0, ICharacter::GetRTTI())->SetHelpText("If you add class types here, the IObjectDeleter will delete all of these class types that exist.");
	GetClassScriptDef()->Prop_AddBool("Class Types Affects Ghosted", m_bClassTypesAffectGhosted, 0)->SetHelpText("If you add class types, this determines whether or not ghosted objects of that type should be affected.");
	GetClassScriptDef()->Prop_AddInstPtrList("Delete Associated With This Object", m_dpDeleteAssociatedObjects, 64, 0)->SetHelpText("This can be linked to either an ICreatureFactory or ICharacterManager ( destroyed all creatures spawned by the factory/manager ) or to a formation member ( destroying everyone in the formation ).");
}
// Remembers the linked managers by ID, so that Trigger can skip any that no longer exist.
bool IObjectDeleter::Init() // FUNCTION: SHH 0x104d3390
{
	for (int i = 0; i < m_dpDeleteAssociatedObjects.Length(); i++)
		m_dDeleteAssociatedObjectsID.Add(m_dpDeleteAssociatedObjects.At(i)->GetID());

	return Parent::Init();
}
// Tries to delete the listed objects, the listed classes and the characters of linked managers.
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
// Deletes or, with a delay, kills one object if the range and visibility settings allow it.
void IObjectDeleter::ApplyTrigger(IObject* pObject) // FUNCTION: SHH 0x104d3810
{
	if (pObject->m_isDeathInitiated && m_bDestroyDelayed)
		return;

	TVector basePosition;
	switch (m_visibilityTraceSource)
	{
	case OD_Player:
		ASSERTMSG(TGO::GetPlayer(), "IObjectDeleter selected player as source of trace, but this game has no player.");
		basePosition = TGO::GetEyeLocation(TGO::GetPlayer());
		break;
	case OD_Camera:
		basePosition = TGO::GetCamera()->Mtx_GetPosition();
		break;
	case OD_IObjectDeleter:
		basePosition = Mtx_GetPosition();
		break;
	default:
		ASSERTMSG(FALSE, TErrorString("IObjectDeleter Internal Error - bad m_visibilityTraceSource value: %i", m_visibilityTraceSource));
		break;
	}

	TVector vDelta = pObject->Mtx_GetPosition() - basePosition;
	float fDistance = vDelta.Length();

	bool bCanDelete = true;

	if (m_bCheckVisibility)
	{
		TCollision coll;
		TVector targetPosition(pObject->Mtx_GetPosition());
		if (pObject->IsTypeOf(ICharacter::GetRTTI()))
			targetPosition = TGO::GetEyeLocation(pObject);
		else if (pObject->IsTypeOf(IMesh::GetRTTI()))
			targetPosition.y += 36.0f;

		targetPosition -= vDelta.Normal() * 6.0f;

		bool bHidden = TGO::TestCollision_LineTrace(coll, basePosition, targetPosition, 0.0f, 0x6001c, NULL, NULL);
		if (!bHidden && m_visibilityTraceSource == OD_Camera)
			bHidden = !TGO::InViewFrustumEntirely(pObject->Mtx_GetPosition(), 50.0f);

		if (bHidden)
		{
			if (!m_bDeleteWhenInvisible)
				bCanDelete = false;
		}
		else
		{
			if (m_bDeleteWhenInvisible)
				bCanDelete = false;
		}
	}

	if (bCanDelete && fDistance >= m_minRange && fDistance <= m_maxRange)
	{
		if (!m_bDestroyDelayed || !TGO::Object_DestroyDelayed(pObject, m_destroyDelayTime, TGDamage()))
			TGO::Object_Delete(pObject);
	}
}



// Draws the deleter's icon in the editor, with lines to the objects and managers it affects.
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
