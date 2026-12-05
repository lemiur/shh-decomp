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
#include "../../GScriptCore/ScriptCharacter.h"
#include "../../GScriptCore/Scripting.h"
#include "CommandManager.h"
#include "TInstRenderData.h"
#include "TargetFinder.h"
#include "DialogueEngine.h"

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

ITriggerActivate::~ITriggerActivate() // FUNCTION: SHH 0x104ee5a0
{
}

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

bool ITriggerActivate::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x104ee730
{
	if (!IObject::GetDebugWatchInfo(dList, mode, worldOrigin) && mode)
		return false;
	return true;
}

void ITriggerActivate::Prop_Serialize() // STUB: SHH 0x104ef4a0
{
}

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

void ITriggerActivate::Start(ICharacter* pCharacter) // STUB: SHH 0x104f0d30
{
}

bool ITriggerActivate::CanApplyTo(ICharacter* pCharacter) // FUNCTION: SHH 0x104f0b60
{
	if (CanTrigger(false) && !pCharacter->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted)
		&& SatisfyInventoryRequirements(pCharacter))
		return true;
	return false;
}

void ITriggerActivate::Ghost() // FUNCTION: SHH 0x104efbc0
{
	if (m_waitTime > 0.0)
		m_bGhostAfterTrigger = true;
	else
		IObject::Ghost();
}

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

void ITriggerActivate::Event_Touch(const TEventParams_Touch& params) // STUB: SHH 0x104f1010
{
}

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

scripting::TSequence* ITriggerActivate::GetSequence(ICharacter* pCharacter) // FUNCTION: SHH 0x104f17f0
{
	TString sequence = GetSequenceName();
	scripting::TSequence* pSequence = pCharacter->FindSequence(*sequence);
	return pSequence;
}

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

bool ITriggerActivate::ItemReady(ICharacter* pCharacter) // FUNCTION: SHH 0x104f0c50
{
	IPickup* pItemToEquip = ItemToEquip(pCharacter);
	if (pItemToEquip && pCharacter->Inventory()->HeldItem() == pItemToEquip)
		return true;
	return false;
}

bool ITriggerActivate::FadeHeldItem(ICharacter* pCharacter) // FUNCTION: SHH 0x104f0be0
{
	scripting::TSequence* pSequence = GetSequence(pCharacter);
	if (pSequence && !pCharacter->m_script->m_scriptData->pState->IsCategory(pSequence, _sqcat_interaction))
		return false;
	if (!ItemReady(pCharacter))
		return true;
	return false;
}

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

void ITriggerActivate::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x104eeb90
{
	IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
	if (m_pMesh)
	{
		TMatrix4 baseMatrix = m_meshToTriggerMat * input;
		m_pMesh->Update_Base(baseMatrix, 0.0f, Render_GetScale(), TVector::ZERO);
	}
}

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

void ITriggerActivate::RestoreItem(IPickup* pPickup) // FUNCTION: SHH 0x104f02b0
{
	m_restoreItemID = pPickup->GetID();
}

void ITriggerActivate::SetMeshToTriggerMat(const TMatrix4& input) // FUNCTION: SHH 0x104ee7e0
{
	m_meshToTriggerMat = input;
}

bool ITriggerActivate::Mesh_Get(TGMMeshSpec*& spec, TGMMesh*& mesh) // FUNCTION: SHH 0x104ee810
{
	spec = &m_meshSpec;
	mesh = m_pMesh;
	return true;
}

void ITriggerActivate::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x104eec50
{
	controller.Serialize();
	controllerDeactivate.Serialize();
	IObject::SerializeProperties(aArchive);
}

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

void ITriggerActivate::Trigger() // STUB: SHH 0x104ef2b0
{
	if (!ShouldObjectRespondToTrigger())
		return;
	if (!CanTrigger(false))
		return;
	if (m_waitTriggerDelay > 0.0)
		return;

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

void ITriggerActivate::Event_Delete() // FUNCTION: SHH 0x104ee770
{
	if (m_pMesh)
	{
		delete m_pMesh;
		m_pMesh = 0;
	}
	IObject::Event_Delete();
}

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

void ITriggerActivate::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x104eeae0
{
	if (!m_pMesh)
		return;

	TMatrix4 baseMatrix = m_meshToTriggerMat * Mtx_GetWorld();
	m_pMesh->Update_Base(baseMatrix, params.elapsed, 1.0f, TVector::ZERO);
}

const char* ITriggerActivate::GetIconName() // FUNCTION: SHH 0x104f1d90
{
	return "TriggerActivate";
}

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

bool ITriggerActivate::SatisfyInventoryRequirements(ICharacter* pCharacter) // STUB: SHH 0x104efc00
{
	return false;
}

void ITriggerActivate::SlideCharacter(float deltaTime) // STUB: SHH 0x104f0390
{
}

// FUNCTION: SHH 0x104f2f20 ??_EITriggerActivate@@UAEPAXI@Z

// FUNCTION: SHH 0x104f2ff0 ?CreateInstance@?$TScriptDefTemplate@UITriggerActivate@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104f3170 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerActivate@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104f31a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerActivate@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104f3340 ??_G?$TScriptDefTemplate@UITriggerActivate@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104f2fe0 ??1?$TControllerInterface@IUTSequenceControllerItem@@@@QAE@XZ
template TControllerInterface<unsigned int, TSequenceControllerItem>::~TControllerInterface();

// FUNCTION: SHH 0x104f2cd0 ??0TSequenceController@@QAE@XZ
// FUNCTION: SHH 0x104f2f60 ??1TSequenceController@@QAE@XZ
