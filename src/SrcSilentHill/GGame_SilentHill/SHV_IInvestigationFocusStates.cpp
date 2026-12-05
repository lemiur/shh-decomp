#include "SHV_IInvestigationFocusStates.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "SHV_IInvestigationFocus.h"
#include "IPickup.h"
#undef GetObject

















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

void IInvestigationFocusState::SendActivateFPTriggers() // FUNCTION: SHH 0x10e74720
{

	for (int i = 0; i < m_dSuccessActivateFPList.Length(); ++i)
		m_dSuccessActivateFPList.At(i)->Activate();
}

void IInvestigationFocusState::SendDeactivateFPTriggers() // STUB: SHH 0x10e74780 // retail evaluates At(i) before m_pFP but keeps the IInstancePtr operand in the first parameter slot; neither operator== overload gives both
{

	bool bDeactivateSelf = false;

	for (int i = 0; i < m_dSuccessDeactivateFPList.Length(); ++i)
	{
		if (m_pFP == m_dSuccessDeactivateFPList.At(i))
			bDeactivateSelf = true;
		m_dSuccessDeactivateFPList.At(i)->Deactivate();
	}
	if ((m_bDeactivateSelf && !bDeactivateSelf) || (m_dSuccessTriggerList.Length() == 0 && m_dSuccessDeactivateFPList.Length() == 0 && m_dSuccessActivateFPList.Length() == 0))
		m_pFP->Deactivate();
}

void IInvestigationFocusState::SendSuccessTriggers() // FUNCTION: SHH 0x10e74880
{

	for (int i = 0; i < m_dSuccessTriggerList.Length(); ++i)
		if (m_dSuccessTriggerList.At(i) == m_pFP)
			m_pFP->Trigger();
		else
			m_pFP->SendTrigger(m_dSuccessTriggerList.At(i), false);
}

void IInvestigationFocusState::SendAllTriggers() // FUNCTION: SHH 0x10e74950
{
	SendActivateFPTriggers();
	SendDeactivateFPTriggers();
	SendSuccessTriggers();
}






void IInvestigationFocusState::HighlightAdditionalObjects(float elapsed, const TRGB& color) // STUB: SHH 0x10e74990 // retail keeps the At(i) result in a temp before IsRunning (one extra slot); no plain spelling found
{
	if (m_dBlurJitters.Length() != m_dAdditionalHighlightObjects.Length())

		for (int i = 0; i < m_dAdditionalHighlightObjects.Length(); ++i)

			m_dBlurJitters.Add(TBlurJitter());



	for (int i = 0; i < m_dAdditionalHighlightObjects.Length(); ++i)
	{
		TGMMesh* pMesh = m_dAdditionalHighlightObjects.At(i)->Mesh();
		if (pMesh)
		{

			if (!m_dBlurJitters.At(i).IsRunning())
			{
				m_dBlurJitters.At(i).Start(pMesh);
				m_dBlurJitters.At(i).AxisDepth(0.26f);
				if (i > 0)
				{
					TOnOffCycle onOffCycle = m_dBlurJitters.At(0).BlurOnOff();
					m_dBlurJitters.At(i).BlurOnOff(onOffCycle);
				}
			}

			m_dBlurJitters.At(i).Tick(elapsed);
		}
	}

}

void IInvestigationFocusState::Display_InvitationTID() // FUNCTION: SHH 0x10e74c00
{
}








void IInvestigationFocusState::Remove_InvitationTID() // FUNCTION: SHH 0x10e74c10
{
}








void IInvestigationFocusState::Remove_AllMessageTIDs() // FUNCTION: SHH 0x10e74c20
{
}


















void IInvestigationFocusState::ProcessActionDelay(float elapsed) // FUNCTION: SHH 0x10e75490
{
	if (m_fDelayTimer > 0.0 && !m_bDelayPaused)
		m_fDelayTimer -= elapsed;
}



void IInvestigationFocusState::PuzzleControllerMessage(TPuzzleControllerMessage* pMessage) // FUNCTION: SHH 0x10e754e0
{
	TFocusPointGridLocationMessage* pLocation = rtti_cast<TFocusPointGridLocationMessage>(pMessage);
	if (pLocation)
		m_location = pLocation->m_location;
}

// FUNCTION: SHH 0x10e75e60 ??$rtti_cast@UTFocusPointGridLocationMessage@@@@YAPAUTFocusPointGridLocationMessage@@PAUTRTTI@@@Z

void IInvestigationFocusState::ReplicateTriggerList(TArray<IInstancePtr<IObject> >& dSrcTriggerList) // FUNCTION: SHH 0x10e75530
{
	m_dSuccessTriggerList.Clear();

	for (int i = 0; i < dSrcTriggerList.Length(); ++i)
		m_dSuccessTriggerList.Add(dSrcTriggerList.At(i));
}

#include "SHV_TBlurJitter.h"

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
template int TArray<TBlurJitter>::Add(TBlurJitter const&);
// FUNCTION: SHH 0x10e76050 ?At@?$TArray@UTBlurJitter@@@@QAEAAUTBlurJitter@@H@Z
template TBlurJitter& TArray<TBlurJitter>::At(int);
// FUNCTION: SHH 0x10e76150 ?Expand@?$TArray@UTBlurJitter@@@@AAEXH@Z
template void TArray<TBlurJitter>::Expand(int);
// FUNCTION: SHH 0x10e761f0 ?MoveToNewBuffer@?$TArray@UTBlurJitter@@@@AAEXXZ
template void TArray<TBlurJitter>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e76270 ?SetAllocLength@?$TArray@UTBlurJitter@@@@QAEXH@Z
template void TArray<TBlurJitter>::SetAllocLength(int);
// FUNCTION: SHH 0x10e763e0 ?Allocate@?$TArray@UTBlurJitter@@@@CAPAUTBlurJitter@@H@Z
template TBlurJitter* TArray<TBlurJitter>::Allocate(int);
// FUNCTION: SHH 0x10e76500 ?Erase@?$TArray@UTBlurJitter@@@@QAEXPAUTBlurJitter@@0@Z
template void TArray<TBlurJitter>::Erase(TBlurJitter*, TBlurJitter*);

// FUNCTION: SHH 0x10e75ed0 ??0TBlurJitter@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e76430 ??$UninitializedCopy@PAUTBlurJitter@@PAU1@@opt@@YAXPAUTBlurJitter@@00@Z
// FUNCTION: SHH 0x10e76610 ??$Move@PAUTBlurJitter@@PAU1@@opt@@YAXPAUTBlurJitter@@00@Z
// FUNCTION: SHH 0x10e766e0 ??4TBlurJitter@@QAEAAU0@ABU0@@Z
