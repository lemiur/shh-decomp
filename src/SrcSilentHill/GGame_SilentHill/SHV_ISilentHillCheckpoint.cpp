#include "SHV_ISilentHillCheckpoint.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "StdIDString.hpp"
#include "GOTypes.h"
#include "GO.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "SHV_IPersistentData.h"
#include "TInstRenderData.h"
#include "SHV_ICharacterSilentHill.h"
#include "SHV_Swarm.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "CommandManager.h"
#include "../../SrcCore/GCore/GOPhysics.h"
#include "../../SrcCore/GCore/GObjects/GPhysicsData.h"
#include "../../SrcCore/GCore/GObjects/GPhysicsInterface.h"
#include "../../SrcCore/GHavokPhysics/HavokShapes.h"


















INSTANCE_IMPLEMENT(ISilentHillCheckpoint, IPointSpawnPlayer) // FUNCTION: SHH 0x10e325a0 // FUNCTION: SHH 0x10e325b0 // FUNCTION: SHH 0x10e325c0 // FUNCTION: SHH 0x10e325d0 // FUNCTION: SHH 0x10e325e0







// Defaults to a bound of 36 units radius and 64 units height that saves only once.
ISilentHillCheckpoint::ISilentHillCheckpoint() // FUNCTION: SHH 0x10e32620
{
	m_radius = 36.0f;
	m_height = 64.0f;
	m_bSilent = false;
	m_bSpawningPlayer = false;
	m_bTriggerOnlyOnce = true;
	m_bTriggered = false;
	m_bIgnoreBound = false;
	managerFlags |= MANAGERFLAG_UNK40;
}
// Sets up the spawn point and creates the bound that the player can walk into.
bool ISilentHillCheckpoint::Init() // FUNCTION: SHH 0x10e326b0
{
	if (!Parent::Init())
		return false;
	CreateBound();
	return true;
}
// Creates an invisible cylinder that only notices the player.
void ISilentHillCheckpoint::CreateBound() // FUNCTION: SHH 0x10e326e0
{
	physics::InitPhysics(this, physics::TObjectParams());

	physics::collision::CreatePhantom(this, physics::TPhantomProps(PHYSICS_CLASS_PLAYER_ONLY), physics::CreateShape(physics::TCylinderProps(m_radius, m_height)));
}
// Saves the checkpoint, unless it may only be used once and already has been.
void ISilentHillCheckpoint::Trigger() // FUNCTION: SHH 0x10e328f0
{
	Parent::Trigger();
	if (m_bTriggered && m_bTriggerOnlyOnce)
		return;
	m_bTriggered = true;
	SaveCheckpoint();
}
// Saves when the player walks into the bound, except right after spawning here. Save points do not do this.
void ISilentHillCheckpoint::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10e32940
{
	if (Ghosted())
		return;
	if (params.m_pObject != TGO::GetPlayer())
		return;
	if (IgnoreBound())
		return;
	if (m_bSpawningPlayer)
	{
		m_bSpawningPlayer = false;
		return;
	}
	if (!AutoActivate())
		return;
	Trigger();







}
// Reads or writes whether the checkpoint was used. Returns false if the archive has an error.
bool ISilentHillCheckpoint::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e329d0
{
	IObject::SerializePersistentData(aArchive);
	aArchive << m_bTriggered;
	return aArchive.errorMessage == 0;
}
// Does nothing, so no checkpoint message appears and the Silent option has no effect.
void ISilentHillCheckpoint::SendMessageToUserInterface() // FUNCTION: SHH 0x10e32a10
{
	// blocked: scores MATCH in match.exe; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h), so it stays STUB



}
// Makes this the point where the player spawns and saves the state of the game.
void ISilentHillCheckpoint::SaveCheckpoint() // FUNCTION: SHH 0x10e32a20
{
	SendMessageToUserInterface();

	TVariableDefinition variableDef;
	variableDef.m_name = GetSpawnVariableName();
	variableDef.m_nValue = GetID();
	variableDef.m_eType = VARTYPE_Int;

	TVariableSystem::GetInstance()->UpdateGlobalVariable(variableDef);

	TSilentHillPersistentDataManager::GetInstance()->SaveCheckpoint();
}
// Spawns the player here and marks the next touch as part of the spawning, so that it does not save.
void ISilentHillCheckpoint::SpawnPlayer(ICharacter* pPlayer) // FUNCTION: SHH 0x10e32b00
{
	m_bSpawningPlayer = true;
	Parent::SpawnPlayer(pPlayer);
}

// Exposes whether it saves only once, the size and use of the bound, and the unused Silent option.
void ISilentHillCheckpoint::Prop_Serialize() // FUNCTION: SHH 0x10e32b30
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Silent", m_bSilent, 0)->SetHelpText("If true, the checkpoint will not display a message when triggered.");
	GetClassScriptDef()->Prop_AddBool("Trigger Checkpoint Only Once", m_bTriggerOnlyOnce, 0)->SetHelpText("If true, the checkpoint will only trigger once.");
	GetClassScriptDef()->Prop_AddBool("Ignore Bound", m_bIgnoreBound, 0)->SetHelpText("If true, the bound properties of this will be ignored, and it will need to be triggered manually to activate.");
	GetClassScriptDef()->Prop_AddFlt("Radius", m_radius, 0, 0.0f, 256.0f)->SetHelpText("The radius of the bound.");
	GetClassScriptDef()->Prop_AddFlt("Height", m_height, 0, 0.0f, 256.0f)->SetHelpText("The height of the bound.");
}
// Draws the cylinder of the bound in the editor.
void ISilentHillCheckpoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e32c60
{
	Parent::SlayEd_QueryDrawInfo(dList);

	TInstRenderDataCylinder* pData = new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, m_height, 0.0f), m_radius, 4, false);

	pData->m_nFilter = RENDER_BOUND;
	dList.Add(pData);
}
// Names the editor icon for checkpoints.
const char* ISilentHillCheckpoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e32e10
{
	return "checkpoint";
}




INSTANCE_IMPLEMENT(ISilentHillSavePoint, ISilentHillCheckpoint) // FUNCTION: SHH 0x10e32e20 // FUNCTION: SHH 0x10e32e30 // FUNCTION: SHH 0x10e32e40 // FUNCTION: SHH 0x10e32e50 // FUNCTION: SHH 0x10e32e60

// Starts without an object to trigger.
ISilentHillSavePoint::ISilentHillSavePoint() : m_pTriggerWhenPlayerSaves(0) // FUNCTION: SHH 0x10e32ea0
{
}
// Exposes the object that is triggered when the player saves here.
void ISilentHillSavePoint::Prop_Serialize() // FUNCTION: SHH 0x10e32ee0
{
	Parent::Prop_Serialize();

	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;

	pProperty = pDef->Prop_AddInstPtr("Trigger When Player Saves", m_pTriggerWhenPlayerSaves, 0);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The object to trigger when the player uses this save point.");
}
// Saves and opens the save screen on the action button, but not in menus, cutscenes, swarm attacks or death.
void ISilentHillSavePoint::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e32f40
{
	IObject::Tick(params);

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_IsActive())
		return;

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_IsActive())
		return;

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_IsActive())
		return;

	if (TGO::IsGameFrozen())
		return;

	if (TGO::Cine_IsCutsceneRunning())
		return;

	if (!static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->IsHudScreenActive())
		return;

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->SpecialDemoMode)
		return;

	ICharacterSilentHill* pAlex = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	if (pAlex)
	{
		if (pAlex->GetSwarmAttachmentManager()->IsAnyAttachmentPointOccupied())
			return;

		if (pAlex->m_health.isDead || pAlex->m_health.current <= 0.0 || pAlex->m_isDeathInitiated)
			return;
	}

	unsigned char inputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
	if (TGO::GetButton(0x22, inputStream, true))
	{
		if (m_pTriggerWhenPlayerSaves.GetPtr())
			GlobalSendTrigger(m_pTriggerWhenPlayerSaves.GetPtr(), false, false, false, 0, false);

		SaveCheckpoint();
		LaunchSaveScreen();
		TGO::OverrideFreezeState(true, true, true, false);
	}
}
// Shows the save prompt when the player comes close.
void ISilentHillSavePoint::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10e33110
{
	Parent::Event_Touch(params);
	if (Ghosted())
		return;
	if (params.m_pObject != TGO::GetPlayer())
		return;
	if (IgnoreBound())
		return;
	Activate();




}
// Removes the save prompt when the player walks away.
void ISilentHillSavePoint::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x10e33170
{
	if (params.m_pObject != TGO::GetPlayer())
		return;
	Deactivate();



}
// Shows the save prompt and turns ticking on, so that Tick can wait for the button.
void ISilentHillSavePoint::Activate() // FUNCTION: SHH 0x10e331a0
{
	((_UI::ISilentHillUIManager*)_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(TIDStringLiteral("IDS_SHELL_SAVE_PROMPT"), TIDStringLiteral("White"), -1.0f, 1, 3, false);

	SetManagerFlags(managerFlags | 8);
}
// Removes the save prompt and turns ticking off.
void ISilentHillSavePoint::Deactivate() // FUNCTION: SHH 0x10e33290
{
	((_UI::ISilentHillUIManager*)_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(TIDStringLiteral("IDS_SHELL_SAVE_PROMPT"));

	SetManagerFlags(managerFlags & ~8);
}
// Meant to return whether the point is ticking, but returns true if any manager flag is set.
bool ISilentHillSavePoint::IsActive() // FUNCTION: SHH 0x10e33330
{
	// Original quirk (R36): uses logical && instead of bitwise &
	return (managerFlags && 8);
}
// Starts the save screen, which begins by loading the save file.
void ISilentHillSavePoint::LaunchSaveScreen() // FUNCTION: SHH 0x10e33370
{
	((_UI::ISilentHillUIManager*)_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->SaveGame_StartLoadGame();
}
// Names the editor icon for save points.
const char* ISilentHillSavePoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e33390
{
	return "save_point";
}




INSTANCE_IMPLEMENT(ISilentHillGameOver, IEntity) // FUNCTION: SHH 0x10e333a0 // FUNCTION: SHH 0x10e333b0 // FUNCTION: SHH 0x10e333c0 // FUNCTION: SHH 0x10e333d0 // FUNCTION: SHH 0x10e333e0
// Shows the death screen. The message set in the editor is not used.
void ISilentHillGameOver::Trigger() // FUNCTION: SHH 0x10e33420
{
	Parent::Trigger();
	((_UI::ISilentHillUIManager*)_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Death_TriggerScreen();
}
// Exposes the tag of a game over message, which Trigger does not use.
void ISilentHillGameOver::Prop_Serialize() // FUNCTION: SHH 0x10e33450
{
	IObject::Prop_Serialize();
	GetScriptDef()->Prop_AddIDStr("Game Over Message", m_textTag, 0)->SetHelpText("The tag from the strings file to send to the game over screen.");
}
// Names the editor icon for game over objects.
const char* ISilentHillGameOver::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e334b0
{
	return "game_over";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e339d0 ??_GISilentHillCheckpoint@@UAEPAXI@Z
// FUNCTION: SHH 0x10e33bc0 ??_EISilentHillSavePoint@@UAEPAXI@Z
// FUNCTION: SHH 0x10e33fc0 ??_E?$TScriptDefTemplate@UISilentHillCheckpoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e34360 ??_E?$TScriptDefTemplate@UISilentHillSavePoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e34850 ??_E?$TScriptDefTemplate@UISilentHillGameOver@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e348a0 ??_GISilentHillGameOver@@UAEPAXI@Z

// FUNCTION: SHH 0x10e33c70 ?CreateInstance@?$TScriptDefTemplate@UISilentHillCheckpoint@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10e33df0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillCheckpoint@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e33e20 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillCheckpoint@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10e34010 ?CreateInstance@?$TScriptDefTemplate@UISilentHillSavePoint@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10e34190 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillSavePoint@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e341c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillSavePoint@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10e343b0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillGameOver@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10e34530 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillGameOver@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e34560 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillGameOver@@@@MAEPAUIInstance@@XZ


// FUNCTION: SHH 0x10e33890 ?GetTypeInfo@ISilentHillCheckpoint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e338c0 ?IsTypeOf@ISilentHillCheckpoint@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e33960 ?GetParentTypeInfo@ISilentHillCheckpoint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e33990 ?GetTypeName@ISilentHillCheckpoint@@UAEPBDXZ
// FUNCTION: SHH 0x10e339b0 ?IsEditorType@ISilentHillCheckpoint@@UBE_NXZ
// FUNCTION: SHH 0x10e33a80 ?GetTypeInfo@ISilentHillSavePoint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e33ab0 ?IsTypeOf@ISilentHillSavePoint@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e33b50 ?GetParentTypeInfo@ISilentHillSavePoint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e33b80 ?GetTypeName@ISilentHillSavePoint@@UAEPBDXZ
// FUNCTION: SHH 0x10e33ba0 ?IsEditorType@ISilentHillSavePoint@@UBE_NXZ
// FUNCTION: SHH 0x10e34730 ?GetTypeInfo@ISilentHillGameOver@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e34760 ?IsTypeOf@ISilentHillGameOver@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e347f0 ?GetParentTypeInfo@ISilentHillGameOver@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e34820 ?GetTypeName@ISilentHillGameOver@@UAEPBDXZ
// FUNCTION: SHH 0x10e34840 ?IsEditorType@ISilentHillGameOver@@UBE_NXZ
