#include "RenderAPI.h"
#include "SHV_IInvestigationFocusStates.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "SHV_IInvestigationFocus.h"
#include "IPickup.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "SHV_IInvestigationPuzCtlrBlockSlider.h"
#undef GetObject



TIDString IInvestigationFocusState_Inspect::m_idsAddToInventoryMsg = TIDStringLiteral("IDS_INVESTIGATION_INVITE_TAKE"); // GLOBAL: SHH 0x11def3a4
TIDString IInvestigationFocusState_Inspect::m_idsAddToInventoryMsg2 = TIDStringLiteral("IDS_INVESTIGATION_INVITE_TAKE_NOBACK"); // GLOBAL: SHH 0x11def38c
TIDString IInvestigationFocusState_Inspect::m_idsBackMsg = TIDStringLiteral("IDS_INVESTIGATION_INVITE_TAKE_BACK"); // GLOBAL: SHH 0x11def398




// Moves the item to the focus point, without turning it, and stops the player from picking it up in the normal
// way.
void IInvestigationFocusState::Init() // FUNCTION: SHH 0x10e74420
{
	if (m_pObject && m_pFP)
	{
		TMatrix4 mat = m_pObject->Mtx_GetWorld();
		mat.rl = m_pFP->Mtx_GetWorld().rl;
		m_pObject->Mtx_SetWorld(mat, true);
		IPickup* pPickup = rtti_cast<IPickup>(m_pObject.GetPtr());
		if (pPickup)
			pPickup->SetCanPickup(false);
	}
}
// Sets the item. For a weapon spawned at run time, uses another weapon of the same name if there is one.
void IInvestigationFocusState::SetObject(IObject* pObj) // FUNCTION: SHH 0x10e74510
{
	if (pObj && (pObj->id & 0x40000000))
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(pObj);
		if (pWeapon)
		{
			TString strName = pWeapon->m_name;
			TArray<IObject*> dList;
			TProximity prox;
			TGO::List_GetNearObject(dList, prox, IWeapon::GetClassScriptDef(), false, -1, true);
			for (int i = 0; i < dList.Length(); ++i)
			{
				IWeapon* pOther = rtti_cast<IWeapon>(dList[i]);
				if (pOther && pOther != pWeapon && strName == pOther->m_name)
					pObj = pOther;
			}
		}
	}
	m_pObject = pObj;
}
// Activates the focus points that this action makes available.
void IInvestigationFocusState::SendActivateFPTriggers() // FUNCTION: SHH 0x10e74720
{

	for (int i = 0; i < m_dSuccessActivateFPList.Length(); ++i)
		m_dSuccessActivateFPList.At(i)->Activate();
}
// Deactivates the focus points on the list. Also this one, if asked to or if all three lists are empty.
void IInvestigationFocusState::SendDeactivateFPTriggers() // FUNCTION: SHH 0x10e74780
{

	bool bDeactivateSelf = false;

	for (int i = 0; i < m_dSuccessDeactivateFPList.Length(); ++i)
	{
		if (m_dSuccessDeactivateFPList[i] == m_pFP)
			bDeactivateSelf = true;
		m_dSuccessDeactivateFPList.At(i)->Deactivate();
	}
	if ((m_bDeactivateSelf && !bDeactivateSelf) || (m_dSuccessTriggerList.Length() == 0 && m_dSuccessDeactivateFPList.Length() == 0 && m_dSuccessActivateFPList.Length() == 0))
		m_pFP->Deactivate();
}
// Triggers the objects on the success list, which can include the focus point itself.
void IInvestigationFocusState::SendSuccessTriggers() // FUNCTION: SHH 0x10e74880
{

	for (int i = 0; i < m_dSuccessTriggerList.Length(); ++i)
		if (m_dSuccessTriggerList.At(i) == m_pFP)
			m_pFP->Trigger();
		else
			m_pFP->SendTrigger(m_dSuccessTriggerList.At(i), false);
}
// Activates and deactivates the listed focus points and fires the success triggers.
void IInvestigationFocusState::SendAllTriggers() // FUNCTION: SHH 0x10e74950
{
	SendActivateFPTriggers();
	SendDeactivateFPTriggers();
	SendSuccessTriggers();
}




// Gives the additional objects a pulsing golden tint while the focus point is selected. They pulse together
// with the first one. The color parameter is not used.
void IInvestigationFocusState::HighlightAdditionalObjects(float elapsed, const TRGB& color) // FUNCTION: SHH 0x10e74990
{
	if (m_dBlurJitters.Length() != m_dAdditionalHighlightObjects.Length())

		for (int i = 0; i < m_dAdditionalHighlightObjects.Length(); ++i)

			m_dBlurJitters.Add(TBlurJitter());



	for (int i = 0; i < m_dAdditionalHighlightObjects.Length(); ++i)
	{
		TGMMesh* pMesh = m_dAdditionalHighlightObjects.At(i)->Mesh();
		if (pMesh)
		{

			if (!m_dBlurJitters[i].IsRunning())
			{
				m_dBlurJitters[i].Start(pMesh);
				m_dBlurJitters[i].AxisDepth(0.26f);
				if (i > 0)
				{
					TOnOffCycle onOffCycle = m_dBlurJitters[0].BlurOnOff();
					m_dBlurJitters[i].BlurOnOff(onOffCycle);
				}
			}

			m_dBlurJitters[i].Tick(elapsed);
		}
	}

}
// Does nothing.
void IInvestigationFocusState::Display_InvitationTID() // FUNCTION: SHH 0x10e74c00
{
}







// Does nothing.
void IInvestigationFocusState::Remove_InvitationTID() // FUNCTION: SHH 0x10e74c10
{
}







// Does nothing by default; place points override it.
void IInvestigationFocusState::Remove_AllMessageTIDs() // FUNCTION: SHH 0x10e74c20
{
}
// Draws links to the item and the focus points and objects on the lists. Weapons also become unpickable.
void IInvestigationFocusState::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e74c30
{
	for (int i = 0; i < m_dSuccessActivateFPList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(m_pFP, m_dSuccessActivateFPList[i].GetPtr(), TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));

	for (int i = 0; i < m_dSuccessDeactivateFPList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(m_pFP, m_dSuccessDeactivateFPList[i].GetPtr(), TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));

	for (int i = 0; i < m_dSuccessTriggerList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(m_pFP, m_dSuccessTriggerList[i].GetPtr(), TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));

	dList.Add(new TInstRenderDataLink(m_pFP, m_pObject.GetPtr(), TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_pObject.GetPtr());
	if (pWeapon)
		pWeapon->SetCanPickup(false);
}

















// Counts down the delay before the action, unless it is paused.
void IInvestigationFocusState::ProcessActionDelay(float elapsed) // FUNCTION: SHH 0x10e75490
{
	if (m_fDelayTimer > 0.0 && !m_bDelayPaused)
		m_fDelayTimer -= elapsed;
}


// Takes over the grid location that a puzzle gives this focus point; ignores any other message.
void IInvestigationFocusState::PuzzleControllerMessage(TPuzzleControllerMessage* pMessage) // FUNCTION: SHH 0x10e754e0
{
	TFocusPointGridLocationMessage* pLocation = rtti_cast<TFocusPointGridLocationMessage>(pMessage);
	if (pLocation)
		m_location = pLocation->m_location;
}

// FUNCTION: SHH 0x10e75e60 ??$rtti_cast@UTFocusPointGridLocationMessage@@@@YAPAUTFocusPointGridLocationMessage@@PAUTRTTI@@@Z
// Replaces the success triggers with a copy of the given list.
void IInvestigationFocusState::ReplicateTriggerList(TArray<IInstancePtr<IObject> >& dSrcTriggerList) // FUNCTION: SHH 0x10e75530
{
	m_dSuccessTriggerList.Clear();

	for (int i = 0; i < dSrcTriggerList.Length(); ++i)
		m_dSuccessTriggerList.Add(dSrcTriggerList.At(i));
}

#include "SHV_TBlurJitter.h"
// Saves or loads the item, the self-deactivation flag and the grid location.
bool IInvestigationFocusState::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e75590
{
	if (!aArchive.IsReading())
	{
		int objid = 0;
		if (m_pObject)
			objid = m_pObject->GetID();
		aArchive << objid;
	}
	else
	{
		int objid;
		aArchive << objid;
		m_pObject = TGO::GetObject(objid, true);
	}

	aArchive << m_bDeactivateSelf;
	aArchive << m_location;

	return !aArchive.errorMessage;
}

#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e75c10 ?Add@?$TArray@UTBlurJitter@@@@QAEHABUTBlurJitter@@@Z

// FUNCTION: SHH 0x10e76050 ?At@?$TArray@UTBlurJitter@@@@QAEAAUTBlurJitter@@H@Z

// FUNCTION: SHH 0x10e76150 ?Expand@?$TArray@UTBlurJitter@@@@AAEXH@Z

// FUNCTION: SHH 0x10e761f0 ?MoveToNewBuffer@?$TArray@UTBlurJitter@@@@AAEXXZ

// FUNCTION: SHH 0x10e76270 ?SetAllocLength@?$TArray@UTBlurJitter@@@@QAEXH@Z

// FUNCTION: SHH 0x10e763e0 ?Allocate@?$TArray@UTBlurJitter@@@@CAPAUTBlurJitter@@H@Z

// FUNCTION: SHH 0x10e76500 ?Erase@?$TArray@UTBlurJitter@@@@QAEXPAUTBlurJitter@@0@Z


// FUNCTION: SHH 0x10e75ed0 ??0TBlurJitter@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e76430 ??$UninitializedCopy@PAUTBlurJitter@@PAU1@@opt@@YAXPAUTBlurJitter@@00@Z
// FUNCTION: SHH 0x10e76610 ??$Move@PAUTBlurJitter@@PAU1@@opt@@YAXPAUTBlurJitter@@00@Z
// FUNCTION: SHH 0x10e766e0 ??4TBlurJitter@@QAEAAU0@ABU0@@Z
