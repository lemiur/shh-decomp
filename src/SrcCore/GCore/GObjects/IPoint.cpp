#include "ILightEffectsManager.h"
#include "StdDynArray.hpp"
#include "IPoint.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "TInstRenderData.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../VariableSystem.h"
#include "ILevelProperties.h"
#include "IWoundManager.h"
#include "../GameLoadLog.h"
INSTANCE_IMPLEMENT(IPoint, IEntity) // FUNCTION: SHH 0x1046b880 // FUNCTION: SHH 0x1046b890 // FUNCTION: SHH 0x1046b8a0 // FUNCTION: SHH 0x1046b8b0 // FUNCTION: SHH 0x1046b8c0

IPoint::IPoint() // FUNCTION: SHH 0x1046b900
{
	m_bShowDirection = false;
}

IPoint::~IPoint() // FUNCTION: SHH 0x1046b930
{
}

void IPoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1046b950
{
	if (m_bShowDirection)
		dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	IEntity::SlayEd_QueryDrawInfo(dList);
}

const char* IPoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x1046ba50
{
	return "Point";
}

void IPoint::Prop_Serialize() // FUNCTION: SHH 0x1046ba60
{
	GetClassScriptDef()->Prop_AddBool("Use Direction", m_bShowDirection, 0)->SetHelpText("Show the Z Axis.")->nSlayEdPropType = 2;
	IObject::Prop_Serialize();
}

INSTANCE_IMPLEMENT(IPointWarp, IPoint) // FUNCTION: SHH 0x1046bab0 // FUNCTION: SHH 0x1046bac0 // FUNCTION: SHH 0x1046bad0 // FUNCTION: SHH 0x1046bae0 // FUNCTION: SHH 0x1046baf0

int IPointWarp::iMarker = 0;

IPointWarp::IPointWarp() // FUNCTION: SHH 0x1046bb30
{
	m_index = -1;
}

IPointWarp::~IPointWarp() // FUNCTION: SHH 0x1046bbb0
{
}

void IPointWarp::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1046bc20
{
	IPoint::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
}

const char* IPointWarp::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x1046bd10
{
	return "Point";
}

void IPointWarp::Prop_Serialize() // FUNCTION: SHH 0x1046bd20
{
	IPoint::Prop_Serialize();
	GetClassScriptDef()->Prop_AddStr("Description", m_desc, 0);
	GetClassScriptDef()->Prop_AddInt("Index", m_index, 0, -1, 10000)->SetHelpText("This is the warp index of this object.  -1 means it will be dynamically chosen at run-time");
	GetClassScriptDef()->Prop_AddInstPtrList("Triggers", m_dTriggerList, 256, 0)->SetHelpText("The list to trigger when this warp point is used.");
}

void IPointWarp::GetList(TArray<IPointWarp::TWarpData>& dList) // FUNCTION: SHH 0x1046bdd0
{
	dList.Clear();
	TArray<IPointWarp::TWarpData> dUnassigned;
	TArray<IPointWarp*> dWarp;
	TGO::List_GetNearObject((TArray<IObject*>&)dWarp, TProximity(), GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int i = 0; i < dWarp.Length(); i++)
	{
		IPointWarp* pWarp = dWarp[i];
		IPointWarp::TWarpData data;
		data.id = pWarp->id;
		data.index = pWarp->m_index;
		data.pData = pWarp;
		if (data.index == -1)
			dUnassigned.Add(data);
		else
			dList.Add(data);
	}

	for (int i = 0; i < dList.Length() - 1; i++)
	{
		for (int j = i + 1; j < dList.Length(); j++)
		{
			if (dList[i].index > dList[j].index)
			{
				IPointWarp::TWarpData data = dList[i];
				dList[i] = dList[j];
				dList[j] = data;
			}
		}
	}

	int index = 0;
	while (dUnassigned.Length())
	{
		IPointWarp::TWarpData data = dUnassigned[0];
		int i = 0;
		while (i < dList.Length() && dList[i].index < index)
			i++;
		if (i < dList.Length() && dList[i].index == index)
		{
			index++;
			continue;
		}
		data.index = index;
		dList.InsertAtIndex(i, data);
		dUnassigned.Remove(0);
	}
}

IPointWarp* IPointWarp::First() // FUNCTION: SHH 0x1046c1a0 // Awaiting comparison of the warp list and its unwind handlers.
{
	TArray<TWarpData> dList;
	GetList(dList);
	if (dList.Length() == 0)
		return 0;
	if (dList.Length() == 1)
		return dList[0].pData;
	iMarker = dList[0].index;
	return dList[0].pData;
}

IPointWarp* IPointWarp::Next() // FUNCTION: SHH 0x1046c280
{
	TArray<TWarpData> dList;
	GetList(dList);
	if (dList.Length() == 0)
		return 0;
	if (dList.Length() == 1)
		return dList[0].pData;

	for (int i = 0; i < dList.Length(); i++)
	{
		if (dList[i].index == iMarker)
		{
			int next = (i + 1) % dList.Length();
			iMarker = dList[next].index;
			return dList[next].pData;
		}
	}
	iMarker = dList[0].index;
	return dList[0].pData;
}

IPointWarp* IPointWarp::Prev() // FUNCTION: SHH 0x1046c410
{
	TArray<TWarpData> dList;
	GetList(dList);
	if (dList.Length() == 0)
		return 0;
	if (dList.Length() == 1)
		return dList[0].pData;

	for (int i = 0; i < dList.Length(); i++)
	{
		if (dList[i].index == iMarker)
		{
			int prev = (i + dList.Length() - 1) % dList.Length();
			iMarker = dList[prev].index;
			return dList[prev].pData;
		}
	}
	iMarker = dList[0].index;
	return dList[0].pData;
}

IPointWarp* IPointWarp::Get(int idx) // FUNCTION: SHH 0x1046c5b0
{
	TArray<TWarpData> dList;
	GetList(dList);
	if (dList.Length() == 0)
		return 0;

	for (int i = 0; i < dList.Length(); i++)
	{
		if (dList[i].index == idx)
			return dList[i].pData;
	}
	return 0;
}

void IPointWarp::WarpTo(IPointWarp* pTarget) // FUNCTION: SHH 0x1046c6a0 // The trigger-loop locals occupy different stack slots.
{
	if (!pTarget)
	{
		return;
	}

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
	{
		return;
	}

	pPlayer->Teleport(pTarget->Mtx_GetWorld(), true, true, true, false, true, true);
	for (int iTrigger = 0, count = pTarget->m_dTriggerList.Length(); iTrigger < count; ++iTrigger)
	{
		pTarget->SendTrigger(pTarget->m_dTriggerList[iTrigger], false);
	}
}

INSTANCE_IMPLEMENT(IPointSpawnPlayer, IPoint) // FUNCTION: SHH 0x1046c760 // FUNCTION: SHH 0x1046c770 // FUNCTION: SHH 0x1046c780 // FUNCTION: SHH 0x1046c790 // FUNCTION: SHH 0x1046c7a0

IPointSpawnPlayer::IPointSpawnPlayer() // FUNCTION: SHH 0x1046c7e0
	: m_bSnapToGround(true)
{
	m_pPlayerDeathTrigger = 0;
	m_pPlayer = 0;
	managerFlags |= MANAGERFLAG_UNK80;
}

bool IPointSpawnPlayer::Init() // FUNCTION: SHH 0x1046c940
{
	if (!IObject::Init())
		return false;

	if (Ghosted())
		UnGhost();

	if (ShouldSpawnPlayer())
		SpawnPlayer(GetPlayerToSpawn());

	return true;
}

void IPointSpawnPlayer::InitInLevel() // FUNCTION: SHH 0x1046c9b0
{
	if (m_pPlayer)
	{
		TMatrix4 world = Mtx_GetWorld();
		if (m_bSnapToGround)
		{
			TCollision output;
			if (TGO::TestCollision_LineTrace(output, world.rl + TVector(0.0f, 10.0f, 0.0f), world.rl - TVector(0.0f, 3000.0f, 0.0f), 0.0f, 0x6001c, 0, 0))
				world.rl = output.contactPoint;
		}
		m_pPlayer->Teleport(world, true, true, false, false, true, true);
		for (int i = 0; i < m_dInitialTriggerList.Length(); i++)
			SendTrigger(m_dInitialTriggerList[i], false);
	}
}

ICharacter* IPointSpawnPlayer::GetPlayerToSpawn() const // FUNCTION: SHH 0x1046cbb0
{
	return rtti_cast<ICharacter>(TGO::GetPlayer());
}

TIDString IPointSpawnPlayer::GetSpawnVariableName() const // FUNCTION: SHH 0x1046cbd0
{
	return TIDStringLiteral("Checkpoint");
}

































bool IPointSpawnPlayer::ShouldSpawnPlayer() const // FUNCTION: SHH 0x1046cc10
{
	if (TGO::DisableDefaultPlayerSpawn())
		return false;



	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->SpecialDemoMode == 4)
	{
		if (StrICmp(IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr(), "M07_Descent") == 0)
		{
			if (GetID() == 19609)
				return true;
			else
				return false;
		}
	}




	TVariableDefinition variableDef;

	if (!TVariableSystem::GetInstance()->GetVariableDefinition(GetSpawnVariableName(), variableDef))
	{
		Warning(WARNING_LevelDesign, TString("The spawn point variable '%s' was not found in the Variables.xml file.", GetSpawnVariableName().ToCharPtr()));
		variableDef.m_nInstanceIDValue = -1;
	}



	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->spawnIndex != -1 && rtti_cast<IPointSpawnPlayer>(TGO::GetObject(IStandard->base.pIF->pStaticParams->spawnIndex, false)))
	{
		if (GetID() == IStandard->base.pIF->pStaticParams->spawnIndex)
			return true;
		else
			return false;
	}





	if (variableDef.m_nInstanceIDValue == GetID())
		return true;

	if (variableDef.m_nInstanceIDValue == -1)
	{
		if (ILevelProperties::GetGlobalInstance()->m_defaultSpawnPointID == -1)
		{
			Warning(WARNING_LevelDesign, TString("The 'Default Spawn Point ID' variable in ILevelProperties is not set, spawning at %s.", m_instanceName.ToCharPtr()));
			ILevelProperties::GetGlobalInstance()->m_defaultSpawnPointID = GetID();
		}

		if (ILevelProperties::GetGlobalInstance()->m_defaultSpawnPointID == GetID())
			return true;
	}

	return false;
}

void IPointSpawnPlayer::SpawnPlayer(ICharacter* pPlayer) // FUNCTION: SHH 0x1046d0f0
{
	ASSERTMSG(pPlayer, TErrorString("IPointSpawnPlayer %s attempt to spawn a null character", m_instanceName.ToCharPtr()));

	m_pPlayer = pPlayer;









	pPlayer->m_pTriggerWhenDead = m_pPlayerDeathTrigger;
	pPlayer->m_pTriggerWhenSpawned = m_pSpawnTrigger;


	if (!m_dLightEffects.IsEmpty())
	{
		TGO::GetPlayer()->m_dLightEffects = m_dLightEffects;
		m_dLightEffects.Clear();
	}

	if (!m_characterVariation.IsEmpty())
	{
		pPlayer->m_idsVariationName = m_characterVariation;


		static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->InitCharacterVariation(pPlayer);


		static_cast<IWoundManager*>(IWoundManager::GetSingleton())->InitCharacterWounds(pPlayer);
	}


	TGameLoadLog::Message(TString("Spawning player at ISpawnPointPlayer %d", GetID()).GetBufPtr());

}

void IPointSpawnPlayer::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x1046d350
{
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	for (int i = 0; i < m_dInitialTriggerList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dInitialTriggerList[i], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	if (m_pSpawnTrigger.GetPtr())
		dList.Add(new TInstRenderDataLink(this, m_pSpawnTrigger, TRGB(0.25f, 0.25f, 0.25f), true, 1.0f, false));
	IPoint::SlayEd_QueryDrawInfo(dList);
}

const char* IPointSpawnPlayer::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x1046d7f0
{
	return "Spawn";
}

void IPointSpawnPlayer::Prop_Serialize() // FUNCTION: SHH 0x1046d800
{
	IPoint::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("Death Trigger", m_pPlayerDeathTrigger, 0)->SetHelpText("Triggered when player dies.");
	GetClassScriptDef()->Prop_AddInstPtr("Spawn Trigger", m_pSpawnTrigger, 0)->SetHelpText("This will get copied to the character and the character will send the trigger. This is how to spawn the player into a spawn IMS");
	GetClassScriptDef()->Prop_AddInstPtrList("Initially trigger objects", m_dInitialTriggerList, 256, 0)->SetHelpText("When this spawn point is taken this list of objects will receive a trigger event.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddIDStr("CharacterVariation Name", m_characterVariation, 0)->SetHelpText("Set this to one of the Character Variation Names in the gameinfo CharacterVariation.xml");
	GetClassScriptDef()->Prop_AddBool("Snap To Ground", m_bSnapToGround, 0);
}

// FUNCTION: SHH 0x1046e150 ?GetTypeInfo@IPoint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1046e180 ?GetParentTypeInfo@IPoint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1046e1b0 ?GetTypeName@IPoint@@UAEPBDXZ
// FUNCTION: SHH 0x1046e1d0 ?IsEditorType@IPoint@@UBE_NXZ
// FUNCTION: SHH 0x1046e1e0 ??_EIPoint@@UAEPAXI@Z
// FUNCTION: SHH 0x1046e220 ?GetTypeInfo@IPointWarp@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1046e250 ?IsTypeOf@IPointWarp@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1046e2f0 ?GetParentTypeInfo@IPointWarp@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1046e320 ?GetTypeName@IPointWarp@@UAEPBDXZ
// FUNCTION: SHH 0x1046e340 ?IsEditorType@IPointWarp@@UBE_NXZ
// FUNCTION: SHH 0x1046e350 ??_GIPointWarp@@UAEPAXI@Z
// FUNCTION: SHH 0x1046e390 ?GetTypeInfo@IPointSpawnPlayer@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1046e3c0 ?IsTypeOf@IPointSpawnPlayer@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1046e460 ?GetParentTypeInfo@IPointSpawnPlayer@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1046e490 ?GetTypeName@IPointSpawnPlayer@@UAEPBDXZ
// FUNCTION: SHH 0x1046e4b0 ?IsEditorType@IPointSpawnPlayer@@UBE_NXZ
// FUNCTION: SHH 0x1046e4c0 ??_EIPointSpawnPlayer@@UAEPAXI@Z
// FUNCTION: SHH 0x1046f840 ??_E?$TScriptDefTemplate@UIPoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1046fbe0 ??_E?$TScriptDefTemplate@UIPointWarp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1046ff80 ??_E?$TScriptDefTemplate@UIPointSpawnPlayer@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1046e570 ?Clear@?$TArray@UTLightEffectInfo@@@@QAEXXZ
// FUNCTION: SHH 0x1046e9a0 ??1?$TArray@PAUIPointWarp@@@@UAE@XZ
// FUNCTION: SHH 0x1046ea90 ?OnHeapSwitch@?$TArray@PAUIPointWarp@@@@UAEXXZ
// FUNCTION: SHH 0x1046ead0 ?OnHeapReset@?$TArray@PAUIPointWarp@@@@UAEXXZ
// FUNCTION: SHH 0x1046eb90 ??_G?$TArray@PAUIPointWarp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1046f170 ?At@?$TArray@PAUIPointWarp@@@@QAEAAPAUIPointWarp@@H@Z
// FUNCTION: SHH 0x1046f4f0 ?CreateInstance@?$TScriptDefTemplate@UIPoint@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1046f670 ?GetTypeInfo@?$TScriptDefTemplate@UIPoint@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1046fc30 ?CreateInstance@?$TScriptDefTemplate@UIPointSpawnPlayer@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1046fdb0 ?GetTypeInfo@?$TScriptDefTemplate@UIPointSpawnPlayer@@@@UAE?AUTTypeInfoPrim@@XZ

template void TArray<TLightEffectInfo>::Clear();
template TArray<IPointWarp*>::~TArray();
template void TArray<IPointWarp*>::OnHeapSwitch();
template void TArray<IPointWarp*>::OnHeapReset();
template IPointWarp*& TArray<IPointWarp*>::At(int);
template IInstance* TScriptDefTemplate<IPoint>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IPoint>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IPointSpawnPlayer>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IPointSpawnPlayer>::GetTypeInfo();

// FUNCTION: SHH 0x1046e620 ?Clear@?$TArray@UTWarpData@IPointWarp@@@@QAEXXZ
template void TArray<IPointWarp::TWarpData>::Clear();
// FUNCTION: SHH 0x1046e6c0 ?Add@?$TArray@UTWarpData@IPointWarp@@@@QAEHABUTWarpData@IPointWarp@@@Z
template int TArray<IPointWarp::TWarpData>::Add(IPointWarp::TWarpData const&);
// FUNCTION: SHH 0x1046e830 ?InsertAtIndex@?$TArray@UTWarpData@IPointWarp@@@@QAEXHABUTWarpData@IPointWarp@@@Z
template void TArray<IPointWarp::TWarpData>::InsertAtIndex(int, IPointWarp::TWarpData const&);
// FUNCTION: SHH 0x1046e930 ?Remove@?$TArray@UTWarpData@IPointWarp@@@@QAE_NH@Z
template bool TArray<IPointWarp::TWarpData>::Remove(int);
// FUNCTION: SHH 0x1046eee0 ?Erase@?$TArray@UTWarpData@IPointWarp@@@@QAEXPAUTWarpData@IPointWarp@@0@Z
template void TArray<IPointWarp::TWarpData>::Erase(IPointWarp::TWarpData*, IPointWarp::TWarpData*);
// FUNCTION: SHH 0x1046eff0 ?Expand@?$TArray@UTWarpData@IPointWarp@@@@AAEXH@Z
template void TArray<IPointWarp::TWarpData>::Expand(int);
// FUNCTION: SHH 0x1046f090 ?MoveToNewBuffer@?$TArray@UTWarpData@IPointWarp@@@@AAEXXZ
template void TArray<IPointWarp::TWarpData>::MoveToNewBuffer();
// FUNCTION: SHH 0x1046f260 ?SetAllocLength@?$TArray@UTWarpData@IPointWarp@@@@QAEXH@Z
template void TArray<IPointWarp::TWarpData>::SetAllocLength(int);
// FUNCTION: SHH 0x1046f4a0 ?Allocate@?$TArray@UTWarpData@IPointWarp@@@@CAPAUTWarpData@IPointWarp@@H@Z
template IPointWarp::TWarpData* TArray<IPointWarp::TWarpData>::Allocate(int);
// FUNCTION: SHH 0x1046f6a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPoint@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IPoint>::CreateDefaultInstance();
// FUNCTION: SHH 0x1046f890 ?CreateInstance@?$TScriptDefTemplate@UIPointWarp@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IPointWarp>::CreateInstance();
// FUNCTION: SHH 0x1046fa10 ?GetTypeInfo@?$TScriptDefTemplate@UIPointWarp@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IPointWarp>::GetTypeInfo();
// FUNCTION: SHH 0x1046fa40 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPointWarp@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IPointWarp>::CreateDefaultInstance();
// FUNCTION: SHH 0x1046fde0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPointSpawnPlayer@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IPointSpawnPlayer>::CreateDefaultInstance();

// FUNCTION: SHH 0x1046ebd0 ?Insert@?$TArray@UTWarpData@IPointWarp@@@@QAEPAUTWarpData@IPointWarp@@PAU23@ABU23@@Z
template IPointWarp::TWarpData* TArray<IPointWarp::TWarpData>::Insert(IPointWarp::TWarpData*, IPointWarp::TWarpData const&);
