#include "RenderAPI.h"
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
#include "../GameLoadLog.h"
INSTANCE_IMPLEMENT(IPoint, IEntity) // FUNCTION: SHH 0x1046b880 // FUNCTION: SHH 0x1046b890 // FUNCTION: SHH 0x1046b8a0 // FUNCTION: SHH 0x1046b8b0 // FUNCTION: SHH 0x1046b8c0
#include "XMLHeader.h"
IPoint::IPoint() // FUNCTION: SHH 0x1046b900
{
	m_bShowDirection = false;
}
#include "VariableOperationNames.h"
IPoint::~IPoint() // FUNCTION: SHH 0x1046b930
{
}
// Draws the point in the editor, with an arrow along its z axis if Use Direction is set.
void IPoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1046b950
{
	if (m_bShowDirection)
		dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	IEntity::SlayEd_QueryDrawInfo(dList);
}
// Names the icon that the editor draws for a point.
const char* IPoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x1046ba50
{
	return "Point";
}
// Exposes whether to show the point's direction, and the settings shared by all objects.
void IPoint::Prop_Serialize() // FUNCTION: SHH 0x1046ba60
{
	GetClassScriptDef()->Prop_AddBool("Use Direction", m_bShowDirection, 0)->SetHelpText("Show the Z Axis.")->nSlayEdPropType = 2;
	IObject::Prop_Serialize();
}

INSTANCE_IMPLEMENT(IPointWarp, IPoint) // FUNCTION: SHH 0x1046bab0 // FUNCTION: SHH 0x1046bac0 // FUNCTION: SHH 0x1046bad0 // FUNCTION: SHH 0x1046bae0 // FUNCTION: SHH 0x1046baf0

int IPointWarp::iMarker = 0;
// Starts without a warp index, so that one is chosen at run time.
IPointWarp::IPointWarp() // FUNCTION: SHH 0x1046bb30
{
	m_index = -1;
}
// Nothing to release beyond the members.
IPointWarp::~IPointWarp() // FUNCTION: SHH 0x1046bbb0
{
}
// Always draws the direction that the warp point faces in the editor.
void IPointWarp::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1046bc20
{
	IPoint::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
}
// Gives warp points the same editor icon as ordinary points.
const char* IPointWarp::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x1046bd10
{
	return "Point";
}
// Exposes the warp point's description, index and the objects to trigger when it is used.
void IPointWarp::Prop_Serialize() // FUNCTION: SHH 0x1046bd20
{
	IPoint::Prop_Serialize();
	GetClassScriptDef()->Prop_AddStr("Description", m_desc, 0);
	GetClassScriptDef()->Prop_AddInt("Index", m_index, 0, -1, 10000)->SetHelpText("This is the warp index of this object.  -1 means it will be dynamically chosen at run-time");
	GetClassScriptDef()->Prop_AddInstPtrList("Triggers", m_dTriggerList, 256, 0)->SetHelpText("The list to trigger when this warp point is used.");
}
// Lists the warp points that are not hidden, sorted by index. Those without an index get the lowest free ones.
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
// Returns the warp point with the lowest index and starts cycling from there, or null if none exist.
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
// Moves on to the next warp point, going back to the first after the last. Returns null if none exist.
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
// Moves back to the previous warp point, going from the first to the last. Returns null if none exist.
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
// Returns the warp point with this index, or null if there is none.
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
// Teleports the player to a warp point and fires that point's triggers.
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
// Starts without triggers or a player, and places the player on the ground below the point.
IPointSpawnPlayer::IPointSpawnPlayer() // FUNCTION: SHH 0x1046c7e0
	: m_bSnapToGround(true)
{
	m_pPlayerDeathTrigger = 0;
	m_pPlayer = 0;
	managerFlags |= MANAGERFLAG_UNK80;
}
// Shows itself if hidden, and claims the player if this is the point where the level should start.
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
// If the player spawns here, moves him to this point, on the ground if set, and fires the triggers.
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
// Returns the character to place here, which is the current player.
ICharacter* IPointSpawnPlayer::GetPlayerToSpawn() const // FUNCTION: SHH 0x1046cbb0
{
	return rtti_cast<ICharacter>(TGO::GetPlayer());
}
// Names the game variable that holds the ID of the spawn point to use.
TIDString IPointSpawnPlayer::GetSpawnVariableName() const // FUNCTION: SHH 0x1046cbd0
{
	return TIDStringLiteral("Checkpoint");
}





























// Returns whether the player should start here; never when default spawning is disabled. A spawn index from the
// startup parameters comes first, then the Checkpoint variable, then the level's default point. If the level
// has no default, the first point that is asked becomes it. One demo mode always uses a fixed point in
// M07_Descent.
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
// Marks the player for this point and hands over its triggers, light effects and character variation.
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
// Draws the direction and lines to the triggers for level start and spawning in the editor.
void IPointSpawnPlayer::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x1046d350
{
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	for (int i = 0; i < m_dInitialTriggerList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dInitialTriggerList[i], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	if (m_pSpawnTrigger.GetPtr())
		dList.Add(new TInstRenderDataLink(this, m_pSpawnTrigger, TRGB(0.25f, 0.25f, 0.25f), true, 1.0f, false));
	IPoint::SlayEd_QueryDrawInfo(dList);
}
// Names the icon that the editor draws for a player spawn point.
const char* IPointSpawnPlayer::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x1046d7f0
{
	return "Spawn";
}
// Exposes the death, spawn and start triggers, character variation and whether to snap to the ground.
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











// FUNCTION: SHH 0x1046e620 ?Clear@?$TArray@UTWarpData@IPointWarp@@@@QAEXXZ

// FUNCTION: SHH 0x1046e6c0 ?Add@?$TArray@UTWarpData@IPointWarp@@@@QAEHABUTWarpData@IPointWarp@@@Z

// FUNCTION: SHH 0x1046e830 ?InsertAtIndex@?$TArray@UTWarpData@IPointWarp@@@@QAEXHABUTWarpData@IPointWarp@@@Z

// FUNCTION: SHH 0x1046e930 ?Remove@?$TArray@UTWarpData@IPointWarp@@@@QAE_NH@Z

// FUNCTION: SHH 0x1046eee0 ?Erase@?$TArray@UTWarpData@IPointWarp@@@@QAEXPAUTWarpData@IPointWarp@@0@Z

// FUNCTION: SHH 0x1046eff0 ?Expand@?$TArray@UTWarpData@IPointWarp@@@@AAEXH@Z

// FUNCTION: SHH 0x1046f090 ?MoveToNewBuffer@?$TArray@UTWarpData@IPointWarp@@@@AAEXXZ

// FUNCTION: SHH 0x1046f260 ?SetAllocLength@?$TArray@UTWarpData@IPointWarp@@@@QAEXH@Z

// FUNCTION: SHH 0x1046f4a0 ?Allocate@?$TArray@UTWarpData@IPointWarp@@@@CAPAUTWarpData@IPointWarp@@H@Z

// FUNCTION: SHH 0x1046f6a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPoint@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1046f890 ?CreateInstance@?$TScriptDefTemplate@UIPointWarp@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1046fa10 ?GetTypeInfo@?$TScriptDefTemplate@UIPointWarp@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x1046fa40 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPointWarp@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1046fde0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPointSpawnPlayer@@@@MAEPAUIInstance@@XZ


// FUNCTION: SHH 0x1046ebd0 ?Insert@?$TArray@UTWarpData@IPointWarp@@@@QAEPAUTWarpData@IPointWarp@@PAU23@ABU23@@Z

