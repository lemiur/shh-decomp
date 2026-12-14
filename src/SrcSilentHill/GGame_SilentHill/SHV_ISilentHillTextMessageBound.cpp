#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "SrcCore/GCore/GObjects/InstanceManager.h"
#include "SHV_ISilentHillTextMessageBound.h"
#include "SHV_SHELL_OnScreenText.h"
#include <limits.h>
enum { MANAGERFLAG_UNK2000000 = 0x2000000 };
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/GObjects/XMLSpecialFXManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/GObjects/GOTypes.h"
// Command IDs used by the bound's interaction and back controls.
enum { TEXT_MESSAGE_ACTION_COMMAND = 0x22, TEXT_MESSAGE_BACK_COMMAND = 6 };
enum { INVESTIGATION_BLUR_CHANNEL = 6 };
#include "../../SrcCore/GCore/GObjects/ICameraControl.h"
#include "../../SrcCore/GCore/GObjects/CommandManager.h"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
// include: c:\slayer\PC
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "../../SrcCore/GCore/GObjects/CharScriptImplement.h"
#include "../../SrcCore/GCore/GObjects/GameCharState.h"
#include "StdMathPlane.h"
// GLOBAL: SHH 0x118f8918
const char* g_TextMessageLocations[] = { "Middle", "Bottom" };
#include "../../Slayer/Engine/eGraphics/Scene/RndWorld.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndConvexHull.h"
#include "SHV_SHELL_GameScript.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"





TTextMessageBoundData::TTextMessageBoundData() // FUNCTION: SHH 0x10d5a580
{
	ColorName = TIDStringLiteral("White");
	Location = TML_Bottom;
	Justification = _UI::Justify_Center_Left_Aligned;
	TimeToDisplay = -1.0f;
}

void TTextMessageBoundData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d5a640
{
	pScriptDef->Prop_AddIDStr("Text Tag", Tag, 0)->SetHelpText("The Text Tag from the strings file.");
	pScriptDef->Prop_AddIDStr("Text Color", ColorName, 0)->SetHelpText("The name of the text color defined in the UI");
	pScriptDef->Prop_AddDrp("Location", Location, 0, g_TextMessageLocations, 2)->SetHelpText("The location this block of text should render in the UI.");
	pScriptDef->Prop_AddDrp("Justification", Justification, 0, _UI::UI_HORIZONTAL_TEXT_JUSTIFICATION, 4)->SetHelpText("The justification of this block of text.");
	pScriptDef->Prop_AddFlt("Time To Display", TimeToDisplay, 0, -1.0e38f, 1.0e38f)->SetHelpText("The time to display the text.  Any number less than 0 will be displayed until untriggered.");
}






INSTANCE_IMPLEMENT(ISilentHillTextMessageBound, IBound) // FUNCTION: SHH 0x10d5a740 // FUNCTION: SHH 0x10d5a750 // FUNCTION: SHH 0x10d5a760 // FUNCTION: SHH 0x10d5a770 // FUNCTION: SHH 0x10d5a780

// GLOBAL: SHH 0x11de9f68
ISilentHillTextMessageBound* ISilentHillTextMessageBound::m_spCurrentBound = 0;
















ISilentHillTextMessageBound::ISilentHillTextMessageBound() // FUNCTION: SHH 0x10d5a7c0
	: m_acceptableAngle(45.0f), m_linkedItemDepth(20.0f), m_linkedItemXRotation(0.0f), m_linkedItemYRotation(0.0f), m_linkedItemZRotation(0.0f), m_currentIndex(0),
	  m_bDisplayAutomatically(false), m_bUnderLDControl(false), m_bImmobilizePlayer(false), m_bBlurScreen(false), m_bActive(false), m_bAllowStickInput(false), m_bRequiresBackButtonToExit(false), m_bCannotExitManually(false), m_bExitWhenCombatWheelActive(false), m_bExitWhenQuickInventoryActive(false), m_bCannotBackOut(false), m_bActivatedThisFrame(false)
{ m_dontManageIfReferenced = true; }

bool ISilentHillTextMessageBound::Init() // FUNCTION: SHH 0x10d5a980
{
	if (!IBound::Init())
		return false;
	return true;
}


void ISilentHillTextMessageBound::Object_Remove() // FUNCTION: SHH 0x10d5a9a0
{
	IObject::Object_Remove();
	if (IsTextMessageActive())
	{
		m_pTriggerOnExit = static_cast<IObject*>(0);
		Deactivate();
		DisableMessageTick();
	}
}








void ISilentHillTextMessageBound::Prop_Serialize() // FUNCTION: SHH 0x10d5aa20
{
	IBound::Prop_Serialize(); GetClassScriptDef()->Prop_AddGrpList_("Text Data List", m_dTextTagList, 32, 0, __FILE__, __LINE__)->SetHelpText("Entries in the strings file.");
	GetClassScriptDef()->Prop_AddInstPtr("Trigger On Exit", m_pTriggerOnExit, 0)->SetHelpText("The object to trigger when message gets closed (intentionally or interrupted by an enemy)");
	GetClassScriptDef()->Prop_AddInstPtr("Trigger On Finished", m_pTriggerOnFinished, 0)->SetHelpText("The object to trigger when the player buttons through the entire message.");
	GetClassScriptDef()->Prop_AddInstPtr("Trigger On Use", m_pTriggerOnUse, 0)->SetHelpText("The object to trigger every time the player opens the message.");
	GetClassScriptDef()->Prop_AddInstPtr("Linked Object", m_pLinkedObject, 0)->SetHelpText("The object to display in front of the camera while this text is active.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Acceptable Angle", m_acceptableAngle, 0, -1.0e38f, 1.0e38f)->SetHelpText("The allowed difference in angle between the player's facing direction and the bound's facing direction.");
	GetClassScriptDef()->Prop_AddFlt("Linked Object Depth", m_linkedItemDepth, 0, -1.0e38f, 1.0e38f)->SetHelpText("The distance from the camera of the linked Object.");
	GetClassScriptDef()->Prop_AddFlt("Linked Object X Rotation", m_linkedItemXRotation, 0, -1.0e38f, 1.0e38f);
	GetClassScriptDef()->Prop_AddFlt("Linked Object Y Rotation", m_linkedItemYRotation, 0, -1.0e38f, 1.0e38f);
	GetClassScriptDef()->Prop_AddFlt("Linked Object Z Rotation", m_linkedItemZRotation, 0, -1.0e38f, 1.0e38f);
	GetClassScriptDef()->Prop_AddBool("Display Automatically", m_bDisplayAutomatically, 0)->SetHelpText("Should this message display automatically without user input.");
	GetClassScriptDef()->Prop_AddBool("Immobilize Player", m_bImmobilizePlayer, 0)->SetHelpText("If set to true, the player will be unable to move while the text is active.");
	GetClassScriptDef()->Prop_AddBool("Blur Screen", m_bBlurScreen, 0)->SetHelpText("If set to true, the screen will blur while the text is active.");
	GetClassScriptDef()->Prop_AddBool("Allow Stick Input", m_bAllowStickInput, 0)->SetHelpText("Allows the player to 'page' forward or back using the stick.  Should be used with the Immobilize Player property.");
	GetClassScriptDef()->Prop_AddBool("Requires Back Button To Exit", m_bRequiresBackButtonToExit, 0)->SetHelpText("The player has to press the back button to exit this message.");
	GetClassScriptDef()->Prop_AddBool("Cannot Exit Manually", m_bCannotExitManually, 0)->SetHelpText("The player cannot exit this message by pressing A or B buttons; it must be deactivated by some other means.");
	GetClassScriptDef()->Prop_AddBool("Exit When Combat Wheel Active", m_bExitWhenCombatWheelActive, 0)->SetHelpText("This message will exit if the player opens the combat wheel.");
	GetClassScriptDef()->Prop_AddBool("Exit When Quick Inventory Active", m_bExitWhenQuickInventoryActive, 0)->SetHelpText("This message will exit if the player opens the quick inventory.");
	GetClassScriptDef()->Prop_AddBool("Cannot Back Out", m_bCannotBackOut, 0)->SetHelpText("The player cannot back out of this message, he must advance the text by pressing A.");
	GetClassScriptDef()->Prop_AddIDStr("Invitation Message", m_actionPromptTag, 0)->SetHelpText("The Invitation Message to display to the player, from the strings file.");
}



const char* ISilentHillTextMessageBound::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10d5af10
{
	return "text";
}

void ISilentHillTextMessageBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10d5af20
{
	IBound::SlayEd_QueryDrawInfo(dList);

	if (m_pLinkedObject)
	{
		dList.Add(new TInstRenderDataLink(this, m_pLinkedObject, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}

	if (m_pTriggerOnExit)
	{
		dList.Add(new TInstRenderDataLink(this, m_pTriggerOnExit, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
	}
}

void ISilentHillTextMessageBound::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10d5b210
{
	if (!(managerFlags & 8))
		return;

	m_bActivatedThisFrame = false;

	IObject::Tick(params);

	if (!static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->IsHudScreenActive())
		return;

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Inspection_IsActive())
		return;

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_IsActive())
		return;

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
	{
		Deactivate();
		DisableMessageTick();
		return;
	}

	if (pPlayer->m_health.isDead || pPlayer->m_health.current <= 0.0)
	{
		Deactivate();
		DisableMessageTick();
		return;
	}

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_IsActive())
	{
		if (m_bExitWhenQuickInventoryActive)
		{
			Deactivate();
			DisableMessageTick();
		}
		return;
	}

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_IsActive())
	{
		if (m_bExitWhenCombatWheelActive)
		{
			Deactivate();
			DisableMessageTick();
		}
		return;
	}

	if (!IsTextMessageActive())
	{
		if (CheckOrientation() && !m_bDisplayAutomatically && CheckActionButton())
		{
			Activate();
			return;
		}
	}
	else
	{
		if (CheckActionButton())
		{
			IncrementCurrentIndex();
			return;
		}
		if (!static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsActive())
		{
			Deactivate();
			if (m_bUnderLDControl)
				DisableMessageTick();
			return;
		}
		else if (CheckBackButton())
		{
			Deactivate();
			if (m_bUnderLDControl)
				DisableMessageTick();
			return;
		}
		else
		{
			HandleStickInput();
		}
	}

	if (!IsTextMessageActive() && !IsActionPromptDisplaying() && CheckOrientation() && !m_bUnderLDControl)
		EnableActionPrompt();

	if (IsActionPromptDisplaying() && !CheckOrientation())
		DisableActionPrompt();

	if (IsTextMessageActive() && !CheckOrientation() && !m_bUnderLDControl)
	{
		Deactivate();
		return;
	}
	else if (!IsTextMessageActive() && CheckOrientation() && m_bDisplayAutomatically)
	{
		Activate();
	}
}

void ISilentHillTextMessageBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10d5b540
{
	IBound::Event_Touch(params);
	if (params.m_pObject != TGO::GetPlayer())
		return;
	if (m_bActive)
		return;
	m_bUnderLDControl = false;
	EnableMessageTick();
	EnableActionPrompt();
}





void ISilentHillTextMessageBound::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x10d5b5a0
{
	IBound::Event_UnTouch(params);
	if (params.m_pObject != TGO::GetPlayer())
		return;
	if (m_bActive && m_bImmobilizePlayer && m_bActivatedThisFrame)
		return;
	Deactivate();
	DisableMessageTick();
	DisableActionPrompt();
}





void ISilentHillTextMessageBound::Trigger() // FUNCTION: SHH 0x10d5b610
{
	IBound::Trigger();
	m_bUnderLDControl = true;
	EnableMessageTick();
	Activate();
}



void ISilentHillTextMessageBound::UnTrigger() // FUNCTION: SHH 0x10d5b640
{
	// This override also calls the base Trigger handler.
	IBound::Trigger();
	Deactivate();
	DisableMessageTick();
}
void ISilentHillTextMessageBound::Activate() // FUNCTION: SHH 0x10d5b670
{
	if (m_bActive)
		return;

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return;

	if (pPlayer->m_health.isDead)
		return;

	if (!m_bUnderLDControl && pPlayer->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted))
		return;

	if (!m_bUnderLDControl && pPlayer->m_script->GetCurrentState()->GetScore() == 8)
		return;

	if (!m_bUnderLDControl && TGO::Cine_IsCutsceneRunning())
		return;

	if (!m_bUnderLDControl && m_actionPromptTag.IsEmpty() && static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsActive())
		return;

	if (!m_bUnderLDControl && !m_actionPromptTag.IsEmpty() && !static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(m_actionPromptTag))
		return;

	m_bActive = true;
	m_spCurrentBound = this;
	m_bActivatedThisFrame = true;

	if (m_bImmobilizePlayer)
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInputEnabled(false);

	ResetCurrentIndex();
	DisableActionPrompt();
	QueueTextMessage();
	SetupInspectItem();
	RemovePlayerControl();
	StartScreenBlur();
	EnableHelpButtons();

	if (m_pTriggerOnUse)
		IObject::GlobalSendTrigger(m_pTriggerOnUse, false, 0, false, 0, false);

	if (!m_bImmobilizePlayer)
		m_bActivatedThisFrame = false;
}


void ISilentHillTextMessageBound::Deactivate() // FUNCTION: SHH 0x10d5b920
{
	if (!m_bActive)
		return;

	m_bActive = false;

	if (m_spCurrentBound == this)
		m_spCurrentBound = 0;

	if (m_bImmobilizePlayer)
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInputEnabled(true);

	RemoveTextMessage();
	ClearInspectItem();
	ReturnPlayerControl();
	ClearScreenBlur();
	DisableHelpButtons();

	if (m_pTriggerOnExit.GetPtr())
		GlobalSendTrigger(m_pTriggerOnExit.GetPtr(), false, 0, false, 0, false);
}

void ISilentHillTextMessageBound::SetupInspectItem() // FUNCTION: SHH 0x10d5b9e0
{
	if (!m_pLinkedObject.GetPtr())
		return;
	EnableBackgroundVeil();

	IObject* pObject = m_pLinkedObject.GetPtr();
	TGMMesh* pMesh = pObject->Mesh();

	if (!pMesh)
		return;
	if (!pMesh->m_pModel.IsPtrValid())
		return;

	IStandard->base.pIF->pRes->BeginStreamGroup(IObject::GetStreamGroupIndexForObject(pObject));

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->TriggerInspectionMesh(pMesh->m_pModel->GetName());
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInspectionMeshDepth(m_linkedItemDepth);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInspectionMeshOrientation((int)m_linkedItemXRotation, (int)m_linkedItemYRotation, (int)m_linkedItemZRotation);

	IStandard->base.pIF->pRes->EndStreamGroup();




}

void ISilentHillTextMessageBound::ClearInspectItem() // FUNCTION: SHH 0x10d5bb60
{
	if (!m_pLinkedObject.GetPtr())
		return;

	DisableBackgroundVeil();

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->UntriggerInspectionMesh();
}

void ISilentHillTextMessageBound::RemovePlayerControl() // FUNCTION: SHH 0x10d5bba0
{
	if (!m_bImmobilizePlayer) return;


	TGO::Interface_MasterCamera()->SetCameraInputLocked(true);

	unsigned char nInputStream = IStandard->base.pIF->pDynamicParams->inputstream;
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(nInputStream, true, true);
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		pPlayer->SetVelocity(TVector(0.0f, 0.0f, 0.0f));
		pPlayer->SetAverageVelocity(TVector(0.0f, 0.0f, 0.0f));
		pPlayer->TriggerToSequence(pPlayer, "Idle", 0.0f, 0, false, 1.0f, false);
	}
}

void ISilentHillTextMessageBound::ReturnPlayerControl() // FUNCTION: SHH 0x10d5bcc0
{
	if (!m_bImmobilizePlayer) return;


	TGO::Interface_MasterCamera()->SetCameraInputLocked(false);

	unsigned char nInputStream = IStandard->base.pIF->pDynamicParams->inputstream;
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(nInputStream, false, false);
}

void ISilentHillTextMessageBound::StartScreenBlur() // FUNCTION: SHH 0x10d5bd20
{
	if (!m_bBlurScreen)
		return;

	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SetTriggerableEffect("SFX_DepthOfField", "InvestigationBlur_UI", INVESTIGATION_BLUR_CHANNEL);
}

void ISilentHillTextMessageBound::ClearScreenBlur() // FUNCTION: SHH 0x10d5bd60
{
	if (!m_bBlurScreen)
		return;

	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->ClearEffectChannel(INVESTIGATION_BLUR_CHANNEL);
}

void ISilentHillTextMessageBound::EnableMessageTick() // FUNCTION: SHH 0x10d5bd90
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}

void ISilentHillTextMessageBound::DisableMessageTick() // FUNCTION: SHH 0x10d5bdb0
{
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}

void ISilentHillTextMessageBound::EnableActionPrompt() // FUNCTION: SHH 0x10d5bdd0
{
	if (m_actionPromptTag.IsEmpty())
		return;

	if (IsActionPromptDisplaying())
		return;

	if (!CheckOrientation())
		return;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(m_actionPromptTag, TIDStringLiteral("White"), 0.0f, 1, 3, false);
}


void ISilentHillTextMessageBound::DisableActionPrompt() // FUNCTION: SHH 0x10d5bef0
{
	if (m_actionPromptTag.IsEmpty())
		return;
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(m_actionPromptTag);
}

bool ISilentHillTextMessageBound::IsActionPromptDisplaying() // FUNCTION: SHH 0x10d5bf70
{
	if (m_actionPromptTag.IsEmpty())
		return false;

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(m_actionPromptTag))
		return true;

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsInQueue(m_actionPromptTag))
		return true;

	return false;
}

void ISilentHillTextMessageBound::QueueTextMessage() // FUNCTION: SHH 0x10d5c030
{
	if (m_currentIndex >= m_dTextTagList.Length())
		return;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(m_dTextTagList[m_currentIndex].Tag, m_dTextTagList[m_currentIndex].ColorName, m_dTextTagList[m_currentIndex].TimeToDisplay, m_dTextTagList[m_currentIndex].Location, 3, false);
}

void ISilentHillTextMessageBound::RemoveTextMessage() // FUNCTION: SHH 0x10d5c140
{
	if (m_currentIndex >= m_dTextTagList.Length())
		return;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(m_dTextTagList[m_currentIndex].Tag);
}

void ISilentHillTextMessageBound::DeactivateThroughPlayerAction() // FUNCTION: SHH 0x10d5c1c0
{
	Deactivate();

	if (m_bUnderLDControl)
		DisableMessageTick();

	if (m_pTriggerOnFinished.GetPtr() && m_currentIndex >= m_dTextTagList.Length() - 1)
		GlobalSendTrigger(m_pTriggerOnFinished.GetPtr(), false, 0, false, 0, false);
}

void ISilentHillTextMessageBound::IncrementCurrentIndex() // FUNCTION: SHH 0x10d5c250
{

	if (m_dTextTagList.Length() != 0 && !static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(m_dTextTagList[m_currentIndex].Tag))
		return;


	if (m_currentIndex >= m_dTextTagList.Length() - 1)
	{
		if (!m_bRequiresBackButtonToExit && !m_bCannotExitManually)

			DeactivateThroughPlayerAction();
		return;
	}
	else if (m_currentIndex == m_dTextTagList.Length() - 2)
	{
		// Original code left an empty else-if branch (X360 debug line 575).
	}

	RemoveTextMessage();

	m_currentIndex++;

	QueueTextMessage();
}
void ISilentHillTextMessageBound::DecrementCurrentIndex() // FUNCTION: SHH 0x10d5c340
{

	if (m_dTextTagList.Length() != 0 && !static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(m_dTextTagList[m_currentIndex].Tag))
		return;

	if (m_currentIndex <= 0)
		return;



	RemoveTextMessage();

	m_currentIndex--;

	QueueTextMessage();
}

void ISilentHillTextMessageBound::ResetCurrentIndex() // FUNCTION: SHH 0x10d5c3f0
{
	m_currentIndex = 0;
}

void ISilentHillTextMessageBound::EnableHelpButtons() // FUNCTION: SHH 0x10d5c410
{
	if (!m_bImmobilizePlayer)
		return;

	TArray<TUIHelpButtonData> dButtons;
	dButtons.Add(TUIHelpButtonData(TEXT_MESSAGE_ACTION_COMMAND, TIDStringLiteral("IDS_SHELL_NEXT")));

	if (!m_bCannotBackOut)
		dButtons.Add(TUIHelpButtonData(TEXT_MESSAGE_BACK_COMMAND, TIDStringLiteral("IDS_SHELL_BACK")));

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Activate(dButtons);
}

void ISilentHillTextMessageBound::DisableHelpButtons() // FUNCTION: SHH 0x10d5c5f0
{
	if (!m_bImmobilizePlayer)
		return;

	if (!m_bCannotBackOut)
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(2);
	else
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(1);
}

void ISilentHillTextMessageBound::EnableBackgroundVeil() // FUNCTION: SHH 0x10d5c650
{
	_UI::TUIScreenItem* pScreenItem = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("TextMessage_Background");

	if (pScreenItem)
		pScreenItem->SetVisible(true);
}

void ISilentHillTextMessageBound::DisableBackgroundVeil() // FUNCTION: SHH 0x10d5c6f0
{
	_UI::TUIScreenItem* pScreenItem = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("TextMessage_Background");

	if (pScreenItem)
		pScreenItem->SetVisible(false);
}

bool ISilentHillTextMessageBound::IsTextMessageActive() // FUNCTION: SHH 0x10d5c790
{
	return m_bActive;
}

bool ISilentHillTextMessageBound::CheckActionButton() // FUNCTION: SHH 0x10d5c7b0
{
	unsigned char inputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);

	if (TGO::GetButton(TEXT_MESSAGE_ACTION_COMMAND, inputStream, true))
		return true;
	return false;
}

bool ISilentHillTextMessageBound::CheckBackButton() // FUNCTION: SHH 0x10d5c7f0
{
	if (m_bCannotExitManually)
		return false;

	if (m_bCannotBackOut)
		return false;

	unsigned char inputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);

	if (TGO::GetButton(TEXT_MESSAGE_BACK_COMMAND, inputStream, true))
		return true;
	return false;
}

void ISilentHillTextMessageBound::HandleStickInput() // FUNCTION: SHH 0x10d5c860
{
	enum { PREVIOUS_MESSAGE_BUTTON = 0x26, NEXT_MESSAGE_BUTTON = 0x27, PREVIOUS_MESSAGE_STICK = 0x2a, NEXT_MESSAGE_STICK = 0x2b };
	if (!m_bAllowStickInput)
		return;

	unsigned char inputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);

	if (TGO::GetButton(PREVIOUS_MESSAGE_BUTTON, inputStream, true) || TGO::GetControl(PREVIOUS_MESSAGE_STICK, inputStream) < -0.25)
		DecrementCurrentIndex();

	else if (TGO::GetButton(NEXT_MESSAGE_BUTTON, inputStream, true) || TGO::GetControl(NEXT_MESSAGE_STICK, inputStream) > 0.25)
		IncrementCurrentIndex();


}

bool ISilentHillTextMessageBound::CheckOrientation() // FUNCTION: SHH 0x10d5c910
{
	IObject* pPlayer = TGO::GetPlayer();

	TVector playerFacing = pPlayer->Mtx_GetWorld().rz;
	TVector boundFacing = Mtx_GetWorld().rz;

	playerFacing.Normalize();
	boundFacing.Normalize();

	float angle = MACos((playerFacing ^ boundFacing) / (playerFacing.Length() * boundFacing.Length())) * 57.29578f;

	if (angle > 180.0)
		angle = 360.0 - angle;

	if (angle > m_acceptableAngle)
		return false;

	return true;
}

INSTANCE_IMPLEMENT(ISHTextMessageBoundManager, IEntity) // FUNCTION: SHH 0x10d5ca50 // FUNCTION: SHH 0x10d5ca60 // FUNCTION: SHH 0x10d5ca70 // FUNCTION: SHH 0x10d5ca80 // FUNCTION: SHH 0x10d5ca90

ISHTextMessageBoundManager::ISHTextMessageBoundManager() // FUNCTION: SHH 0x10d5cad0
{
	managerFlags |= MANAGERFLAG_UNK2000000 | MANAGERFLAG_UNK8;
	m_bInitialized = false;
	m_timerGroup = 23;
}
























































void ISHTextMessageBoundManager::Prop_Serialize() // FUNCTION: SHH 0x10d5cb70
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddGrpList_("SectorData", m_dSectors, 256, 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddGrpList_("BoundData", m_dBounds, 256, 0, __FILE__, __LINE__);
}

bool ISHTextMessageBoundManager::SlayEd_BorrowData(IObject* pObject) // FUNCTION: SHH 0x10d5cc00
{
	ISilentHillTextMessageBound* pBound = rtti_cast<ISilentHillTextMessageBound>(pObject);
	if (!pBound)
		return false;

	TResource<TRndWorld> hWorld = TRndWorld::GetWorld();
	if (!hWorld.IsPtrValid())
		return false;

	if (!m_bInitialized)
	{
		m_bInitialized = true;
		m_dBounds.Clear();
		m_dSectors.Clear();
		m_dSectors.SetLength(hWorld->GetNumOfSectors(), TTextMessageBoundSector());
		for (int i = 0, nSectors = m_dSectors.Length(); i < nSectors; ++i)
		{
			TTextMessageBoundSector& sector = m_dSectors.At(i);
			sector.m_dHulls.Clear();
			TResource<TRndSector> hSector = hWorld->GetSector(i, false);
			if (hSector.IsPtrValid())
			{
				sector.m_dHulls.SetLength(hSector->GetNumVisibilityHulls(), TTextMessageBoundHull());
			}
		}
	}

	bool bAdded = false;
	int nBoundIndex = m_dBounds.Length();
	TTextMessageBound& bound = m_dBounds.AddAndGet(TTextMessageBound());
	bound.SetData(pBound);

	for (int i = 0, nSectors = hWorld->GetNumOfSectors(); i < nSectors; ++i)
	{
		TResource<TRndSector> hSector = hWorld->GetSector(i, false);
		if (hSector.IsPtrValid())
		{
			TRndConvexHull* pHull = hSector->GetVisibilityHull(0);
			if (pHull && pHull->TestPoint(bound.m_bound.m_matrix.rl) != VISIBILITY_INVISIBLE)
			{
				bool bAddedToHull = false;
				bAdded = true;
				for (int j = 1, nHulls = hSector->GetNumVisibilityHulls(); j < nHulls; ++j)
				{
					pHull = hSector->GetVisibilityHull(j);
					if (pHull && pHull->TestPoint(bound.m_bound.m_matrix.rl) != VISIBILITY_INVISIBLE)
					{
						bAddedToHull = true;
						TTextMessageBoundSector& sector = m_dSectors.At(i);
						sector.m_dHulls.At(j).m_dBoundIndices.Add(nBoundIndex);
					}
				}
				if (!bAddedToHull)
				{
					TTextMessageBoundSector& sector = m_dSectors.At(i);
					sector.m_dHulls.At(0).m_dBoundIndices.Add(nBoundIndex);
				}
			}
		}
	}
	return bAdded;
}

void ISHTextMessageBoundManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10d5d1a0
{
	IObject::Tick(params);
	IObject* pPlayer = TGO::GetPlayer();
	if (!pPlayer)
		return;
	const TMatrix4& playMatrix = pPlayer->Mtx_GetWorld();
	TResource<TRndWorld> pRndWorld = TRndWorld::GetWorld();
	if (!pRndWorld.IsPtrValid())
		return;




































	ASSERT( rtti_cast<ICharacter>( TGO::GetPlayer() ) );
	float characterBoundRadius = 10.0f;
	ICharacter* pChar = (ICharacter*)TGO::GetPlayer();
	if (pChar)
		characterBoundRadius = pChar->GetPrimaryBoundRadius();
	for (int k = 0, numBounds = m_dBounds.Length(); k < numBounds; ++k)
	{
		TTextMessageBound& Bound = m_dBounds.At(k);
		TBoundInfo& BoundInfo = Bound.m_bound;
		float MaxRadius = 2500.0f;
		switch (BoundInfo.m_BoundType)
		{
		case 1:
			MaxRadius = BoundInfo.m_BoundRadius > BoundInfo.m_BoundHeight ? BoundInfo.m_BoundRadius : BoundInfo.m_BoundHeight;
			MaxRadius += characterBoundRadius;
			MaxRadius *= MaxRadius;
			break;
		case 0:
			MaxRadius = BoundInfo.m_BoundRadius;
			MaxRadius += characterBoundRadius;
			MaxRadius *= MaxRadius;
			break;
		case 2:
			MaxRadius = BoundInfo.m_BoundDepth > BoundInfo.m_BoundHeight ? BoundInfo.m_BoundDepth : BoundInfo.m_BoundHeight;
			MaxRadius = MaxRadius > BoundInfo.m_BoundWidth ? MaxRadius : BoundInfo.m_BoundWidth;
			MaxRadius += characterBoundRadius;
			MaxRadius *= MaxRadius;
			break;
		}
		float LengthSquared = (playMatrix.rl - BoundInfo.m_matrix.rl).LengthSquared();
		if (LengthSquared > MaxRadius)
		{
			if (Bound.m_InBound)
				Bound.Event_UnTouch();
			continue;
		}
		Bound.Tick(playMatrix);
	}
	if (IStandard->base.pIF->pDynamicParams->drawPhysics)
	{
		for (int k = 0, numBounds = m_dBounds.Length(); k < numBounds; ++k)
		{
			TRGBA color(1.0f, 1.0f, 1.0f, 1.0f);
			TTextMessageBound& Bound = m_dBounds.At(k);
			TBoundInfo& BoundInfo = Bound.m_bound;
			if (IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange < (playMatrix.rl - BoundInfo.m_matrix.rl).LengthSquared())
				continue;
			switch (BoundInfo.m_BoundType)
			{
			case 1:
				TRnd3DPrim::Cylinder(BoundInfo.m_matrix, BoundInfo.m_BoundRadius, BoundInfo.m_BoundHeight, color, 2, 8, true, false, -1);
				break;
			case 0:
				TRnd3DPrim::Sphere(BoundInfo.m_matrix, BoundInfo.m_BoundRadius, color, 6, 6, true, false, -1);
				break;
			case 2:
			{
				TMatrix4 World(BoundInfo.m_matrix);
				World.rl.y += BoundInfo.m_BoundHeight * 0.5;
				TRnd3DPrim::Box(World, BoundInfo.m_BoundDepth, BoundInfo.m_BoundHeight, BoundInfo.m_BoundWidth, color, true, false, -1);
				break;
			}
			}
		}
	}
}





























bool ISHTextMessageBoundManager::Init() // FUNCTION: SHH 0x10d5d840
{
	if (!IEntity::Init())
		return false;

	for (int i = 0, nBounds = m_dBounds.Length(); i < nBounds; ++i)
	{
		m_dBounds.At(i).Init();
	}
	return true;
}




void TTextMessageBoundSector::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d5d8b0
{
	pScriptDef->Prop_AddGrpList_("HullData", m_dHulls, 256, 0, __FILE__, __LINE__);
}

void TTextMessageBoundHull::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d5d8f0
{
	// Keep the original spelling of the serialized property.
	pScriptDef->Prop_AddIntList("BoundIndicies", m_dBoundIndices, 256, 0, INT_MIN, INT_MAX);
}



















TTextMessageBound::TTextMessageBound() // FUNCTION: SHH 0x10d5d930
	: m_acceptableAngle(45.0f), m_linkedItemDepth(20.0f), m_linkedItemXRotation(0.0f), m_linkedItemYRotation(0.0f), m_linkedItemZRotation(0.0f), m_currentIndex(0),
	  m_bDisplayAutomatically(false), m_bUnderLDControl(false), m_bImmobilizePlayer(false), m_bBlurScreen(false), m_bActive(false), m_bAllowStickInput(false), m_bRequiresBackButtonToExit(false), m_bCannotExitManually(false), m_bExitWhenCombatWheelActive(false), m_bExitWhenQuickInventoryActive(false), m_bCannotBackOut(false), m_TickEnabled(false), m_InBound(false)
{}

void TTextMessageBound::Init() // FUNCTION: SHH 0x10d5dae0
{
	m_bound.Init();
}

void TTextMessageBound::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d5db00
{
	pScriptDef->Prop_AddGrpList_("Text Data List", m_dTextTagList, 32, 0, __FILE__, __LINE__)->SetHelpText("Entries in the strings file.");
	pScriptDef->Prop_AddInstPtr("Trigger On Exit", m_pTriggerOnExit, 0)->SetHelpText("The object to trigger when message gets closed (intentionally or interrupted by an enemy)");
	pScriptDef->Prop_AddInstPtr("Trigger On Finished", m_pTriggerOnFinished, 0)->SetHelpText("The object to trigger when the player buttons through the entire message.");
	pScriptDef->Prop_AddInstPtr("Trigger On Use", m_pTriggerOnUse, 0)->SetHelpText("The object to trigger every time the player opens the message.");
	pScriptDef->Prop_AddInstPtr("Linked Object", m_pLinkedObject, 0)->SetHelpText("The object to display in front of the camera while this text is active.")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Acceptable Angle", m_acceptableAngle, 0, -1.0e38f, 1.0e38f)->SetHelpText("The allowed difference in angle between the player's facing direction and the bound's facing direction.");
	pScriptDef->Prop_AddFlt("Linked Object Depth", m_linkedItemDepth, 0, -1.0e38f, 1.0e38f)->SetHelpText("The distance from the camera of the linked Object.");
	pScriptDef->Prop_AddFlt("Linked Object X Rotation", m_linkedItemXRotation, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Linked Object Y Rotation", m_linkedItemYRotation, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Linked Object Z Rotation", m_linkedItemZRotation, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddBool("Display Automatically", m_bDisplayAutomatically, 0)->SetHelpText("Should this message display automatically without user input.");
	pScriptDef->Prop_AddBool("Immobilize Player", m_bImmobilizePlayer, 0)->SetHelpText("If set to true, the player will be unable to move while the text is active.");
	pScriptDef->Prop_AddBool("Blur Screen", m_bBlurScreen, 0)->SetHelpText("If set to true, the screen will blur while the text is active.");
	pScriptDef->Prop_AddBool("Allow Stick Input", m_bAllowStickInput, 0)->SetHelpText("Allows the player to 'page' forward or back using the stick.  Should be used with the Immobilize Player property.");
	pScriptDef->Prop_AddBool("Requires Back Button To Exit", m_bRequiresBackButtonToExit, 0)->SetHelpText("The player has to press the back button to exit this message.");
	pScriptDef->Prop_AddBool("Cannot Exit Manually", m_bCannotExitManually, 0)->SetHelpText("The player cannot exit this message by pressing A or B buttons; it must be deactivated by some other means.");
	pScriptDef->Prop_AddBool("Exit When Combat Wheel Active", m_bExitWhenCombatWheelActive, 0)->SetHelpText("This message will exit if the player opens the combat wheel.");
	pScriptDef->Prop_AddBool("Exit When Quick Inventory Active", m_bExitWhenQuickInventoryActive, 0)->SetHelpText("This message will exit if the player opens the quick inventory.");
	pScriptDef->Prop_AddBool("Cannot Back Out", m_bCannotBackOut, 0)->SetHelpText("The player cannot back out of this message, he must advance the text by pressing A.");
	pScriptDef->Prop_AddIDStr("Invitation Message", m_actionPromptTag, 0)->SetHelpText("The Invitation Message to display to the player, from the strings file.");
	m_bound.Prop_Serialize(pScriptDef);
}

void TTextMessageBound::Tick(const TMatrix4& playerMatrix) // FUNCTION: SHH 0x10d5dee0
{
	if (m_bound.PointInBound(TVector(playerMatrix.rl)))
	{
		if (!m_InBound)
			Event_Touch();
	}
	else
	{
		if (m_InBound)
			Event_UnTouch();
	}

	if (!m_TickEnabled)
		return;

	if (!static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->IsHudScreenActive())
		return;

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Inspection_IsActive())
		return;

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_IsActive())
		return;

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
	{
		Deactivate();
		DisableMessageTick();
		return;
	}

	if (pPlayer->m_health.isDead || pPlayer->m_health.current <= 0.0)
	{
		Deactivate();
		DisableMessageTick();
		return;
	}

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_IsActive())
	{
		if (m_bExitWhenQuickInventoryActive)
		{
			Deactivate();
			DisableMessageTick();
		}
		return;
	}

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_IsActive())
	{
		if (m_bExitWhenCombatWheelActive)
		{
			Deactivate();
			DisableMessageTick();
		}
		return;
	}

	if (!IsTextMessageActive())
	{
		if (CheckOrientation(TGO::GetPlayer()->Mtx_GetWorld()) && !m_bDisplayAutomatically && CheckActionButton())
		{
			Activate();
			return;
		}
	}
	else
	{
		if (CheckActionButton())
		{
			IncrementCurrentIndex();
			return;
		}
		if (!static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsActive())
		{
			Deactivate();
			if (m_bUnderLDControl)
				DisableMessageTick();
			return;
		}
		else if (CheckBackButton())
		{
			Deactivate();
			if (m_bUnderLDControl)
				DisableMessageTick();
			return;
		}
		else
		{
			HandleStickInput();
		}
	}

	if (!IsTextMessageActive() && !IsActionPromptDisplaying() && CheckOrientation(TGO::GetPlayer()->Mtx_GetWorld()) && !m_bUnderLDControl)
		EnableActionPrompt();

	if (IsActionPromptDisplaying() && !CheckOrientation(TGO::GetPlayer()->Mtx_GetWorld()))
		DisableActionPrompt();

	if (IsTextMessageActive() && !CheckOrientation(TGO::GetPlayer()->Mtx_GetWorld()) && !m_bUnderLDControl)
	{
		Deactivate();
		return;
	}
	else if (!IsTextMessageActive() && CheckOrientation(TGO::GetPlayer()->Mtx_GetWorld()) && m_bDisplayAutomatically)
	{
		Activate();
	}
}


void TTextMessageBound::Event_Touch() // FUNCTION: SHH 0x10d5e2f0
{
	if (m_bActive)
		return;

	m_InBound = true;
	m_bUnderLDControl = false;
	EnableMessageTick();
	EnableActionPrompt();
}





void TTextMessageBound::Event_UnTouch() // FUNCTION: SHH 0x10d5e330
{
	if (m_bActive && m_bImmobilizePlayer)
		return;

	m_InBound = false;
	Deactivate();
	DisableMessageTick();
	DisableActionPrompt();
}




void TTextMessageBound::EnableMessageTick() // FUNCTION: SHH 0x10d5e380
{
	m_TickEnabled = true;
}


void TTextMessageBound::DisableMessageTick() // FUNCTION: SHH 0x10d5e3a0
{
	m_TickEnabled = false;
}


void TTextMessageBound::Activate() // FUNCTION: SHH 0x10d5e3c0
{
	if (m_bActive)
		return;

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return;

	if (pPlayer->m_health.isDead)
		return;

	if (pPlayer->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted))
		return;

	if (pPlayer->m_script->GetCurrentState()->GetScore() == 8)
		return;

	if (!m_bUnderLDControl && TGO::Cine_IsCutsceneRunning())
		return;

	if (!m_bUnderLDControl && m_actionPromptTag.IsEmpty() && static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsActive())
		return;

	if (!m_bUnderLDControl && !m_actionPromptTag.IsEmpty() && !static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(m_actionPromptTag))
		return;

	m_bActive = true;

	if (m_bImmobilizePlayer)
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInputEnabled(false);

	ResetCurrentIndex();
	DisableActionPrompt();
	QueueTextMessage();
	SetupInspectItem();
	RemovePlayerControl();
	StartScreenBlur();
	EnableHelpButtons();

	if (m_pTriggerOnUse)
		IObject::GlobalSendTrigger(m_pTriggerOnUse, false, 0, false, 0, false);






}


void TTextMessageBound::Deactivate() // FUNCTION: SHH 0x10d5e630
{
	if (!m_bActive)
		return;

	m_bActive = false;

	if (m_bImmobilizePlayer)
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInputEnabled(true);

	RemoveTextMessage();
	ClearInspectItem();
	ReturnPlayerControl();
	ClearScreenBlur();
	DisableHelpButtons();

	if (m_pTriggerOnExit.GetPtr())
		IObject::GlobalSendTrigger(m_pTriggerOnExit.GetPtr(), false, 0, false, 0, false);
}

void TTextMessageBound::SetupInspectItem() // FUNCTION: SHH 0x10d5e6e0
{
	if (!m_pLinkedObject.GetPtr())
		return;
	EnableBackgroundVeil();

	IObject* pObject = m_pLinkedObject.GetPtr();
	TGMMesh* pMesh = pObject->Mesh();

	if (!pMesh)
		return;
	if (!pMesh->m_pModel.IsPtrValid())
		return;

	IStandard->base.pIF->pRes->BeginStreamGroup(IObject::GetStreamGroupIndexForObject(pObject));

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->TriggerInspectionMesh(pMesh->m_pModel->GetName());
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInspectionMeshDepth(m_linkedItemDepth);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInspectionMeshOrientation((int)m_linkedItemXRotation, (int)m_linkedItemYRotation, (int)m_linkedItemZRotation);

	IStandard->base.pIF->pRes->EndStreamGroup();
}

void TTextMessageBound::ClearInspectItem() // FUNCTION: SHH 0x10d5e860
{
	if (!m_pLinkedObject.GetPtr())
		return;

	DisableBackgroundVeil();

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->UntriggerInspectionMesh();
}

void TTextMessageBound::RemovePlayerControl() // FUNCTION: SHH 0x10d5e8a0
{
	if (!m_bImmobilizePlayer) return;


	TGO::Interface_MasterCamera()->SetCameraInputLocked(true);

	unsigned char nInputStream = IStandard->base.pIF->pDynamicParams->inputstream;
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(nInputStream, true, true);
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		pPlayer->SetVelocity(TVector(0.0f, 0.0f, 0.0f));
		pPlayer->SetAverageVelocity(TVector(0.0f, 0.0f, 0.0f));
		pPlayer->TriggerToSequence(pPlayer, "Idle", 0.0f, 0, false, 1.0f, false);
	}
}

void TTextMessageBound::ReturnPlayerControl() // FUNCTION: SHH 0x10d5e9c0
{
	if (!m_bImmobilizePlayer) return;


	TGO::Interface_MasterCamera()->SetCameraInputLocked(false);

	unsigned char nInputStream = IStandard->base.pIF->pDynamicParams->inputstream;
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(nInputStream, false, false);
}

void TTextMessageBound::StartScreenBlur() // FUNCTION: SHH 0x10d5ea20
{
	if (!m_bBlurScreen)
		return;

	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SetTriggerableEffect("SFX_DepthOfField", "InvestigationBlur_UI", INVESTIGATION_BLUR_CHANNEL);
}

void TTextMessageBound::ClearScreenBlur() // FUNCTION: SHH 0x10d5ea60
{
	if (!m_bBlurScreen)
		return;

	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->ClearEffectChannel(INVESTIGATION_BLUR_CHANNEL);
}

void TTextMessageBound::EnableActionPrompt() // FUNCTION: SHH 0x10d5ea90
{
	if (m_actionPromptTag.IsEmpty())
		return;

	if (IsActionPromptDisplaying())
		return;

	if (!CheckOrientation(TGO::GetPlayer()->Mtx_GetWorld()))
		return;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(m_actionPromptTag, TIDStringLiteral("White"), 0.0f, 1, 3, false);
}


void TTextMessageBound::DisableActionPrompt() // FUNCTION: SHH 0x10d5ebb0
{
	if (m_actionPromptTag.IsEmpty())
		return;
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(m_actionPromptTag);
}

bool TTextMessageBound::IsActionPromptDisplaying() // FUNCTION: SHH 0x10d5ec30
{
	if (m_actionPromptTag.IsEmpty())
		return false;

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(m_actionPromptTag))
		return true;

	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsInQueue(m_actionPromptTag))
		return true;

	return false;
}

void TTextMessageBound::QueueTextMessage() // FUNCTION: SHH 0x10d5ecf0
{
	if (m_currentIndex >= m_dTextTagList.Length())
		return;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(m_dTextTagList[m_currentIndex].Tag, m_dTextTagList[m_currentIndex].ColorName, m_dTextTagList[m_currentIndex].TimeToDisplay, m_dTextTagList[m_currentIndex].Location, 3, false);
}

void TTextMessageBound::RemoveTextMessage() // FUNCTION: SHH 0x10d5edf0
{
	if (m_currentIndex >= m_dTextTagList.Length())
		return;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(m_dTextTagList[m_currentIndex].Tag);
}


void TTextMessageBound::DeactivateThroughPlayerAction() // FUNCTION: SHH 0x10d5ee70
{
	Deactivate();

	if (m_pTriggerOnFinished.GetPtr() && m_currentIndex >= m_dTextTagList.Length() - 1)
		IObject::GlobalSendTrigger(m_pTriggerOnFinished.GetPtr(), false, 0, false, 0, false);
}

void TTextMessageBound::IncrementCurrentIndex() // FUNCTION: SHH 0x10d5eee0
{

	if (m_dTextTagList.Length() != 0 && !static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(m_dTextTagList[m_currentIndex].Tag))
		return;


	if (m_currentIndex >= m_dTextTagList.Length() - 1)
	{
		if (!m_bRequiresBackButtonToExit && !m_bCannotExitManually)
			DeactivateThroughPlayerAction();
		return;
	}
	else if (m_currentIndex == m_dTextTagList.Length() - 2)
	{
		// Original code left an empty else-if branch (X360 debug line 1429).
	}

	RemoveTextMessage();

	m_currentIndex++;

	QueueTextMessage();
}

void TTextMessageBound::DecrementCurrentIndex() // FUNCTION: SHH 0x10d5efd0
{
	if (m_dTextTagList.Length() != 0 && !static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(m_dTextTagList[m_currentIndex].Tag))
		return;

	if (m_currentIndex <= 0)
		return;

	RemoveTextMessage();
	m_currentIndex--;
	QueueTextMessage();
}

void TTextMessageBound::ResetCurrentIndex() // FUNCTION: SHH 0x10d5f080
{
	m_currentIndex = 0;
}

void TTextMessageBound::EnableHelpButtons() // FUNCTION: SHH 0x10d5f0a0
{
	if (!m_bImmobilizePlayer)
		return;

	TArray<TUIHelpButtonData> dButtons;
	dButtons.Add(TUIHelpButtonData(TEXT_MESSAGE_ACTION_COMMAND, TIDStringLiteral("IDS_SHELL_NEXT")));

	if (!m_bCannotBackOut)
		dButtons.Add(TUIHelpButtonData(TEXT_MESSAGE_BACK_COMMAND, TIDStringLiteral("IDS_SHELL_BACK")));

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Activate(dButtons);
}

void TTextMessageBound::DisableHelpButtons() // FUNCTION: SHH 0x10d5f280
{
	if (!m_bImmobilizePlayer)
		return;

	if (!m_bCannotBackOut)
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(2);
	else
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(1);
}

void TTextMessageBound::EnableBackgroundVeil() // FUNCTION: SHH 0x10d5f2e0
{
	_UI::TUIScreenItem* pScreenItem = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("TextMessage_Background");

	if (pScreenItem)
		pScreenItem->SetVisible(true);
}

void TTextMessageBound::DisableBackgroundVeil() // FUNCTION: SHH 0x10d5f380
{
	_UI::TUIScreenItem* pScreenItem = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("TextMessage_Background");

	if (pScreenItem)
		pScreenItem->SetVisible(false);
}

bool TTextMessageBound::IsTextMessageActive() // FUNCTION: SHH 0x10d5f420
{
	return m_bActive;
}

bool TTextMessageBound::CheckActionButton() // FUNCTION: SHH 0x10d5f440
{
	unsigned char inputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);

	if (TGO::GetButton(TEXT_MESSAGE_ACTION_COMMAND, inputStream, true))
		return true;
	return false;
}




bool TTextMessageBound::CheckBackButton() // FUNCTION: SHH 0x10d5f480
{
	if (m_bCannotExitManually)
		return false;

	if (m_bCannotBackOut)
		return false;

	unsigned char inputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);

	if (TGO::GetButton(TEXT_MESSAGE_BACK_COMMAND, inputStream, true))
		return true;
	return false;
}




void TTextMessageBound::HandleStickInput() // FUNCTION: SHH 0x10d5f4f0
{
	enum { PREVIOUS_MESSAGE_BUTTON = 0x26, NEXT_MESSAGE_BUTTON = 0x27, PREVIOUS_MESSAGE_STICK = 0x2a, NEXT_MESSAGE_STICK = 0x2b };
	if (!m_bAllowStickInput)
		return;

	unsigned char inputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);

	if (TGO::GetButton(PREVIOUS_MESSAGE_BUTTON, inputStream, true) || TGO::GetControl(PREVIOUS_MESSAGE_STICK, inputStream) < -0.25)
		DecrementCurrentIndex();
	else if (TGO::GetButton(NEXT_MESSAGE_BUTTON, inputStream, true) || TGO::GetControl(NEXT_MESSAGE_STICK, inputStream) > 0.25)
		IncrementCurrentIndex();
}

bool TTextMessageBound::CheckOrientation(const TMatrix4& playerMatrix) // FUNCTION: SHH 0x10d5f5a0
{
	TVector playerFacing = playerMatrix.rz;
	TVector boundFacing = m_bound.m_matrix.rz;

	playerFacing.Normalize();
	boundFacing.Normalize();

	float angle = MACos((playerFacing ^ boundFacing) / (playerFacing.Length() * boundFacing.Length())) * 57.29578f;

	if (angle > 180.0)
		angle = 360.0 - angle;

	if (angle > m_acceptableAngle)
		return false;

	return true;
}

void TTextMessageBound::SetData(ISilentHillTextMessageBound* pBound) // FUNCTION: SHH 0x10d5f6d0
{
	if (!pBound)
		return;

	m_dTextTagList.Clear();
	for (int i = 0, maxLength = pBound->m_dTextTagList.Length(); i < maxLength; ++i)
		m_dTextTagList.Add(pBound->m_dTextTagList.At(i));

	m_pTriggerOnExit = pBound->m_pTriggerOnExit;
	m_pTriggerOnFinished = pBound->m_pTriggerOnFinished;
	m_pTriggerOnUse = pBound->m_pTriggerOnUse;
	m_pLinkedObject = pBound->m_pLinkedObject;

	m_acceptableAngle = pBound->m_acceptableAngle;
	m_linkedItemDepth = pBound->m_linkedItemDepth;
	m_linkedItemXRotation = pBound->m_linkedItemXRotation;
	m_linkedItemYRotation = pBound->m_linkedItemYRotation;
	m_linkedItemZRotation = pBound->m_linkedItemZRotation;

	m_bDisplayAutomatically = pBound->m_bDisplayAutomatically;
	m_bImmobilizePlayer = pBound->m_bImmobilizePlayer;
	m_bBlurScreen = pBound->m_bBlurScreen;
	m_bAllowStickInput = pBound->m_bAllowStickInput;
	m_bRequiresBackButtonToExit = pBound->m_bRequiresBackButtonToExit;
	m_bCannotExitManually = pBound->m_bCannotExitManually;
	m_bExitWhenCombatWheelActive = pBound->m_bExitWhenCombatWheelActive;
	m_bExitWhenQuickInventoryActive = pBound->m_bExitWhenQuickInventoryActive;
	m_actionPromptTag = pBound->m_actionPromptTag;

	m_bound.m_BoundRadius = pBound->m_BoundRadius;
	m_bound.m_BoundWidth = pBound->m_BoundWidth;
	m_bound.m_BoundDepth = pBound->m_BoundDepth;
	m_bound.m_BoundHeight = pBound->m_BoundHeight;
	m_bound.m_BoundType = pBound->m_BoundType;

	m_bound.m_matrix = pBound->Mtx_GetWorld();
}

bool TBoundInfo::PointInBound(const TVector& point) // FUNCTION: SHH 0x10d5f910
{
	float fXZFudge = 15.0f;
	float fYFudge = 60.0f;
	if (m_BoundType == 2)
	{
		TPlane plane;
		plane.Set(m_matrix.rx, m_matrix.rl);
		float fDist = plane.DistanceToPlane(point);
		if ((fDist < 0.0f ? -fDist : fDist) >= m_BoundHalfDepth + fXZFudge)
			return false;

		plane.Set(m_matrix.rz, m_matrix.rl);
		fDist = plane.DistanceToPlane(point);
		if ((fDist < 0.0f ? -fDist : fDist) >= m_BoundHalfWidth + fXZFudge)
			return false;

		plane.Set(m_matrix.ry, m_matrix.rl);
		fDist = plane.DistanceToPlane(point);
		if (fDist >= m_BoundHeight || fDist <= -fYFudge)
			return false;
		return true;
	}
	else if (m_BoundType == 1)
	{
		float fYDist = point.y - m_matrix.rl.y;
		if (fYDist >= m_BoundHeight || fYDist <= -fYFudge)
		{
			return false;
		}
		else
		{
			TVector vDiff = point - m_matrix.rl;
			float fRad = m_BoundRadius + fXZFudge;
			fRad *= fRad;
			return vDiff.LengthHorizSquared() <= fRad;
		}
	}
	else
	{
		TVector vDiff = point - m_matrix.rl;
		float fRad = m_BoundRadius + fXZFudge;
		fRad *= fRad;
		return vDiff.LengthSquared() <= fRad;
	}
}

void TBoundInfo::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d5fda0
{
	pScriptDef->Prop_AddFlt("Bound Radius", m_BoundRadius, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Bound Width", m_BoundWidth, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Bound Height", m_BoundHeight, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Bound Depth", m_BoundDepth, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddInt("Bounds Type", m_BoundType, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddTfm("Matrix", m_matrix, 0);
}

void TBoundInfo::Init() // FUNCTION: SHH 0x10d5feb0
{
	m_BoundRadiusSq = m_BoundRadius * m_BoundRadius;
	m_BoundHalfWidth = m_BoundWidth * 0.5f;
	m_BoundHalfHeight = m_BoundHeight * 0.5f;
	m_BoundHalfDepth = m_BoundDepth * 0.5f;
}

#include "SHV_ISilentHillTextMessageBound.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
struct TArchive;
struct TProperty;
struct TRTTI;
#include "SHV_SHELL_GameScript.h"
struct TTextMessageBoundData;
struct TTextMessageBoundHull;
struct TTextMessageBoundSector;
struct TTextMessageBound;

// FUNCTION: SHH 0x10d61a30 ??0?$TArray@UTTextMessageBoundData@@@@QAE@XZ
template TArray<TTextMessageBoundData>::TArray();
// FUNCTION: SHH 0x10d61ab0 ??1?$TArray@UTTextMessageBoundData@@@@UAE@XZ
template TArray<TTextMessageBoundData>::~TArray();
// FUNCTION: SHH 0x10d61bb0 ?Clear@?$TArray@UTTextMessageBoundData@@@@QAEXXZ
template void TArray<TTextMessageBoundData>::Clear();
// FUNCTION: SHH 0x10d61c40 ?OnHeapSwitch@?$TArray@UTTextMessageBoundData@@@@UAEXXZ
template void TArray<TTextMessageBoundData>::OnHeapSwitch();
// FUNCTION: SHH 0x10d61c80 ?OnHeapReset@?$TArray@UTTextMessageBoundData@@@@UAEXXZ
template void TArray<TTextMessageBoundData>::OnHeapReset();
// FUNCTION: SHH 0x10d61d50 ?Add@?$TArray@UTTextMessageBoundData@@@@QAEHABUTTextMessageBoundData@@@Z
template int TArray<TTextMessageBoundData>::Add(TTextMessageBoundData const&);
// FUNCTION: SHH 0x10d61f00 ??0?$TArray@UTTextMessageBoundHull@@@@QAE@XZ
template TArray<TTextMessageBoundHull>::TArray();
// FUNCTION: SHH 0x10d61f80 ??1?$TArray@UTTextMessageBoundHull@@@@UAE@XZ
template TArray<TTextMessageBoundHull>::~TArray();
// FUNCTION: SHH 0x10d62080 ?Clear@?$TArray@UTTextMessageBoundHull@@@@QAEXXZ
template void TArray<TTextMessageBoundHull>::Clear();
// FUNCTION: SHH 0x10d62110 ?OnHeapSwitch@?$TArray@UTTextMessageBoundHull@@@@UAEXXZ
template void TArray<TTextMessageBoundHull>::OnHeapSwitch();
// FUNCTION: SHH 0x10d62150 ?OnHeapReset@?$TArray@UTTextMessageBoundHull@@@@UAEXXZ
template void TArray<TTextMessageBoundHull>::OnHeapReset();
// FUNCTION: SHH 0x10d62220 ?SetLength@?$TArray@UTTextMessageBoundHull@@@@QAEXHABUTTextMessageBoundHull@@@Z
template void TArray<TTextMessageBoundHull>::SetLength(int, TTextMessageBoundHull const&);
// FUNCTION: SHH 0x10d62370 ??0?$TArray@UTTextMessageBoundSector@@@@QAE@XZ
template TArray<TTextMessageBoundSector>::TArray();
// FUNCTION: SHH 0x10d623f0 ??1?$TArray@UTTextMessageBoundSector@@@@UAE@XZ
template TArray<TTextMessageBoundSector>::~TArray();
// FUNCTION: SHH 0x10d624f0 ?Clear@?$TArray@UTTextMessageBoundSector@@@@QAEXXZ
template void TArray<TTextMessageBoundSector>::Clear();
// FUNCTION: SHH 0x10d62580 ?OnHeapSwitch@?$TArray@UTTextMessageBoundSector@@@@UAEXXZ
template void TArray<TTextMessageBoundSector>::OnHeapSwitch();
// FUNCTION: SHH 0x10d625c0 ?OnHeapReset@?$TArray@UTTextMessageBoundSector@@@@UAEXXZ
template void TArray<TTextMessageBoundSector>::OnHeapReset();
// FUNCTION: SHH 0x10d62690 ?SetLength@?$TArray@UTTextMessageBoundSector@@@@QAEXHABUTTextMessageBoundSector@@@Z
template void TArray<TTextMessageBoundSector>::SetLength(int, TTextMessageBoundSector const&);
// FUNCTION: SHH 0x10d63160 ?At@?$TArray@UTTextMessageBoundData@@@@QAEAAUTTextMessageBoundData@@H@Z
template TTextMessageBoundData& TArray<TTextMessageBoundData>::At(int);
// FUNCTION: SHH 0x10d63250 ?Expand@?$TArray@UTTextMessageBoundData@@@@AAEXH@Z
template void TArray<TTextMessageBoundData>::Expand(int);
// FUNCTION: SHH 0x10d632f0 ?MoveToNewBuffer@?$TArray@UTTextMessageBoundData@@@@AAEXXZ
template void TArray<TTextMessageBoundData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d633d0 ??$Destroy@PAUTTextMessageBoundData@@@opt@@YAXPAUTTextMessageBoundData@@0@Z
template void opt::Destroy<TTextMessageBoundData*>(TTextMessageBoundData*, TTextMessageBoundData*);
// FUNCTION: SHH 0x10d63480 ??0?$TArray@UTTextMessageBoundHull@@@@QAE@ABU0@@Z
template TArray<TTextMessageBoundHull>::TArray(TArray<TTextMessageBoundHull> const&);
// FUNCTION: SHH 0x10d63550 ?At@?$TArray@UTTextMessageBoundHull@@@@QAEAAUTTextMessageBoundHull@@H@Z
template TTextMessageBoundHull& TArray<TTextMessageBoundHull>::At(int);
// FUNCTION: SHH 0x10d63640 ?Erase@?$TArray@UTTextMessageBoundHull@@@@QAEXPAUTTextMessageBoundHull@@0@Z
template void TArray<TTextMessageBoundHull>::Erase(TTextMessageBoundHull*, TTextMessageBoundHull*);
// FUNCTION: SHH 0x10d63720 ?Expand@?$TArray@UTTextMessageBoundHull@@@@AAEXH@Z
template void TArray<TTextMessageBoundHull>::Expand(int);
// FUNCTION: SHH 0x10d637c0 ??$Destroy@PAUTTextMessageBoundHull@@@opt@@YAXPAUTTextMessageBoundHull@@0@Z
template void opt::Destroy<TTextMessageBoundHull*>(TTextMessageBoundHull*, TTextMessageBoundHull*);
// FUNCTION: SHH 0x10d63820 ?At@?$TArray@UTTextMessageBoundSector@@@@QAEAAUTTextMessageBoundSector@@H@Z
template TTextMessageBoundSector& TArray<TTextMessageBoundSector>::At(int);
// FUNCTION: SHH 0x10d63910 ?Erase@?$TArray@UTTextMessageBoundSector@@@@QAEXPAUTTextMessageBoundSector@@0@Z
template void TArray<TTextMessageBoundSector>::Erase(TTextMessageBoundSector*, TTextMessageBoundSector*);
// FUNCTION: SHH 0x10d639f0 ?Expand@?$TArray@UTTextMessageBoundSector@@@@AAEXH@Z
template void TArray<TTextMessageBoundSector>::Expand(int);
// FUNCTION: SHH 0x10d63a90 ??$Destroy@PAUTTextMessageBoundSector@@@opt@@YAXPAUTTextMessageBoundSector@@0@Z
template void opt::Destroy<TTextMessageBoundSector*>(TTextMessageBoundSector*, TTextMessageBoundSector*);
// FUNCTION: SHH 0x10d683f0 ??0?$TArray@UTTextMessageBoundData@@@@QAE@ABU0@@Z
template TArray<TTextMessageBoundData>::TArray(TArray<TTextMessageBoundData> const&);
// FUNCTION: SHH 0x10d685a0 ?SetLength@?$TArray@UTTextMessageBoundData@@@@QAEXHABUTTextMessageBoundData@@@Z
template void TArray<TTextMessageBoundData>::SetLength(int, TTextMessageBoundData const&);
// FUNCTION: SHH 0x10d686b0 ?Remove@?$TArray@UTTextMessageBoundData@@@@QAE_NH@Z
template bool TArray<TTextMessageBoundData>::Remove(int);
// FUNCTION: SHH 0x10d68720 ?SetAllocLength@?$TArray@UTTextMessageBoundData@@@@QAEXH@Z
template void TArray<TTextMessageBoundData>::SetAllocLength(int);
// FUNCTION: SHH 0x10d688f0 ?Allocate@?$TArray@UTTextMessageBoundData@@@@CAPAUTTextMessageBoundData@@H@Z
template TTextMessageBoundData* TArray<TTextMessageBoundData>::Allocate(int);
// FUNCTION: SHH 0x10d68ab0 ?Add@?$TArray@UTTextMessageBoundHull@@@@QAEHABUTTextMessageBoundHull@@@Z
template int TArray<TTextMessageBoundHull>::Add(TTextMessageBoundHull const&);
// FUNCTION: SHH 0x10d68c80 ?Remove@?$TArray@UTTextMessageBoundHull@@@@QAE_NH@Z
template bool TArray<TTextMessageBoundHull>::Remove(int);
// FUNCTION: SHH 0x10d68cf0 ?SetAllocLength@?$TArray@UTTextMessageBoundHull@@@@QAEXH@Z
template void TArray<TTextMessageBoundHull>::SetAllocLength(int);
// FUNCTION: SHH 0x10d68e60 ?Add@?$TArray@UTTextMessageBoundSector@@@@QAEHABUTTextMessageBoundSector@@@Z
template int TArray<TTextMessageBoundSector>::Add(TTextMessageBoundSector const&);
// FUNCTION: SHH 0x10d69030 ?Remove@?$TArray@UTTextMessageBoundSector@@@@QAE_NH@Z
template bool TArray<TTextMessageBoundSector>::Remove(int);
// FUNCTION: SHH 0x10d690a0 ?SetAllocLength@?$TArray@UTTextMessageBoundSector@@@@QAEXH@Z
template void TArray<TTextMessageBoundSector>::SetAllocLength(int);
// FUNCTION: SHH 0x10d698e0 ?Reset@?$TArray@UTTextMessageBoundData@@@@QAEXXZ
template void TArray<TTextMessageBoundData>::Reset();
// FUNCTION: SHH 0x10d69a30 ?Erase@?$TArray@UTTextMessageBoundData@@@@QAEXPAUTTextMessageBoundData@@0@Z
template void TArray<TTextMessageBoundData>::Erase(TTextMessageBoundData*, TTextMessageBoundData*);
// FUNCTION: SHH 0x10d69c10 ?Reset@?$TArray@UTTextMessageBoundHull@@@@QAEXXZ
template void TArray<TTextMessageBoundHull>::Reset();
// FUNCTION: SHH 0x10d69cd0 ?Allocate@?$TArray@UTTextMessageBoundHull@@@@CAPAUTTextMessageBoundHull@@H@Z
template TTextMessageBoundHull* TArray<TTextMessageBoundHull>::Allocate(int);
// FUNCTION: SHH 0x10d69d20 ?MoveToNewBuffer@?$TArray@UTTextMessageBoundHull@@@@AAEXXZ
template void TArray<TTextMessageBoundHull>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d69da0 ??$Add@PBUTTextMessageBoundHull@@@?$TArray@UTTextMessageBoundHull@@@@QAEXPBUTTextMessageBoundHull@@0@Z
template void TArray<TTextMessageBoundHull>::Add<TTextMessageBoundHull const*>(TTextMessageBoundHull const*, TTextMessageBoundHull const*);
// FUNCTION: SHH 0x10d69ea0 ?Allocate@?$TArray@UTTextMessageBoundSector@@@@CAPAUTTextMessageBoundSector@@H@Z
template TTextMessageBoundSector* TArray<TTextMessageBoundSector>::Allocate(int);
// FUNCTION: SHH 0x10d69ef0 ?MoveToNewBuffer@?$TArray@UTTextMessageBoundSector@@@@AAEXXZ
template void TArray<TTextMessageBoundSector>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d6a580 ??$Add@PBUTTextMessageBoundData@@@?$TArray@UTTextMessageBoundData@@@@QAEXPBUTTextMessageBoundData@@0@Z
template void TArray<TTextMessageBoundData>::Add<TTextMessageBoundData const*>(TTextMessageBoundData const*, TTextMessageBoundData const*);
// FUNCTION: SHH 0x10d62fc0 ??_G?$TArray@UTTextMessageBoundData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d63060 ??_G?$TArray@UTTextMessageBoundHull@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d630a0 ??_G?$TArray@UTTextMessageBoundSector@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d627e0 ??0?$TArray@UTTextMessageBound@@@@QAE@XZ
template TArray<TTextMessageBound>::TArray();
// FUNCTION: SHH 0x10d62860 ??1?$TArray@UTTextMessageBound@@@@UAE@XZ
template TArray<TTextMessageBound>::~TArray();
// FUNCTION: SHH 0x10d62960 ?Clear@?$TArray@UTTextMessageBound@@@@QAEXXZ
template void TArray<TTextMessageBound>::Clear();
// FUNCTION: SHH 0x10d629f0 ?OnHeapSwitch@?$TArray@UTTextMessageBound@@@@UAEXXZ
template void TArray<TTextMessageBound>::OnHeapSwitch();
// FUNCTION: SHH 0x10d62a30 ?OnHeapReset@?$TArray@UTTextMessageBound@@@@UAEXXZ
template void TArray<TTextMessageBound>::OnHeapReset();
// FUNCTION: SHH 0x10d63af0 ?At@?$TArray@UTTextMessageBound@@@@QAEAAUTTextMessageBound@@H@Z
template TTextMessageBound& TArray<TTextMessageBound>::At(int);
// FUNCTION: SHH 0x10d63bf0 ?Add@?$TArray@UTTextMessageBound@@@@QAEHABUTTextMessageBound@@@Z
template int TArray<TTextMessageBound>::Add(TTextMessageBound const&);
// FUNCTION: SHH 0x10d63e90 ??$Destroy@PAUTTextMessageBound@@@opt@@YAXPAUTTextMessageBound@@0@Z
template void opt::Destroy<TTextMessageBound*>(TTextMessageBound*, TTextMessageBound*);
// FUNCTION: SHH 0x10d69360 ?Remove@?$TArray@UTTextMessageBound@@@@QAE_NH@Z
template bool TArray<TTextMessageBound>::Remove(int);
// FUNCTION: SHH 0x10d693d0 ?Expand@?$TArray@UTTextMessageBound@@@@AAEXH@Z
template void TArray<TTextMessageBound>::Expand(int);
// FUNCTION: SHH 0x10d6a030 ?Erase@?$TArray@UTTextMessageBound@@@@QAEXPAUTTextMessageBound@@0@Z
template void TArray<TTextMessageBound>::Erase(TTextMessageBound*, TTextMessageBound*);
// FUNCTION: SHH 0x10d6a130 ?SetAllocLength@?$TArray@UTTextMessageBound@@@@QAEXH@Z
template void TArray<TTextMessageBound>::SetAllocLength(int);
// FUNCTION: SHH 0x10d6a2b0 ?Allocate@?$TArray@UTTextMessageBound@@@@CAPAUTTextMessageBound@@H@Z
template TTextMessageBound* TArray<TTextMessageBound>::Allocate(int);
// FUNCTION: SHH 0x10d630e0 ??_E?$TArray@UTTextMessageBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d68a20 ?Add@?$TArray@UTTextMessageBoundHull@@@@QAEXABU1@@Z
template void TArray<TTextMessageBoundHull>::Add(TArray<TTextMessageBoundHull> const&);
// FUNCTION: SHH 0x10d699a0 ?Add@?$TArray@UTTextMessageBoundData@@@@QAEXABU1@@Z
template void TArray<TTextMessageBoundData>::Add(TArray<TTextMessageBoundData> const&);
// FUNCTION: SHH 0x10d684c0 ??4?$TArray@UTTextMessageBoundData@@@@QAEAAU0@ABU0@@Z
template TArray<TTextMessageBoundData>& TArray<TTextMessageBoundData>::operator=(TArray<TTextMessageBoundData> const&);
// FUNCTION: SHH 0x10d68940 ??4?$TArray@UTTextMessageBoundHull@@@@QAEAAU0@ABU0@@Z
template TArray<TTextMessageBoundHull>& TArray<TTextMessageBoundHull>::operator=(TArray<TTextMessageBoundHull> const&);

// FUNCTION: SHH 0x10d65170 ??1?$TProperty_GroupList@UTTextMessageBoundData@@@@UAE@XZ
template TProperty_GroupList<TTextMessageBoundData>::~TProperty_GroupList();
// FUNCTION: SHH 0x10d65190 ??1?$TProperty_GroupList@UTTextMessageBoundSector@@@@UAE@XZ
template TProperty_GroupList<TTextMessageBoundSector>::~TProperty_GroupList();
// FUNCTION: SHH 0x10d651b0 ??1?$TProperty_GroupList@UTTextMessageBound@@@@UAE@XZ
template TProperty_GroupList<TTextMessageBound>::~TProperty_GroupList();
// FUNCTION: SHH 0x10d651d0 ??1?$TProperty_GroupList@UTTextMessageBoundHull@@@@UAE@XZ
template TProperty_GroupList<TTextMessageBoundHull>::~TProperty_GroupList();
// FUNCTION: SHH 0x10d652b0 ?GetTypeInfo@?$TProperty_GroupList@UTTextMessageBoundData@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TTextMessageBoundData>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10d652e0 ?IsTypeOf@?$TProperty_GroupList@UTTextMessageBoundData@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TTextMessageBoundData>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10d65360 ?GetParentTypeInfo@?$TProperty_GroupList@UTTextMessageBoundData@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TTextMessageBoundData>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10d65390 ?GetTypeName@?$TProperty_GroupList@UTTextMessageBoundData@@@@UAEPBDXZ
template char const* TProperty_GroupList<TTextMessageBoundData>::GetTypeName();
// FUNCTION: SHH 0x10d653b0 ?NewProperty@?$TProperty_GroupList@UTTextMessageBoundData@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TTextMessageBoundData>::NewProperty()const ;
// FUNCTION: SHH 0x10d65490 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTTextMessageBoundData@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TTextMessageBoundData>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10d654c0 ?GetValue@?$TProperty_GroupList@UTTextMessageBoundData@@@@UBEPAUTTextMessageBoundData@@QAXF@Z
template TTextMessageBoundData* TProperty_GroupList<TTextMessageBoundData>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10d65560 ?SetValue@?$TProperty_GroupList@UTTextMessageBoundData@@@@UAEXPAXABQAUTTextMessageBoundData@@F@Z
template void TProperty_GroupList<TTextMessageBoundData>::SetValue(void*, TTextMessageBoundData* const&, short);
// FUNCTION: SHH 0x10d65660 ?SerializeList@?$TProperty_GroupList@UTTextMessageBoundData@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TTextMessageBoundData>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10d657a0 ?SerializeItem@?$TProperty_GroupList@UTTextMessageBoundData@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TTextMessageBoundData>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d65800 ?ConstrainItem@?$TProperty_GroupList@UTTextMessageBoundData@@@@MAEXPAXF@Z
template void TProperty_GroupList<TTextMessageBoundData>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10d65840 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundData>, TTextMessageBoundData, TProperty_GroupInterface, TTextMessageBoundData*>::NewProperty()const ;
// FUNCTION: SHH 0x10d658f0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundData>, TTextMessageBoundData, TProperty_GroupInterface, TTextMessageBoundData*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10d659c0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundData>, TTextMessageBoundData, TProperty_GroupInterface, TTextMessageBoundData*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10d65a00 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundData>, TTextMessageBoundData, TProperty_GroupInterface, TTextMessageBoundData*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10d65a40 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundData>, TTextMessageBoundData, TProperty_GroupInterface, TTextMessageBoundData*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10d65aa0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundData>, TTextMessageBoundData, TProperty_GroupInterface, TTextMessageBoundData*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d65b20 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundData>, TTextMessageBoundData, TProperty_GroupInterface, TTextMessageBoundData*>::Constrain(void*, short);
// FUNCTION: SHH 0x10d65bd0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTTextMessageBoundData@@@@QAX@Z
template TArray<TTextMessageBoundData>& TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundData>, TTextMessageBoundData, TProperty_GroupInterface, TTextMessageBoundData*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10d65c30 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTTextMessageBoundData@@QAXF@Z
template TTextMessageBoundData& TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundData>, TTextMessageBoundData, TProperty_GroupInterface, TTextMessageBoundData*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10d65cf0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundData>, TTextMessageBoundData, TProperty_GroupInterface, TTextMessageBoundData*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10d65d70 ?GetTypeInfo@?$TProperty_GroupList@UTTextMessageBoundSector@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TTextMessageBoundSector>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10d65da0 ?IsTypeOf@?$TProperty_GroupList@UTTextMessageBoundSector@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TTextMessageBoundSector>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10d65e20 ?GetParentTypeInfo@?$TProperty_GroupList@UTTextMessageBoundSector@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TTextMessageBoundSector>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10d65e50 ?GetTypeName@?$TProperty_GroupList@UTTextMessageBoundSector@@@@UAEPBDXZ
template char const* TProperty_GroupList<TTextMessageBoundSector>::GetTypeName();
// FUNCTION: SHH 0x10d65e70 ?NewProperty@?$TProperty_GroupList@UTTextMessageBoundSector@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TTextMessageBoundSector>::NewProperty()const ;
// FUNCTION: SHH 0x10d65f50 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTTextMessageBoundSector@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TTextMessageBoundSector>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10d65f80 ?GetValue@?$TProperty_GroupList@UTTextMessageBoundSector@@@@UBEPAUTTextMessageBoundSector@@QAXF@Z
template TTextMessageBoundSector* TProperty_GroupList<TTextMessageBoundSector>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10d66020 ?SetValue@?$TProperty_GroupList@UTTextMessageBoundSector@@@@UAEXPAXABQAUTTextMessageBoundSector@@F@Z
template void TProperty_GroupList<TTextMessageBoundSector>::SetValue(void*, TTextMessageBoundSector* const&, short);
// FUNCTION: SHH 0x10d66110 ?SerializeList@?$TProperty_GroupList@UTTextMessageBoundSector@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TTextMessageBoundSector>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10d66240 ?SerializeItem@?$TProperty_GroupList@UTTextMessageBoundSector@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TTextMessageBoundSector>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d662a0 ?ConstrainItem@?$TProperty_GroupList@UTTextMessageBoundSector@@@@MAEXPAXF@Z
template void TProperty_GroupList<TTextMessageBoundSector>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10d662e0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundSector>, TTextMessageBoundSector, TProperty_GroupInterface, TTextMessageBoundSector*>::NewProperty()const ;
// FUNCTION: SHH 0x10d66390 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundSector>, TTextMessageBoundSector, TProperty_GroupInterface, TTextMessageBoundSector*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10d66450 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundSector>, TTextMessageBoundSector, TProperty_GroupInterface, TTextMessageBoundSector*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10d66490 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundSector>, TTextMessageBoundSector, TProperty_GroupInterface, TTextMessageBoundSector*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10d664d0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundSector>, TTextMessageBoundSector, TProperty_GroupInterface, TTextMessageBoundSector*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10d66530 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundSector>, TTextMessageBoundSector, TProperty_GroupInterface, TTextMessageBoundSector*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d665b0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundSector>, TTextMessageBoundSector, TProperty_GroupInterface, TTextMessageBoundSector*>::Constrain(void*, short);
// FUNCTION: SHH 0x10d66660 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTTextMessageBoundSector@@@@QAX@Z
template TArray<TTextMessageBoundSector>& TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundSector>, TTextMessageBoundSector, TProperty_GroupInterface, TTextMessageBoundSector*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10d666c0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTTextMessageBoundSector@@QAXF@Z
template TTextMessageBoundSector& TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundSector>, TTextMessageBoundSector, TProperty_GroupInterface, TTextMessageBoundSector*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10d66780 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundSector>, TTextMessageBoundSector, TProperty_GroupInterface, TTextMessageBoundSector*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10d66800 ?GetTypeInfo@?$TProperty_GroupList@UTTextMessageBound@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TTextMessageBound>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10d66830 ?IsTypeOf@?$TProperty_GroupList@UTTextMessageBound@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TTextMessageBound>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10d668b0 ?GetParentTypeInfo@?$TProperty_GroupList@UTTextMessageBound@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TTextMessageBound>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10d668e0 ?GetTypeName@?$TProperty_GroupList@UTTextMessageBound@@@@UAEPBDXZ
template char const* TProperty_GroupList<TTextMessageBound>::GetTypeName();
// FUNCTION: SHH 0x10d66900 ?NewProperty@?$TProperty_GroupList@UTTextMessageBound@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TTextMessageBound>::NewProperty()const ;
// FUNCTION: SHH 0x10d669e0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTTextMessageBound@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TTextMessageBound>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10d66a10 ?GetValue@?$TProperty_GroupList@UTTextMessageBound@@@@UBEPAUTTextMessageBound@@QAXF@Z
template TTextMessageBound* TProperty_GroupList<TTextMessageBound>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10d66ab0 ?SetValue@?$TProperty_GroupList@UTTextMessageBound@@@@UAEXPAXABQAUTTextMessageBound@@F@Z
template void TProperty_GroupList<TTextMessageBound>::SetValue(void*, TTextMessageBound* const&, short);
// FUNCTION: SHH 0x10d66c40 ?SerializeList@?$TProperty_GroupList@UTTextMessageBound@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TTextMessageBound>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10d66e20 ?SerializeItem@?$TProperty_GroupList@UTTextMessageBound@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TTextMessageBound>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d66e80 ?ConstrainItem@?$TProperty_GroupList@UTTextMessageBound@@@@MAEXPAXF@Z
template void TProperty_GroupList<TTextMessageBound>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10d66ec0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TTextMessageBound>, TTextMessageBound, TProperty_GroupInterface, TTextMessageBound*>::NewProperty()const ;
// FUNCTION: SHH 0x10d66f70 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TTextMessageBound>, TTextMessageBound, TProperty_GroupInterface, TTextMessageBound*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10d670b0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBound>, TTextMessageBound, TProperty_GroupInterface, TTextMessageBound*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10d670f0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TTextMessageBound>, TTextMessageBound, TProperty_GroupInterface, TTextMessageBound*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10d67130 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBound>, TTextMessageBound, TProperty_GroupInterface, TTextMessageBound*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10d67190 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBound>, TTextMessageBound, TProperty_GroupInterface, TTextMessageBound*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d67210 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBound>, TTextMessageBound, TProperty_GroupInterface, TTextMessageBound*>::Constrain(void*, short);
// FUNCTION: SHH 0x10d672c0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTTextMessageBound@@@@QAX@Z
template TArray<TTextMessageBound>& TPropertyTemplateBase<TProperty_GroupList<TTextMessageBound>, TTextMessageBound, TProperty_GroupInterface, TTextMessageBound*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10d67320 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTTextMessageBound@@QAXF@Z
template TTextMessageBound& TPropertyTemplateBase<TProperty_GroupList<TTextMessageBound>, TTextMessageBound, TProperty_GroupInterface, TTextMessageBound*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10d673e0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TTextMessageBound>, TTextMessageBound, TProperty_GroupInterface, TTextMessageBound*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10d67460 ?GetTypeInfo@?$TProperty_GroupList@UTTextMessageBoundHull@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TTextMessageBoundHull>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10d67490 ?IsTypeOf@?$TProperty_GroupList@UTTextMessageBoundHull@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TTextMessageBoundHull>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10d67510 ?GetParentTypeInfo@?$TProperty_GroupList@UTTextMessageBoundHull@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TTextMessageBoundHull>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10d67540 ?GetTypeName@?$TProperty_GroupList@UTTextMessageBoundHull@@@@UAEPBDXZ
template char const* TProperty_GroupList<TTextMessageBoundHull>::GetTypeName();
// FUNCTION: SHH 0x10d67560 ?NewProperty@?$TProperty_GroupList@UTTextMessageBoundHull@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TTextMessageBoundHull>::NewProperty()const ;
// FUNCTION: SHH 0x10d67640 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTTextMessageBoundHull@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TTextMessageBoundHull>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10d67670 ?GetValue@?$TProperty_GroupList@UTTextMessageBoundHull@@@@UBEPAUTTextMessageBoundHull@@QAXF@Z
template TTextMessageBoundHull* TProperty_GroupList<TTextMessageBoundHull>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10d67710 ?SetValue@?$TProperty_GroupList@UTTextMessageBoundHull@@@@UAEXPAXABQAUTTextMessageBoundHull@@F@Z
template void TProperty_GroupList<TTextMessageBoundHull>::SetValue(void*, TTextMessageBoundHull* const&, short);
// FUNCTION: SHH 0x10d67800 ?SerializeList@?$TProperty_GroupList@UTTextMessageBoundHull@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TTextMessageBoundHull>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10d67930 ?SerializeItem@?$TProperty_GroupList@UTTextMessageBoundHull@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TTextMessageBoundHull>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d67990 ?ConstrainItem@?$TProperty_GroupList@UTTextMessageBoundHull@@@@MAEXPAXF@Z
template void TProperty_GroupList<TTextMessageBoundHull>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10d679d0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundHull>, TTextMessageBoundHull, TProperty_GroupInterface, TTextMessageBoundHull*>::NewProperty()const ;
// FUNCTION: SHH 0x10d67a80 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundHull>, TTextMessageBoundHull, TProperty_GroupInterface, TTextMessageBoundHull*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10d67b40 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundHull>, TTextMessageBoundHull, TProperty_GroupInterface, TTextMessageBoundHull*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10d67b80 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundHull>, TTextMessageBoundHull, TProperty_GroupInterface, TTextMessageBoundHull*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10d67bc0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundHull>, TTextMessageBoundHull, TProperty_GroupInterface, TTextMessageBoundHull*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10d67c20 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundHull>, TTextMessageBoundHull, TProperty_GroupInterface, TTextMessageBoundHull*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d67ca0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundHull>, TTextMessageBoundHull, TProperty_GroupInterface, TTextMessageBoundHull*>::Constrain(void*, short);
// FUNCTION: SHH 0x10d67d50 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTTextMessageBoundHull@@@@QAX@Z
template TArray<TTextMessageBoundHull>& TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundHull>, TTextMessageBoundHull, TProperty_GroupInterface, TTextMessageBoundHull*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10d67db0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTTextMessageBoundHull@@QAXF@Z
template TTextMessageBoundHull& TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundHull>, TTextMessageBoundHull, TProperty_GroupInterface, TTextMessageBoundHull*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10d67e70 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TTextMessageBoundHull>, TTextMessageBoundHull, TProperty_GroupInterface, TTextMessageBoundHull*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10d69720 ??$rtti_cast@U?$TProperty_GroupList@UTTextMessageBoundData@@@@@@YAPAU?$TProperty_GroupList@UTTextMessageBoundData@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TTextMessageBoundData>* rtti_cast<TProperty_GroupList<TTextMessageBoundData> >(TRTTI*);
// FUNCTION: SHH 0x10d69790 ??$rtti_cast@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@@@YAPAU?$TProperty_GroupList@UTTextMessageBoundSector@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TTextMessageBoundSector>* rtti_cast<TProperty_GroupList<TTextMessageBoundSector> >(TRTTI*);
// FUNCTION: SHH 0x10d69800 ??$rtti_cast@U?$TProperty_GroupList@UTTextMessageBound@@@@@@YAPAU?$TProperty_GroupList@UTTextMessageBound@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TTextMessageBound>* rtti_cast<TProperty_GroupList<TTextMessageBound> >(TRTTI*);
// FUNCTION: SHH 0x10d69870 ??$rtti_cast@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@@@YAPAU?$TProperty_GroupList@UTTextMessageBoundHull@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TTextMessageBoundHull>* rtti_cast<TProperty_GroupList<TTextMessageBoundHull> >(TRTTI*);
// FUNCTION: SHH 0x10d67ef0 ??_E?$TProperty_GroupList@UTTextMessageBoundData@@@@UAEPAXI@Z

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10d62b00 ??0?$TArray@UTUIHelpButtonData@@@@QAE@XZ
template TArray<TUIHelpButtonData>::TArray();
// FUNCTION: SHH 0x10d62b80 ??1?$TArray@UTUIHelpButtonData@@@@UAE@XZ
template TArray<TUIHelpButtonData>::~TArray();
// FUNCTION: SHH 0x10d62c80 ?OnHeapSwitch@?$TArray@UTUIHelpButtonData@@@@UAEXXZ
template void TArray<TUIHelpButtonData>::OnHeapSwitch();
// FUNCTION: SHH 0x10d62cc0 ?OnHeapReset@?$TArray@UTUIHelpButtonData@@@@UAEXXZ
template void TArray<TUIHelpButtonData>::OnHeapReset();
// FUNCTION: SHH 0x10d62d90 ?Add@?$TArray@UTUIHelpButtonData@@@@QAEHABUTUIHelpButtonData@@@Z
template int TArray<TUIHelpButtonData>::Add(TUIHelpButtonData const&);
// FUNCTION: SHH 0x10d64290 ?Expand@?$TArray@UTUIHelpButtonData@@@@AAEXH@Z
template void TArray<TUIHelpButtonData>::Expand(int);
// FUNCTION: SHH 0x10d64330 ?MoveToNewBuffer@?$TArray@UTUIHelpButtonData@@@@AAEXXZ
template void TArray<TUIHelpButtonData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d64420 ??$Destroy@PAUTUIHelpButtonData@@@opt@@YAXPAUTUIHelpButtonData@@0@Z
template void opt::Destroy<TUIHelpButtonData*>(TUIHelpButtonData*, TUIHelpButtonData*);
// FUNCTION: SHH 0x10d69210 ?SetLength@?$TArray@UTTextMessageBound@@@@QAEXHABUTTextMessageBound@@@Z // The exception unwind funclet differs from retail.
template void TArray<TTextMessageBound>::SetLength(int, TTextMessageBound const&);
// FUNCTION: SHH 0x10d69470 ?MoveToNewBuffer@?$TArray@UTTextMessageBound@@@@AAEXXZ // The relocation or instruction sequence for moving the bound buffer still differs.
template void TArray<TTextMessageBound>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d694f0 ?SetAllocLength@?$TArray@UTUIHelpButtonData@@@@QAEXH@Z
template void TArray<TUIHelpButtonData>::SetAllocLength(int);
// FUNCTION: SHH 0x10d696d0 ?Allocate@?$TArray@UTUIHelpButtonData@@@@CAPAUTUIHelpButtonData@@H@Z
template TUIHelpButtonData* TArray<TUIHelpButtonData>::Allocate(int);
// FUNCTION: SHH 0x10d6a3d0 ?Erase@?$TArray@UTUIHelpButtonData@@@@QAEXPAUTUIHelpButtonData@@0@Z
template void TArray<TUIHelpButtonData>::Erase(TUIHelpButtonData*, TUIHelpButtonData*);
// FUNCTION: SHH 0x10d63120 ??_G?$TArray@UTUIHelpButtonData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d67fa0 ??_G?$TProperty_GroupList@UTTextMessageBoundSector@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d67fe0 ??_G?$TProperty_GroupList@UTTextMessageBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d682b0 ??_G?$TProperty_GroupList@UTTextMessageBoundHull@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d616d0 ??_EISilentHillTextMessageBound@@UAEPAXI@Z
// FUNCTION: SHH 0x10d61780 ??1TUIHelpButtonData@@QAE@XZ
// FUNCTION: SHH 0x10d618c0 ??_EISHTextMessageBoundManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10d6abc0 ??_E?$TScriptDefTemplate@UISilentHillTextMessageBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d6af60 ??_G?$TScriptDefTemplate@UISHTextMessageBoundManager@@@@UAEPAXI@Z

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10d62f50 ??$rtti_cast@UISilentHillTextMessageBound@@@@YAPAUISilentHillTextMessageBound@@PAUTRTTI@@@Z
template ISilentHillTextMessageBound* rtti_cast<ISilentHillTextMessageBound>(TRTTI*);
// FUNCTION: SHH 0x10d6a870 ?CreateInstance@?$TScriptDefTemplate@UISilentHillTextMessageBound@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillTextMessageBound>::CreateInstance();
// FUNCTION: SHH 0x10d6a9f0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillTextMessageBound@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillTextMessageBound>::GetTypeInfo();
// FUNCTION: SHH 0x10d6aa20 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillTextMessageBound@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillTextMessageBound>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d6ac10 ?CreateInstance@?$TScriptDefTemplate@UISHTextMessageBoundManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISHTextMessageBoundManager>::CreateInstance();
// FUNCTION: SHH 0x10d6ad90 ?GetTypeInfo@?$TScriptDefTemplate@UISHTextMessageBoundManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISHTextMessageBoundManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d6adc0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISHTextMessageBoundManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISHTextMessageBoundManager>::CreateDefaultInstance();

// FUNCTION: SHH 0x10d61970 ??1TTextMessageBoundSector@@QAE@XZ
// FUNCTION: SHH 0x10d61990 ??1TTextMessageBoundHull@@QAE@XZ
// FUNCTION: SHH 0x10d619b0 ??1TTextMessageBound@@QAE@XZ
// FUNCTION: SHH 0x10d63000 ??1TTextMessageBoundData@@QAE@XZ
// FUNCTION: SHH 0x10d67f30 ??4TTextMessageBoundData@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d68020 ??4TTextMessageBound@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d682f0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundData@@@@UTTextMessageBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d68330 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundSector@@@@UTTextMessageBoundSector@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d68370 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBound@@@@UTTextMessageBound@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d683b0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTextMessageBoundHull@@@@UTTextMessageBoundHull@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d69b20 ??$Move@PAUTTextMessageBoundData@@PAU1@@opt@@YAXPAUTTextMessageBoundData@@00@Z
// FUNCTION: SHH 0x10d69de0 ??$UninitializedCopy@PAUTTextMessageBoundHull@@PAU1@@opt@@YAXPAUTTextMessageBoundHull@@00@Z
// FUNCTION: SHH 0x10d69f70 ??$UninitializedCopy@PAUTTextMessageBoundSector@@PAU1@@opt@@YAXPAUTTextMessageBoundSector@@00@Z
// FUNCTION: SHH 0x10d6a300 ??$UninitializedCopy@PAUTTextMessageBound@@PAU1@@opt@@YAXPAUTTextMessageBound@@00@Z
// FUNCTION: SHH 0x10d6a4c0 ??$Move@PAUTUIHelpButtonData@@PAU1@@opt@@YAXPAUTUIHelpButtonData@@00@Z
// FUNCTION: SHH 0x10d6a5c0 ??$MoveOpt@PAUTTextMessageBoundHull@@PAU1@@detail@opt@@YAXPAUTTextMessageBoundHull@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10d6a690 ??$MoveOpt@PAUTTextMessageBoundSector@@PAU1@@detail@opt@@YAXPAUTTextMessageBoundSector@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10d6a760 ??$MoveOpt@PAUTTextMessageBound@@PAU1@@detail@opt@@YAXPAUTTextMessageBound@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10d63f60 ??$Prop_AddGrpList__@UTTextMessageBoundData@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTTextMessageBoundData@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TTextMessageBoundData, TScriptDef>(const char*, TArray<TTextMessageBoundData>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x10d64490 ??$Prop_AddGrpList__@UTTextMessageBoundSector@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTTextMessageBoundSector@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TTextMessageBoundSector, TScriptDef>(const char*, TArray<TTextMessageBoundSector>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x10d647b0 ??$Prop_AddGrpList__@UTTextMessageBound@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTTextMessageBound@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TTextMessageBound, TScriptDef>(const char*, TArray<TTextMessageBound>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x10d64bb0 ??$Prop_AddGrpList__@UTTextMessageBoundHull@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTTextMessageBoundHull@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TTextMessageBoundHull, TScriptDef>(const char*, TArray<TTextMessageBoundHull>&, short, unsigned short, const char*, int);

// Compiler-generated in this object:
// FUNCTION: SHH 0x10d64ed0 ??0TTextMessageBound@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10d651f0 ??0TBoundInfo@@QAE@ABU0@@Z
