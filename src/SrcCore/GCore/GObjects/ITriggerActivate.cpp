#include "ITriggerActivate.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "IPickup.h"
#include "../IUIManager.h"
#undef GetObject
#include "GO.h"
#include "../../GMesh/GMAnimMesh.h"
#include "CharacterInventory.h"
#include "StdArchive.h"
#include "../SequenceUsageTracker.h"
#include "GameCharState.h"
#include "CharScriptImplement.h"
#include "ScriptCharacter.h"
#include "../../GScriptCore/Scripting.h"
#include "CommandManager.h"
#include "TInstRenderData.h"
#include "TargetFinder.h"
#include "DialogueEngine.h"
#include "AI.h"
#include "AIBrain.h"
#include "StdMathTrig.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"

static const char* s_pCommandNames[] =
{
	"COMMAND_INVALID",
	"COMMAND_FORWARD",
	"COMMAND_BACKWARD",
	"COMMAND_LEFT",
	"COMMAND_RIGHT",
	"COMMAND_PUNCH",
	"COMMAND_KICK",
	"COMMAND_JUMP",
	"COMMAND_STALK",
	"COMMAND_BLOCK",
	"COMMAND_USE",
	"COMMAND_RELOAD",
	"COMMAND_INVENTORY",
	0
};

INSTANCE_IMPLEMENT(ITriggerActivate, ITriggerBound) // FUNCTION: SHH 0x104ee110 // FUNCTION: SHH 0x104ee120 // FUNCTION: SHH 0x104ee130 // FUNCTION: SHH 0x104ee140 // FUNCTION: SHH 0x104ee150
// By default needs no command from the player, moves the character into place and locks input meanwhile.
ITriggerActivate::ITriggerActivate() // FUNCTION: SHH 0x104ee190
	: m_bTriggeredFromScript(false)
	, m_LockInput(true)
{
	managerFlags |= 0x4080;
	m_tiRequiredHeldItem = TTypeInfoPrim();
	m_tiSwapHeldItemFor = TTypeInfoPrim();
	m_meshSpec.m_file.SetPath("Items");
	m_bAutomatic = false;
	m_bUseDirection = true;
	m_pSlideCharacter = (ICharacter*)0;
	m_bEquipItem = true;
	m_bPutHeldItemAway = false;
	m_delayTime = 0.0f;
	m_waitTime = 0.0f;
	m_bActivated = false;
	m_renderClassify = 1;
	m_bGhostAfterTrigger = false;
	m_turnSpeed = 12.0f;
	m_moveSpeed = 10.0f / 3.0f;
	m_requiredRange = 0.0f;
	m_preventTime = 0.0f;
	m_pLastUsedItem = (IPickup*)0;
	m_pLastUseCharacter = (ICharacter*)0;
	m_bUseUpItem = false;
	m_bAlwaysActivate = false;
	m_restoreItemID = 0;
	m_bRestoreOriginalItem = false;
	m_bCheckRequiredItemIsReady = false;
	m_activateCommand = 0;
	m_pMesh = 0;
	m_meshToTriggerMat.Identity();
	m_bImediateSequenceTrans = false;
	m_offset.Set(0.0f, 0.0f, 0.0f);
	Sleep_Allow(false);
}

// Nothing to release; Event_Delete() has already deleted the mesh.
ITriggerActivate::~ITriggerActivate() // FUNCTION: SHH 0x104ee5a0
{
}

// Returns true if the base class has debug text or mode is 0. Adds no text of its own.
bool ITriggerActivate::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x104ee730
{
	if (!IObject::GetDebugWatchInfo(dList, mode, worldOrigin) && mode)
		return false;
	return true;
}



























// Deletes the trigger's own mesh before the object goes away.
void ITriggerActivate::Event_Delete() // FUNCTION: SHH 0x104ee770
{
	if (m_pMesh)
	{
		delete m_pMesh;
		m_pMesh = 0;
	}
	IObject::Event_Delete();
}
// Sets where the mesh sits relative to the trigger. The mesh follows at its next update.
void ITriggerActivate::SetMeshToTriggerMat(const TMatrix4& input) // FUNCTION: SHH 0x104ee7e0
{
	m_meshToTriggerMat = input;
}
// Returns the mesh and its description. The mesh is null if none is loaded. Always returns true.
bool ITriggerActivate::Mesh_Get(TGMMeshSpec*& spec, TGMMesh*& mesh) // FUNCTION: SHH 0x104ee810
{
	spec = &m_meshSpec;
	mesh = m_pMesh;
	return true;
}
// Creates the trigger volume, looks up the activate command and loads the mesh, if one is set.
bool ITriggerActivate::Init() // FUNCTION: SHH 0x104ee840
{
	TMatrix4 world = Mtx_GetWorld();
	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToCommand((unsigned char*)&m_activateCommand, s_pCommandNames[m_activateCommand]))
		m_activateCommand = 0;
	if (Parent::Init())
	{
		Mtx_SetWorld(world, true);
		if (m_meshSpec.m_file.GetFileLen() > 0)
		{
			m_pMesh = new TGMAnimMesh();
			if (m_pMesh->Load(m_meshSpec))
			{
				SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
				TMatrix4 baseMatrix = m_meshToTriggerMat * Mtx_GetWorld();
				m_pMesh->Update_Base(baseMatrix, 0.0f, 1.0f, TVector::ZERO);
			}
			else
			{
				delete m_pMesh;
				m_pMesh = 0;
			}
		}
		return true;
	}
	else
		return false;
}




// Keeps the mesh at the trigger and advances its animation by the elapsed time.
void ITriggerActivate::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x104eeae0
{
	if (!m_pMesh)
		return;

	TMatrix4 baseMatrix = m_meshToTriggerMat * Mtx_GetWorld();
	m_pMesh->Update_Base(baseMatrix, params.elapsed, 1.0f, TVector::ZERO);
}



// Moves the trigger and, if it has one, its mesh, which keeps its place relative to the trigger.
void ITriggerActivate::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x104eeb90
{
	IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
	if (m_pMesh)
	{
		TMatrix4 baseMatrix = m_meshToTriggerMat * input;
		m_pMesh->Update_Base(baseMatrix, 0.0f, Render_GetScale(), TVector::ZERO);
	}
}


// Refreshes the names of the activate and deactivate sequences before the properties are read or written.
void ITriggerActivate::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x104eec50
{
	controller.Serialize();
	controllerDeactivate.Serialize();
	IObject::SerializeProperties(aArchive);
}

// Also shows magenta lines to the specific items, white lines to the touch targets, and the direction.
void ITriggerActivate::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104eec90
{
	Parent::SlayEd_QueryDrawInfo(dList);
	for (int i = 0; i < m_dSpecificObjects.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dSpecificObjects[i], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	for (int i = 0; i < m_dTriggerWhenTouched.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dTriggerWhenTouched[i], TRGB(1.0f, 1.0f, 1.0f), true, 1.0f, false));
	if (m_bUseDirection)
		dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
}


// Refuses to fire while there is no player, or while the player is dead, in a fully committed sequence or in
// the "stalk" script state (the one with score 8), whatever object set off the trigger.
bool ITriggerActivate::ShouldObjectRespondToTrigger() // FUNCTION: SHH 0x104ef1e0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (!pPlayer)
		return false;

	if (pPlayer->m_health.isDead)
		return false;

	if (pPlayer->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted))
		return false;

	if (pPlayer->m_script->GetCurrentState()->GetScore() == 8) // The original assumes the script state is set.
		return false;

	return ITrigger::ShouldObjectRespondToTrigger();
}
// Fires, unless blocked. If a swap item and a required held item are set, first exchanges the held item.
void ITriggerActivate::Trigger() // FUNCTION: SHH 0x104ef2b0
{
	if (!ShouldObjectRespondToTrigger())
	{
		return;
	}

	if (!CanTrigger(false))
	{
		return;
	}

	if (m_waitTriggerDelay > 0.0)
	{
		return;
	}

	if (m_tiSwapHeldItemFor != TTypeInfoPrim() && m_tiRequiredHeldItem != TTypeInfoPrim())
	{
		IPickup* pPickupNew = (IPickup*)TGO::Object_Spawn(m_tiSwapHeldItemFor, 0, m4Identity);

		ASSERT(pPickupNew);

		IPickup* pPickupOld = m_pLastUseCharacter->Inventory()->HeldItem();
		ASSERT(pPickupOld);
		m_pLastUseCharacter->Inventory()->Drop(pPickupOld);
		TGO::Object_Delete(pPickupOld);
		m_pLastUseCharacter->Inventory()->Equip(pPickupNew, false, false);
	}
	ITrigger::Trigger();
}
// Exposes the mesh, required items, animations, timing, dialogue, command and message of the trigger.
void ITriggerActivate::Prop_Serialize() // FUNCTION: SHH 0x104ef4a0
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddMesh("MeshName", m_meshSpec.m_file.GetPath(), m_meshSpec, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddClassList("Required Item", m_requiredItemList, 0x100, 0, IPickup::GetRTTI())->SetHelpText("Which inventory items can activate the trigger.");
	GetClassScriptDef()->Prop_AddClass("Required Held Item", m_tiRequiredHeldItem, 0, IPickup::GetRTTI())->SetHelpText("Character must be holding this item to activate this trigger");
	GetClassScriptDef()->Prop_AddBool("Verify Required Item Is Ready to be Used", m_bCheckRequiredItemIsReady, 0)->SetHelpText("Use in conjunction with 'Required Held Item' option. Will check to make sure the object is actually ready to be used before triggering.");
	GetClassScriptDef()->Prop_AddClass("Swap Held Item For ...", m_tiSwapHeldItemFor, 0, IPickup::GetRTTI())->SetHelpText("Character will swap their required held item for this item.");
	GetClassScriptDef()->Prop_AddInstPtrList("Specific Items", m_dSpecificObjects, 0x100, 0)->SetHelpText("Which specific inventory items can activate the trigger.");
	GetClassScriptDef()->Prop_AddInstPtrList("Trigger When Touched", m_dTriggerWhenTouched, 0x100, 0)->SetHelpText("These objects will receive a trigger when the player enters the bounds, and an untrigger when the player exits");
	GetClassScriptDef()->Prop_AddBool("Trigger from script?", m_bTriggeredFromScript, 0)->SetHelpText("If true, delay/wait time are ignored and actions are triggered directly from the script.");
	GetClassScriptDef()->Prop_AddFlt("Delay Time", m_delayTime, 0, 0.0f, 1e38f)->SetHelpText("Delay trigger by this time.");
	GetClassScriptDef()->Prop_AddBool("Automatic", m_bAutomatic, 0)->SetHelpText("If true, the player doesn't need to hit use.");
	GetClassScriptDef()->Prop_AddBool("Use Direction", m_bUseDirection, 0)->SetHelpText("If true, the character will move to be orientated with the ITriggerActivate.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Destroy Item", m_bUseUpItem, 0)->SetHelpText("If true, the item will be destroyed when used.");
	GetClassScriptDef()->Prop_AddBool("Equip Item", m_bEquipItem, 0)->SetHelpText("If true, the character will equip the item if not equipped.");
	GetClassScriptDef()->Prop_AddBool("Put Held Item Away", m_bPutHeldItemAway, 0)->SetHelpText("If true, the character will put away any held item.");
	GetClassScriptDef()->Prop_AddBool("Activated", m_bActivated, 0)->SetHelpText("Whether or not the trigger is created in its activated state.");
	GetClassScriptDef()->Prop_AddBool("Always Activate", m_bAlwaysActivate, 0)->SetHelpText("If true, the trigger always used the activate animation and ignores the deactivate settings.");
	GetClassScriptDef()->Prop_AddFlt("Required Range", m_requiredRange, 0, -1e38f, 1e38f)->SetHelpText("Character needs to slide at least this close to the target point.");
	controller.Prop_SerializeSequenceController(GetClassScriptDef(), "Activate Animation", "controller");
	controllerDeactivate.Prop_SerializeSequenceController(GetClassScriptDef(), "Deactivate Animation", "controllerDeactivate");
	GetClassScriptDef()->Prop_AddStr("Type Tag Success", m_strTypeSuccess, 0)->SetHelpText("The dialog tag to speak for success.");
	GetClassScriptDef()->Prop_AddStr("Line Tag Success", m_strLineTagSuccess, 0)->SetHelpText("The line tag to speak for success.");
	GetClassScriptDef()->Prop_AddStr("Type Tag Failure", m_strTypeFailure, 0)->SetHelpText("The dialog tag to speak for failure.");
	GetClassScriptDef()->Prop_AddStr("Line Tag Failure", m_strLineTagFailure, 0)->SetHelpText("The line tag to speak for failure.");
	GetClassScriptDef()->Prop_AddClr("Ambient light", reinterpret_cast<TRGB&>(m_ambient.r), 0)->SetHelpText("This is the ambient color applied to the materials of this entity (only applies to meshes)");
	GetClassScriptDef()->Prop_AddBool("Lock input after activation", m_LockInput, 0)->SetHelpText("Locking input will prevent the player from re-activation or de-activation.");
	GetClassScriptDef()->Prop_AddDrp("Activate Command", (unsigned int&)m_activateCommand, 0, s_pCommandNames, 13)->SetHelpText("The command that can activates and deactivates the trigger");
	GetClassScriptDef()->Prop_AddIDStr("Text Message", m_textMessageToDisplay, 0)->SetHelpText("The Text Message to display to the player, from the strings file.");
}


// Ghosts the trigger. While its delay is running, it is ghosted only after it has fired.
void ITriggerActivate::Ghost() // FUNCTION: SHH 0x104efbc0
{
	if (m_waitTime > 0.0)
		m_bGhostAfterTrigger = true;
	else
		IObject::Ghost();
}
// Checks the held item, else the specific items, else the item classes. Remembers the item that fits.
bool ITriggerActivate::SatisfyInventoryRequirements(ICharacter* pCharacter) // FUNCTION: SHH 0x104efc00
{
	m_pLastUsedItem = (IPickup*)0;
	if (m_requiredItemList.Length() == 0 && m_dSpecificObjects.Length() == 0 && m_tiRequiredHeldItem == TTypeInfoPrim())
		return true;
	if (!pCharacter)
		return false;
	const TArray<IPickup*>& items = pCharacter->Inventory()->Items();
	if (m_tiRequiredHeldItem != TTypeInfoPrim())
	{
		IPickup* pHeldItem = pCharacter->Inventory()->HeldItem();
		if (pHeldItem && pHeldItem->GetTypeInfo() == m_tiRequiredHeldItem)
		{
			if (m_bCheckRequiredItemIsReady && !pHeldItem->IsObjectTriggerActivateReady())
				return false;
			m_pLastUsedItem = pHeldItem;
			return true;
		}
		return false;
	}
	if (m_dSpecificObjects.Length() != 0)
	{
		for (int i = 0; i < m_dSpecificObjects.Length(); ++i)
		{
			for (int j = 0; j < items.Length(); ++j)
			{
				if (items[j] == m_dSpecificObjects[i])
				{
					m_pLastUsedItem = items[j];
					return true;
				}
			}
		}
		return false;
	}
	for (int i = 0; i < m_requiredItemList.Length(); ++i)
	{
		for (int j = 0; j < items.Length(); ++j)
		{
			if (items[j]->IsTypeOf(m_requiredItemList[i]))
			{
				m_pLastUsedItem = items[j];
				return true;
			}
		}
	}
	return false;
}











// Returns the item to equip from those the character carries: the first match in the list of specific items or,
// if none are listed, in the list of required classes (exact class only). Returns null if there is no match.
// The required held item is not considered.
IPickup* ITriggerActivate::ItemToEquip(ICharacter* pCharacter) // FUNCTION: SHH 0x104f0070
{
	const TArray<IPickup*>& items = pCharacter->Inventory()->Items();
	if (m_dSpecificObjects.Length() != 0)
	{
		for (int i = 0; i < m_dSpecificObjects.Length(); ++i)
		{
			for (int j = 0; j < items.Length(); ++j)
			{
				if (items[j] == m_dSpecificObjects[i])
					return items[j];
			}
		}
		return 0;
	}
	for (int i = 0; i < m_requiredItemList.Length(); ++i)
	{
		for (int j = 0; j < items.Length(); ++j)
		{
			if (items[j]->GetTypeInfo() == m_requiredItemList[i])
				return items[j];
		}
	}
	return 0;
}



// Equips the item that the trigger asks for. Returns false if there is none, it can't be equipped or it is
// already held.
bool ITriggerActivate::EquipItem(ICharacter* pCharacter) // FUNCTION: SHH 0x104f0210
{
	IPickup* pItemToEquip = ItemToEquip(pCharacter);
	if (pItemToEquip && pItemToEquip->CanEquip() && !pCharacter->Inventory()->IsHeld(pItemToEquip))
	{
		pCharacter->Inventory()->Equip(pItemToEquip, false, false);
		return true;
	}
	return false;
}



// Remembers the item that should be taken out again after the activation. Completed() only does so if
// m_bRestoreOriginalItem is set, and nothing sets it.
void ITriggerActivate::RestoreItem(IPickup* pPickup) // FUNCTION: SHH 0x104f02b0
{
	m_restoreItemID = pPickup->GetID();
}


// Returns true if pRequiredMatch is touching the trigger and may set it off.
bool ITriggerActivate::ValidTouch(IObject* pRequiredMatch) // FUNCTION: SHH 0x104f02e0
{
	for (int i = 0; i < m_dTouching.Length(); ++i)
	{
		if (pRequiredMatch->GetID() == m_dTouching[i].objectId)
		{
			IObject* pObject = TGO::GetObject(m_dTouching[i].objectId, false);
			return CanObjectCauseTrigger(pObject);
		}
	}
	return false;
}
// Takes one step and turn towards the trigger. Calls Execute() when in place or unable to get closer.
void ITriggerActivate::SlideCharacter(float deltaTime) // FUNCTION: SHH 0x104f0390
{
	m_pSlideCharacter->pScriptData->nav.fScriptSpeed = 0.0f;
	m_pSlideCharacter->pScriptData->nav.iScriptDir = 0;
	TVector targetPos = Mtx_GetWorld() * m_offset;
	TVector delta = targetPos - m_pSlideCharacter->Mtx_GetPosition();
	delta.y = 0.0f;
	float dist = delta.Length();
	bool moveDone = false;
	if (dist + 0.1f >= m_lastDistance)
		moveDone = true;
	m_lastDistance = dist;
	if (dist > m_requiredRange + m_moveSpeed)
	{
		dist = m_moveSpeed;
	}
	else
	{
		if (dist > m_requiredRange)
			dist = dist - m_requiredRange;
		else
			dist = 0.0f;
		moveDone = true;
	}
	delta.Normalize();
	delta *= dist;

	const TMatrix4& charMat = m_pSlideCharacter->Mtx_GetWorld();
	float curYaw = MATan(charMat.rz.x, charMat.rz.z) * 57.29578f;
	const TMatrix4& trigMat = Mtx_GetWorld();
	float targetYaw = MATan(trigMat.rz.x, trigMat.rz.z) * 57.29578f;
	if (m_requiredRange > 0.0f)
	{
		TVector toTrig = Mtx_GetPosition() - m_pSlideCharacter->Mtx_GetPosition();
		targetYaw = MATan(toTrig.x, toTrig.z) * 57.29578f;
	}
	float yawDelta = targetYaw - curYaw;
	while (yawDelta < -180.0f)
		yawDelta += 360.0f;
	while (yawDelta >= 180.0f)
		yawDelta -= 360.0f;
	bool turnDone = false;
	if (yawDelta > m_turnSpeed)
		yawDelta = m_turnSpeed;
	else if (yawDelta < -m_turnSpeed)
		yawDelta = -m_turnSpeed;
	else
		turnDone = true;

	float newYawRad = (curYaw + yawDelta) * (3.14159265358979323846f / 180.0f);
	float sinVal = MSin(newYawRad);
	float cosVal = MCos(newYawRad);
	m_pSlideCharacter->m_intendedFacingDir = TVector(cosVal, 0.0f, sinVal);
	TRotation rot(TVector(0.0f, 1.0f, 0.0f), yawDelta);
	TGO::MoveRelative(m_pSlideCharacter, deltaTime, delta, &rot, true);
	if (moveDone && turnDone)
		Execute(m_pSlideCharacter);
}














// Returns true if the trigger can fire, the character carries what is required, and it is not in a fully
// committed sequence.
bool ITriggerActivate::CanApplyTo(ICharacter* pCharacter) // FUNCTION: SHH 0x104f0b60
{
	if (CanTrigger(false) && !pCharacter->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted)
		&& SatisfyInventoryRequirements(pCharacter))
		return true;
	return false;
}


// Returns true if the character's held item has to go before the activation: the trigger's sequence is an
// interaction (or missing) and the item is not the one that the trigger needs.
bool ITriggerActivate::FadeHeldItem(ICharacter* pCharacter) // FUNCTION: SHH 0x104f0be0
{
	scripting::TSequence* pSequence = GetSequence(pCharacter);
	if (pSequence && !pCharacter->m_script->m_scriptData->pState->IsCategory(pSequence, _sqcat_interaction))
		return false;
	if (!ItemReady(pCharacter))
		return true;
	return false;
}



// Returns true if the character already holds the item that the trigger wants equipped.
bool ITriggerActivate::ItemReady(ICharacter* pCharacter) // FUNCTION: SHH 0x104f0c50
{
	IPickup* pItemToEquip = ItemToEquip(pCharacter);
	if (pItemToEquip && pCharacter->Inventory()->HeldItem() == pItemToEquip)
		return true;
	return false;
}

// Returns the item that the character has to take out first. Returns null if there is none, equipping is turned
// off, or the item is already held or can't be equipped.
IPickup* ITriggerActivate::RequireTakeOut(ICharacter* pCharacter) // FUNCTION: SHH 0x104f0cb0
{
	if (!m_bEquipItem)
		return 0;

	IPickup* pItemToEquip = ItemToEquip(pCharacter);
	if (ItemReady(pCharacter))
		return 0;

	if (pItemToEquip && !pItemToEquip->CanEquip())
		return 0;

	return pItemToEquip;
}

// Begins the activation: locks input, equips the item and moves the character, or executes at once.
void ITriggerActivate::Start(ICharacter* pCharacter) // FUNCTION: SHH 0x104f0d30
{
	pCharacter->Event_TriggerActivate(this);
	if (!m_bImediateSequenceTrans)
		pCharacter->ExecuteScript(TIDStringLiteral("CallReturnFromCommittedState"), 0.0f, 0);
	if (m_LockInput && pCharacter == TGO::GetPlayer())
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(pCharacter->inputId, true, false);
	pCharacter->pScriptData->m_pTargetFinder->SetTarget(0);
	if ((!m_bEquipItem || !EquipItem(pCharacter)) && m_bPutHeldItemAway && pCharacter->Inventory()->HeldItem())
		pCharacter->Inventory()->ToggleHeld(false);
	if (m_bUseDirection)
	{
		m_lastDistance = 1e38f;
		m_pSlideCharacter = pCharacter;
		m_pSlideCharacter->ExecuteScript(TIDStringLiteral("Shuffle"), 0.0f, 0);
	}
	else
	{
		Execute(pCharacter);
	}
	if (m_bImediateSequenceTrans && GetSequence(pCharacter))
		pCharacter->TriggerToSequence(GetSequence(pCharacter), 0.0f, 0, false, 1.0f);
	if (!m_textMessageToDisplay.IsEmpty())
		_UI::IUIManager::Instance()->UntriggerText(m_textMessageToDisplay);
}





























// Starts the activation if the character may use the trigger and the command is pressed or not needed. An AI
// character must also have last seen its target inside the bound. Triggers the "Trigger When Touched" objects
// and shows the text message as well.
void ITriggerActivate::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x104f1010
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	unsigned char inputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
	if (m_waitTriggerDelay <= 0.0
		&& (m_bAutomatic || m_activateCommand >= 0x5d || inputStream >= 4 || TGO::GetButton((unsigned char)m_activateCommand, inputStream, true) == true)
		&& EnablerEnabled() && m_waitTime <= 0.0 && m_preventTime <= 0.0 && !m_pSlideCharacter)
	{
		ICharacter* pChar = rtti_cast<ICharacter>(params.m_pObject);
		if (pChar && CanApplyTo(pChar))
		{
			if (!pChar->AI() || GetPointInBoundWeight(pChar->GetAI()->GetBrain()->Get_TargetLastVisiblePosition()) > 0.0f)
			{
				if (CanObjectCauseTrigger(pChar))
					Start(pChar);
			}
		}
	}
	for (int i = 0; i < m_dTriggerWhenTouched.Length(); ++i)
		GlobalSendTrigger(m_dTriggerWhenTouched[i], false, 0, false, 0, false);
	if (CanTrigger(false) && !m_textMessageToDisplay.IsEmpty())
		_UI::IUIManager::Instance()->TriggerText(m_textMessageToDisplay);
}








// Stops ticking, untriggers the "Trigger When Touched" objects and hides the text message, besides the usual
// exit actions.
void ITriggerActivate::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x104f12b0
{
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	for (int i = 0; i < m_dTriggerWhenTouched.Length(); ++i)
	{
		GlobalSendTrigger(m_dTriggerWhenTouched[i], true, 0, false, 0, false);
	}
	if (!m_textMessageToDisplay.IsEmpty())
	{
		_UI::IUIManager::Instance()->UntriggerText(m_textMessageToDisplay);
	}
	ITriggerBound::Event_UnTouch(params);
}

// Fires when the delay after the activation is over, and keeps moving a character that is on its way into
// place.
void ITriggerActivate::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104f13b0
{
	m_waitTriggerDelay -= params.elapsed;
	if (!EnablerEnabled())
		return;

	if (!m_bTriggeredFromScript)
	{
		if (m_waitTime > 0.0)
		{
			m_waitTime -= params.elapsed;
			if (m_waitTime <= 0.0)
			{
				Trigger();
				Completed();
				if (m_bGhostAfterTrigger)
				{
					m_bGhostAfterTrigger = false;
					Ghost();
				}
			}
		}
		else if (m_preventTime > 0.0)
		{
			m_preventTime -= params.elapsed;
			return;
		}
	}

	if (m_pSlideCharacter)
		SlideCharacter(params.elapsed);
}






// Offers the trigger as a target to a character that touches it and can use it. Does nothing while the trigger
// is disabled, in use or waiting.
void ITriggerActivate::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const // FUNCTION: SHH 0x104f1520
{
	if (!EnablerEnabled())
		return;
	if (m_waitTime > 0.0 || m_preventTime > 0.0 || m_pSlideCharacter || m_waitTriggerDelay > 0.0)
		return;
	ITriggerActivate* pNonConstThis = const_cast<ITriggerActivate*>(this);
	IObject* pNonConstTriggerer = const_cast<IObject*>(pTriggerer);
	if (!pNonConstTriggerer)
		return;
	if (pNonConstThis->ValidTouch(pNonConstTriggerer) && pTriggerer && pTriggerer->IsTypeOf(ICharacter::GetRTTI()) && pNonConstThis->CanTrigger(false))
	{
		ICharacter* pChar = rtti_cast<ICharacter>(pNonConstTriggerer);
		if (pNonConstThis->CanApplyTo(pChar))
		{
			IObject::GetAsTarget(aProspect, pTriggerer, aTransform);
			aProspect.type = 4;
		}
	}
}









// Returns the deactivate sequence if the trigger is activated, unless it always activates. Otherwise, or if
// that name is empty, returns the activate sequence, and the default name as the last choice.
TString ITriggerActivate::GetSequenceName() // FUNCTION: SHH 0x104f1670
{
	TString sequence;
	if (m_bActivated && !m_bAlwaysActivate)
		sequence = controllerDeactivate.GetSequence();
	if (sequence.IsEmpty())
		sequence = controller.GetSequence();
	if (sequence.IsEmpty())
		sequence = GetDefaultSequenceName();
	return sequence;
}





// Finds the sequence for the next use of the trigger among the character's own; null if it has none of that
// name.
scripting::TSequence* ITriggerActivate::GetSequence(ICharacter* pCharacter) // FUNCTION: SHH 0x104f17f0
{
	TString sequence = GetSequenceName();
	scripting::TSequence* pSequence = pCharacter->FindSequence(*sequence);
	return pSequence;
}


// Reports the activate and deactivate sequences as used by the player.
void ITriggerActivate::GatherSequences(TSequenceUsageTracker* pSequences) // FUNCTION: SHH 0x104f1870
{
	IObject::GatherSequences(pSequences);

	TString seq1 = controllerDeactivate.GetSequence();
	TString seq2 = controller.GetSequence();

	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	if (pPlayer)
	{
		pSequences->Mesh_Begin(pPlayer);
		if (seq1.Length())
			pSequences->Mesh_InsertSequence(*seq1);
		if (seq2.Length())
			pSequences->Mesh_InsertSequence(*seq2);
		pSequences->Mesh_End();
	}
}






// Plays the sequence (unless Start() does so itself), toggles the activated state and fires, either at once or
// after the delay time.
void ITriggerActivate::Execute(ICharacter* pCharacter) // FUNCTION: SHH 0x104f1950
{
	if (!m_bImediateSequenceTrans && GetSequence(pCharacter))
		pCharacter->TriggerToSequence(GetSequence(pCharacter), 0.0f, 0, false, 1.0f);
	m_pLastUseCharacter = pCharacter;
	m_pSlideCharacter = (ICharacter*)0;
	m_preventTime = 1.0f;
	m_bActivated = !m_bActivated;
	if (m_delayTime <= 0.0)
	{
		Trigger();
		Completed();
	}
	else
	{
		m_waitTime = m_delayTime;
	}
}





// Ends the activation: plays the success dialogue, deletes the used item if it is to be used up, and unlocks
// input.
void ITriggerActivate::Completed() // FUNCTION: SHH 0x104f1ab0
{
	TString empty;
	TGO::Interface_DialogueEngine()->PlayDialog(m_pLastUseCharacter, m_strTypeSuccess, m_strLineTagSuccess, empty, empty, empty);
	if (m_bUseUpItem && m_pLastUseCharacter && m_pLastUsedItem)
		TGO::Object_Delete(m_pLastUsedItem);
	if (m_LockInput && m_pLastUseCharacter)
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(m_pLastUseCharacter->inputId, false, false);
	if (m_restoreItemID && m_bRestoreOriginalItem)
	{
		IPickup* pPickup = (IPickup*)TGO::GetObject(m_restoreItemID, false);
		if (pPickup)
			m_pLastUseCharacter->Inventory()->TakeOut(pPickup, false, false);
	}
	m_restoreItemID = 0;
	m_waitTime = 0.0f;
	m_preventTime = 0.0f;
	m_pSlideCharacter = (ICharacter*)0;
}






// Also saves or loads whether the trigger is activated, a pending ghosting and what happens to the items.
bool ITriggerActivate::SerializeSaveGame(TArchive& aArchive) // FUNCTION: SHH 0x104f1cd0
{
	if (!ITrigger::SerializeSaveGame(aArchive))
		return false;
	aArchive << m_bGhostAfterTrigger;
	aArchive << m_lastDistance;
	aArchive << m_bActivated;
	aArchive << m_restoreItemID;
	aArchive << m_bRestoreOriginalItem;
	aArchive << m_bUseUpItem;
	return true;
}
// Returns the name of the sprite that marks this kind of trigger in the editor.
const char* ITriggerActivate::GetIconName() // FUNCTION: SHH 0x104f1d90
{
	return "TriggerActivate";
}


// FUNCTION: SHH 0x104f2f20 ??_EITriggerActivate@@UAEPAXI@Z
// FUNCTION: SHH 0x104f2ff0 ?CreateInstance@?$TScriptDefTemplate@UITriggerActivate@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104f3170 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerActivate@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104f31a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerActivate@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104f3340 ??_G?$TScriptDefTemplate@UITriggerActivate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104f2fe0 ??1?$TControllerInterface@IUTSequenceControllerItem@@@@QAE@XZ
// FUNCTION: SHH 0x104f2cd0 ??0TSequenceController@@QAE@XZ
// FUNCTION: SHH 0x104f2f60 ??1TSequenceController@@QAE@XZ
