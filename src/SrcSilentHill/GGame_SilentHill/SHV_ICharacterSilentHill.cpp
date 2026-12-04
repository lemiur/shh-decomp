#include "SHV_ICharacterSilentHill.h"
#include "SHV_TLookAtTargetTracker.h"
#include "SHV_CharacterInventorySilentHill.h"
#include "SHV_DialogueTreeSystem.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.h"
#include "SHV_ISilentHillTextMessageBound.h"
#include "IWeapon.h"
#undef GetObject
#include "SHV_Swarm.h"
#include "TInstRenderData.h"










































TCharacterBoneInfoSilentHill::TCharacterBoneInfoSilentHill() // FUNCTION: SHH 0x10cd2360
{
}

TCharacterBoneInfoSilentHill::~TCharacterBoneInfoSilentHill() // FUNCTION: SHH 0x10cd2430
{
}

void TCharacterBoneInfoSilentHill::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10cd2500
{
	TCharacterBoneInfo::XML_Serialize(f);

	f.XML_ChildValue("LeftShoulderJoint", m_leftShoulderJoint);
	f.XML_ChildValue("LeftElbowJoint", m_leftElbowJoint);
	f.XML_ChildValue("LeftHand", m_leftHandBone);
	f.XML_ChildValue("LeftArmIK", m_leftArmIKBone);

	f.XML_ChildValue("RightShoulderJoint", m_rightShoulderJoint);
	f.XML_ChildValue("RightElbowJoint", m_rightElbowJoint);
	f.XML_ChildValue("RightHand", m_rightHandBone);
	f.XML_ChildValue("RightArmIK", m_rightArmIKBone);
}



INSTANCE_IMPLEMENT(ICharacterSilentHill, ICharacter) // FUNCTION: SHH 0x10cd25d0 // FUNCTION: SHH 0x10cd25e0 // FUNCTION: SHH 0x10cd25f0 // FUNCTION: SHH 0x10cd2600 // FUNCTION: SHH 0x10cd2610















ICharacterSilentHill::ICharacterSilentHill() // FUNCTION: SHH 0x10cd2650
	: m_weaponTargetHeadFollow(0.0f, 0.0f, 0.0f),
	  m_weaponTargetBodyFollow(0.0f, 0.0f, 0.0f),
	  m_indirectTargetPos(0.0f, 0.0f, 0.0f),
	  m_hitAngleFront(0.707f),
	  m_hitAngleBack(0.707f),
	  m_bScriptStartWeaponArmed(false),
	  m_pHeldItemIK(0),
	  m_pFootIK(0),
	  m_pSwarmAttachmentManager(0)
{
	ai = &m_AI;
	m_AI.m_pCharacter = this;
	m_health.max = 0.0f;
	m_health.current = 0.0f;
	m_accuracy = 1.0f;
	m_rangedTranslationVec.Set(0.0f, 0.0f, 0.0f);
	m_bTwoHandWeaponIKEnabled = false;
	m_bDialogue_ConversationEnabled = true;
}




// STUB: SHH 0x10cd28a0 // ICharacterSilentHill::~ICharacterSilentHill() - pending reconstruction










// STUB: SHH 0x10cd29b0 // bool ICharacterSilentHill::Init() - pending reconstruction



















void ICharacterSilentHill::InitPhysics() // FUNCTION: SHH 0x10cd2e20
{
	ICharacter::InitPhysics();
}












TVector ICharacterSilentHill::GetAimAtPosition() // FUNCTION: SHH 0x10cd2e40
{
	if (m_indirectTargetPos.IsNonZero())
	{
		return m_indirectTargetPos;
	}

	return ICharacter::GetAimAtPosition();
}



// STUB: SHH 0x10cd2f00 // bool ICharacterSilentHill::CalcIndirectTargetPos(IObject* relative, short bone1, short bone2) - pending reconstruction






















void ICharacterSilentHill::InformEnteringSequence(const scripting::TSequence* pSequence, int tweenTicks, int skipTicks, int slot) // FUNCTION: SHH 0x10cd3060
{
	ICharacter::InformEnteringSequence(pSequence, tweenTicks, skipTicks, slot);
	m_lastTweenTicks = (short)tweenTicks;
	m_lastSkipTicks = (short)skipTicks;
}



// STUB: SHH 0x10cd30b0 // void ICharacterSilentHill::Render_Debug(const TDebugDrawOptions& options) - pending reconstruction










































































bool ICharacterSilentHill::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10cd3370
{
	if (!ICharacter::GetDebugWatchInfo(dList, mode, worldOrigin))
		return false;
	return true;
}





// STUB: SHH 0x10cd33a0 // void ICharacterSilentHill::ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t) - pending reconstruction



















bool ICharacterSilentHill::CanPlayAmbientDialogue() // STUB: SHH 0x10cd3480
{
	if (!ICharacter::CanPlayAmbientDialogue())
		return false;
	if (((IDialogueTreeManager*)IDialogueTreeManager::GetSingleton())->GetActiveTree())
	{
		IDialogueTree* pActiveTree = ((IDialogueTreeManager*)IDialogueTreeManager::GetSingleton())->GetActiveTree();
		if (m_pDialogue_LinkedTree.GetPtr() == pActiveTree)
			return false;
	}
	return true;
}





// STUB: SHH 0x10cd34f0 // void ICharacterSilentHill::Tick(const TGTickParams& params) - pending reconstruction













































































// STUB: SHH 0x10cd36a0 // void ICharacterSilentHill::CalcWeaponTargetHomeIn(TVector& output, float minSpeed, float maxSpeed, float maxSpeedAtDist) - pending reconstruction






























void ICharacterSilentHill::UpdateAccuracy() // FUNCTION: SHH 0x10cd3840
{
	if (TGO::GetPlayer() == this)
	{

		IWeapon* pWeapon = rtti_cast<IWeapon>(Inventory()->HeldItem());
		if (pWeapon)
			SetAccuracy(pWeapon->Weapon_GetAccuracy(0, 0, 0.0f));
	}

}



void ICharacterSilentHill::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10cd38c0
{
	ICharacter::SlayEd_QueryDrawInfo(dList);

	for (int i = 0, nItems = dList.Length(); i < nItems; i++)
	{
		TInstRenderDataMesh* pMesh = rtti_cast<TInstRenderDataMesh>(dList[i]);
		if (pMesh)
		{
			static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->SlayEd_SetVariation(this, pMesh, m_idsVariationName);
			i = nItems;
		}
	}
}




void ICharacterSilentHill::Respawn(TEventParams_Die& params) // FUNCTION: SHH 0x10cd3960
{
	ICharacter::Respawn(params);
}




bool ICharacterSilentHill::DestroyDeadInstances() // FUNCTION: SHH 0x10cd3980
{
	return TGO::MPServerOrClient();
}






void ICharacterSilentHill::Prop_Serialize() // FUNCTION: SHH 0x10cd3990
{
	ICharacter::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Script Start Weapon Armed", m_bScriptStartWeaponArmed, 0)->SetHelpText("If TRUE, the character will spawn with his primary weapon armed.");
	GetClassScriptDef()->Prop_AddInstPtr("Linked Dialogue Tree", m_pDialogue_LinkedTree, 0);
	m_AI.Prop_Serialize(GetClassScriptDef());
}






TCharacterInventory* ICharacterSilentHill::SpawnInventory() // FUNCTION: SHH 0x10cd3a10
{
	return new TCharacterInventorySilentHill(this);
}



// STUB: SHH 0x10cd3a90 // IPickup* ICharacterSilentHill::LoadInventoryItem(int EntityId, unsigned int state, bool bDrop, bool isWeapon) - pending reconstruction















































bool ICharacterSilentHill::LinkWeaponUpgrade(int sourceID, int upgradeID) // FUNCTION: SHH 0x10cd3cc0
{
	return Inventory()->AddUpgrade(sourceID, upgradeID);
}




bool ICharacterSilentHill::Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence) // FUNCTION: SHH 0x10cd3cf0
{

	bool bResult = ICharacter::Reaction_Call(params, data, ppSequence);

	if (ISilentHillTextMessageBound::GetCurrentBound())
		ISilentHillTextMessageBound::GetCurrentBound()->UnTrigger();















	return bResult;
}


// STUB: SHH 0x10cd3d40 // unsigned int ICharacterSilentHill::Reaction_QueryHitLocation(ICharacter* attacker, const TVector& defenderLocalHitPos, const TVector& defenderLocalHitVelocity, const TRegisterCapsule* pCapsule) - pending reconstruction




























































// STUB: SHH 0x10cd3fb0 // int ICharacterSilentHill::DetermineHitOrientation(const TVector& n) - pending reconstruction














void ICharacterSilentHill::Health_Change(float delta, bool overrideGodMode, IObject* pAttacker) // FUNCTION: SHH 0x10cd4080
{
	if (pAttacker == this)
		return;
	ICharacter::Health_Change(delta, overrideGodMode, pAttacker);
}


// STUB: SHH 0x10cd40b0 // void ICharacterSilentHill::Health_InitialSetup(float health, float Max) - pending reconstruction



























void ICharacterSilentHill::Event_CineStart(IStreamedCinematicManager* cine) // FUNCTION: SHH 0x10cd4250
{
	ICharacter::Event_CineStart(cine);
	if (Inventory() && Inventory()->HeldItem())
		Inventory()->ToggleHeld(true);
	EnableFootIK(false);
}




void ICharacterSilentHill::Event_CineEnd() // STUB: SHH 0x10cd42e0 // Lock-free SAME; awaiting a match run.
{
	ICharacter::Event_CineEnd();

	if (Inventory() && Inventory()->GetLastHeld() && !Inventory()->HeldItem())
		Inventory()->ToggleHeld(true);

	EnableFootIK(true);
}


void ICharacterSilentHill::Event_IMSBegin(IInteractiveMesh* pInteractiveMesh) // FUNCTION: SHH 0x10cd4390
{
	ICharacter::Event_IMSBegin(pInteractiveMesh);
}





void ICharacterSilentHill::Event_IMSEnd() // FUNCTION: SHH 0x10cd43b0
{
	ICharacter::Event_IMSEnd();
}




void ICharacterSilentHill::Event_KilledEnemy(ICharacter* pEnemy) // FUNCTION: SHH 0x10cd43d0
{
	ICharacter::Event_KilledEnemy(this);
	ExecuteScript(TIDStringLiteral("KilledEnemy"), 0.0f, 0);
}


void ICharacterSilentHill::Event_InitiateDeath(TEventParams_InitiateDeath& params) // FUNCTION: SHH 0x10cd4450
{
	ICharacter::Event_InitiateDeath(params);
	ICharacterSilentHill* pKiller = rtti_cast<ICharacterSilentHill>(TGO::GetObject(DLG.m_lastHitBy, false));
	if (pKiller && pKiller->m_bIsPlayer)
		ExecuteScript(TIDStringLiteral("EnemyDeathAchievements"), 0.0f, 0);
}









void ICharacterSilentHill::Script_Setup() // FUNCTION: SHH 0x10cd4510
{
}














TSwarmAttachmentManager* ICharacterSilentHill::GetSwarmAttachmentManager() // FUNCTION: SHH 0x10cd4520
{
	return m_pSwarmAttachmentManager;
}













// STUB: SHH 0x10cd4540 // bool ICharacterSilentHill::Movement_DropForCeilingCharacters(TVector& Movement) - pending reconstruction






































































































































































































void ICharacterSilentHill::EnableFootIK(bool bEnable) // FUNCTION: SHH 0x10cd4c30
{
	if (m_pFootIK)
		m_pFootIK->m_footIKData.m_footPlacementOn = bEnable;
}


void ICharacterSilentHill::Teleport(const TMatrix4& matrix, bool affectRotation, bool affectCamera, bool bClearSequence, bool onGround, bool removeController, bool bNotifyAI) // FUNCTION: SHH 0x10cd4c60
{
	ICharacter::Teleport(matrix, affectRotation, affectCamera, bClearSequence, onGround, removeController, bNotifyAI);
	if (m_pFootIK)
		m_pFootIK->Teleport();
}




















THeldItemIK::THeldItemIK(void* skelInst, ICharacterSilentHill* pCharacter) // FUNCTION: SHH 0x10cd4cc0
	: HavokAnimationAPI::THavokIKTwoJoint(skelInst), m_pCharacter(pCharacter), m_LeftArmEnabled(false), m_RightArmEnabled(false), m_idLeftArmIK(-1), m_idRightArmIK(-1)
{
	Init();
}




// STUB: SHH 0x10cd4d50 // void THeldItemIK::Init() - pending reconstruction















































































// STUB: SHH 0x10cd5090 // void THeldItemIK::Update(float Elapsed) - pending reconstruction































































TFootIK::TFootIK(void* skelInst, ICharacterSilentHill* pCharacter) // FUNCTION: SHH 0x10cd5260
	: HavokAnimationAPI::THavokIKFoot(skelInst), m_pCharacter(pCharacter)
{
	Init();
}




// STUB: SHH 0x10cd52d0 // void TFootIK::Init() - pending reconstruction





















































void ICharacterSilentHill::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10cd5a00
{
	if (eEvent == MAPEVENT_Unload)
	{
		if (!Mem_DataIsInGlobalHeap(m_pSwarmAttachmentManager))
		{
			delete m_pSwarmAttachmentManager;
			m_pSwarmAttachmentManager = 0;
		}
	}

	ICharacter::Singleton_OnMapEvent(szMapName, eEvent, flags);
}

// STUB: SHH 0x10cd2bf0 (no PDB evidence: ?InitInLevel@ICharacterSilentHill@@UAEXXZ)

// STUB: SHH 0x10cd2c60 (no PDB evidence: ?UnGhost@ICharacterSilentHill@@UAEXXZ)



// STUB: SHH 0x10cd2bf0 ?InitInLevel@ICharacterSilentHill@@UAEXXZ // pending TManager_SilentHill
// STUB: SHH 0x10cd2c60 ?UnGhost@ICharacterSilentHill@@UAEXXZ // pending reconstruction

// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10cd6870 ??_GTCharacterBoneInfoSilentHill@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd68b0 ??1TAISilentHill@@QAE@XZ
// STUB: SHH 0x10cd6960 ??1TAIEvents@@QAE@XZ
// FUNCTION: SHH 0x10cd69f0 ??1TAIBrainSHV@@UAE@XZ
// FUNCTION: SHH 0x10cd6a10 ??1TAIAttributesSHV@@UAE@XZ
// FUNCTION: SHH 0x10cd6a30 ?GetTypeInfo@ICharacterSilentHill@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10cd6a60 ?GetParentTypeInfo@ICharacterSilentHill@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10cd6a90 ?GetTypeName@ICharacterSilentHill@@UAEPBDXZ
// FUNCTION: SHH 0x10cd6ab0 ?IsEditorType@ICharacterSilentHill@@UBE_NXZ
// FUNCTION: SHH 0x10cd6ac0 ??_GICharacterSilentHill@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd6b00 ??1TLookAtTargetTracker@@UAE@XZ
// FUNCTION: SHH 0x10cd6b70 ??1TTargetConditionBase@@UAE@XZ
// FUNCTION: SHH 0x10cd6b90 ??1TObjectTrackingInfo@@QAE@XZ
// FUNCTION: SHH 0x10cd6ba0 ??_ETHeldItemIK@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd6be0 ??_ETFootIK@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd6c20 ??1?$TArray@UTObjectTrackingInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10cd6d50 ?OnHeapSwitch@?$TArray@UTObjectTrackingInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10cd6d90 ?OnHeapReset@?$TArray@UTObjectTrackingInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10cd6e90 ??1?$IInstancePtr@UIDialogueTree@@@@QAE@XZ
template IInstancePtr<IDialogueTree>::~IInstancePtr();
// FUNCTION: SHH 0x10cd6ea0 ??$Prop_AddInstPtr@UIDialogueTree@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIDialogueTree@@@@G@Z
// FUNCTION: SHH 0x10cd6f60 ??$rtti_cast@UICharacterSilentHill@@@@YAPAUICharacterSilentHill@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10cd6fd0 ??_E?$TArray@UTObjectTrackingInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd7010 ?CreateInstance@?$TScriptDefTemplate@UICharacterSilentHill@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10cd7190 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterSilentHill@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10cd71c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterSilentHill@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10cd7360 ??_G?$TScriptDefTemplate@UICharacterSilentHill@@@@UAEPAXI@Z
