#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "SHV_IInvestigationPuzCtlrWireSwap.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../../Slayer/Engine/eGraphics/material/RndTexture.h"
#include "StdFileName.h"
#include "StdSimple.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "InstanceManager.h"
#include "StdMathBound.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.hpp"
#include "SHV_IInvestigationFocus.h"
#include "SHV_IInvestigation.h"
#include "ICameraControl.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "IFXHandleManager.h"
#include "../../Slayer/Engine/eGraphics/particles/FXEventMapper.h"
#include "../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#undef FindResource
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_Texture.h"


void IInvestigationPuzzle_WireSwap::PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage) // FUNCTION: SHH 0x10e8c020
{
	TPuzzleWireSwapActionMessage* pActionMessage = rtti_cast<TPuzzleWireSwapActionMessage>(pMessage);
	if (pActionMessage)
	{
		pActionMessage->m_bStartActionDelay = true;


		if (!m_startLocation.IsValidLocation() && pActionMessage->m_location.IsValidLocation())
		{


			ASSERT(pActionMessage->m_location.GetYCoord() == 0);
			Log(TString("Starting Move - State (%d)", m_eMoveState));

			StartMove(pActionMessage->m_location);
		}
		else
		{
			if (pActionMessage->m_location.GetYCoord() != 1)
				return;

			Move(pActionMessage->m_location);
		}
	}

	TPuzzleWireSwapSwitchMessage* pSwitchMessage = rtti_cast<TPuzzleWireSwapSwitchMessage>(pMessage);
	if (pSwitchMessage)
		GetPuzzleControllerData()->m_nSwitchState = TXMLWireSwapPuzzleControllerData::SWITCH_TURN_ON;

	TWireSwapMessageUnhideWire* pUnhideWireMessage = rtti_cast<TWireSwapMessageUnhideWire>(pMessage);
	if (pUnhideWireMessage && GetPuzzleControllerData()->m_wires.Length() >= pUnhideWireMessage->nWireIdx)
	{
		TXMLWirePuzzleWireData* pWireData = &GetPuzzleControllerData()->m_wires[pUnhideWireMessage->nWireIdx - 1];
		if (pWireData)
		{
			pWireData->m_bHidden = false;
			pWireData->m_pMesh->AddToDefaultWorldRenderList(0);
		}
	}


}













void IInvestigationPuzzle_WireSwap::InitInLevel() // FUNCTION: SHH 0x10e8c380
{
	IInvestigationPuzzleController::InitInLevel();

	TFocusPointGridLocationMessage message;

	for (int i = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs().Length() - 1; i >= 0; --i)
	{
		message.m_location = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs()[i].GetLocation();
		if (message.m_location.GetYCoord() == 0)
		{
			GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs()[i].GetFocusPoint()->Activate();
		}
		else
		{
			GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs()[i].GetFocusPoint()->Deactivate();
		}
		GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs()[i].GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
	}

	for (int i = GetPuzzleControllerData()->m_wires.Length() - 1; i >= 0; --i)
	{
		TXMLWirePuzzleWireData& wire = GetPuzzleControllerData()->m_wires[i];
		if (wire.m_to.IsValidLocation())
		{
			int excludeVariation = GetPuzzleControllerData()->GetWireVariation(i);
			wire.m_pMesh = GetPuzzleControllerData()->GetMesh(MAbs(wire.m_from.GetXCoord() - wire.m_to.GetXCoord()), excludeVariation, wire.m_bHidden);
		}
		else
		{
			wire.m_pMesh = GetPuzzleControllerData()->GetMesh(-1, -1, wire.m_bHidden);
		}
		TMatrix4 worldMat;
		GetPuzzleControllerData()->GetMeshLocation(worldMat, wire.m_from, wire.m_to);
		wire.m_pMesh->Update_Base(worldMat, 1.0f, 1.0f, TVector::ZERO);
	}

	if (m_pWiringBox)
	{
		TMatrix4 worldMat = m_pWiringBox->Mtx_GetWorld();

		for (int i = GetPuzzleControllerData()->m_Connectors.Length() - 1; i >= 0; --i)
		{
			if (GetPuzzleControllerData()->m_Connectors[i].m_pMesh)
			{
				GetPuzzleControllerData()->m_Connectors[i].m_pMesh->Update_Base(worldMat, 1.0f, 1.0f, TVector::ZERO);
				GetPuzzleControllerData()->m_Connectors[i].m_pMesh->AddToDefaultWorldRenderList(0);
				GetPuzzleControllerData()->m_Connectors[i].m_pMesh->m_pModel->SetVisible(true);
			}
		}

		for (int i = GetPuzzleControllerData()->m_Lights.Length() - 1; i >= 0; --i)
		{
			if (GetPuzzleControllerData()->m_Lights[i].m_pOnMesh)
			{
				GetPuzzleControllerData()->m_Lights[i].m_pOnMesh->Update_Base(worldMat, 1.0f, 1.0f, TVector::ZERO);
				GetPuzzleControllerData()->m_Lights[i].m_pOnMesh->m_pModel->SetVisible(true);
			}
			if (GetPuzzleControllerData()->m_Lights[i].m_pOffMesh)
			{
				GetPuzzleControllerData()->m_Lights[i].m_pOffMesh->Update_Base(worldMat, 1.0f, 1.0f, TVector::ZERO);
				GetPuzzleControllerData()->m_Lights[i].m_pOffMesh->AddToDefaultWorldRenderList(0);
				GetPuzzleControllerData()->m_Lights[i].m_pOffMesh->m_pModel->SetVisible(true);
			}
		}

		if (GetPuzzleControllerData()->m_Switch.m_pOffMesh && GetPuzzleControllerData()->m_Switch.m_pOnMesh)
		{
			GetPuzzleControllerData()->m_Switch.m_pOffMesh->Update_Base(worldMat, 1.0f, 1.0f, TVector::ZERO);
			GetPuzzleControllerData()->m_Switch.m_pOnMesh->Update_Base(worldMat, 1.0f, 1.0f, TVector::ZERO);
			GetPuzzleControllerData()->HighlightSwitch(0.0f, false);
			GetPuzzleControllerData()->m_pSwithFPRef->GetFocusPoint()->Activate();
			message.m_location = GetPuzzleControllerData()->m_pSwithFPRef->GetLocation();
			GetPuzzleControllerData()->m_pSwithFPRef->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
		}
	}
}



bool IInvestigationPuzzle_WireSwap::StartMove(const TXML2DGridLocation& from) // FUNCTION: SHH 0x10e8cf80
{
	TXMLWirePuzzleWireData* wire = GetPuzzleControllerData()->GetWire(from);
	if (!wire)
		return false;


	ASSERT(wire && m_eMoveState == MOVE_STATE_WAITING);
	m_startLocation = from;
	m_eMoveState = MOVE_STATE_STARTED_MOVE;

	if (!wire->m_to.IsValidLocation())
	{
		wire->m_pMesh->m_pModel->SetVisible(false);
		GetPuzzleControllerData()->ReleaseMesh(wire->m_pMesh, -1);
		TXML2DGridLocation lowerLocStart(0, 1);
		wire->m_to = GetPuzzleControllerData()->GetFirstOpenLocation(lowerLocStart);
		if (wire->m_to.IsValidLocation())
		{
			int wireidx = GetPuzzleControllerData()->GetWireIndex(wire);
			int currentVariation = GetPuzzleControllerData()->GetWireVariation(wireidx);
			wire->m_pMesh = GetPuzzleControllerData()->GetMesh(MAbs(wire->m_from.GetXCoord() - wire->m_to.GetXCoord()), currentVariation, wire->m_bHidden);
		}
		else
		{
			wire->m_pMesh = GetPuzzleControllerData()->GetMesh(-1, -1, wire->m_bHidden);
		}
		TMatrix4 meshLocation;
		GetPuzzleControllerData()->GetMeshLocation(meshLocation, wire->m_from, wire->m_to);
		wire->m_pMesh->Update_Base(meshLocation, 1.0f, 1.0f, TVector::ZERO);
		wire->m_pMesh->m_pModel->SetVisible(true);
		if (GetPuzzleControllerData()->m_SndWireAttach.IsValid())
		{
			GetPuzzleControllerData()->m_SndWireAttach.Set3DPosition(m_pWiringBox->Mtx_GetWorld());
			GetPuzzleControllerData()->m_SndWireAttach.Play();
		}
	}
	m_startingLocationTo = wire->m_to;
	LastSwapFrom.SetInvalidLocation();
	LastSwapTo.SetInvalidLocation();
	GrabSnapshot();
	return true;
}



















void IInvestigationPuzzle_WireSwap::GrabSnapshot() // FUNCTION: SHH 0x10e8d550
{
	m_Snapshot.Clear();
	TXML2DGridLocation from;

	// Five wires start on the lower row.
	enum { NUM_WIRES = 5 };
	for (int i = 0; i < NUM_WIRES; ++i)
	{
		from.SetXCoord(i);

		from.SetYCoord(0);
		TXMLWirePuzzleWireData* pWire = GetPuzzleControllerData()->GetWire(from);
		m_Snapshot.Add(pWire->m_to);
	}
}
bool IInvestigationPuzzle_WireSwap::Swap(const TXML2DGridLocation& from, const TXML2DGridLocation& to) // STUB: SHH 0x10e8d5d0
{
	TXMLWirePuzzleWireData* pToWire = GetPuzzleControllerData()->GetWireByToLocation(to);
	TXMLWirePuzzleWireData* pFromWire = GetPuzzleControllerData()->GetWire(from);

	if (pFromWire->m_to == to)
	{
		return false;
	}

	if (to == m_startingLocationTo)
	{
		LastSwapFrom.SetInvalidLocation();
	}

	if (LastSwapFrom.IsValidLocation() && (!(LastSwapFrom == from) || !(LastSwapTo == to)))
	{
		TXML2DGridLocation undofrom = LastSwapFrom;
		TXML2DGridLocation undoto = m_startingLocationTo;
		LastSwapFrom.SetInvalidLocation();
		LastSwapTo.SetInvalidLocation();
		Swap(undofrom, undoto);
	}

	LastSwapFrom = pFromWire->m_from;
	LastSwapTo = pFromWire->m_to;

	if (pFromWire->m_to.IsValidLocation())
	{
		pFromWire->m_pMesh->m_pModel->SetVisible(false);
		GetPuzzleControllerData()->ReleaseMesh(pFromWire->m_pMesh, MAbs(pFromWire->m_to.GetXCoord() - pFromWire->m_from.GetXCoord()));
	}
	else
	{
		pFromWire->m_pMesh->m_pModel->SetVisible(false);
		GetPuzzleControllerData()->ReleaseMesh(pFromWire->m_pMesh, -1);
	}

	if (pToWire && !(pToWire->m_from == from))
	{
		pToWire->m_pMesh->m_pModel->SetVisible(false);
		GetPuzzleControllerData()->ReleaseMesh(pToWire->m_pMesh, MAbs(pToWire->m_to.GetXCoord() - pToWire->m_from.GetXCoord()));
		pToWire->m_to = pFromWire->m_to;
		if (pToWire->m_to.IsValidLocation())
		{
			pToWire->m_pMesh = GetPuzzleControllerData()->GetMesh(MAbs(pToWire->m_from.GetXCoord() - pToWire->m_to.GetXCoord()), -1, pToWire->m_bHidden);
		}
		else
		{
			pToWire->m_pMesh = GetPuzzleControllerData()->GetMesh(-1, -1, pToWire->m_bHidden);
		}
		TMatrix4 meshLocation;
		GetPuzzleControllerData()->GetMeshLocation(meshLocation, pToWire->m_from, pToWire->m_to);
		pToWire->m_pMesh->Update_Base(meshLocation, 1.0f, 1.0f, TVector::ZERO);
		pToWire->m_pMesh->m_pModel->SetVisible(true);
	}

	pFromWire->m_to = to;
	if (pFromWire->m_to.IsValidLocation())
	{
		pFromWire->m_pMesh = GetPuzzleControllerData()->GetMesh(MAbs(pFromWire->m_from.GetXCoord() - pFromWire->m_to.GetXCoord()), -1, pFromWire->m_bHidden);
	}
	else
	{
		pFromWire->m_pMesh = GetPuzzleControllerData()->GetMesh(-1, -1, pFromWire->m_bHidden);
	}
	TMatrix4 meshLocation;
	GetPuzzleControllerData()->GetMeshLocation(meshLocation, pFromWire->m_from, pFromWire->m_to);
	pFromWire->m_pMesh->Update_Base(meshLocation, 1.0f, 1.0f, TVector::ZERO);
	pFromWire->m_pMesh->m_pModel->SetVisible(true);

	if (GetPuzzleControllerData()->m_SndWireSwap.IsValid())
	{
		GetPuzzleControllerData()->m_SndWireSwap.Set3DPosition(m_pWiringBox->Mtx_GetWorld());
		GetPuzzleControllerData()->m_SndWireSwap.Play();
	}

	return true;
}











bool IInvestigationPuzzle_WireSwap::Move(const TXML2DGridLocation& to) // FUNCTION: SHH 0x10e8e250
{
	if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && m_eMoveState == MOVE_STATE_WAITING_FOR_MOVE)
	{
		IInvestigationFocusPoint* pFP = m_pInvestigation->GetActiveFocusPoint();
		TXML2DGridLocation location(0, 0);

		if (pFP)
		{
			location = pFP->GetState()->GetLocation();
			Swap(m_startLocation, location);
		}
	}



	m_eMoveState = MOVE_STATE_FADING_OUT_ALREADY_ATTACHED;
	return true;
}



bool IInvestigationPuzzle_WireSwap::ProcessMove(float elapsed) // FUNCTION: SHH 0x10e8e320
{
	if (!AMeshIsFading())
	{
		switch (m_eMoveState)
		{
		case MOVE_STATE_STARTED_MOVE:
		{
			TWireSwapMessageActionOver message;
			GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(m_startLocation)->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);

			GetPuzzleControllerData()->FlipFlopActiveFocusPoints();

			TXML2DGridLocation loc = GetPuzzleControllerData()->GetWire(m_startLocation)->m_to;
			if (!loc.IsValidLocation())
			{
				loc = m_startLocation;
				loc.SetYCoord(1);
			}

			if (loc.IsValidLocation())
			{
				IInvestigationFocusPoint* pFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(loc)->GetFocusPoint();
				m_pInvestigation->SelectNewFocus(pFP);
			}


			m_eMoveState = MOVE_STATE_INVITE_CONNECT;
		}
		break;

		case MOVE_STATE_FADING_OUT_ALREADY_ATTACHED:
			m_eMoveState = MOVE_STATE_FADING_IN_NEW_ATTACHED;
			break;

		case MOVE_STATE_FADING_IN_NEW_ATTACHED:
		{

			TWireSwapMessageActionOver message;
			TXMLWirePuzzleWireData* wire = GetPuzzleControllerData()->GetWire(m_startLocation);

			ASSERT(wire);

			GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(wire->m_to)->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
			SwitchToUpperConnectors();
		}
		break;
		}
	}



	return true;
}

bool IInvestigationPuzzle_WireSwap::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e8e5f0
{
	switch (input)
	{
	case INPUT_LSTICK_UP:
	case INPUT_LSTICK_DN:
	case INPUT_RSTICK_UP:
	case INPUT_RSTICK_DN:
		return true;

	case INPUT_ACTION:
	case INPUT_LSTICK_LT:
	case INPUT_LSTICK_RT:
	case INPUT_LDPAD_LT:
	case INPUT_LDPAD_RT:
	case INPUT_RSTICK_LT:
	case INPUT_RSTICK_RT:

		if (m_eMoveState == MOVE_STATE_WAITING || m_eMoveState == MOVE_STATE_WAITING_FOR_MOVE)
			return true;
		else
			return false;
		break;

	case INPUT_ACTION2:
		if (m_eMoveState == MOVE_STATE_WAITING)
			return true;
		else
			return false;
		break;

	case INPUT_BACK:


		if (m_eMoveState == MOVE_STATE_STARTED_MOVE || m_eMoveState == MOVE_STATE_WAITING_FOR_MOVE || m_eMoveState == MOVE_STATE_SWITCH_ON)
			return true;
		else
			return false;
		break;
	}

	return false;
}

bool IInvestigationPuzzle_WireSwap::DoesThisInputCauseAction(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e8e6c0
{
	switch (input)
	{
	case INPUT_ACTION2:
	case INPUT_ACTION:
	case INPUT_BACK:
	case INPUT_LSTICK_LT:
	case INPUT_LSTICK_RT:
	case INPUT_LDPAD_LT:
	case INPUT_LDPAD_RT:
	case INPUT_RSTICK_LT:
	case INPUT_RSTICK_RT:
		m_LastInput = input;
		return true;
	}

	return false;
}

void IInvestigationPuzzle_WireSwap::ActionStart() // FUNCTION: SHH 0x10e8e720
{
	switch (m_LastInput)
	{
	case INPUT_LSTICK_LT: case INPUT_LSTICK_RT: case INPUT_LDPAD_LT: case INPUT_LDPAD_RT: case INPUT_RSTICK_LT: case INPUT_RSTICK_RT:
		if (static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
			SelectNextConnector();
		break;
	case INPUT_ACTION:
	{
		if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && m_eMoveState == MOVE_STATE_WAITING)
		{
			float x, y;
			static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPos(x, y);
			float boundsMinX, boundsMaxX, boundsMinY, boundsMaxY;
			if (StrICmp("M11_Prison", IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr()) == 0)
			{
				boundsMinX = 0.273689f; boundsMaxX = 0.322733f; boundsMinY = 0.396564f; boundsMaxY = 0.540005f;
			}
			else
			{
				boundsMinX = 0.19842142f; boundsMaxX = 0.2502963f; boundsMinY = 0.37580356f; boundsMaxY = 0.53258067f;
			}
			if (x > boundsMinX && x < boundsMaxX && y > boundsMinY && y < boundsMaxY)
			{
				GetPuzzleControllerData()->m_nSwitchState = TXMLWireSwapPuzzleControllerData::SWITCH_TURN_ON;
				m_eMoveState = MOVE_STATE_SWITCH_ON;
				break;
			}
		}
		IInvestigationFocusPoint* pFP = m_pInvestigation->GetActiveFocusPoint();
		TXML2DGridLocation currentFPlocation = pFP->GetState()->GetLocation();
		if ((static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) || IsCursorInBounds(pFP))
		{
			switch (m_eMoveState)
			{
			case MOVE_STATE_WAITING:
				if (!m_startLocation.IsValidLocation() && currentFPlocation.IsValidLocation() && currentFPlocation.GetYCoord() == 0)
					StartMove(currentFPlocation);
				break;
			case MOVE_STATE_WAITING_FOR_MOVE:
				if (currentFPlocation.GetYCoord() == 1)
					Move(currentFPlocation);
				break;
			}
		}
		break;
	}
	case INPUT_ACTION2:
		GetPuzzleControllerData()->m_nSwitchState = TXMLWireSwapPuzzleControllerData::SWITCH_TURN_ON;
		m_eMoveState = MOVE_STATE_SWITCH_ON;
		break;
	case INPUT_BACK:
		m_eMoveState = MOVE_STATE_FADING_OUT_ALREADY_ATTACHED;
		DisplayActions();
		SwitchToUpperConnectors();
		break;
	}
}

void IInvestigationPuzzle_WireSwap::SelectNextConnector() // FUNCTION: SHH 0x10e8eaa0
{
	enum { INVESTIGATION_COMPONENT_ID = 0x24 };
	ICameraControl* pDefaultCamera = TGO::GetCameraManager()->FindDefaultCamera("Investigation");
	TCameraControlComponentBase* pCameraComponent = pDefaultCamera->FindComponent(INVESTIGATION_COMPONENT_ID);

	IInvestigationFocusPoint* pSelected = m_pInvestigation->GetActiveFocusPoint();
	TXML2DGridLocation location(0, 0);
	TXML2DGridLocation currentLocation;

	if (pSelected)
	{
		currentLocation = pSelected->GetState()->GetLocation();
		if (currentLocation.IsValidLocation())
		{
			TXML2DGridLocation newLocation = currentLocation;
			switch (m_LastInput)
			{
			case INPUT_LSTICK_LT:
			case INPUT_LDPAD_LT:
			case INPUT_RSTICK_LT:
				newLocation.x = currentLocation.x - 1;
				break;

			case INPUT_LSTICK_RT:
			case INPUT_LDPAD_RT:
			case INPUT_RSTICK_RT:
				newLocation.x = currentLocation.x + 1;
				break;
			}

			if (newLocation.IsValidLocation())
				location = newLocation;
			else
				return;
		}
	}

	if (location.IsValidLocation())
	{
		if (location.ValidateData(m_pXMLData->GetFocusPointGrid().GetGridXSize(), m_pXMLData->GetFocusPointGrid().GetGridYSize()))
		{
			m_ActionTimer = 0.0f;
			IInvestigationFocusPoint* pNextFocusPoint = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(location)->GetFocusPoint();
			m_pInvestigation->SelectNewFocus(pNextFocusPoint);
			m_ActionTimer = 0.1f;
			GetPuzzleControllerData()->HighlightSwitch(0.0f, false);

			if (m_eMoveState == MOVE_STATE_WAITING_FOR_MOVE)
				Swap(m_startLocation, location);
		}
	}
}









void IInvestigationPuzzle_WireSwap::SwitchToUpperConnectors() // FUNCTION: SHH 0x10e8ed40
{
	IInvestigationFocusPoint* pFP = m_pInvestigation->GetActiveFocusPoint();
	if (!pFP)
	{

		return;
	}

	TXML2DGridLocation location = pFP->GetState()->GetLocation();

	if (location.GetYCoord() == 1)
	{
		Log(TString("Toggling active focus point row to the top"));
		GetPuzzleControllerData()->FlipFlopActiveFocusPoints();
	}

	if (GetPuzzleControllerData()->m_nSwitchState == TXMLWireSwapPuzzleControllerData::SWITCH_ON || GetPuzzleControllerData()->m_nSwitchState == TXMLWireSwapPuzzleControllerData::SWITCH_TURN_ON)
	{
		GetPuzzleControllerData()->m_nSwitchState = TXMLWireSwapPuzzleControllerData::SWITCH_TURN_OFF;
		GetPuzzleControllerData()->HighlightLights();
		GetPuzzleControllerData()->HighlightSwitch(10.0f, false);
		GetPuzzleControllerData()->m_lightClickCounter = 0;
		GetPuzzleControllerData()->m_fSwitchtimer = 0.0f;
	}

	m_eMoveState = MOVE_STATE_DISPLAY_INVITE;

	if (m_startLocation.IsValidLocation() && m_startLocation.GetYCoord() == 1)
		m_startLocation.SetYCoord(0);

	TXML2DGridLocation loc = m_startLocation;
	if (loc.IsValidLocation())
	{
		IInvestigationFocusPoint* pNewFocus = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(loc)->GetFocusPoint();
		Log(TString("Selecting Location X(%d), Y(%d)", loc.GetXCoord(), loc.GetYCoord()));
		m_pInvestigation->SelectNewFocus(pNewFocus);
	}

	m_startLocation.SetInvalidLocation();
}












void IInvestigationPuzzle_WireSwap::ResetCurrentToUpperConnector() // FUNCTION: SHH 0x10e8f150
{
	IInvestigationFocusPoint* pFP = m_pInvestigation->GetActiveFocusPoint();
	if (!pFP)
	{

		return;
	}
	TXML2DGridLocation location = pFP->GetState()->GetLocation();
	switch (m_eMoveState)
	{
	case MOVE_STATE_DISPLAY_INVITE: case MOVE_STATE_WAITING:
		if (location.IsValidLocation() && location.GetYCoord() == 1)
			SwitchToUpperConnectors();
		break;
	}
}




void IInvestigationPuzzle_WireSwap::Tick(const TGTickParams& params) // STUB: SHH 0x10e8f250
{
	DisplayActions();
	if (m_eMoveState == MOVE_STATE_DISPLAY_INVITE)
		ResetCurrentToUpperConnector();
	if (m_pInvestigation == IInvestigation::GetActiveInvestigation())
		ProcessMove(params.elapsed);
	for (int i = GetPuzzleControllerData()->m_wires.Length() - 1; i >= 0; --i)
	{
		if (GetPuzzleControllerData()->m_wires[i].m_texture.IsPtrValid() && GetPuzzleControllerData()->m_wires[i].m_pMesh->m_pModel.IsResourceValid())
		{
			GetPuzzleControllerData()->m_wires[i].m_pMesh->m_pModel->VisualHint_Texture(GetPuzzleControllerData()->m_wires[i].m_texture, TResource<TRndMaterial>::Null, 0, false);
		}
	}
	IInvestigationPuzzleController::Tick(params);
	if (m_pInvestigation.GetPtr() && IInvestigation::GetActiveInvestigation() == m_pInvestigation)
	{
		IInvestigationFocusPoint* pFP = m_pInvestigation->GetActiveFocusPoint();
		if (pFP)
		{
			if (m_eMoveState != MOVE_STATE_SWITCH_ON)
			{
				TXMLFocusPointref* pRef = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(pFP);
				if (pRef)
				{
					GetPuzzleControllerData()->HighlightActiveConnector(params.elapsed, pRef->GetLocation());
				}
			}
			else
			{
				GetPuzzleControllerData()->HighlightSwitch(params.elapsed, true);
				GetPuzzleControllerData()->HighlightLights();
				if (GetPuzzleControllerData()->m_nSwitchState == TXMLWireSwapPuzzleControllerData::SWITCH_OFF)
					m_eMoveState = MOVE_STATE_DISPLAY_INVITE;
			}
		}
	}
	if (!IInvestigation::GetActiveInvestigation())
		IInvestigationPuzzleController::End();

}



























bool IInvestigationPuzzle_WireSwap::TestForSolution() // FUNCTION: SHH 0x10e8f620
{
	m_bSolved = GetPuzzleControllerData()->IsSolved();

	if (m_bSolved)
	{
		GetPuzzleControllerData()->PlaySuccessSound(m_pWiringBox->Mtx_GetWorld());


		for (int i = 0; i < m_dSwitchSuccessTriggerList.Length(); i++)
			SendTrigger(m_dSwitchSuccessTriggerList.At(i).GetPtr(), false);
	}
	else
	{
		GetPuzzleControllerData()->PlayFailSound(m_pWiringBox->Mtx_GetWorld());


		for (int i = 0; i < m_dSwitchFailTriggerList.Length(); i++)
			SendTrigger(m_dSwitchFailTriggerList.At(i).GetPtr(), false);
	}

	return m_bSolved;
}

IInvestigationPuzzle_WireSwap::IInvestigationPuzzle_WireSwap() : m_nDisplayState(0), m_ActionTimer(0.0f), m_pWiringBox(0), m_eMoveState(MOVE_STATE_DISPLAY_INVITE) // FUNCTION: SHH 0x10e8f7a0
{
	m_bTickAlways = true;
	m_pXMLData = new TXMLWireSwapPuzzleControllerData;
	m_startLocation.SetInvalidLocation();
	GetPuzzleControllerData()->SetFocusPointType(TYPE_PUZZLE_WIRE_SWAP);
	m_timerGroup = 16;
	unk331 = true;




}





























































bool IInvestigationPuzzle_WireSwap::IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint) // FUNCTION: SHH 0x10e8ff10 // Open. Verify the screen-bounds transform and cursor tests in the original-path build.
{
	TXMLWirePuzzleConnectorData* pConnector = 0;
	TXMLFocusPointref* pFocusPointRef = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(pFocusPoint);
	if (pFocusPointRef)
		pConnector = GetPuzzleControllerData()->GetConnector(pFocusPointRef->GetLocation());

	if (pConnector)
	{
		TBoundBox bounds;
		pConnector->m_pMesh->GetLocalBounds(0, bounds);
		bounds.m_vMin = pConnector->m_pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMin);
		bounds.m_vMax = pConnector->m_pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMax);
		TVector2 min;
		TVector2 max;
		ConvertToScreenBounds(bounds, min, max);
		float x, y;
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPosScreenSpace(x, y);
		if (x >= min.x && x < max.x && y >= min.y && y < max.y)
			return true;
	}
	return false;
}


void TXMLWirePuzzleMeshData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e90290 // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
{
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Attr("XDifference", m_xDifference);
}

void TXMLWirePuzzleMeshData::PreCacheDataFromXML() // STUB: SHH 0x10e902d0 // The filename slot and its unwind funclet differ from retail.
{
	TFileName file(m_meshName, LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(file, RESOURCETYPE_MODEL, 0);
}
void TXMLWirePuzzleMeshData::CreateXMLAssets() // STUB: SHH 0x10e90340 // The filename slot and its unwind funclet differ from retail.
{
	m_meshSpec.m_file.Set(m_meshName);
	TFileName file(m_meshSpec.m_file.GetFile(REMOVE_EXT), LOWERCASE);
	IStandard->base.pIF->pRes->Lock(file, RESOURCETYPE_MODEL, 0);
}

void TXMLWirePuzzleMeshData::Init() // FUNCTION: SHH 0x10e903c0
{
}







void TXMLWirePuzzleWireData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e903d0 // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
{
	f.XML_Attr("TextureName", m_textureName);
	f.XML_Attr("Hidden", m_bHidden);
	f.XML_Element("From", m_from, 0, "id");
	f.XML_Element("To", m_to, 0, "id");
	f.XML_Element("Solution", m_solution, 0, "id");
}

void TXMLWirePuzzleWireData::PreCacheDataFromXML() // FUNCTION: SHH 0x10e90460 // Open. The TFileName temporary layout and resource-manager call evaluation order still differ.
{
	TFileName file(m_textureName, LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(file, RESOURCETYPE_TEXTURE, 0);
}

void TXMLWirePuzzleWireData::CreateXMLAssets() // FUNCTION: SHH 0x10e904d0 // Open. Original-path relocation verification is pending.
{
	m_texture = TRndTexture::CreateFromAsset(*m_textureName);
}

void TXMLWirePuzzleWireData::Clear() // FUNCTION: SHH 0x10e90500 // Open. Original-path byte verification is pending.
{
	if (m_pMesh)
	{
		delete m_pMesh;
		m_pMesh = 0;
	}
}






TXMLWirePuzzleConnectorData::~TXMLWirePuzzleConnectorData() // FUNCTION: SHH 0x10e90550 // Open. Verify the virtual delete and member cleanup in the original-path build.
{
	delete m_pMesh;
	m_pMesh = 0;
}

void TXMLWirePuzzleConnectorData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e905f0
{
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Element("puzzles:Location", m_location, 0, "id");
}



void TXMLWirePuzzleConnectorData::PreCacheDataFromXML() // FUNCTION: SHH 0x10e90640 // Open. Original-path relocation verification is pending.
{
	TFileName file(m_meshName, LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(file, RESOURCETYPE_MODEL, 0);
}

void TXMLWirePuzzleConnectorData::CreateXMLAssets() // FUNCTION: SHH 0x10e906b0
{
	m_meshSpec.m_file.Set(m_meshName);
	if (IStandard->base.pIF->pRes->QueryResourceExists(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL))
	{
		m_pMesh = new TGMMesh;
		m_pMesh->Load(m_meshSpec);
	}
	else
	{
		m_pMesh = 0;
	}
}

void TXMLWirePuzzleConnectorData::Clear() // FUNCTION: SHH 0x10e907b0 // Open. Original-path byte verification is pending.
{
	if (m_pMesh)
	{
		delete m_pMesh;
		m_pMesh = 0;
	}
}






TXMLWirePuzzleOnOffData::~TXMLWirePuzzleOnOffData() // FUNCTION: SHH 0x10e90800
{
	Clear();
}

void TXMLWirePuzzleOnOffData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e908c0 // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
{
	f.XML_Attr("OnMeshName", m_meshNameOn);
	f.XML_Attr("OffMeshName", m_meshNameOff);
	f.XML_Attr("OnTextureName", m_OnTextureName);
	f.XML_Attr("OffTextureName", m_OffTextureName);
	f.XML_Element("AssociatedLocation", m_location, 0, "id");
}
void TXMLWirePuzzleOnOffData::PreCacheDataFromXML() // FUNCTION: SHH 0x10e90940
{
	IStandard->base.pIF->pRes->PreCache(m_meshNameOn, RESOURCETYPE_MODEL, 0);
	IStandard->base.pIF->pRes->PreCache(m_meshNameOff, RESOURCETYPE_MODEL, 0);
	IStandard->base.pIF->pRes->PreCache(m_OnTextureName, RESOURCETYPE_TEXTURE, 0);
	IStandard->base.pIF->pRes->PreCache(m_OffTextureName, RESOURCETYPE_TEXTURE, 0);
}

void TXMLWirePuzzleOnOffData::CreateXMLAssets() // FUNCTION: SHH 0x10e90a80
{
	m_meshSpec_On.m_file.Set(m_meshNameOn);
	m_meshSpec_Off.m_file.Set(m_meshNameOff);
	if (IStandard->base.pIF->pRes->QueryResourceExists(m_meshSpec_On.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL))
	{
		m_pOnMesh = new TGMMesh;
		m_pOnMesh->Load(m_meshSpec_On);
	}
	else
		m_pOnMesh = 0;
	if (IStandard->base.pIF->pRes->QueryResourceExists(m_meshSpec_Off.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL))
	{
		m_pOffMesh = new TGMMesh;
		m_pOffMesh->Load(m_meshSpec_Off);
	}
	else
		m_pOffMesh = 0;
	if (IStandard->base.pIF->pRes->QueryResourceExists(m_OnTextureName, RESOURCETYPE_TEXTURE))
	{
		m_OnTexture = IStandard->base.pIF->pRes->FindResource(TIDString(m_OnTextureName), RESOURCETYPE_TEXTURE);
		IStandard->base.pIF->Res()->Lock(m_OnTexture.m_pResBase, 0);
	}
	else
		m_OnTexture = 0;
	if (IStandard->base.pIF->pRes->QueryResourceExists(m_OffTextureName, RESOURCETYPE_TEXTURE))
	{
		m_OffTexture = IStandard->base.pIF->pRes->FindResource(TIDString(m_OffTextureName), RESOURCETYPE_TEXTURE);
		IStandard->base.pIF->Res()->Lock(m_OffTexture.m_pResBase, 0);
	}
	else
		m_OffTexture = 0;
}

void TXMLWirePuzzleOnOffData::Clear() // FUNCTION: SHH 0x10e90ef0 // Open. Original-path byte verification is pending.
{
	if (m_pOnMesh)
	{
		delete m_pOnMesh;
		m_pOnMesh = 0;
	}
	if (m_pOffMesh)
	{
		delete m_pOffMesh;
		m_pOffMesh = 0;
	}
}

void TXMLWireSwapPuzzleControllerData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e90f90
{
	TXMLPuzzleControllerData::XML_Serialize(f);
	f.XML_ElementList("MeshData", meshData);
	f.XML_ElementList("Wires", m_wires);
	f.XML_ElementList("Connectors", m_Connectors);
	f.XML_ElementList("Lights", m_Lights);
	f.XML_Element("Switch", m_Switch, 0, "id");
	f.XML_Attr("MeshFadeTime", m_meshFadeTime);
	f.XML_Element("HighlightColor", m_highlightColor, 0, "id");
	f.XML_Attr("SwitchOnTime", m_fSwitchOnTime);
	f.XML_Attr("WireAttachSound", m_wireAttachSound);
	f.XML_Attr("WireSwapSound", m_wireSwapSound);
	f.XML_Attr("LightOnSound", m_lightOnSound);
	f.XML_Attr("PowerOnSound", m_powerUpSound);
	f.XML_Attr("PowerFailSound", m_powerFailSound);
	f.XML_Attr("SwitchOnSound", m_SwitchOnSound);
	f.XML_Attr("SwitchOffSound", m_SwitchOffSound);
	f.XML_ChildValueList("SparkFXName", m_SparkFXIDs);
	if (f.XML_IsReading())
		ProcessMeshData(meshData);
}

void TXMLWireSwapPuzzleControllerData::PreCacheDataFromXML() // FUNCTION: SHH 0x10e91180
{
	for (int i = m_meshData.Length() - 1; i >= 0; --i)
	{
		for (int j = m_meshData[i].Length() - 1; j >= 0; --j)
			m_meshData[i][j].PreCacheDataFromXML();
	}
	for (int i = m_wires.Length() - 1; i >= 0; --i)
		m_wires[i].PreCacheDataFromXML();
	for (int i = m_Connectors.Length() - 1; i >= 0; --i)
		m_Connectors[i].PreCacheDataFromXML();
	for (int i = m_Lights.Length() - 1; i >= 0; --i)
		m_Lights[i].PreCacheDataFromXML();
	m_Switch.PreCacheDataFromXML();
	for (int i = 0; i < m_SparkFXIDs.Length(); ++i)
	{
		if (!IFXHandleManager::PreCacheEffect(m_SparkFXIDs[i]))
		{
			if (!TGO::RunningEditor())
				Warning(WARNING_FXArt, TString("Could not precache FX Event '%s'", m_SparkFXIDs[i].ToString().GetBufPtr()));
		}
	}
}

void TXMLWireSwapPuzzleControllerData::CreateXMLAssets() // FUNCTION: SHH 0x10e91450
{
	if (TGO::RunningEngine())
	{
		TXMLPuzzleControllerData::CreateXMLAssets();
		for (int i = m_meshData.Length() - 1; i >= 0; --i)
		{
			for (int j = m_meshData[i].Length() - 1; j >= 0; --j)
				m_meshData[i][j].CreateXMLAssets();
		}
		for (int i = m_wires.Length() - 1; i >= 0; --i)
			m_wires[i].CreateXMLAssets();
		for (int i = m_Connectors.Length() - 1; i >= 0; --i)
			m_Connectors[i].CreateXMLAssets();
		for (int i = m_Lights.Length() - 1; i >= 0; --i)
			m_Lights[i].CreateXMLAssets();
		m_Switch.CreateXMLAssets();
	}
	if (TGO::RunningEditor())
		TXMLPuzzleControllerData::CreateXMLAssets();
}































































































bool TXMLWireSwapPuzzleControllerData::Init() // FUNCTION: SHH 0x10e915e0
{
	if (TGO::RunningEngine())
	{
		if (!m_wireAttachSound.IsEmpty() && !m_SndWireAttach.Init(m_wireAttachSound))
			Warning(WARNING_Programming, TString("Wire attach Sound Failed Init"));
		if (!m_wireSwapSound.IsEmpty() && !m_SndWireSwap.Init(m_wireSwapSound))
			Warning(WARNING_Programming, TString("wire swap Sound Failed Init"));
		if (!m_lightOnSound.IsEmpty() && !m_SndLightOn.Init(m_lightOnSound))
			Warning(WARNING_Programming, TString("light on Sound Failed Init"));
		if (!m_powerUpSound.IsEmpty() && !m_SndPowerSuccess.Init(m_powerUpSound))
			Warning(WARNING_Programming, TString("power success Sound Failed Init"));
		if (!m_powerFailSound.IsEmpty() && !m_SndPowerFail.Init(m_powerFailSound))
			Warning(WARNING_Programming, TString("power fail Sound Failed Init"));
		if (!m_SwitchOnSound.IsEmpty() && !m_SndSwitchOn.Init(m_SwitchOnSound))
			Warning(WARNING_Programming, TString("switch on Sound Failed Init"));
		if (!m_SwitchOffSound.IsEmpty() && !m_SndSwitchOff.Init(m_SwitchOffSound))
			Warning(WARNING_Programming, TString("switch off Sound Failed Init"));
	}
	return true;
}

















































































































bool TXMLWireSwapPuzzleControllerData::CreateFocusPoints(IInvestigation* pInvestigationObject) // FUNCTION: SHH 0x10e91e10
{
	ASSERT(pInvestigationObject);
	bool bSuccess = m_focusPointGrid.CreateFocusPoints(m_eFocusPointType, pInvestigationObject);
	m_pSwithFPRef = new TXMLFocusPointref(-1, 0, TString("Switch"));
	bSuccess &= m_pSwithFPRef->CreateFocusPoints(TYPE_PUZZLE_WIRE_SWAP, pInvestigationObject, TMatrix4::IDENTITY);
	return bSuccess;
}

void TXMLWireSwapPuzzleControllerData::ProcessMeshData(const TArray<TXMLWirePuzzleMeshData>& meshData) // FUNCTION: SHH 0x10e92040
{
	for (int i = meshData.Length() - 1; i >= 0; --i)
	{
		int adjustedXDiff = meshData[i].m_xDifference + 1;
		if (m_meshData.Length() <= adjustedXDiff)
			m_meshData.SetLength(adjustedXDiff + 1, TArray<TXMLWirePuzzleMeshData>());
		m_meshData[adjustedXDiff].Add(meshData[i]);
	}
}

int TXMLWireSwapPuzzleControllerData::GetWireVariation(int wireindex) // FUNCTION: SHH 0x10e92130
{
	int xDifference;
	if (m_wires[wireindex].m_to.IsValidLocation())
		xDifference = MAbs(m_wires[wireindex].m_from.GetXCoord() - m_wires[wireindex].m_to.GetXCoord());
	else
		xDifference = -1;

	int adjustedXDifference = xDifference + 1;
	if (m_wires[wireindex].m_pMesh)
	{
		const char* szMeshName = m_wires[wireindex].m_pMesh->GetName();
		for (int i = 0; i < m_meshData[adjustedXDifference].Length(); ++i)
		{
			const char* szDataName = m_meshData[adjustedXDifference][i].m_meshName.GetBufPtr();
			if (StrICmp(szMeshName, szDataName) == 0)
				return i;
		}
	}
	return -1;
}


























TGMMesh* TXMLWireSwapPuzzleControllerData::GetMesh(int xDifference, int ExcludeVariation, bool bHidden) // FUNCTION: SHH 0x10e922d0
{
	m_dMeshPool.SetLength(m_meshData.Length(), TArray<TGMMesh*>());
	int adjustedXDifference = xDifference + 1;
	ASSERT(adjustedXDifference >= 0 && m_meshData[adjustedXDifference].Length() >= 0);

	int index = TGO::RandInt(m_meshData[adjustedXDifference].Length());
	if (ExcludeVariation != -1 && index == ExcludeVariation)
	{
		for (int i = 0; i < 5; ++i)
		{
			index = TGO::RandInt(m_meshData[adjustedXDifference].Length());
			if (index != ExcludeVariation)
				break;
		}
	}

	const char* meshName = m_meshData[adjustedXDifference][index].m_meshName.GetBufPtr();
	for (int i = m_dMeshPool[adjustedXDifference].Length() - 1; i >= 0; --i)
	{
		const char* szPoolMeshName = m_dMeshPool[adjustedXDifference][i]->m_pModel->GetName();
		if (StrICmp(szPoolMeshName, meshName) == 0)
		{
			TGMMesh* pMesh = m_dMeshPool[adjustedXDifference][i];
			m_dMeshPool[adjustedXDifference].Remove(i);
			return pMesh;
		}
	}

	TGMMesh* mesh = new TGMMesh;
	m_meshData[adjustedXDifference][index].m_meshSpec.m_file.Set(meshName);
	mesh->Load(m_meshData[adjustedXDifference][index].m_meshSpec);
	if (!bHidden)
		mesh->AddToDefaultWorldRenderList(0);
	return mesh;
}



void TXMLWireSwapPuzzleControllerData::ReleaseMesh(TGMMesh* finishedMesh, int xDifference) // FUNCTION: SHH 0x10e92690
{
	int adjustedXDifference = xDifference + 1;
	ASSERT(finishedMesh && adjustedXDifference >= 0);

	bool bValid = false;
	const char* szMeshName = finishedMesh->m_pModel->GetName();
	for (int i = m_meshData[adjustedXDifference].Length() - 1; i >= 0; --i)
	{
		const char* szDataName = m_meshData[adjustedXDifference][i].m_meshName.GetBufPtr();
		if (StrICmp(szMeshName, szDataName) == 0)
			bValid = true;
	}




	ASSERT(bValid);
	m_dMeshPool[adjustedXDifference].Add(finishedMesh);
}

void TXMLWireSwapPuzzleControllerData::GetMeshLocation(TMatrix4& dst, const TXML2DGridLocation& from, const TXML2DGridLocation& to) // FUNCTION: SHH 0x10e927d0
{
	if (to.IsValidLocation())
	{
		if (from.GetXCoord() > to.GetXCoord())
		{
			TMatrix4 rotationMod;
			Matrix4Construct(rotationMod, 0.0f, 3.14159265f, 0.0f, TVector(0.0f, 0.0f, 0.0f));
			Matrix4Mul(&dst, &rotationMod, &m_focusPointGrid.GetFocusPointRef(from)->GetFocusPoint()->Mtx_GetWorld());
		}
		else
		{
			dst = m_focusPointGrid.GetFocusPointRef(from)->GetFocusPoint()->Mtx_GetWorld();
		}
	}
	else
	{
		dst = m_focusPointGrid.GetFocusPointRef(from)->GetFocusPoint()->Mtx_GetWorld();
	}
}

bool TXMLWireSwapPuzzleControllerData::IsSolved() // FUNCTION: SHH 0x10e92c30
{
	bool bSolved = true;
	for (int i = m_wires.Length() - 1; i >= 0; --i)
	{
		if (!(m_wires[i].m_to == m_wires[i].m_solution))
		{
			bSolved = false;
			int nIndex = TGO::RandInt(m_SparkFXIDs.Length() - 1);
			TFXHandle* pFX = 0;
			pFX = IFXHandleManager::SpawnTransientEffect(m_SparkFXIDs[nIndex]);
			if (pFX)
			{
				TMatrix4 meshLocation;
				GetMeshLocation(meshLocation, m_wires[i].m_from, m_wires[i].m_to);
				pFX->SetPosition(meshLocation);
				pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
			}
		}
	}
	return bSolved;
}

void TXMLWireSwapPuzzleControllerData::HighlightActiveConnector(float fElapsed, const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e933c0
{
	for (int i = 0; i < m_Connectors.Length(); ++i)
	{
		if (m_Connectors[i].m_location == location)
		{
			if (!m_PieceBlurJitter.IsManagingMesh(m_Connectors[i].m_pMesh))
			{
				if (m_PieceBlurJitter.IsRunning())
					m_PieceBlurJitter.Stop();
				m_PieceBlurJitter.Start(m_Connectors[i].m_pMesh);
				m_PieceBlurJitter.AxisDepth(0.3f);
			}
			m_PieceBlurJitter.Tick(fElapsed);
		}
	}
}

TXMLWireSwapPuzzleControllerData::TXMLWireSwapPuzzleControllerData() // FUNCTION: SHH 0x10e96650
	: m_meshFadeTime(0.0f)
	, m_highlightColor(1.0f, 1.0f, 1.0f, 1.0f)
	, m_wireAttachSound("")
	, m_wireSwapSound("")
	, m_lightOnSound("")
	, m_powerUpSound("")
	, m_powerFailSound("")
	, m_SwitchOnSound("")
	, m_SwitchOffSound("")
	, unk344(false)
	, m_nSwitchState(SWITCH_START_OFF)
	, m_pSwithFPRef(0)
	, m_fSwitchtimer(0.0f)
	, m_fTotalSwitchTime(0.0f)
	, m_fSwitchOnTime(1.9f)
	, m_lightClickCounter(0)
{
}

TXMLWireSwapPuzzleControllerData::~TXMLWireSwapPuzzleControllerData() // FUNCTION: SHH 0x10e92f20
{
	if (TGO::RunningEditor())
		return;
	for (int i = m_dMeshPool.Length() - 1; i >= 0; --i)
	{
		for (int j = m_dMeshPool[i].Length() - 1; j >= 0; --j)
		{
			delete m_dMeshPool[i][j];
			m_dMeshPool[i][j] = 0;
		}
	}
	for (int i = m_wires.Length() - 1; i >= 0; --i)
	{
		delete m_wires[i].m_pMesh;
		m_wires[i].m_pMesh = 0;
	}
	delete m_pSwithFPRef;
	m_pSwithFPRef = 0;
	Clear();
}

void TXMLWireSwapPuzzleControllerData::HighlightSwitch(float elapsed, bool bHighlight) // FUNCTION: SHH 0x10e93540
{
	TGMMesh* pMesh = 0;
	int solutionCount;
	if (!m_Switch.m_pOffMesh || !m_Switch.m_pOffMesh->m_pModel.IsResourceValid())
		return;
	if (!m_Switch.m_pOnMesh || !m_Switch.m_pOnMesh->m_pModel.IsResourceValid())
		return;

	switch (m_nSwitchState)
	{
	case SWITCH_START_OFF:
		pMesh = m_Switch.m_pOffMesh;
		pMesh->AddToDefaultWorldRenderList(0);
		break;
	case SWITCH_OFF:
		pMesh = m_Switch.m_pOffMesh;
		break;
	case SWITCH_ON:
		pMesh = m_Switch.m_pOnMesh;
		if (m_fSwitchtimer > m_fTotalSwitchTime)
		{
			m_fSwitchtimer = 0.0f;
			m_nSwitchState = SWITCH_TURN_OFF;
			TWireSwapMessageActionOver msg;
			m_pSwithFPRef->GetFocusPoint()->GetState()->PuzzleControllerMessage(&msg);
		}
		else
		{
			m_fSwitchtimer += elapsed;
		}
		break;
	case SWITCH_TURN_OFF:
		{
			TWireSwapMessageTestSolution msg;
			m_pSwithFPRef->GetFocusPoint()->GetState()->PuzzleControllerMessage(&msg);
			unk344 = msg.unk4;
		}
		if (!unk344)
		{
			if (m_SndSwitchOff.IsValid())
			{
				m_SndSwitchOff.Set3DPosition(m_pSwithFPRef->GetFocusPoint()->Mtx_GetWorld());
				m_SndSwitchOff.Play();
			}
			if (m_Switch.m_pOnMesh)
				m_Switch.m_pOnMesh->RemoveFromDefaultWorldRenderList();
			pMesh = m_Switch.m_pOffMesh;
			if (pMesh)
				pMesh->AddToDefaultWorldRenderList(0);
		}
		m_nSwitchState = SWITCH_OFF;
		break;
	case SWITCH_TURN_ON:
		if (m_SndSwitchOn.IsValid())
		{
			m_SndSwitchOn.Set3DPosition(m_pSwithFPRef->GetFocusPoint()->Mtx_GetWorld());
			m_SndSwitchOn.Play();
		}
		solutionCount = GetSolutionCount();
		m_fTotalSwitchTime = (m_fSwitchOnTime / 5.0) * (float)(solutionCount + 1);
		if (m_Switch.m_pOffMesh)
			m_Switch.m_pOffMesh->RemoveFromDefaultWorldRenderList();
		pMesh = m_Switch.m_pOnMesh;
		if (pMesh)
			pMesh->AddToDefaultWorldRenderList(0);
		m_nSwitchState = SWITCH_ON;
		break;
	}

	if (bHighlight && pMesh)
		pMesh->m_pModel->VisualHint_Tint(1.0f, m_highlightColor, TRGBA(0.0f, 0.0f, 0.0f, 0.0f), false);
}

void TXMLWireSwapPuzzleControllerData::HighlightLights() // FUNCTION: SHH 0x10e939c0
{
	TGMMesh* pMesh = 0;
	int nSolutions = GetSolutionCount();
	int nLights = m_Lights.Length();
	float timeRatio = m_fSwitchtimer * (1.0f / (m_fTotalSwitchTime * 0.8f));
	float lightLimit = timeRatio * (float)nLights;
	int count = 0;

	for (int i = 0; i < nLights; ++i)
	{
		int idx = nLights - 1 - i;
		switch (m_nSwitchState)
		{
		case SWITCH_START_OFF:
			pMesh = m_Lights[idx].m_pOffMesh;
			if (pMesh && pMesh->m_pModel.IsPtrValid())
				pMesh->AddToDefaultWorldRenderList(0);
			break;
		case SWITCH_OFF:
			if (!unk344)
				break;
			nSolutions = nLights;
			lightLimit = (float)nLights;
		case SWITCH_ON:
			if (i < nSolutions && (float)i <= lightLimit)
			{
				++count;
				if (count > m_lightClickCounter)
				{
					if (m_SndLightOn.IsValid())
					{
						m_SndLightOn.Set3DPosition(m_pSwithFPRef->GetFocusPoint()->Mtx_GetWorld());
						m_SndLightOn.Play();
					}
					++m_lightClickCounter;
				}
				if (m_Lights[idx].m_pOffMesh)
					m_Lights[idx].m_pOffMesh->RemoveFromDefaultWorldRenderList();
				pMesh = m_Lights[idx].m_pOnMesh;
				if (pMesh && pMesh->m_pModel.IsPtrValid())
					pMesh->AddToDefaultWorldRenderList(0);
			}
			break;
		case SWITCH_TURN_OFF:
			if (!unk344)
			{
				if (m_Lights[idx].m_pOnMesh)
					m_Lights[idx].m_pOnMesh->RemoveFromDefaultWorldRenderList();
				pMesh = m_Lights[idx].m_pOffMesh;
				if (pMesh)
					pMesh->AddToDefaultWorldRenderList(0);
			}
			break;
		case SWITCH_TURN_ON:
			m_lightClickCounter = 0;
			break;
		}
	}
}

// FUNCTION: SHH 0x10e96b50 ??_GTXMLWireSwapPuzzleControllerData@@UAEPAXI@Z
// FUNCTION: SHH 0x10e96c50 ?GetTypeInfo@TWireSwapMessageTestSolution@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e96c80 ?IsTypeOf@TWireSwapMessageTestSolution@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e96d00 ?GetParentTypeInfo@TWireSwapMessageTestSolution@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e96d30 ?GetTypeName@TWireSwapMessageTestSolution@@UAEPBDXZ
// FUNCTION: SHH 0x10e96d50 ??1TWireSwapMessageTestSolution@@UAE@XZ
// FUNCTION: SHH 0x10e96d70 ??_GTWireSwapMessageTestSolution@@UAEPAXI@Z









// FUNCTION: SHH 0x10e97e90 ??0?$TArray@U?$TArray@PAUTGMMesh@@@@@@QAE@XZ
// FUNCTION: SHH 0x10e97f10 ??1?$TArray@U?$TArray@PAUTGMMesh@@@@@@UAE@XZ
// FUNCTION: SHH 0x10e98040 ?OnHeapSwitch@?$TArray@U?$TArray@PAUTGMMesh@@@@@@UAEXXZ
// FUNCTION: SHH 0x10e98080 ?OnHeapReset@?$TArray@U?$TArray@PAUTGMMesh@@@@@@UAEXXZ
// FUNCTION: SHH 0x10e98180 ?SetLength@?$TArray@U?$TArray@PAUTGMMesh@@@@@@QAEXHABU?$TArray@PAUTGMMesh@@@@@Z
// FUNCTION: SHH 0x10e992c0 ?Remove@?$TArray@PAUTGMMesh@@@@QAE_NH@Z
// FUNCTION: SHH 0x10e995b0 ??_G?$TArray@U?$TArray@PAUTGMMesh@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e9a170 ?At@?$TArray@U?$TArray@PAUTGMMesh@@@@@@QAEAAU?$TArray@PAUTGMMesh@@@@H@Z
// FUNCTION: SHH 0x10e9a260 ?Erase@?$TArray@U?$TArray@PAUTGMMesh@@@@@@QAEXPAU?$TArray@PAUTGMMesh@@@@0@Z
// FUNCTION: SHH 0x10e9a380 ?Expand@?$TArray@U?$TArray@PAUTGMMesh@@@@@@AAEXH@Z
// FUNCTION: SHH 0x10e9a420 ??0?$TArray@PAUTGMMesh@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e9c7c0 ?SetAllocLength@?$TArray@U?$TArray@PAUTGMMesh@@@@@@QAEXH@Z
// FUNCTION: SHH 0x10e9e170 ?Allocate@?$TArray@U?$TArray@PAUTGMMesh@@@@@@CAPAU?$TArray@PAUTGMMesh@@@@H@Z
// FUNCTION: SHH 0x10e9e350 ?Reset@?$TArray@PAUTGMMesh@@@@QAEXXZ
// FUNCTION: SHH 0x10e9e400 ??$Add@PBQAUTGMMesh@@@?$TArray@PAUTGMMesh@@@@QAEXPBQAUTGMMesh@@0@Z

template TArray<TArray<TGMMesh*> >::TArray();
template TArray<TArray<TGMMesh*> >::~TArray();
template void TArray<TArray<TGMMesh*> >::OnHeapSwitch();
template void TArray<TArray<TGMMesh*> >::OnHeapReset();
template void TArray<TArray<TGMMesh*> >::SetLength(int, TArray<TGMMesh*> const&);
template bool TArray<TGMMesh*>::Remove(int);
template TArray<TGMMesh*>& TArray<TArray<TGMMesh*> >::At(int);
template void TArray<TArray<TGMMesh*> >::Erase(TArray<TGMMesh*>*, TArray<TGMMesh*>*);
template void TArray<TArray<TGMMesh*> >::Expand(int);
template TArray<TGMMesh*>::TArray(TArray<TGMMesh*> const&);
template void TArray<TArray<TGMMesh*> >::SetAllocLength(int);
template TArray<TGMMesh*>* TArray<TArray<TGMMesh*> >::Allocate(int);
template void TArray<TGMMesh*>::Reset();
template void TArray<TGMMesh*>::Add<TGMMesh* const*>(TGMMesh* const*, TGMMesh* const*);
// FUNCTION: SHH 0x10e97160 ??0?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@QAE@XZ
template TArray<TArray<TXMLWirePuzzleMeshData> >::TArray();
// FUNCTION: SHH 0x10e971e0 ??1?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@UAE@XZ
template TArray<TArray<TXMLWirePuzzleMeshData> >::~TArray();
// FUNCTION: SHH 0x10e97310 ?Clear@?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@QAEXXZ
template void TArray<TArray<TXMLWirePuzzleMeshData> >::Clear();
// FUNCTION: SHH 0x10e973d0 ?OnHeapSwitch@?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@UAEXXZ
template void TArray<TArray<TXMLWirePuzzleMeshData> >::OnHeapSwitch();
// FUNCTION: SHH 0x10e97410 ?OnHeapReset@?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@UAEXXZ
template void TArray<TArray<TXMLWirePuzzleMeshData> >::OnHeapReset();
// FUNCTION: SHH 0x10e97510 ?SetLength@?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@QAEXHABU?$TArray@UTXMLWirePuzzleMeshData@@@@@Z
template void TArray<TArray<TXMLWirePuzzleMeshData> >::SetLength(int, TArray<TXMLWirePuzzleMeshData> const&);
// FUNCTION: SHH 0x10e982c0 ??0?$TArray@UTXMLWirePuzzleMeshData@@@@QAE@XZ
template TArray<TXMLWirePuzzleMeshData>::TArray();
// FUNCTION: SHH 0x10e98340 ??1?$TArray@UTXMLWirePuzzleMeshData@@@@UAE@XZ
template TArray<TXMLWirePuzzleMeshData>::~TArray();
// FUNCTION: SHH 0x10e98440 ?OnHeapSwitch@?$TArray@UTXMLWirePuzzleMeshData@@@@UAEXXZ
template void TArray<TXMLWirePuzzleMeshData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e98480 ?OnHeapReset@?$TArray@UTXMLWirePuzzleMeshData@@@@UAEXXZ
template void TArray<TXMLWirePuzzleMeshData>::OnHeapReset();
// FUNCTION: SHH 0x10e996b0 ?At@?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@QAEAAU?$TArray@UTXMLWirePuzzleMeshData@@@@H@Z
template TArray<TXMLWirePuzzleMeshData>& TArray<TArray<TXMLWirePuzzleMeshData> >::At(int);
// FUNCTION: SHH 0x10e997a0 ?Erase@?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@QAEXPAU?$TArray@UTXMLWirePuzzleMeshData@@@@0@Z
template void TArray<TArray<TXMLWirePuzzleMeshData> >::Erase(TArray<TXMLWirePuzzleMeshData>*, TArray<TXMLWirePuzzleMeshData>*);
// FUNCTION: SHH 0x10e998c0 ?Expand@?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@AAEXH@Z
template void TArray<TArray<TXMLWirePuzzleMeshData> >::Expand(int);
// FUNCTION: SHH 0x10e99960 ??0?$TArray@UTXMLWirePuzzleMeshData@@@@QAE@ABU0@@Z
template TArray<TXMLWirePuzzleMeshData>::TArray(TArray<TXMLWirePuzzleMeshData> const&);
// FUNCTION: SHH 0x10e99a30 ?At@?$TArray@UTXMLWirePuzzleMeshData@@@@QAEAAUTXMLWirePuzzleMeshData@@H@Z
template TXMLWirePuzzleMeshData& TArray<TXMLWirePuzzleMeshData>::At(int);
// FUNCTION: SHH 0x10e99b20 ?At@?$TArray@UTXMLWirePuzzleMeshData@@@@QBEABUTXMLWirePuzzleMeshData@@H@Z
template TXMLWirePuzzleMeshData const& TArray<TXMLWirePuzzleMeshData>::At(int)const ;
// FUNCTION: SHH 0x10e99c10 ?Expand@?$TArray@UTXMLWirePuzzleMeshData@@@@AAEXH@Z
template void TArray<TXMLWirePuzzleMeshData>::Expand(int);
// FUNCTION: SHH 0x10e99cb0 ?MoveToNewBuffer@?$TArray@UTXMLWirePuzzleMeshData@@@@AAEXXZ
template void TArray<TXMLWirePuzzleMeshData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e9a4f0 ??$Destroy@PAUTXMLWirePuzzleMeshData@@@opt@@YAXPAUTXMLWirePuzzleMeshData@@0@Z
template void opt::Destroy<TXMLWirePuzzleMeshData*>(TXMLWirePuzzleMeshData*, TXMLWirePuzzleMeshData*);
// FUNCTION: SHH 0x10e9bda0 ?SetAllocLength@?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@QAEXH@Z
template void TArray<TArray<TXMLWirePuzzleMeshData> >::SetAllocLength(int);
// FUNCTION: SHH 0x10e9bfe0 ?SetLength@?$TArray@UTXMLWirePuzzleMeshData@@@@QAEXHABUTXMLWirePuzzleMeshData@@@Z
template void TArray<TXMLWirePuzzleMeshData>::SetLength(int, TXMLWirePuzzleMeshData const&);
// FUNCTION: SHH 0x10e9c3a0 ?Allocate@?$TArray@UTXMLWirePuzzleMeshData@@@@CAPAUTXMLWirePuzzleMeshData@@H@Z
template TXMLWirePuzzleMeshData* TArray<TXMLWirePuzzleMeshData>::Allocate(int);
// FUNCTION: SHH 0x10e9cdb0 ?Allocate@?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@CAPAU?$TArray@UTXMLWirePuzzleMeshData@@@@H@Z
template TArray<TXMLWirePuzzleMeshData>* TArray<TArray<TXMLWirePuzzleMeshData> >::Allocate(int);
// FUNCTION: SHH 0x10e9ce00 ??$UninitializedCopy@PAU?$TArray@UTXMLWirePuzzleMeshData@@@@PAU1@@opt@@YAXPAU?$TArray@UTXMLWirePuzzleMeshData@@@@00@Z
template void opt::UninitializedCopy<TArray<TXMLWirePuzzleMeshData>*, TArray<TXMLWirePuzzleMeshData>*>(TArray<TXMLWirePuzzleMeshData>*, TArray<TXMLWirePuzzleMeshData>*, TArray<TXMLWirePuzzleMeshData>*);
// FUNCTION: SHH 0x10e9cec0 ??$Move@PAU?$TArray@UTXMLWirePuzzleMeshData@@@@PAU1@@opt@@YAXPAU?$TArray@UTXMLWirePuzzleMeshData@@@@00@Z
template void opt::Move<TArray<TXMLWirePuzzleMeshData>*, TArray<TXMLWirePuzzleMeshData>*>(TArray<TXMLWirePuzzleMeshData>*, TArray<TXMLWirePuzzleMeshData>*, TArray<TXMLWirePuzzleMeshData>*);
// FUNCTION: SHH 0x10e9cf90 ?Reset@?$TArray@UTXMLWirePuzzleMeshData@@@@QAEXXZ
template void TArray<TXMLWirePuzzleMeshData>::Reset();
// FUNCTION: SHH 0x10e9d140 ??$Add@PBUTXMLWirePuzzleMeshData@@@?$TArray@UTXMLWirePuzzleMeshData@@@@QAEXPBUTXMLWirePuzzleMeshData@@0@Z
template void TArray<TXMLWirePuzzleMeshData>::Add<TXMLWirePuzzleMeshData const*>(TXMLWirePuzzleMeshData const*, TXMLWirePuzzleMeshData const*);
// FUNCTION: SHH 0x10e994b0 ??_E?$TArray@U?$TArray@UTXMLWirePuzzleMeshData@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e995f0 ??_E?$TArray@UTXMLWirePuzzleMeshData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e9c160 ?Add@?$TArray@UTXMLWirePuzzleMeshData@@@@QAEXABU1@@Z
template void TArray<TXMLWirePuzzleMeshData>::Add(TArray<TXMLWirePuzzleMeshData> const&);
// FUNCTION: SHH 0x10e9ca00 ?Add@?$TArray@PAUTGMMesh@@@@QAEXABU1@@Z
template void TArray<TGMMesh*>::Add(TArray<TGMMesh*> const&);
// FUNCTION: SHH 0x10e9bf00 ??4?$TArray@UTXMLWirePuzzleMeshData@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLWirePuzzleMeshData>& TArray<TXMLWirePuzzleMeshData>::operator=(TArray<TXMLWirePuzzleMeshData> const&);
// FUNCTION: SHH 0x10e9c920 ??4?$TArray@PAUTGMMesh@@@@QAEAAU0@ABU0@@Z
template TArray<TGMMesh*>& TArray<TGMMesh*>::operator=(TArray<TGMMesh*> const&);
// FUNCTION: SHH 0x10e9a950 ??$XML_ElementList@UTXMLWirePuzzleMeshData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleMeshData@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLWirePuzzleMeshData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleMeshData>&, int);

// FUNCTION: SHH 0x10e97650 ??0?$TArray@UTXMLWirePuzzleWireData@@@@QAE@XZ
template TArray<TXMLWirePuzzleWireData>::TArray();
// FUNCTION: SHH 0x10e976d0 ??1?$TArray@UTXMLWirePuzzleWireData@@@@UAE@XZ
template TArray<TXMLWirePuzzleWireData>::~TArray();
// FUNCTION: SHH 0x10e977d0 ?Clear@?$TArray@UTXMLWirePuzzleWireData@@@@QAEXXZ
template void TArray<TXMLWirePuzzleWireData>::Clear();
// FUNCTION: SHH 0x10e97860 ?OnHeapSwitch@?$TArray@UTXMLWirePuzzleWireData@@@@UAEXXZ
template void TArray<TXMLWirePuzzleWireData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e978a0 ?OnHeapReset@?$TArray@UTXMLWirePuzzleWireData@@@@UAEXXZ
template void TArray<TXMLWirePuzzleWireData>::OnHeapReset();
// FUNCTION: SHH 0x10e97970 ??0?$TArray@UTXMLWirePuzzleConnectorData@@@@QAE@XZ
template TArray<TXMLWirePuzzleConnectorData>::TArray();
// FUNCTION: SHH 0x10e979f0 ??1?$TArray@UTXMLWirePuzzleConnectorData@@@@UAE@XZ
template TArray<TXMLWirePuzzleConnectorData>::~TArray();
// FUNCTION: SHH 0x10e97af0 ?OnHeapSwitch@?$TArray@UTXMLWirePuzzleConnectorData@@@@UAEXXZ
template void TArray<TXMLWirePuzzleConnectorData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e97b30 ?OnHeapReset@?$TArray@UTXMLWirePuzzleConnectorData@@@@UAEXXZ
template void TArray<TXMLWirePuzzleConnectorData>::OnHeapReset();
// FUNCTION: SHH 0x10e97c00 ??0?$TArray@UTXMLWirePuzzleOnOffData@@@@QAE@XZ
template TArray<TXMLWirePuzzleOnOffData>::TArray();
// FUNCTION: SHH 0x10e97c80 ??1?$TArray@UTXMLWirePuzzleOnOffData@@@@UAE@XZ
template TArray<TXMLWirePuzzleOnOffData>::~TArray();
// FUNCTION: SHH 0x10e97d80 ?OnHeapSwitch@?$TArray@UTXMLWirePuzzleOnOffData@@@@UAEXXZ
template void TArray<TXMLWirePuzzleOnOffData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e97dc0 ?OnHeapReset@?$TArray@UTXMLWirePuzzleOnOffData@@@@UAEXXZ
template void TArray<TXMLWirePuzzleOnOffData>::OnHeapReset();
// STUB: SHH 0x10e98550 ?Add@?$TArray@UTXMLWirePuzzleMeshData@@@@QAEHABUTXMLWirePuzzleMeshData@@@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
template int TArray<TXMLWirePuzzleMeshData>::Add(TXMLWirePuzzleMeshData const&);
// FUNCTION: SHH 0x10e99d70 ?At@?$TArray@UTXMLWirePuzzleWireData@@@@QAEAAUTXMLWirePuzzleWireData@@H@Z
template TXMLWirePuzzleWireData& TArray<TXMLWirePuzzleWireData>::At(int);
// FUNCTION: SHH 0x10e99e60 ??$Destroy@PAUTXMLWirePuzzleWireData@@@opt@@YAXPAUTXMLWirePuzzleWireData@@0@Z
template void opt::Destroy<TXMLWirePuzzleWireData*>(TXMLWirePuzzleWireData*, TXMLWirePuzzleWireData*);
// FUNCTION: SHH 0x10e99ec0 ?At@?$TArray@UTXMLWirePuzzleConnectorData@@@@QAEAAUTXMLWirePuzzleConnectorData@@H@Z
template TXMLWirePuzzleConnectorData& TArray<TXMLWirePuzzleConnectorData>::At(int);
// FUNCTION: SHH 0x10e99fb0 ??$Destroy@PAUTXMLWirePuzzleConnectorData@@@opt@@YAXPAUTXMLWirePuzzleConnectorData@@0@Z
template void opt::Destroy<TXMLWirePuzzleConnectorData*>(TXMLWirePuzzleConnectorData*, TXMLWirePuzzleConnectorData*);
// FUNCTION: SHH 0x10e9a010 ?At@?$TArray@UTXMLWirePuzzleOnOffData@@@@QAEAAUTXMLWirePuzzleOnOffData@@H@Z
template TXMLWirePuzzleOnOffData& TArray<TXMLWirePuzzleOnOffData>::At(int);
// FUNCTION: SHH 0x10e9a110 ??$Destroy@PAUTXMLWirePuzzleOnOffData@@@opt@@YAXPAUTXMLWirePuzzleOnOffData@@0@Z
template void opt::Destroy<TXMLWirePuzzleOnOffData*>(TXMLWirePuzzleOnOffData*, TXMLWirePuzzleOnOffData*);
// STUB: SHH 0x10e9a5b0 ??$XML_ElementList@UTXMLWirePuzzleMeshData@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleMeshData@@@@H@Z // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLWirePuzzleMeshData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleMeshData>&, int);
// STUB: SHH 0x10e9a7d0 ??$XML_ElementList@UTXMLWirePuzzleMeshData@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleMeshData@@@@H@Z // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLWirePuzzleMeshData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleMeshData>&, int);
// FUNCTION: SHH 0x10e9ab20 ??$XML_ElementList@UTXMLWirePuzzleWireData@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleWireData@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLWirePuzzleWireData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleWireData>&, int);
// FUNCTION: SHH 0x10e9ad90 ??$XML_ElementList@UTXMLWirePuzzleWireData@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleWireData@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLWirePuzzleWireData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleWireData>&, int);
// FUNCTION: SHH 0x10e9aeb0 ??$XML_ElementList@UTXMLWirePuzzleWireData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleWireData@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLWirePuzzleWireData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleWireData>&, int);
// FUNCTION: SHH 0x10e9b080 ??$XML_ElementList@UTXMLWirePuzzleConnectorData@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleConnectorData@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLWirePuzzleConnectorData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleConnectorData>&, int);
// FUNCTION: SHH 0x10e9b2e0 ??$XML_ElementList@UTXMLWirePuzzleConnectorData@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleConnectorData@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLWirePuzzleConnectorData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleConnectorData>&, int);
// FUNCTION: SHH 0x10e9b430 ??$XML_ElementList@UTXMLWirePuzzleConnectorData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleConnectorData@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLWirePuzzleConnectorData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleConnectorData>&, int);
// FUNCTION: SHH 0x10e9b600 ??$XML_ElementList@UTXMLWirePuzzleOnOffData@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleOnOffData@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLWirePuzzleOnOffData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleOnOffData>&, int);
// FUNCTION: SHH 0x10e9b7d0 ??$XML_ElementList@UTXMLWirePuzzleOnOffData@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleOnOffData@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLWirePuzzleOnOffData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleOnOffData>&, int);
// FUNCTION: SHH 0x10e9b930 ??$XML_ElementList@UTXMLWirePuzzleOnOffData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLWirePuzzleOnOffData@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLWirePuzzleOnOffData>(TXMLPropertyFormatter&, char const*, TArray<TXMLWirePuzzleOnOffData>&, int);
// STUB: SHH 0x10e9c1f0 ?SetAllocLength@?$TArray@UTXMLWirePuzzleMeshData@@@@QAEXH@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
template void TArray<TXMLWirePuzzleMeshData>::SetAllocLength(int);
// FUNCTION: SHH 0x10e9c3f0 ?SetLength@?$TArray@UTXMLWirePuzzleWireData@@@@QAEXHABUTXMLWirePuzzleWireData@@@Z
template void TArray<TXMLWirePuzzleWireData>::SetLength(int, TXMLWirePuzzleWireData const&);
// FUNCTION: SHH 0x10e9c530 ?SetLength@?$TArray@UTXMLWirePuzzleConnectorData@@@@QAEXHABUTXMLWirePuzzleConnectorData@@@Z
template void TArray<TXMLWirePuzzleConnectorData>::SetLength(int, TXMLWirePuzzleConnectorData const&);
// FUNCTION: SHH 0x10e9c670 ?SetLength@?$TArray@UTXMLWirePuzzleOnOffData@@@@QAEXHABUTXMLWirePuzzleOnOffData@@@Z
template void TArray<TXMLWirePuzzleOnOffData>::SetLength(int, TXMLWirePuzzleOnOffData const&);
// FUNCTION: SHH 0x10e9d050 ?Erase@?$TArray@UTXMLWirePuzzleMeshData@@@@QAEXPAUTXMLWirePuzzleMeshData@@0@Z
template void TArray<TXMLWirePuzzleMeshData>::Erase(TXMLWirePuzzleMeshData*, TXMLWirePuzzleMeshData*);
// STUB: SHH 0x10e9d180 ?Add@?$TArray@UTXMLWirePuzzleWireData@@@@QAEHABUTXMLWirePuzzleWireData@@@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
template int TArray<TXMLWirePuzzleWireData>::Add(TXMLWirePuzzleWireData const&);
// FUNCTION: SHH 0x10e9d3a0 ?Erase@?$TArray@UTXMLWirePuzzleWireData@@@@QAEXPAUTXMLWirePuzzleWireData@@0@Z
template void TArray<TXMLWirePuzzleWireData>::Erase(TXMLWirePuzzleWireData*, TXMLWirePuzzleWireData*);
// STUB: SHH 0x10e9d490 ?SetAllocLength@?$TArray@UTXMLWirePuzzleWireData@@@@QAEXH@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
template void TArray<TXMLWirePuzzleWireData>::SetAllocLength(int);
// FUNCTION: SHH 0x10e9d600 ?Expand@?$TArray@UTXMLWirePuzzleWireData@@@@AAEXH@Z
template void TArray<TXMLWirePuzzleWireData>::Expand(int);
// STUB: SHH 0x10e9d6a0 ?Add@?$TArray@UTXMLWirePuzzleConnectorData@@@@QAEHABUTXMLWirePuzzleConnectorData@@@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
template int TArray<TXMLWirePuzzleConnectorData>::Add(TXMLWirePuzzleConnectorData const&);
// FUNCTION: SHH 0x10e9d8e0 ?Erase@?$TArray@UTXMLWirePuzzleConnectorData@@@@QAEXPAUTXMLWirePuzzleConnectorData@@0@Z
template void TArray<TXMLWirePuzzleConnectorData>::Erase(TXMLWirePuzzleConnectorData*, TXMLWirePuzzleConnectorData*);
// FUNCTION: SHH 0x10e9d9d0 ?SetAllocLength@?$TArray@UTXMLWirePuzzleConnectorData@@@@QAEXH@Z
template void TArray<TXMLWirePuzzleConnectorData>::SetAllocLength(int);
// FUNCTION: SHH 0x10e9db40 ?Expand@?$TArray@UTXMLWirePuzzleConnectorData@@@@AAEXH@Z
template void TArray<TXMLWirePuzzleConnectorData>::Expand(int);
// STUB: SHH 0x10e9dbe0 ?Add@?$TArray@UTXMLWirePuzzleOnOffData@@@@QAEHABUTXMLWirePuzzleOnOffData@@@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
template int TArray<TXMLWirePuzzleOnOffData>::Add(TXMLWirePuzzleOnOffData const&);
// FUNCTION: SHH 0x10e9de50 ?Erase@?$TArray@UTXMLWirePuzzleOnOffData@@@@QAEXPAUTXMLWirePuzzleOnOffData@@0@Z
template void TArray<TXMLWirePuzzleOnOffData>::Erase(TXMLWirePuzzleOnOffData*, TXMLWirePuzzleOnOffData*);
// FUNCTION: SHH 0x10e9df50 ?SetAllocLength@?$TArray@UTXMLWirePuzzleOnOffData@@@@QAEXH@Z
template void TArray<TXMLWirePuzzleOnOffData>::SetAllocLength(int);
// FUNCTION: SHH 0x10e9e0d0 ?Expand@?$TArray@UTXMLWirePuzzleOnOffData@@@@AAEXH@Z
template void TArray<TXMLWirePuzzleOnOffData>::Expand(int);
// FUNCTION: SHH 0x10e9e910 ?Allocate@?$TArray@UTXMLWirePuzzleWireData@@@@CAPAUTXMLWirePuzzleWireData@@H@Z
template TXMLWirePuzzleWireData* TArray<TXMLWirePuzzleWireData>::Allocate(int);
// FUNCTION: SHH 0x10e9e960 ?MoveToNewBuffer@?$TArray@UTXMLWirePuzzleWireData@@@@AAEXXZ
template void TArray<TXMLWirePuzzleWireData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e9eaa0 ?Allocate@?$TArray@UTXMLWirePuzzleConnectorData@@@@CAPAUTXMLWirePuzzleConnectorData@@H@Z
template TXMLWirePuzzleConnectorData* TArray<TXMLWirePuzzleConnectorData>::Allocate(int);
// FUNCTION: SHH 0x10e9eaf0 ?MoveToNewBuffer@?$TArray@UTXMLWirePuzzleConnectorData@@@@AAEXXZ
template void TArray<TXMLWirePuzzleConnectorData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e9ec30 ?Allocate@?$TArray@UTXMLWirePuzzleOnOffData@@@@CAPAUTXMLWirePuzzleOnOffData@@H@Z
template TXMLWirePuzzleOnOffData* TArray<TXMLWirePuzzleOnOffData>::Allocate(int);
// FUNCTION: SHH 0x10e9ec80 ?MoveToNewBuffer@?$TArray@UTXMLWirePuzzleOnOffData@@@@AAEXXZ
template void TArray<TXMLWirePuzzleOnOffData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e994f0 ??_E?$TArray@UTXMLWirePuzzleWireData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e99530 ??_G?$TArray@UTXMLWirePuzzleConnectorData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e99570 ??_E?$TArray@UTXMLWirePuzzleOnOffData@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10e96a00 ??0TXMLWirePuzzleOnOffData@@QAE@XZ
// FUNCTION: SHH 0x10e98820 ??1TXMLWirePuzzleMeshData@@QAE@XZ
// STUB: SHH 0x10e99630 ??0TXMLWirePuzzleMeshData@@QAE@ABU0@@Z // Open. The retail object emits the implicit copy constructor at a non-inlined record copy site.
// FUNCTION: SHH 0x10e9acb0 ??0TXMLWirePuzzleWireData@@QAE@XZ
// FUNCTION: SHH 0x10e9ad70 ??1TXMLWirePuzzleWireData@@QAE@XZ
// FUNCTION: SHH 0x10e9b250 ??0TXMLWirePuzzleConnectorData@@QAE@XZ
// FUNCTION: SHH 0x10e9ca90 ??0TXMLWirePuzzleWireData@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e9cb80 ??0TXMLWirePuzzleConnectorData@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e9cc30 ??0TXMLWirePuzzleOnOffData@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e9e440 ??4TXMLWirePuzzleMeshData@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10e9e4b0 ??4TXMLWirePuzzleWireData@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10e9e5a0 ??4TXMLWirePuzzleConnectorData@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10e9e630 ??4TXMLWirePuzzleOnOffData@@QAEAAU0@ABU0@@Z

struct TRTTI;
// FUNCTION: SHH 0x10e98910 ??$rtti_cast@UTWireSwapMessageUnhideWire@@@@YAPAUTWireSwapMessageUnhideWire@@PAUTRTTI@@@Z
template TWireSwapMessageUnhideWire* rtti_cast<TWireSwapMessageUnhideWire>(TRTTI*);

// FUNCTION: SHH 0x10e988a0 ??$rtti_cast@UTPuzzleWireSwapSwitchMessage@@@@YAPAUTPuzzleWireSwapSwitchMessage@@PAUTRTTI@@@Z
template TPuzzleWireSwapSwitchMessage* rtti_cast<TPuzzleWireSwapSwitchMessage>(TRTTI*);
// FUNCTION: SHH 0x10e99330 ??$ClearAndDelete@U?$TArray@PAUTGMMesh@@@@@@YAXAAU?$TArray@PAUTGMMesh@@@@@Z
template void ClearAndDelete<TArray<TGMMesh*> >(TArray<TGMMesh*>&);
// FUNCTION: SHH 0x10e9e1c0 ??$UninitializedCopy@PAU?$TArray@PAUTGMMesh@@@@PAU1@@opt@@YAXPAU?$TArray@PAUTGMMesh@@@@00@Z
template void opt::UninitializedCopy<TArray<TGMMesh*>*, TArray<TGMMesh*>*>(TArray<TGMMesh*>*, TArray<TGMMesh*>*, TArray<TGMMesh*>*);
// FUNCTION: SHH 0x10e9e280 ??$Move@PAU?$TArray@PAUTGMMesh@@@@PAU1@@opt@@YAXPAU?$TArray@PAUTGMMesh@@@@00@Z
template void opt::Move<TArray<TGMMesh*>*, TArray<TGMMesh*>*>(TArray<TGMMesh*>*, TArray<TGMMesh*>*, TArray<TGMMesh*>*);

INSTANCE_IMPLEMENT(IInvestigationPuzzle_WireSwap, IInvestigationPuzzleController) // FUNCTION: SHH 0x10e8bf10 // FUNCTION: SHH 0x10e8bf20 // FUNCTION: SHH 0x10e8bf30 // FUNCTION: SHH 0x10e8bf40 // FUNCTION: SHH 0x10e8bf50

void IInvestigationPuzzle_WireSwap::Prop_Serialize() // FUNCTION: SHH 0x10e8bf90
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("Wiring Box Static Object", m_pWiringBox, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Wiring Failure Triggers", m_dSwitchFailTriggerList, 255, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Wiring Success Triggers", m_dSwitchSuccessTriggerList, 255, 0);
}

IInvestigationPuzzle_WireSwap::~IInvestigationPuzzle_WireSwap() // FUNCTION: SHH 0x10e8c290
{
	delete m_pXMLData;
	m_pXMLData = 0;
	delete m_pDebugInfo;
	m_pDebugInfo = 0;
}

bool IInvestigationPuzzle_WireSwap::ActionTick(float elapsed) // FUNCTION: SHH 0x10e8f200
{
	if (m_ActionTimer > 0.0)
	{
		m_ActionTimer -= elapsed;
		return true;
	}
	return false;
}

bool IInvestigationPuzzle_WireSwap::ProcessInterrupt() // FUNCTION: SHH 0x10e8f5b0
{
	SwitchToUpperConnectors();
	DisplayActions();
	return true;
}

void IInvestigationPuzzle_WireSwap::End() // FUNCTION: SHH 0x10e8f5d0
{
	Parent::End();
	SendAllTriggers();
}

bool IInvestigationPuzzle_WireSwap::IsSolved() // FUNCTION: SHH 0x10e8f600
{
	return m_bSolved;
}

int TXMLWireSwapPuzzleControllerData::GetWireIndex(TXMLWirePuzzleWireData* pWireData) // FUNCTION: SHH 0x10e92940
{
	for (int i = m_wires.Length() - 1; i >= 0; --i)
	{
		if (&m_wires.At(i) == pWireData)
			return i;
	}
	return -1;
}

void TXMLWireSwapPuzzleControllerData::PlaySuccessSound(const TMatrix4& loc) // FUNCTION: SHH 0x10e93cf0
{
	if (m_SndPowerSuccess.IsValid())
	{
		m_SndPowerSuccess.Set3DPosition(loc);
		m_SndPowerSuccess.Play();
	}
}

void TXMLWireSwapPuzzleControllerData::PlayFailSound(const TMatrix4& loc) // FUNCTION: SHH 0x10e93d40
{
	if (m_SndPowerFail.IsValid())
	{
		m_SndPowerFail.Set3DPosition(loc);
		m_SndPowerFail.Play();
	}
}

TXMLWirePuzzleConnectorData* TXMLWireSwapPuzzleControllerData::GetConnector(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e93d90 // Open. Original-path relocation verification is pending.
{
	for (int i = 0; i < m_Connectors.Length(); ++i)
	{
		if (m_Connectors.At(i).m_location == location)
			return &m_Connectors.At(i);
	}
	return 0;
}

INSTANCE_IMPLEMENT(IInvestigationPuzzle_WireUnhide, IEntity) // FUNCTION: SHH 0x10e93e30 // FUNCTION: SHH 0x10e93e40 // FUNCTION: SHH 0x10e93e50 // FUNCTION: SHH 0x10e93e60 // FUNCTION: SHH 0x10e93e70

IInvestigationPuzzle_WireUnhide::IInvestigationPuzzle_WireUnhide() : m_nWireIdx(0) // FUNCTION: SHH 0x10e93eb0
{
}

void IInvestigationPuzzle_WireUnhide::Trigger() // FUNCTION: SHH 0x10e93f00
{
	if (m_pPuzController.GetPtr())
	{
		TWireSwapMessageUnhideWire msg;
		msg.nWireIdx = m_nWireIdx;
		m_pPuzController->PuzzleStateMachineMessage((TPuzzleStateMachineMessage*)&msg);
	}
}

void IInvestigationPuzzle_WireUnhide::Prop_Serialize() // FUNCTION: SHH 0x10e93fb0
{
	IObject::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProp = pDef->Prop_AddInstPtr("Wire Puzzle Controller", m_pPuzController, 0);
	pProp->SetHelpText("Wire Puzzle Controller Object");
	pProp = pDef->Prop_AddInt("Wire Index", m_nWireIdx, 0, 1, 5);
	pProp->SetHelpText("Integer value: 1 to 5 corresponds with entries in the puzzle XML file.");
}

#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "SHV_SHELL_GameScript.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"

void IInvestigationPuzzle_WireUnhide::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e94030
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataLink(this, m_pPuzController.GetPtr(), g_colorBlue, true, 1.0f, false));
	TString str("%d", m_nWireIdx);
	dList.Add(new TInstRenderData3DText(str, TVector2(12.0f, 3.0f)));
}

void IInvestigationPuzzle_WireSwap::DisplayActions() // FUNCTION: SHH 0x10e8f9c0
{
	if (!IInvestigation::GetActiveInvestigation())
		return;
	if (IInvestigation::GetActiveInvestigation()->GetPuzzleController() != this)
		return;
	if (!IInvestigation::GetActiveInvestigation()->IsPuzzleActive())
	{
		if (m_nDisplayState != 0)
		{
			switch (m_nDisplayState)
			{
			case 1:
				static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(4);
				break;
			case 2:
				static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(3);
				break;
			}
			m_nDisplayState = 0;
			m_eMoveState = MOVE_STATE_DISPLAY_INVITE;
		}
		return;
	}

	_UI::IUIManager* pUImgr = _UI::IUIManager::Instance();
	TIDString tidsWireSrc("IDS_INVESTIGATION_WIRE_SOURCE");
	TIDString tidsWireDst("IDS_INVESTIGATION_WIRE_DEST");
	TIDString tidsWireSel("IDS_INVESTIGATION_WIRE_SELECT");
	TIDString tidsWireBack("IDS_INVESTIGATION_WIRE_BACK");
	TIDString tidsWireConnect("IDS_INVESTIGATION_WIRE_CONNECT");
	TIDString tidsSwitch("IDS_INVESTIGATION_WIRE_SWITCH");

	switch (m_eMoveState)
	{
	case MOVE_STATE_DISPLAY_INVITE:
		m_nDisplayState = 1;
		if (static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			TArray<TUIHelpButtonData> dButtonList;
			dButtonList.Add(TUIHelpButtonData(5, tidsWireSel));
			dButtonList.Add(TUIHelpButtonData(4, tidsSwitch));
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Activate(dButtonList);
		}
		m_eMoveState = MOVE_STATE_WAITING;
		break;
	case MOVE_STATE_WAITING:
		break;
	case MOVE_STATE_SWITCH_ON:
		if (GetPuzzleControllerData()->m_nSwitchState == TXMLWireSwapPuzzleControllerData::SWITCH_TURN_ON)
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(4);
		break;
	case MOVE_STATE_STARTED_MOVE:
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(4);
		break;
	case MOVE_STATE_INVITE_CONNECT:
		m_nDisplayState = 2;
		if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			TArray<TUIHelpButtonData> dButtonList;
			dButtonList.Add(TUIHelpButtonData(5, tidsWireConnect));
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Activate(dButtonList);
		}
		m_eMoveState = MOVE_STATE_WAITING_FOR_MOVE;
		break;
	case MOVE_STATE_WAITING_FOR_MOVE:
		break;
	case MOVE_STATE_FADING_OUT_ALREADY_ATTACHED:
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(3);
		break;
	}
}

// FUNCTION: SHH 0x10e94280 static ValidateName






TXMLWirePuzzleWireData* TXMLWireSwapPuzzleControllerData::GetWire(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e929a0
{
	for (int i = m_wires.Length() - 1; i >= 0; --i)
	{
		if (m_wires[i].m_from == location)
		{
			return &m_wires.At(i);
		}
	}
	return 0;
}

TXMLWirePuzzleWireData* TXMLWireSwapPuzzleControllerData::GetWireByToLocation(const TXML2DGridLocation& toLocation) // FUNCTION: SHH 0x10e92a40
{
	for (int i = m_wires.Length() - 1; i >= 0; --i)
	{
		if (m_wires[i].m_to == toLocation)
		{
			return &m_wires.At(i);
		}
	}
	return 0;
}

TXML2DGridLocation TXMLWireSwapPuzzleControllerData::GetFirstOpenLocation(const TXML2DGridLocation& startLocation) // FUNCTION: SHH 0x10e92ae0
{
	TXML2DGridLocation testLoc = startLocation;

	TXMLWirePuzzleWireData* wire;

	for (int x = 0; x < m_wires.Length(); ++x)
	{

		testLoc.x = x;
		wire = GetWireByToLocation(testLoc);
		if (!wire) return testLoc;
	}
	testLoc.x = -1;
	testLoc.y = -1;
	return testLoc;
}

// FUNCTION: SHH 0x10e964d0 ?GetTypeInfo@IInvestigationPuzzle_WireSwap@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e96500 ?IsTypeOf@IInvestigationPuzzle_WireSwap@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e965a0 ?GetParentTypeInfo@IInvestigationPuzzle_WireSwap@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e965d0 ?GetTypeName@IInvestigationPuzzle_WireSwap@@UAEPBDXZ
// FUNCTION: SHH 0x10e965f0 ?IsEditorType@IInvestigationPuzzle_WireSwap@@UBE_NXZ
// FUNCTION: SHH 0x10e96610 ??_GIInvestigationPuzzle_WireSwap@@UAEPAXI@Z
// FUNCTION: SHH 0x10e96db0 ?GetTypeInfo@IInvestigationPuzzle_WireUnhide@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e96de0 ?IsTypeOf@IInvestigationPuzzle_WireUnhide@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e96e70 ?GetParentTypeInfo@IInvestigationPuzzle_WireUnhide@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e96ea0 ?GetTypeName@IInvestigationPuzzle_WireUnhide@@UAEPBDXZ
// FUNCTION: SHH 0x10e96ec0 ?IsEditorType@IInvestigationPuzzle_WireUnhide@@UBE_NXZ
// FUNCTION: SHH 0x10e96ed0 ??_GIInvestigationPuzzle_WireUnhide@@UAEPAXI@Z
// FUNCTION: SHH 0x10e96f10 ?GetTypeInfo@TWireSwapMessageUnhideWire@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e96f40 ?IsTypeOf@TWireSwapMessageUnhideWire@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e96fc0 ?GetParentTypeInfo@TWireSwapMessageUnhideWire@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e96ff0 ?GetTypeName@TWireSwapMessageUnhideWire@@UAEPBDXZ
// FUNCTION: SHH 0x10e97010 ??1TWireSwapMessageUnhideWire@@UAE@XZ
// FUNCTION: SHH 0x10e97030 ??_GTWireSwapMessageUnhideWire@@UAEPAXI@Z
// FUNCTION: SHH 0x10e993f0 ??$Prop_AddInstPtr@UIInvestigationPuzzle_WireSwap@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIInvestigationPuzzle_WireSwap@@@@G@Z
// FUNCTION: SHH 0x10e9f020 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_WireSwap@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e9f1a0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzle_WireSwap@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e9f1d0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_WireSwap@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e9f370 ??_E?$TScriptDefTemplate@UIInvestigationPuzzle_WireSwap@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e9f3c0 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_WireUnhide@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e9f540 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzle_WireUnhide@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e9f570 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_WireUnhide@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e9f710 ??_E?$TScriptDefTemplate@UIInvestigationPuzzle_WireUnhide@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10e9e790 ??$MoveOpt@PAUTXMLWirePuzzleMeshData@@PAU1@@detail@opt@@YAXPAUTXMLWirePuzzleMeshData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10e9e860 ??$placement_new@UTXMLWirePuzzleMeshData@@U1@@@YAPAUTXMLWirePuzzleMeshData@@PAXABU0@@Z
// FUNCTION: SHH 0x10e9e9e0 ??$UninitializedCopy@PAUTXMLWirePuzzleWireData@@PAU1@@opt@@YAXPAUTXMLWirePuzzleWireData@@00@Z
// FUNCTION: SHH 0x10e9eb70 ??$UninitializedCopy@PAUTXMLWirePuzzleConnectorData@@PAU1@@opt@@YAXPAUTXMLWirePuzzleConnectorData@@00@Z
// FUNCTION: SHH 0x10e9ed00 ??$UninitializedCopy@PAUTXMLWirePuzzleOnOffData@@PAU1@@opt@@YAXPAUTXMLWirePuzzleOnOffData@@00@Z
// FUNCTION: SHH 0x10e9edd0 ??$MoveOpt@PAUTXMLWirePuzzleWireData@@PAU1@@detail@opt@@YAXPAUTXMLWirePuzzleWireData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10e9ee90 ??$MoveOpt@PAUTXMLWirePuzzleConnectorData@@PAU1@@detail@opt@@YAXPAUTXMLWirePuzzleConnectorData@@00U?$IsPODTag@$0A@@01@@Z
// STUB: SHH 0x10e9ef50 ??$MoveOpt@PAUTXMLWirePuzzleOnOffData@@PAU1@@detail@opt@@YAXPAUTXMLWirePuzzleOnOffData@@00U?$IsPODTag@$0A@@01@@Z // Retail emits different record copy and cleanup for TXMLWirePuzzleOnOffData.

void TXMLWireSwapPuzzleControllerData::HighlightWire(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e93380
{
	TXMLWirePuzzleWireData* pWire = GetWire(location);
	if (!pWire)
	{
		// The original performs the fallback lookup and discards its result.
		pWire = GetWireByToLocation(location);
	}
}

void TXMLWireSwapPuzzleControllerData::Clear() // FUNCTION: SHH 0x10e91f80
{
	TXMLPuzzleControllerData::Clear();

	m_meshData.Clear();

	for (int i = m_wires.Length() - 1; i >= 0; --i)
		m_wires[i].Clear();
	m_wires.Clear();

	for (int i = m_dMeshPool.Length() - 1; i >= 0; --i)
		ClearAndDelete(m_dMeshPool[i]);
}

int TXMLWireSwapPuzzleControllerData::GetSolutionCount() // FUNCTION: SHH 0x10e92e60
{
	int count = 0;
	for (int i = m_wires.Length() - 1; i >= 0; --i)
	{
		if (m_wires[i].m_to == m_wires[i].m_solution)
		{
			++count;
		}
	}

	return count;
}

void TXMLWireSwapPuzzleControllerData::FlipFlopActiveFocusPoints() // STUB: SHH 0x10e92b80 // The retail frame reserves one fewer inline-temporary slot across the focus-point accessors.
{
	for (int i = m_focusPointGrid.GetFocusPointRefs().Length() - 1; i >= 0; --i)
	{
		if (m_focusPointGrid.GetFocusPointRefs()[i].GetFocusPoint()->IsActive())
		{
			m_focusPointGrid.GetFocusPointRefs()[i].GetFocusPoint()->Deactivate();
		}
		else
		{
			m_focusPointGrid.GetFocusPointRefs()[i].GetFocusPoint()->Activate();
		}
	}
}
// FUNCTION: SHH 0x10e98980 ??$XML_ElementList@UTXMLWirePuzzleMeshData@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLWirePuzzleMeshData@@@@H@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TXMLWirePuzzleMeshData>(char const*, TArray<TXMLWirePuzzleMeshData>&, int);
// FUNCTION: SHH 0x10e98b80 ??$XML_ElementList@UTXMLWirePuzzleWireData@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLWirePuzzleWireData@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TXMLWirePuzzleWireData>(char const*, TArray<TXMLWirePuzzleWireData>&, int);
// FUNCTION: SHH 0x10e98d80 ??$XML_ElementList@UTXMLWirePuzzleConnectorData@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLWirePuzzleConnectorData@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TXMLWirePuzzleConnectorData>(char const*, TArray<TXMLWirePuzzleConnectorData>&, int);
// FUNCTION: SHH 0x10e98f80 ??$XML_ElementList@UTXMLWirePuzzleOnOffData@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLWirePuzzleOnOffData@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TXMLWirePuzzleOnOffData>(char const*, TArray<TXMLWirePuzzleOnOffData>&, int);
// FUNCTION: SHH 0x10e99180 ??$XML_Element@UTXMLWirePuzzleOnOffData@@@TXMLPropertyFormatter@@QAEXPBDAAUTXMLWirePuzzleOnOffData@@00@Z
template void TXMLPropertyFormatter::XML_Element<TXMLWirePuzzleOnOffData>(char const*, TXMLWirePuzzleOnOffData&, char const*, char const*);
// FUNCTION: SHH 0x10e9bb00 ??$XML_Element@UTXMLWirePuzzleOnOffData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLWirePuzzleOnOffData@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TXMLWirePuzzleOnOffData>(TXMLPropertyFormatter&, char const*, TXMLWirePuzzleOnOffData&, char const*, char const*);
