#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "StdRTTI.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "SHV_IInvestigationPuzCtlrBlockSlider.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include <limits.h>
#include "StdSimple.h"
INSTANCE_IMPLEMENT(IInvestigationPuzzle_BlockSlider, IInvestigationPuzzleController) // FUNCTION: SHH 0x10e767d0 // FUNCTION: SHH 0x10e767e0 // FUNCTION: SHH 0x10e767f0 // FUNCTION: SHH 0x10e76800 // FUNCTION: SHH 0x10e76810
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_IInvestigationFocus.h"
#include "SHV_IInvestigation.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../SrcCore/GCore/GObjects/CommandManager.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
IInvestigationPuzzle_BlockSlider::~IInvestigationPuzzle_BlockSlider() // FUNCTION: SHH 0x10e76850
{
	delete m_pXMLData;
	m_pXMLData = 0;
	delete m_pDebugInfo;
	m_pDebugInfo = 0;
}

#include "SHV_UIScript.h"
#include "StdMathBound.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
void IInvestigationPuzzle_BlockSlider::Prop_Serialize() // FUNCTION: SHH 0x10e76900
{
	Parent::Prop_Serialize();
}



















































































































































void IInvestigationPuzzle_BlockSlider::ActionStart() // FUNCTION: SHH 0x10e76da0
{
	IInvestigationFocusPoint* pFP = m_pInvestigation->GetActiveFocusPoint();
	TXML2DGridLocation location(1, 1);
	if (!pFP)
	{
		IInvestigationFocusPoint* pDefaultFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(location)->GetFocusPoint();
		m_pInvestigation->SelectNewFocus(pDefaultFP);
		return;
	}
	TXML2DGridLocation currentFPlocation = pFP->GetState()->GetLocation();
	TArray<TXML2DGridLocation> dPieceLocations;
	TXMLBlockSliderPiece* pPiece = 0;
	TXML2DGridLocation adjacentlocation;
	int maxdepth;
	if (currentFPlocation.IsValidLocation())
	{
		pPiece = GetPuzzleControllerData()->GetPiece(currentFPlocation);
		adjacentlocation = pPiece->m_location;
		switch (m_LastInput)
		{
		case INPUT_RSTICK_LT:
			adjacentlocation.SetXCoord(adjacentlocation.x - 1);
			maxdepth = adjacentlocation.x + 1;
			break;
		case INPUT_RSTICK_RT:
			adjacentlocation.SetXCoord(adjacentlocation.x + 1);
			maxdepth = GetPuzzleControllerData()->GetFocusPointGrid().GetGridXSize() - adjacentlocation.x;
			break;
		case INPUT_RSTICK_UP:
			adjacentlocation.SetYCoord(adjacentlocation.GetYCoord() - 1);
			maxdepth = adjacentlocation.GetYCoord() + 1;
			break;
		case INPUT_RSTICK_DN:
			adjacentlocation.SetYCoord(adjacentlocation.GetYCoord() + 1);
			maxdepth = GetPuzzleControllerData()->GetFocusPointGrid().GetGridYSize() - adjacentlocation.GetYCoord();
			break;
		}
		pPiece->GetMyGridLocations(adjacentlocation, dPieceLocations);
	}
	if (dPieceLocations.Length())
	{
		TArray<TXML2DGridLocation> dEmptyLocations;
		for (int depth = 0; depth < maxdepth; ++depth)
		{
			for (int i = 0; i < dPieceLocations.Length(); ++i)
			{
				TXML2DGridLocation testlocation = dPieceLocations[i];
				switch (m_LastInput)
				{
				case INPUT_RSTICK_LT:
					testlocation.SetXCoord(testlocation.x - depth);
					break;
				case INPUT_RSTICK_RT:
					testlocation.SetXCoord(testlocation.x + depth);
					break;
				case INPUT_RSTICK_UP:
					testlocation.SetYCoord(testlocation.GetYCoord() - depth);
					break;
				case INPUT_RSTICK_DN:
					testlocation.SetYCoord(testlocation.GetYCoord() + depth);
					break;
				}
				TXMLBlockSliderPiece* pTestPiece = GetPuzzleControllerData()->GetPiece(testlocation);
				if (pTestPiece && pTestPiece != pPiece)
				{
					IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(testlocation)->GetFocusPoint();
					m_pInvestigation->SelectNewFocus(pNewFP);
					GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(testlocation)->GetFocusPoint()->Activate();
					return;
				}
				else if (!pTestPiece && depth == 0)
				{
					dEmptyLocations.Add(dPieceLocations[i]);
				}
			}
		}
		if (dEmptyLocations.Length() && pPiece)
		{
			int maxX = GetPuzzleControllerData()->GetFocusPointGrid().GetGridXSize() - 1;
			int maxY = GetPuzzleControllerData()->GetFocusPointGrid().GetGridYSize() - 1;
			switch (m_LastInput)
			{
			case INPUT_RSTICK_LT:
			case INPUT_RSTICK_RT:
			{
				TXML2DGridLocation Scanlocation = dEmptyLocations[0];
				for (int y = dEmptyLocations[0].GetYCoord() - 1; y >= 0; --y)
				{
					Scanlocation.y = y;
					if (Scanlocation.ValidateData(maxX, maxY))
					{
						TXMLBlockSliderPiece* pTestPiece = GetPuzzleControllerData()->GetPiece(Scanlocation);
						if (pTestPiece && pTestPiece != pPiece)
						{
							IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint();
							m_pInvestigation->SelectNewFocus(pNewFP);
							GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint()->Activate();
							return;
						}
					}
				}
				Scanlocation = dEmptyLocations[0];
				for (int y = dEmptyLocations[0].GetYCoord() + 1; y <= maxY; ++y)
				{
					Scanlocation.y = y;
					if (Scanlocation.ValidateData(maxX, maxY))
					{
						TXMLBlockSliderPiece* pTestPiece = GetPuzzleControllerData()->GetPiece(Scanlocation);
						if (pTestPiece && pTestPiece != pPiece)
						{
							IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint();
							m_pInvestigation->SelectNewFocus(pNewFP);
							GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint()->Activate();
							return;
						}
					}
				}
				break;
			}
			case INPUT_RSTICK_UP:
			case INPUT_RSTICK_DN:
			{
				TXML2DGridLocation Scanlocation = dEmptyLocations[0];
				for (int x = dEmptyLocations[0].GetXCoord() - 1; x >= 0; --x)
				{
					Scanlocation.x = x;
					if (Scanlocation.ValidateData(maxX, maxY))
					{
						TXMLBlockSliderPiece* pTestPiece = GetPuzzleControllerData()->GetPiece(Scanlocation);
						if (pTestPiece && pTestPiece != pPiece)
						{
							IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint();
							m_pInvestigation->SelectNewFocus(pNewFP);
							GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint()->Activate();
							return;
						}
					}
				}
				Scanlocation = dEmptyLocations.At(0);
				for (int x = dEmptyLocations[0].GetXCoord() + 1; x <= maxX; ++x)
				{
					Scanlocation.x = x;
					if (Scanlocation.ValidateData(maxX, maxY))
					{
						TXMLBlockSliderPiece* pTestPiece = GetPuzzleControllerData()->GetPiece(Scanlocation);
						if (pTestPiece && pTestPiece != pPiece)
						{
							IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint();
							m_pInvestigation->SelectNewFocus(pNewFP);
							GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint()->Activate();
							return;
						}
					}
				}
				break;
			}
			}
		}
	}
}

bool IInvestigationPuzzle_BlockSlider::ActionTick(float elapsed) // FUNCTION: SHH 0x10e77bc0
{
	return false;
}


bool IInvestigationPuzzle_BlockSlider::ProcessInterrupt() // FUNCTION: SHH 0x10e77bd0
{
	return true;
}





















void IInvestigationPuzzle_BlockSlider::PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage) // FUNCTION: SHH 0x10e77c40
{
	TPuzzleBlockSliderStateMachineMessage* pMoveMessage = rtti_cast<TPuzzleBlockSliderStateMachineMessage>(pMessage);
	TPuzzleBlockSliderInteruptStateMachineMessage* pInterruptMessage;
	if (pMoveMessage)
	{
		TXMLBlockSliderPiece* pPiece = GetPuzzleControllerData()->CanMovePiece(pMoveMessage->m_from, pMoveMessage->m_to);
		if (pPiece)
		{
			if (GetPuzzleControllerData()->m_lastPosition.IsValidLocation())
			{
				TBlockSliderMessageDoneMoving message;
				TXMLFocusPointref* pFPRef = GetPuzzleControllerData()->m_focusPointGrid.GetFocusPointRef(pMoveMessage->m_from);
				ASSERT(pFPRef);
				pFPRef->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
				return;
			}

			TXML2DGridLocation moveFrom = pMoveMessage->m_from;
			GetPuzzleControllerData()->m_lastPosition = moveFrom;
			TXML2DGridLocation adjustedTo = pPiece->m_location - pMoveMessage->m_from + pMoveMessage->m_to;
			MovePiece(pPiece, adjustedTo);
		}
		else
		{
			TBlockSliderMessageDoneMoving message;
			TXMLFocusPointref* pFPRef = GetPuzzleControllerData()->m_focusPointGrid.GetFocusPointRef(pMoveMessage->m_from);
			ASSERT(pFPRef);
			pFPRef->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
			if (GetPuzzleControllerData()->m_SndBlocked.IsValid())
			{
				GetPuzzleControllerData()->m_SndBlocked.Set3DPosition(pFPRef->GetFocusPoint()->Mtx_GetWorld());
				GetPuzzleControllerData()->m_SndBlocked.Play();
			}
		}
	}
	else
		pInterruptMessage = rtti_cast<TPuzzleBlockSliderInteruptStateMachineMessage>(pMessage);
}
















void IInvestigationPuzzle_BlockSlider::InitInLevel() // FUNCTION: SHH 0x10e77f90
{
	IInvestigationPuzzleController::InitInLevel();
	for (int i = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs().Length() - 1; i >= 0; --i)
	{
		IInvestigationFocusPoint* pFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs()[i].GetFocusPoint();
		ASSERT(pFP);
		TMatrix4 FPWorldMat(pFP->Mtx_GetWorld());
		FPWorldMat.rl = FPWorldMat.rl;
		pFP->Mtx_SetWorld(FPWorldMat, true);
	}
	for (int i = GetPuzzleControllerData()->m_dPuzzlePieces.Length() - 1; i >= 0; --i)
	{
		TXMLFocusPointref* pFPRef = GetPuzzleControllerData()->m_focusPointGrid.GetFocusPointRef(GetPuzzleControllerData()->m_dPuzzlePieces[i].m_location);
		ASSERT(pFPRef);
		IInvestigationFocusPoint* pFP = pFPRef->GetFocusPoint();
		ASSERT(pFP);
		if (GetPuzzleControllerData()->m_dPuzzlePieces[i].m_pMesh)
		{
			ASSERT(GetPuzzleControllerData()->m_dPuzzlePieces[i].GetRenderMatrix().ValidNumbers());
			TMatrix4 fromMat(GetPuzzleControllerData()->m_dPuzzlePieces[i].GetRenderMatrix() * pFP->Mtx_GetWorld());
			ASSERT(pFP->Mtx_GetWorld().ValidNumbers());
			GetPuzzleControllerData()->m_dPuzzlePieces[i].m_pMesh->Update_Base(fromMat, 1.0f, 1.0f, TVector::ZERO);
			GetPuzzleControllerData()->ActivateFocusPoints(&GetPuzzleControllerData()->m_dPuzzlePieces[i]);
		}
	}
}









































































void IInvestigationPuzzle_BlockSlider::SlayEd_Init() // FUNCTION: SHH 0x10e79040
{
}








TXMLBlockSliderPiece::~TXMLBlockSliderPiece() // FUNCTION: SHH 0x10e793e0
{
	Clear();
}

























void TXMLBlockSliderPiece::PreCacheDataFromXML() // FUNCTION: SHH 0x10e79660 // Open. The TFileName temporary layout and resource-manager call evaluation order still differ.
{
	TFileName file(m_meshName, LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(file, RESOURCETYPE_MODEL, 0);
}














































bool TXMLBlockSliderPiece::ValidateXMLData() // FUNCTION: SHH 0x10e79b20
{
	return m_location.IsValidLocation() && m_shape.ValidateXMLData();
}




























void TXMLBlockSliderPiece::CreateXMLAssets() // FUNCTION: SHH 0x10e796d0
{
	m_shape.CreateXMLAssets();
	m_meshSpec.m_file.Set(m_meshName);
	m_pMesh = new TGMMesh();
	m_pMesh->Load(m_meshSpec);
	m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
	switch (m_eOrientation)
	{
	case DEG0:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z, TVector(0.0f, 0.0f, 0.0f));
		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	case DEG90:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z + 1.5707963705062866f, TVector(0.0f, 0.0f, 0.0f));


		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	case DEG180:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z + 3.1415927410125732f, TVector(0.0f, 0.0f, 0.0f));


		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	case DEG270:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z + 4.7123889923095703f, TVector(0.0f, 0.0f, 0.0f));


		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	default:


		ASSERT(FALSE);
		break;
	}
}







bool TXMLBlockSliderPiece::ThisPieceOccupiesThisPosition(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e79b80
{
	TXML2DGridLocation adjustedLocation;
	switch (m_eOrientation)
	{
	case DEG0:
		{
			adjustedLocation.x = location.GetXCoord() - m_location.GetXCoord();
			adjustedLocation.y = location.GetYCoord() - m_location.GetYCoord();
			break;
		}
	case DEG90:
		{
			adjustedLocation.x = location.GetYCoord() - m_location.GetYCoord();
			adjustedLocation.y = m_location.GetXCoord() - location.GetXCoord();
			break;
		}
	case DEG180:
		{
			adjustedLocation.x = m_location.GetXCoord() - location.GetXCoord();
			adjustedLocation.y = m_location.GetYCoord() - location.GetYCoord();
			break;
		}
	case DEG270:
		{
			adjustedLocation.x = m_location.GetYCoord() - location.GetYCoord();
			adjustedLocation.y = location.GetXCoord() - m_location.GetXCoord();
			break;
		}
	default:
		{
			ASSERT(FALSE);
		}
	}

	return m_shape.GetFocusPointRef(adjustedLocation) != 0;
}


























void TXMLBlockSliderPiece::GetMyGridLocations(const TXML2DGridLocation& location, TArray<TXML2DGridLocation>& dMyLocations) // FUNCTION: SHH 0x10e79d40
{
	dMyLocations.Clear();
	for (int i = m_shape.GetFocusPointRefs().Length() - 1; i >= 0; --i)
	{
		TXML2DGridLocation newLocation;
		switch (m_eOrientation)
		{
		case DEG0:
			newLocation.SetXCoord(location.GetXCoord() + m_shape.GetFocusPointRefs()[i].GetLocation().GetXCoord());
			newLocation.SetYCoord(location.GetYCoord() + m_shape.GetFocusPointRefs()[i].GetLocation().GetYCoord());
			break;
		case DEG90:
			newLocation.SetXCoord(location.GetXCoord() - m_shape.GetFocusPointRefs()[i].GetLocation().GetYCoord());
			newLocation.SetYCoord(location.GetYCoord() + m_shape.GetFocusPointRefs()[i].GetLocation().GetXCoord());
			break;
		case DEG180:
			newLocation.SetXCoord(location.GetXCoord() - m_shape.GetFocusPointRefs()[i].GetLocation().GetXCoord());
			newLocation.SetYCoord(location.GetYCoord() - m_shape.GetFocusPointRefs()[i].GetLocation().GetYCoord());
			break;
		case DEG270:
			newLocation.SetXCoord(location.GetXCoord() + m_shape.GetFocusPointRefs()[i].GetLocation().GetYCoord());
			newLocation.SetYCoord(location.GetYCoord() - m_shape.GetFocusPointRefs()[i].GetLocation().GetXCoord());
			break;
		default:
			ASSERT(FALSE);
		}
		dMyLocations.Add(newLocation);
	}
}






























void TXMLBlockSliderPiece::GetMyMiddleLocations(const TXML2DGridLocation& location, TArray<TXML2DGridLocation>& MyMiddleLocation) // FUNCTION: SHH 0x10e7a090
{
	if (m_shape.GetFocusPointBlock().Length())
	{
		for (int i = m_shape.GetFocusPointBlock().Length() - 1; i >= 0; --i)
		{
			TXML2DGridLocation middle;
			middle.x = (m_shape.GetFocusPointBlock()[i].GetUpperLeft().GetXCoord() + m_shape.GetFocusPointBlock()[i].GetLowerRight().GetXCoord()) / 2;
			middle.y = (m_shape.GetFocusPointBlock()[i].GetUpperLeft().GetYCoord() + m_shape.GetFocusPointBlock()[i].GetLowerRight().GetYCoord()) / 2;
			TXML2DGridLocation newLocation;
			switch (m_eOrientation)
			{
			case DEG0:
				newLocation.x = location.GetXCoord() + middle.x;
				newLocation.y = location.GetYCoord() + middle.GetYCoord();
				break;
			case DEG90:
				newLocation.x = location.GetXCoord() - middle.GetYCoord();
				newLocation.SetYCoord(location.GetYCoord() + middle.x);
				break;
			case DEG180:
				newLocation.x = location.GetXCoord() - middle.x;
				newLocation.y = location.GetYCoord() - middle.GetYCoord();
				break;
			case DEG270:
				newLocation.x = location.GetXCoord() + middle.GetYCoord();
				newLocation.SetYCoord(location.GetYCoord() - middle.x);
				break;
			default:
				ASSERT(FALSE);
			}
			MyMiddleLocation.Add(newLocation);
		}
	}
	else
		GetMyGridLocations(location, MyMiddleLocation);
}
struct TRTTI;

// FUNCTION: SHH 0x10e7e070 ??$rtti_cast@UTPuzzleBlockSliderStateMachineMessage@@@@YAPAUTPuzzleBlockSliderStateMachineMessage@@PAUTRTTI@@@Z
template TPuzzleBlockSliderStateMachineMessage* rtti_cast<TPuzzleBlockSliderStateMachineMessage>(TRTTI*);
// FUNCTION: SHH 0x10e7e0e0 ??$rtti_cast@UTPuzzleBlockSliderInteruptStateMachineMessage@@@@YAPAUTPuzzleBlockSliderInteruptStateMachineMessage@@PAUTRTTI@@@Z
template TPuzzleBlockSliderInteruptStateMachineMessage* rtti_cast<TPuzzleBlockSliderInteruptStateMachineMessage>(TRTTI*);

bool IInvestigationPuzzle_BlockSlider::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e76d30
{
	switch (input)
	{
	case INPUT_RSTICK_UP:
	case INPUT_RSTICK_DN:
	case INPUT_RSTICK_LT:
	case INPUT_RSTICK_RT:
		return true;
	}
	return false;
}

bool IInvestigationPuzzle_BlockSlider::DoesThisInputCauseAction(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e76d60
{
	switch (input)
	{
	case INPUT_RSTICK_UP:
	case INPUT_RSTICK_DN:
	case INPUT_RSTICK_LT:
	case INPUT_RSTICK_RT:
		m_LastInput = input;
		return true;
	}
	return false;
}

bool IInvestigationPuzzle_BlockSlider::TestForSolution() // FUNCTION: SHH 0x10e77be0
{
	return GetPuzzleControllerData()->TestForSolution();
}

void IInvestigationPuzzle_BlockSlider::End() // FUNCTION: SHH 0x10e77c10
{
	Parent::End();
	SendAllTriggers();
}

void IInvestigationPuzzle_BlockSlider::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e77f70
{
	Parent::SlayEd_QueryDrawInfo(dList);
	TGO::RunningEngine();
}

IInvestigationPuzzle_BlockSlider::IInvestigationPuzzle_BlockSlider() : pMovingPiece(0), m_nDisplayState(0) // FUNCTION: SHH 0x10e78ec0
{
	m_pXMLData = new TXMLBlockSliderPuzzleControllerData();
	m_puzzleXMLFile.Set("CoffinPuzzle");
	m_pXMLData->SetFocusPointType(TYPE_PUZZLE_BLOCK_SLIDER);
	m_pDebugInfo = new TBlockSliderDebugInfo(this);
}

void TXMLBlockSliderPuzzleControllerData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e7a3e0
{
	TXMLPuzzleControllerData::XML_Serialize(f);
	f.XML_Attr("MovementTime", m_movementTime);
	f.XML_ElementList("Piece", m_dPuzzlePieces, INT_MAX);
	f.XML_Element("HighlightColor", m_highlightColor, 0, "id");
	f.XML_Attr("MovementSound", m_movementSound);
	f.XML_Attr("BlockedSound", m_blockedSound);
}

void TXMLBlockSliderPuzzleControllerData::PreCacheDataFromXML() // FUNCTION: SHH 0x10e7a4a0
{
	if (TGO::RunningEngine())
	{
		for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
		{
			m_dPuzzlePieces.At(i).PreCacheDataFromXML();
		}
	}
}

TXMLBlockSliderPiece* TXMLBlockSliderPuzzleControllerData::GetPiece(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e7a9d0
{
	for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
	{
		if (m_dPuzzlePieces[i].ThisPieceOccupiesThisPosition(location))
			return &m_dPuzzlePieces.At(i);
	}
	return 0;
}

bool TXMLBlockSliderPuzzleControllerData::TestForSolution() // FUNCTION: SHH 0x10e7aa50
{
	for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
	{
		if (!m_dPuzzlePieces[i].IsSolved())
			return false;
	}
	return true;
}

void TXMLBlockSliderPuzzleControllerData::Clear() // FUNCTION: SHH 0x10e7ae90
{
	TXMLPuzzleControllerData::Clear();
	for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
	{
		m_dPuzzlePieces.At(i).Clear();
	}
	m_dPuzzlePieces.Clear();
}

bool TXMLBlockSliderPuzzleControllerData::ValidatePuzzleData() // FUNCTION: SHH 0x10e7a780
{
	if (TGO::RunningEngine())
	{
		if (!TXMLPuzzleControllerData::ValidatePuzzleData())
			return false;

		for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
		{
			if (!m_dPuzzlePieces[i].ValidateXMLData())
				return false;
		}
	}
	return true;
}

void TXMLBlockSliderPuzzleControllerData::DisplayPieceDescription(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e7ac70
{
	RemovePieceDescription();
	TXMLBlockSliderPiece* pPiece = GetPiece(location);
	if (pPiece)
	{
		pPiece->Display_DescriptionTID();
		m_lastHighlightLocation = location;
	}
}

void TXMLBlockSliderPuzzleControllerData::RemovePieceDescription() // FUNCTION: SHH 0x10e7acd0
{
	if (m_lastHighlightLocation.IsValidLocation())
	{
		TXMLBlockSliderPiece* pPiece = GetPiece(m_lastHighlightLocation);
		if (pPiece)
			pPiece->Remove_DescriptionTID();

		m_lastHighlightLocation.SetInvalidLocation();
	}
}










void TXMLBlockSliderPuzzleControllerData::ActivateFocusPoints(TXMLBlockSliderPiece* pPiece) // FUNCTION: SHH 0x10e7aab0
{
	TArray<TXML2DGridLocation> dLocations;
	pPiece->GetMyGridLocations(pPiece->m_location, dLocations);
	for (int i = dLocations.Length() - 1; i >= 0; --i)
	{
		TXMLFocusPointref* pFPref = m_focusPointGrid.GetFocusPointRef(dLocations[i]);
		ASSERT(pFPref);
		pFPref->GetFocusPoint()->Activate();
	}
}



void TXMLBlockSliderPuzzleControllerData::DeactivateFocusPoints(TXMLBlockSliderPiece* pPiece) // FUNCTION: SHH 0x10e7ab90
{
	TArray<TXML2DGridLocation> dLocations;
	pPiece->GetMyGridLocations(pPiece->m_location, dLocations);
	for (int i = dLocations.Length() - 1; i >= 0; --i)
	{
		TXMLFocusPointref* pFPref = m_focusPointGrid.GetFocusPointRef(dLocations[i]);
		ASSERT(pFPref);
		pFPref->GetFocusPoint()->Deactivate();
	}
}

void TXMLBlockSliderPuzzleControllerData::TickPieceHighlight(float elapsed, const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e7ad60
{
	TXML2DGridLocation pieceOrigin;
	TXMLBlockSliderPiece* pPiece = GetPiece(location);
	if (pPiece)
	{
		pieceOrigin = pPiece->m_location;
		if (!m_PieceBlurJitter.IsManagingMesh(pPiece->m_pMesh))
		{
			if (m_PieceBlurJitter.IsRunning())
			{
				RemovePieceDescription();
				m_PieceBlurJitter.Stop();
			}
			m_PieceBlurJitter.Start(pPiece->m_pMesh);
			m_PieceBlurJitter.AxisDepth(0.4f);
			DisplayPieceDescription(location);
		}
		m_PieceBlurJitter.Tick(elapsed);
	}
	else
	{
		RemovePieceDescription();
		m_PieceBlurJitter.Stop();
	}
}

void TXMLBlockSliderPiece::Display_DescriptionTID() // FUNCTION: SHH 0x10e7a2c0
{
	if (m_tidDescription.IsEmpty())
		return;

	_UI::ISilentHillUIManager* pUIManager = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton());
	pUIManager->TriggerTip(m_tidDescription, m_fDescriptionTime, false, 0x5D);
}

void TXMLBlockSliderPiece::Remove_DescriptionTID() // FUNCTION: SHH 0x10e7a350
{
	if (m_tidDescription.IsEmpty())
		return;

	_UI::ISilentHillUIManager* pUIManager = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton());
	while (pUIManager->UntriggerTip(m_tidDescription))
	{
	}
}

// GLOBAL: SHH 0x118fc82c
static const char* g_pCurPieceSliderPieceOrientationStrings[] =
{
	"Forward",
	"Right",
	"Backward",
	"Left",
	0
};

EBlockSliderPieceOrientation TXMLBlockSliderPiece::GetOrientationFromString(const char* orientation) // FUNCTION: SHH 0x10e79cf0 // Open. The original-path check must resolve the file-local orientation string table.
{
	for (int i = 0; g_pCurPieceSliderPieceOrientationStrings[i]; ++i)
	{
		if (StrICmp(g_pCurPieceSliderPieceOrientationStrings[i], orientation) == 0)
			return static_cast<EBlockSliderPieceOrientation>(i);
	}
	return INVALID_ORIENTATION;
}

bool TXMLBlockSliderPiece::IsSolved() // FUNCTION: SHH 0x10e79fb0
{
	if (m_solution.IsValidLocation())
		return m_location == m_solution;
	return true;
}

void TXMLBlockSliderPiece::Clear() // FUNCTION: SHH 0x10e7a030 // Open. Original-path byte verification is pending.
{
	if (m_pMesh)
	{
		delete m_pMesh;
		m_pMesh = 0;
	}
}

#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"

void TBlockSliderDebugInfo::DrawDebugInfo() // FUNCTION: SHH 0x10e7af00
{
	if (m_highlightLocation.IsValidLocation())
	{
		TXMLFocusPointref* pFPRef = m_pPuzzleController->GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(m_highlightLocation);
		if (pFPRef)
		{
			TRnd3DPrim::Sphere(pFPRef->GetFocusPoint()->Mtx_GetWorld(), 1.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 6, 6, false, false, -1);
		}
	}
	for (int i = m_pPuzzleController->GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs().Length() - 1; i >= 0; --i)
	{
		if (m_pPuzzleController->GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs()[i].GetFocusPoint()->IsActive())
		{
			TRnd3DPrim::Sphere(m_pPuzzleController->GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs()[i].GetFocusPoint()->Mtx_GetWorld(), 0.8f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 6, 6, false, false, -1);
		}
	}
}

void IInvestigationPuzzle_BlockSlider::MovePiece(TXMLBlockSliderPiece* pPiece, const TXML2DGridLocation& to) // FUNCTION: SHH 0x10e78690
{
	pMovingPiece = pPiece;
	TMatrix4 fromMat(pPiece->m_renderMatrix * GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(pPiece->m_location)->GetFocusPoint()->Mtx_GetWorld());
	fromMat.rl = fromMat.rl;
	TMatrix4 toMat(pPiece->m_renderMatrix * GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(to)->GetFocusPoint()->Mtx_GetWorld());
	toMat.rl = toMat.rl;
	MoveMesh(pPiece->m_pMesh, fromMat, toMat, GetPuzzleControllerData()->m_movementTime);
	m_movingto = to;
	if (GetPuzzleControllerData()->m_SndMove.IsValid())
	{
		GetPuzzleControllerData()->m_SndMove.Set3DPosition(fromMat);
		GetPuzzleControllerData()->m_SndMove.Play();
	}
	if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		TVector worldPos(pMovingPiece->m_pMesh->m_pModel->GetWorldTransform().rl);
		TVector2 screenPos;
		TGO::WorldToScreen(screenPos, worldPos, false);
		float x, y;
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPosScreenSpace(x, y);
		m_cursorOffset = TVector2(x - screenPos.x, y - screenPos.y);
		m_pDraggedMesh = pMovingPiece->m_pMesh;
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->LockCursor(true);
	}
}

TXMLBlockSliderPiece* TXMLBlockSliderPuzzleControllerData::CanMovePiece(const TXML2DGridLocation& from, const TXML2DGridLocation& to) // FUNCTION: SHH 0x10e7a800
{
	TXMLBlockSliderPiece* pPiece = GetPiece(from);
	if (pPiece == NULL)
		return NULL;

	TXML2DGridLocation adjustedTo = pPiece->m_location - from + to;
	TArray<TXML2DGridLocation> dMyNewLocations;
	pPiece->GetMyGridLocations(adjustedTo, dMyNewLocations);
	for (int i = dMyNewLocations.Length() - 1; i >= 0; --i)
	{
		if (!m_focusPointGrid.GetFocusPointRef(dMyNewLocations[i]))
			return NULL;

		for (int j = m_dPuzzlePieces.Length() - 1; j >= 0; --j)
		{
			if (pPiece != &m_dPuzzlePieces.At(j) && m_dPuzzlePieces[j].ThisPieceOccupiesThisPosition(dMyNewLocations[i]))
				return NULL;
		}
	}
	return pPiece;
}

const unsigned char COMMAND_MOUSE_LEFT_CLICK = 79; // g_rgpszCommands[79]

void IInvestigationPuzzle_BlockSlider::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e76920
{
	IInvestigationPuzzleController::Tick(params);
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		const TCommandState& mouseClick = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream), COMMAND_MOUSE_LEFT_CLICK, false, 0);
		if (mouseClick.m_Info.m_FirstOn)
		{
			if (IsCursorInBounds(m_pInvestigation->GetActiveFocusPoint()))
				static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->LockCursor(true);
		}
		if (!mouseClick.m_Info.m_on && !AMeshIsMoving())
			static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->LockCursor(false);
	}
	ProcessPieceMovement(params.elapsed);
	HighlightPiece(params);
	DisplayActions();
	if (m_bSolved || !IsThisControllerActive())
		GetPuzzleControllerData()->RemovePieceDescription();
	if (!IInvestigation::GetActiveInvestigation())
		IInvestigationPuzzleController::End();
}

void IInvestigationPuzzle_BlockSlider::DisplayActions() // FUNCTION: SHH 0x10e76be0
{
	if (m_bSolved)
	{
		switch (m_nDisplayState)
		{
		case 1:
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(3);
			m_nDisplayState = 0;
			break;
		}
	}
	else if (!IsThisControllerActive())
	{
		switch (m_nDisplayState)
		{
		case 1:
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(3);
			m_nDisplayState = 0;
			break;
		}
	}
	else
	{
		_UI::IUIManager* pUI = _UI::IUIManager::Instance();
		TIDString tidsItemSelect("IDS_INVESTIGATION_SLIDER_SELECT");
		TIDString tidsItemMove("IDS_INVESTIGATION_SLIDER_MOVE");
		TIDString tidsBack("IDS_INVESTIGATION_WIRE_BACK");
		switch (m_nDisplayState)
		{
		case 0:
			m_nDisplayState = 1;
			break;
		}
	}
}

void IInvestigationPuzzle_BlockSlider::HighlightPiece(const TGTickParams& params) // FUNCTION: SHH 0x10e76aa0
{
	if (!IsThisControllerActive())
		return;

	IInvestigationFocusPoint* pFocusPoint = GetInvestigationPtr()->GetActiveFocusPoint();
	if (pFocusPoint)
	{
		GetPuzzleControllerData()->TickPieceHighlight(params.elapsed, pFocusPoint->GetState()->GetLocation());
		static_cast<TBlockSliderDebugInfo*>(m_pDebugInfo)->m_highlightLocation = pFocusPoint->GetState()->GetLocation();
	}
	else
	{
		GetPuzzleControllerData()->TickPieceHighlight(params.elapsed, TXML2DGridLocation::INVALID);
		static_cast<TBlockSliderDebugInfo*>(m_pDebugInfo)->m_highlightLocation.SetInvalidLocation();
	}
}

static const double DEGREES_TO_RADIANS = 0.017453292f;

void TXMLBlockSliderPiece::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e794b0
{
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Element("PieceShape", m_shape);
	f.XML_Element("PieceLocation", m_location);
	f.XML_Element("Solution", m_solution);
	f.XML_Attr("Description", m_tidDescription);
	f.XML_Attr("DescriptionTime", m_fDescriptionTime);
	f.XML_Attr("PieceOrientation", orientationString);
	if (f.XML_IsReading())
		m_eOrientation = GetOrientationFromString(orientationString.GetBufPtr());

	f.XML_Element("RotationOffset", rotationOffset);
	if (f.XML_IsReading())
	{
		m_rotationOffset.x = rotationOffset.x * DEGREES_TO_RADIANS;
		m_rotationOffset.y = rotationOffset.y * DEGREES_TO_RADIANS;
		m_rotationOffset.z = rotationOffset.z * DEGREES_TO_RADIANS;
	}
}

void IInvestigationPuzzle_BlockSlider::UpdateFPLocations(const TMatrix4& input) // FUNCTION: SHH 0x10e78460
{
	for (int i = GetPuzzleControllerData()->m_dPuzzlePieces.Length() - 1; i >= 0; --i)
	{
		TXMLFocusPointref* pFPref = GetPuzzleControllerData()->m_focusPointGrid.GetFocusPointRef(GetPuzzleControllerData()->m_dPuzzlePieces[i].m_location);
		if (pFPref)
		{
			IInvestigationFocusPoint* pFP = pFPref->GetFocusPoint();
			if (pFP && GetPuzzleControllerData()->m_dPuzzlePieces[i].m_pMesh)
			{
				TMatrix4 fromMat = GetPuzzleControllerData()->m_dPuzzlePieces[i].m_renderMatrix * pFP->Mtx_GetWorld();
				GetPuzzleControllerData()->m_dPuzzlePieces[i].m_pMesh->Update_Base(fromMat, 1.0f, 1.0f, TVector::ZERO);
			}
		}
	}
}

void TXMLBlockSliderPuzzleControllerData::CreateXMLAssets() // FUNCTION: SHH 0x10e7a500
{
	if (TGO::RunningEngine())
	{
		TXMLPuzzleControllerData::CreateXMLAssets();
		for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
			m_dPuzzlePieces.At(i).CreateXMLAssets();

		if (!m_movementSound.IsEmpty())
		{
			if (!m_SndMove.Init(m_movementSound))
				Warning(WARNING_Programming, TString("Block Slider Puzzle movement sound failed init"));
		}
		if (!m_blockedSound.IsEmpty())
		{
			if (!m_SndBlocked.Init(m_blockedSound))
				Warning(WARNING_Programming, TString("Block Slider Puzzle blocked sound failed init"));
		}
	}
	if (TGO::RunningEditor())
		TXMLPuzzleControllerData::CreateXMLAssets();
}

bool IInvestigationPuzzle_BlockSlider::IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint) // FUNCTION: SHH 0x10e79050
{
	TXMLBlockSliderPiece* pPiece = 0;
	TXMLFocusPointref* pFocusPointRef = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(pFocusPoint);
	if (pFocusPointRef)
		pPiece = GetPuzzleControllerData()->GetPiece(pFocusPointRef->GetLocation());

	if (pPiece)
	{
		TBoundBox bounds;
		pPiece->m_pMesh->GetLocalBounds(0, bounds);
		bounds.m_vMin = pPiece->m_pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMin);
		bounds.m_vMax = pPiece->m_pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMax);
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

void IInvestigationPuzzle_BlockSlider::ProcessPieceMovement(float elapsed) // STUB: SHH 0x10e78a60 // X360 _d names in the shared block (the cursor block is PC-only). Retail declines both TVector::Set for meshPos and the implicit TPuzzleControllerMessage ctor (fi 0x10e7c850) for message; ours declines one or the other: TVector meshPos = ...GetTranslation() (copy-init) declines Set but then expands the ctor (fi goes MISSING); with it, cursorPos assigned (retail copies through the trivial operator=) and screenPos + m_cursorOffset (retail loads m_cursorOffset first) leave only the ctor (/Ob1 budget).
{
	if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && GetPuzzleControllerData()->m_lastPosition.IsValidLocation())
	{
		TVector meshPos;
		meshPos.Set(m_pDraggedMesh->m_pModel->GetWorldTransform().GetTranslation());
		TVector2 screenPos;
		TGO::WorldToScreen(screenPos, meshPos, false);
		TVector2 cursorPos = m_cursorOffset + screenPos;
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->SetCursorPosScreenSpace(cursorPos.x, cursorPos.y);
	}

	if (GetPuzzleControllerData()->m_lastPosition.IsValidLocation() && !AMeshIsMoving())
	{
		TBlockSliderMessageDoneMoving message;
		TXMLFocusPointref* pFPRef_From = GetPuzzleControllerData()->m_focusPointGrid.GetFocusPointRef(GetPuzzleControllerData()->m_lastPosition);
		pFPRef_From->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
		TXMLFocusPointref* pFPRef_To = GetPuzzleControllerData()->m_focusPointGrid.GetFocusPointRef(m_movingto);
		pFPRef_To->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
		pFPRef_From->GetFocusPoint()->Deactivate();
		GetPuzzleControllerData()->DeactivateFocusPoints(pMovingPiece);
		pMovingPiece->m_location = m_movingto;
		GetPuzzleControllerData()->ActivateFocusPoints(pMovingPiece);
		m_pInvestigation->SelectNewFocus(pFPRef_To->GetFocusPoint());
		pFPRef_To->GetFocusPoint()->Activate();
		m_bSolved = TestForSolution();
		GetPuzzleControllerData()->m_lastPosition.SetInvalidLocation();
	}
}

// FUNCTION: SHH 0x10e7d080 ??_ETXMLBlockSliderPuzzleControllerData@@UAEPAXI@Z
// FUNCTION: SHH 0x10e7d0c0 ??1TXMLBlockSliderPuzzleControllerData@@UAE@XZ

// FUNCTION: SHH 0x10e7d1c0 ??1TXMLFocusPointGrid@@QAE@XZ
// FUNCTION: SHH 0x10e7e490 ??$XML_Element@UTRGBA@@@TXMLPropertyFormatter@@QAEXPBDAAUTRGBA@@00@Z
// FUNCTION: SHH 0x10e7f500 ??$XML_Element@UTRGBA@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRGBA@@11@Z
// FUNCTION: SHH 0x10e804e0 ??4TXMLFocusPointGrid@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10e7e150 ??$XML_Element@UTXMLFocusPointGrid@@@TXMLPropertyFormatter@@QAEXPBDAAUTXMLFocusPointGrid@@00@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_Element<TXMLFocusPointGrid>(char const*, TXMLFocusPointGrid&, char const*, char const*);
// FUNCTION: SHH 0x10e7ead0 ??$XML_Element@UTXMLFocusPointGrid@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLFocusPointGrid@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TXMLFocusPointGrid>(TXMLPropertyFormatter&, char const*, TXMLFocusPointGrid&, char const*, char const*);




// FUNCTION: SHH 0x10e7d230 ??0?$TArray@UTXMLFocusPointref@@@@QAE@XZ
template TArray<TXMLFocusPointref>::TArray();
// FUNCTION: SHH 0x10e7d2b0 ??1?$TArray@UTXMLFocusPointref@@@@UAE@XZ
template TArray<TXMLFocusPointref>::~TArray();
// FUNCTION: SHH 0x10e7d3b0 ?OnHeapSwitch@?$TArray@UTXMLFocusPointref@@@@UAEXXZ
template void TArray<TXMLFocusPointref>::OnHeapSwitch();
// FUNCTION: SHH 0x10e7d3f0 ?OnHeapReset@?$TArray@UTXMLFocusPointref@@@@UAEXXZ
template void TArray<TXMLFocusPointref>::OnHeapReset();
// FUNCTION: SHH 0x10e7d4c0 ??0?$TArray@UTMXLFocusPointBlock@@@@QAE@XZ
template TArray<TMXLFocusPointBlock>::TArray();
// FUNCTION: SHH 0x10e7d540 ??1?$TArray@UTMXLFocusPointBlock@@@@UAE@XZ
template TArray<TMXLFocusPointBlock>::~TArray();
// FUNCTION: SHH 0x10e7d640 ?OnHeapSwitch@?$TArray@UTMXLFocusPointBlock@@@@UAEXXZ
template void TArray<TMXLFocusPointBlock>::OnHeapSwitch();
// FUNCTION: SHH 0x10e7d680 ?OnHeapReset@?$TArray@UTMXLFocusPointBlock@@@@UAEXXZ
template void TArray<TMXLFocusPointBlock>::OnHeapReset();
// FUNCTION: SHH 0x10e7dd50 ??0?$TArray@UTXMLBlockSliderPiece@@@@QAE@XZ
template TArray<TXMLBlockSliderPiece>::TArray();
// FUNCTION: SHH 0x10e7ddd0 ??1?$TArray@UTXMLBlockSliderPiece@@@@UAE@XZ
template TArray<TXMLBlockSliderPiece>::~TArray();
// FUNCTION: SHH 0x10e7ded0 ?Clear@?$TArray@UTXMLBlockSliderPiece@@@@QAEXXZ
template void TArray<TXMLBlockSliderPiece>::Clear();
// FUNCTION: SHH 0x10e7df60 ?OnHeapSwitch@?$TArray@UTXMLBlockSliderPiece@@@@UAEXXZ
template void TArray<TXMLBlockSliderPiece>::OnHeapSwitch();
// FUNCTION: SHH 0x10e7dfa0 ?OnHeapReset@?$TArray@UTXMLBlockSliderPiece@@@@UAEXXZ
template void TArray<TXMLBlockSliderPiece>::OnHeapReset();
// FUNCTION: SHH 0x10e7e790 ?At@?$TArray@UTXMLFocusPointref@@@@QBEABUTXMLFocusPointref@@H@Z
template TXMLFocusPointref const& TArray<TXMLFocusPointref>::At(int)const ;
// FUNCTION: SHH 0x10e7e880 ?At@?$TArray@UTMXLFocusPointBlock@@@@QBEABUTMXLFocusPointBlock@@H@Z
template TMXLFocusPointBlock const& TArray<TMXLFocusPointBlock>::At(int)const ;
// FUNCTION: SHH 0x10e7e970 ?At@?$TArray@UTXMLBlockSliderPiece@@@@QAEAAUTXMLBlockSliderPiece@@H@Z
template TXMLBlockSliderPiece& TArray<TXMLBlockSliderPiece>::At(int);
// FUNCTION: SHH 0x10e7ea70 ??$Destroy@PAUTXMLBlockSliderPiece@@@opt@@YAXPAUTXMLBlockSliderPiece@@0@Z
template void opt::Destroy<TXMLBlockSliderPiece*>(TXMLBlockSliderPiece*, TXMLBlockSliderPiece*);
// FUNCTION: SHH 0x10e7ed70 ??$XML_ElementList@UTXMLBlockSliderPiece@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBlockSliderPiece@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLBlockSliderPiece>(TXMLPropertyFormatter&, char const*, TArray<TXMLBlockSliderPiece>&, int);
// FUNCTION: SHH 0x10e7f1a0 ??$XML_ElementList@UTXMLBlockSliderPiece@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBlockSliderPiece@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLBlockSliderPiece>(TXMLPropertyFormatter&, char const*, TArray<TXMLBlockSliderPiece>&, int);
// FUNCTION: SHH 0x10e7f330 ??$XML_ElementList@UTXMLBlockSliderPiece@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBlockSliderPiece@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLBlockSliderPiece>(TXMLPropertyFormatter&, char const*, TArray<TXMLBlockSliderPiece>&, int);
// FUNCTION: SHH 0x10e7f7a0 ?SetLength@?$TArray@UTXMLBlockSliderPiece@@@@QAEXHABUTXMLBlockSliderPiece@@@Z
template void TArray<TXMLBlockSliderPiece>::SetLength(int, TXMLBlockSliderPiece const&);
// FUNCTION: SHH 0x10e7fbf0 ?Add@?$TArray@UTXMLBlockSliderPiece@@@@QAEHABUTXMLBlockSliderPiece@@@Z
template int TArray<TXMLBlockSliderPiece>::Add(TXMLBlockSliderPiece const&);
// FUNCTION: SHH 0x10e7fe50 ?Erase@?$TArray@UTXMLBlockSliderPiece@@@@QAEXPAUTXMLBlockSliderPiece@@0@Z
template void TArray<TXMLBlockSliderPiece>::Erase(TXMLBlockSliderPiece*, TXMLBlockSliderPiece*);
// FUNCTION: SHH 0x10e7ff50 ?SetAllocLength@?$TArray@UTXMLBlockSliderPiece@@@@QAEXH@Z
template void TArray<TXMLBlockSliderPiece>::SetAllocLength(int);
// FUNCTION: SHH 0x10e800d0 ?Expand@?$TArray@UTXMLBlockSliderPiece@@@@AAEXH@Z
template void TArray<TXMLBlockSliderPiece>::Expand(int);
// FUNCTION: SHH 0x10e80170 ??0?$TArray@UTXMLFocusPointref@@@@QAE@ABU0@@Z
template TArray<TXMLFocusPointref>::TArray(TArray<TXMLFocusPointref> const&);
// FUNCTION: SHH 0x10e80240 ??0?$TArray@UTMXLFocusPointBlock@@@@QAE@ABU0@@Z
template TArray<TMXLFocusPointBlock>::TArray(TArray<TMXLFocusPointBlock> const&);
// FUNCTION: SHH 0x10e80580 ?Allocate@?$TArray@UTXMLBlockSliderPiece@@@@CAPAUTXMLBlockSliderPiece@@H@Z
template TXMLBlockSliderPiece* TArray<TXMLBlockSliderPiece>::Allocate(int);
// FUNCTION: SHH 0x10e805d0 ?MoveToNewBuffer@?$TArray@UTXMLBlockSliderPiece@@@@AAEXXZ
template void TArray<TXMLBlockSliderPiece>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e80720 ??4?$TArray@UTXMLFocusPointref@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLFocusPointref>& TArray<TXMLFocusPointref>::operator=(TArray<TXMLFocusPointref> const&);
// FUNCTION: SHH 0x10e80800 ?Add@?$TArray@UTXMLFocusPointref@@@@QAEXABU1@@Z
template void TArray<TXMLFocusPointref>::Add(TArray<TXMLFocusPointref> const&);
// FUNCTION: SHH 0x10e80890 ??4?$TArray@UTMXLFocusPointBlock@@@@QAEAAU0@ABU0@@Z
template TArray<TMXLFocusPointBlock>& TArray<TMXLFocusPointBlock>::operator=(TArray<TMXLFocusPointBlock> const&);
// FUNCTION: SHH 0x10e80970 ?Add@?$TArray@UTMXLFocusPointBlock@@@@QAEXABU1@@Z
template void TArray<TMXLFocusPointBlock>::Add(TArray<TMXLFocusPointBlock> const&);
// FUNCTION: SHH 0x10e80ad0 ?Reset@?$TArray@UTXMLFocusPointref@@@@QAEXXZ
template void TArray<TXMLFocusPointref>::Reset();
// FUNCTION: SHH 0x10e80b90 ??$Add@PBUTXMLFocusPointref@@@?$TArray@UTXMLFocusPointref@@@@QAEXPBUTXMLFocusPointref@@0@Z
template void TArray<TXMLFocusPointref>::Add<TXMLFocusPointref const*>(TXMLFocusPointref const*, TXMLFocusPointref const*);
// FUNCTION: SHH 0x10e80bd0 ?Reset@?$TArray@UTMXLFocusPointBlock@@@@QAEXXZ
template void TArray<TMXLFocusPointBlock>::Reset();
// FUNCTION: SHH 0x10e80c90 ??$Add@PBUTMXLFocusPointBlock@@@?$TArray@UTMXLFocusPointBlock@@@@QAEXPBUTMXLFocusPointBlock@@0@Z
template void TArray<TMXLFocusPointBlock>::Add<TMXLFocusPointBlock const*>(TMXLFocusPointBlock const*, TMXLFocusPointBlock const*);
// FUNCTION: SHH 0x10e7e650 ??_E?$TArray@UTXMLFocusPointref@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e7e690 ??_E?$TArray@UTMXLFocusPointBlock@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e7e750 ??_G?$TArray@UTXMLBlockSliderPiece@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10e7ce70 ??0TXMLFocusPointGrid@@QAE@XZ
// FUNCTION: SHH 0x10e7cf50 ??1TXMLPuzzleControllerData@@UAE@XZ // Open. The block-slider controller-data constructor is needed to emit the retail copy.
// FUNCTION: SHH 0x10e7cfd0 ?Init@TXMLPuzzleControllerData@@UAE_NXZ // Open. The block-slider controller-data constructor is needed to emit the retail copy.
// FUNCTION: SHH 0x10e7cfe0 ??_ETXMLPuzzleControllerData@@UAEPAXI@Z // Open. The block-slider controller-data constructor is needed to emit the retail copy.
// FUNCTION: SHH 0x10e7efc0 ??0TXMLBlockSliderPiece@@QAE@XZ
// FUNCTION: SHH 0x10e7f8f0 ??0TXMLBlockSliderPiece@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e7fb20 ??0TXMLFocusPointGrid@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e80310 ??4TXMLBlockSliderPiece@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10e7c670 ??_EIInvestigationPuzzle_BlockSlider@@UAEPAXI@Z
// FUNCTION: SHH 0x10e80cd0 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e80e50 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e80e80 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e81020 ??_G?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e7cc40 ??_GIInvestigationPuzzleController@@UAEPAXI@Z // Base-class deleting destructor emitted by the inline constructor.
// FUNCTION: SHH 0x10e7d750 ??0?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAE@XZ
template TArray<IInvestigationPuzzleController::TMeshMovementData>::TArray();
// FUNCTION: SHH 0x10e7d7d0 ??1?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAE@XZ
template TArray<IInvestigationPuzzleController::TMeshMovementData>::~TArray();
// FUNCTION: SHH 0x10e7d8e0 ?Clear@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::Clear();
// FUNCTION: SHH 0x10e7d980 ?OnHeapSwitch@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e7d9c0 ?OnHeapReset@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::OnHeapReset();
// FUNCTION: SHH 0x10e7daa0 ??0?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAE@XZ
template TArray<IInvestigationPuzzleController::TMeshFadeData>::TArray();
// FUNCTION: SHH 0x10e7db20 ??1?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAE@XZ
template TArray<IInvestigationPuzzleController::TMeshFadeData>::~TArray();
// FUNCTION: SHH 0x10e7dc30 ?OnHeapSwitch@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e7dc70 ?OnHeapReset@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::OnHeapReset();
// FUNCTION: SHH 0x10e7e6d0 ??_G?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e7e710 ??_G?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAEPAXI@Z


// FUNCTION: SHH 0x10e7e290 ??$XML_ElementList@UTXMLBlockSliderPiece@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLBlockSliderPiece@@@@H@Z // Stream and array helper reservations leave the formatter frame 672 bytes short.
// FUNCTION: SHH 0x10e80650 ??$UninitializedCopy@PAUTXMLBlockSliderPiece@@PAU1@@opt@@YAXPAUTXMLBlockSliderPiece@@00@Z
// FUNCTION: SHH 0x10e80a00 ??$MoveOpt@PAUTXMLBlockSliderPiece@@PAU1@@detail@opt@@YAXPAUTXMLBlockSliderPiece@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10e7c6f0 ?GetTypeInfo@TBlockSliderMessageDoneMoving@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e7c720 ?IsTypeOf@TBlockSliderMessageDoneMoving@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e7c7a0 ?GetParentTypeInfo@TBlockSliderMessageDoneMoving@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e7c7d0 ?GetTypeName@TBlockSliderMessageDoneMoving@@UAEPBDXZ
// FUNCTION: SHH 0x10e7c7f0 ??1TBlockSliderMessageDoneMoving@@UAE@XZ
// FUNCTION: SHH 0x10e7c810 ??_GTBlockSliderMessageDoneMoving@@UAEPAXI@Z
// FUNCTION: SHH 0x10e7c850 ??0TPuzzleControllerMessage@@QAE@XZ
// FUNCTION: SHH 0x10e7b0d0 static ValidateName
