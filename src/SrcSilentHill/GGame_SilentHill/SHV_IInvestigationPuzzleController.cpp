#include "SHV_IInvestigationPuzzleController.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdSequenceOptimizers.hpp"
#include "XMLDataLoader.hpp"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "StdMathInclude.h"
#include "StdMathBound.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.hpp"
// Name inferred; matches the inline linear-interpolation helper in ILensGlow.cpp.
static inline float InterpValues(float a, float b, float t) { return a * (1.0f - t) + b * t; }
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
// flags: /D RND_EXTERNAL


































IInvestigationPuzzleController::~IInvestigationPuzzleController() // FUNCTION: SHH 0x10e9f760
{
	delete m_pXMLData;
	m_pXMLData = 0;
}

void IInvestigationPuzzleController::Reset() // FUNCTION: SHH 0x10e9f8d0
{
	m_dSelectedFPList.Clear();
}

void IInvestigationPuzzleController::SendActivateFPTriggers() // FUNCTION: SHH 0x10e9f8f0
{

	for (int i = 0; i < m_dSuccessActivateFPList.Length(); ++i)
		m_dSuccessActivateFPList.At(i)->Activate();
}

void IInvestigationPuzzleController::SendDeactivateFPTriggers() // FUNCTION: SHH 0x10e9f950
{

	for (int i = 0; i < m_dSuccessDeactivateFPList.Length(); ++i)
	{
		m_dSuccessDeactivateFPList.At(i)->Deactivate();
	}



	for (int i = 0; i < m_dPuzzleFPList.Length(); ++i)
	{
		m_dPuzzleFPList.At(i)->Deactivate();
	}
}
void IInvestigationPuzzleController::SendSuccessTriggers() // FUNCTION: SHH 0x10e9fa10
{

	for (int i = 0; i < m_dSuccessTriggerList.Length(); ++i)
		SendTrigger(m_dSuccessTriggerList.At(i).GetPtr(), false);
}

void IInvestigationPuzzleController::SendAllTriggers() // FUNCTION: SHH 0x10e9fa90
{



	SendActivateFPTriggers();


	SendDeactivateFPTriggers();


	SendSuccessTriggers();
}

void IInvestigationPuzzleController::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // STUB: SHH 0x10e9fad0 // All 812 instructions equal; frame 0x2c0 vs 0x358: retail reserves 192 bytes for an explored inline XML_Deserialize (XMLDataLoader.hpp:18) and explores no TArray::At in the four loops.
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (TGO::RunningEngine())
		return;

	if (m_pXMLData && m_puzzleXMLDirectory != m_puzzleXMLFile)
	{
		m_pXMLData->Clear();
		if (m_puzzleXMLDirectory == TString("gameinfo\\puzzles"))
		{
			m_puzzleXMLDirectory.Append('\\');
			m_puzzleXMLDirectory.Append(m_puzzleXMLFile);
			m_puzzleXMLFile = m_puzzleXMLDirectory;
		}
		TFileName fileName(m_puzzleXMLFile.Res_GetFile());
		if ((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && StdGetInterface()->base.pIF->pRes->QueryResourceExists(fileName.GetFullFilePath(), RESOURCETYPE_BINARY_XML))
			|| StdGetInterface()->base.pIF->pRes->QueryResourceExists(fileName.GetFullFilePath(), RESOURCETYPE_XML))
		{
			StdGetInterface()->base.pIF->pRes->BeginDebugLock();
			bool bLoaded = TXMLDataLoader::XML_Deserialize("Puzzle", *m_pXMLData, fileName, true);
			StdGetInterface()->base.pIF->pRes->EndDebugLock();
			if (!bLoaded || !m_pXMLData->ValidatePuzzleData())
				Warning(WARNING_Programming, TString("File %s doesn't contain a valid puzzle", m_puzzleXMLFile.GetBufPtr()));
			else
				m_pXMLData->CreateXMLAssets();
		}
		else
			Warning(WARNING_Programming, TString("File %s doesn't contain a valid puzzle", m_puzzleXMLFile.GetBufPtr()));
		m_puzzleXMLDirectory = m_puzzleXMLFile;
	}

	if (m_pXMLData)
	{
		m_pXMLData->GetFocusPointGrid().SetPuzzleScaleX(m_puzzleScaleX);
		m_pXMLData->GetFocusPointGrid().SetPuzzleScaleY(m_puzzleScaleY);
		m_pXMLData->SetShowArrow(m_bDrawArrow);
		m_pXMLData->SlayEdRender(dList, Mtx_GetWorld());
	}

	for (int i = 0; i < m_dPuzzleFPList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dPuzzleFPList.At(i).GetPtr(), g_colorBlack, true, 1.0f, false));

	for (int i = 0; i < m_dSuccessActivateFPList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dSuccessActivateFPList.At(i).GetPtr(), g_colorGreen, true, 1.0f, false));

	for (int i = 0; i < m_dSuccessDeactivateFPList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dSuccessDeactivateFPList.At(i).GetPtr(), g_colorRed, true, 1.0f, false));

	for (int i = 0; i < m_dSuccessTriggerList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dSuccessTriggerList.At(i).GetPtr(), g_colorBlue, true, 1.0f, false));
}
















int IInvestigationPuzzleController::SlayEd_Tick(float elapsed) // FUNCTION: SHH 0x10ea09c0
{
	enum { SLAYED_UPDATE_DRAW_INFO = 2 };

	if (unk330)
	{
		unk330 = false;
		return IEntity::SlayEd_Tick(elapsed) | SLAYED_UPDATE_DRAW_INFO;
	}
	return IEntity::SlayEd_Tick(elapsed);
}

void IInvestigationPuzzleController::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x10ea0a10
{



	unk330 = unk331;
	IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
	UpdateFPLocations(input);
}
void IInvestigationPuzzleController::SelectFocusPoint(IInstancePtr<IInvestigationFocusPoint> pFP) // FUNCTION: SHH 0x10ea0a60
{
	if (pFP->IsPuzzle())
		m_dSelectedFPList.Add(pFP);

	if (m_dSelectedFPList.Length() >= m_nNumSelectForAction)
	{
		PerformSelectionAction();
		m_dSelectedFPList.Clear();
	}
}

void IInvestigationPuzzleController::PerformSelectionAction() // FUNCTION: SHH 0x10ea0b10
{
}


void IInvestigationPuzzleController::DisplaySelection() // FUNCTION: SHH 0x10ea0b20
{
}


bool IInvestigationPuzzleController::IsSolved() // FUNCTION: SHH 0x10ea0b30
{
	if (m_bSolved)
		return true;

	bool bSolved = TestForSolution();
	return bSolved;
}


bool IInvestigationPuzzleController::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10ea0b70
{
	if (m_pInvestigation->GetActiveFocusPoint())
	{
		m_pInvestigation->GetActiveFocusPoint()->GetState()->ProcessState(input, elapsed);
		return true;
	}
	else
	{
		return false;
	}
}

void IInvestigationPuzzleController::Prop_Serialize() // FUNCTION: SHH 0x10ea0c00
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("Investigation", m_pInvestigation, 6);
	GetClassScriptDef()->Prop_AddInstPtrList("Puzzle Focus Points", m_dPuzzleFPList, 255, 6);
	GetClassScriptDef()->Prop_AddInstPtrList("Focus Points to Activate on puzzle completion", m_dSuccessActivateFPList, 255, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Focus Points to Deactivate on puzzle completion", m_dSuccessDeactivateFPList, 255, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Objects to trigger on puzzle completion", m_dSuccessTriggerList, 255, 0);
	GetClassScriptDef()->Prop_AddBool("Disable On Success", m_bDisableOnSuccess, 0)->SetHelpText("Should this puzzle controller disables all its focus points when the puzzles is solved");
	if (m_pXMLData)
	{
		GetScriptDef()->Prop_AddRes("Puzzle File Name", "gameinfo\\puzzles", "gameinfo\\puzzles", ".xml", m_puzzleXMLFile, 0)->nSlayEdPropType = 3;
		GetScriptDef()->Prop_AddFlt("Puzzle Scale X", m_puzzleScaleX, 0, 0.001f, 1.0e38f)->nSlayEdPropType = 2;
		GetScriptDef()->Prop_AddFlt("Puzzle Scale Y", m_puzzleScaleY, 0, 0.001f, 1.0e38f)->nSlayEdPropType = 2;
		GetScriptDef()->Prop_AddBool("Draw Direction Arrow", m_bDrawArrow, 0)->nSlayEdPropType = 2;
	}
}



INSTANCE_IMPLEMENT(IInvestigationPuzzleController, IEntity) // FUNCTION: SHH 0x10ea0e80 // FUNCTION: SHH 0x10ea0e90 // FUNCTION: SHH 0x10ea0ea0 // FUNCTION: SHH 0x10ea0eb0 // FUNCTION: SHH 0x10ea0ec0
void IInvestigationPuzzleController::SetFocusPoints(const TArray<IInstancePtr<IInvestigationFocusPoint> >& dPuzzleFPList) // FUNCTION: SHH 0x10ea0f00
{
	m_dPuzzleFPList.Clear();
	for (int i = dPuzzleFPList.Length() - 1; i >= 0; --i)
	{
		if (dPuzzleFPList.At(i) && dPuzzleFPList.At(i)->IsPuzzle())
		{
			m_dPuzzleFPList.Add(dPuzzleFPList.At(i));
		}
	}
}

void IInvestigationPuzzleController::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ea0fb0
{
	ProcessMeshMovement(params.elapsed);
	ProcessMeshFade(params.elapsed);


	if (m_bDrawDebug)
	{
		if (m_pXMLData)
		{
			m_pXMLData->DebugRender();
		}
		if (m_pDebugInfo)
		{
			m_pDebugInfo->DrawDebugInfo();
		}
	}


	if (m_bSolved && !m_bAlreadySolved)
	{
		m_bAlreadySolved = true;
		if (m_bDisableOnSuccess)
			for (int i = m_dPuzzleFPList.Length() - 1; i >= 0; --i)
			{
				m_dPuzzleFPList.At(i)->Deactivate();
			}

		End();
	}
}

void IInvestigationPuzzleController::PreCache() // FUNCTION: SHH 0x10ea10d0
{
	if (TGO::RunningEditor())
		return;



	TFileName fileName(m_puzzleXMLFile);
	bool bPreCached = false;

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_BINARY_XML, 0);
		bPreCached = true;
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_XML, 0);
		bPreCached = true;
	}

	m_bPuzzleValid = (m_pXMLData == 0);
	if (!m_bPuzzleValid && bPreCached)
	{
		LoadXML();
		if (m_pXMLData)
			PreCacheDataFromXML();
	}
}




void IInvestigationPuzzleController::LoadXML() // FUNCTION: SHH 0x10ea1230
{
	TFileName fileName(m_puzzleXMLFile);
	if (!m_puzzleXMLFile.IsEmpty())
		m_bPuzzleValid = TXMLDataLoader::XML_Deserialize("Puzzle", *m_pXMLData, fileName, true);
}

bool IInvestigationPuzzleController::ValidateXML() // FUNCTION: SHH 0x10ea12f0
{
	if (!m_pXMLData)
		return true;

	m_pXMLData->GetFocusPointGrid().SetPuzzleScaleX(m_puzzleScaleX);
	m_pXMLData->GetFocusPointGrid().SetPuzzleScaleY(m_puzzleScaleY);

	m_bPuzzleValid &= m_pXMLData->ValidatePuzzleData();

	return m_bPuzzleValid;
}

void IInvestigationPuzzleController::PreCacheDataFromXML() // FUNCTION: SHH 0x10ea13b0
{
	m_pXMLData->PreCacheDataFromXML();
}

void IInvestigationPuzzleController::CreateXMLAssets() // FUNCTION: SHH 0x10ea13e0
{
	m_pXMLData->CreateXMLAssets();
}

bool IInvestigationPuzzleController::Init() // FUNCTION: SHH 0x10ea1410
{
	if (!m_bPuzzleValid)
		LoadXML();

	if (!ValidateXML())
		return false;



	if (!IObject::Init())
		return false;

	if (m_bTickAlways)
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	}

	if (m_pXMLData && m_bPuzzleValid)
	{
		CreateXMLAssets();





		m_bPuzzleValid = m_pXMLData->Init();



		if (GetInvestigationPtr() && m_bPuzzleValid)
		{
			m_bPuzzleValid &= m_pXMLData->CreateFocusPoints(GetInvestigationPtr());

			IObject* pParent = Hier_GetParent();
			if (pParent)
			{
				m_pXMLData->SetFocusPointParent(pParent);
				pParent->Hier_ReorderLast(this);
			}
		}
		else
		{
			m_bPuzzleValid = false;
		}
		if (!m_bPuzzleValid)
		{
			m_pXMLData->Clear();
			Warning(WARNING_Programming, TString("Invalid Puzzle tell Neal or Kurt"));
		}
	}

	return true;
}


void IInvestigationPuzzleController::Start() // FUNCTION: SHH 0x10ea16f0
{
	if (!m_bTickAlways)
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	}
}



void IInvestigationPuzzleController::End() // FUNCTION: SHH 0x10ea1720
{
	if (!m_bTickAlways)
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}


bool IInvestigationPuzzleController::IsThisControllerActive() // FUNCTION: SHH 0x10ea1750
{
	if (!IInvestigation::GetActiveInvestigation())
		return false;

	if (IInvestigation::GetActiveInvestigation()->GetPuzzleController() != this)
		return false;

	if (!IInvestigation::GetActiveInvestigation()->IsPuzzleActive())
		return false;

	return true;
}


bool IInvestigationPuzzleController::ProcessInterrupt() // FUNCTION: SHH 0x10ea17b0
{
	bool bPlayerDying = TGO::GetPlayer()->IsDeathInitiated(); // the original reads it and never uses it

	if (!m_bTickAlways)
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);

	return true;
}

void IInvestigationPuzzleController::InitInLevel() // FUNCTION: SHH 0x10ea1800
{
	IObject::InitInLevel();



	if (m_bSolved && !m_bAlreadySolved)
	{
		m_bAlreadySolved = true;
		if (m_bDisableOnSuccess)
		{
			for (int i = m_dPuzzleFPList.Length() - 1; i >= 0; --i)
				m_dPuzzleFPList.At(i)->Deactivate();
		}

		SendSuccessTriggers();
	}
}

void IInvestigationPuzzleController::MoveMesh(TGMMesh* pMesh, const TMatrix4& from, const TMatrix4& to, float moveTime) // FUNCTION: SHH 0x10ea18b0
{
	TMeshMovementData newData;

	ASSERT(pMesh);
	newData.m_meshMovementTimer = 0.0f;
	newData.m_meshMovementTime = moveTime;
	newData.m_pCurrentlyMovingMesh = pMesh;
	newData.m_meshFrom = from;
	newData.m_meshTo = to;
	m_dMeshMovementData.Add(newData);
}
void IInvestigationPuzzleController::ProcessMeshMovement(float elapsed) // FUNCTION: SHH 0x10ea1950
{
	if (m_bMeshMovementPaused)
		return;



	for (int i = m_dMeshMovementData.Length() - 1; i >= 0; --i)
	{
		m_dMeshMovementData[i].m_meshMovementTimer += elapsed;

		float fraction = m_dMeshMovementData[i].m_meshMovementTimer / m_dMeshMovementData[i].m_meshMovementTime;
		fraction = MClamp(fraction, 0.0f, 1.0f);
		TMatrix4 newPosition;
		Matrix4Interpolate(newPosition, m_dMeshMovementData[i].m_meshFrom, m_dMeshMovementData[i].m_meshTo, fraction);
		m_dMeshMovementData[i].m_pCurrentlyMovingMesh->Update_Base(newPosition, elapsed, 1.0f, TVector::ZERO);

		if (fraction >= 1.0)
			m_dMeshMovementData.Remove(i);
	}
}

bool IInvestigationPuzzleController::MeshMoving(TGMMesh* pMesh) // FUNCTION: SHH 0x10ea1b80
{
	for (int i = m_dMeshMovementData.Length() - 1; i >= 0; --i)
	{

		if (m_dMeshMovementData[i].m_pCurrentlyMovingMesh == pMesh)
			return true;
	}

	return false;
}

void IInvestigationPuzzleController::FadeMesh(TGMMesh* pMesh, bool bFadeOut, float fadeOutTime) // FUNCTION: SHH 0x10ea1be0
{
	TMeshFadeData newData;

	ASSERT(pMesh);
	newData.m_meshFadeOutTimer = 0.0f;
	newData.m_meshFadeOutTime = fadeOutTime;
	newData.m_pCurrentlyFadingOutMesh = pMesh;
	newData.m_bFadingOut = bFadeOut;
	m_dMeshFadeData.Add(newData);
}

void IInvestigationPuzzleController::ProcessMeshFade(float elapsed) // FUNCTION: SHH 0x10ea1c60
{
	for (int i = m_dMeshFadeData.Length() - 1; i >= 0; --i)
	{
		if (m_dMeshFadeData[i].m_bFadingOut)
		{
			if (!m_bMeshFadeOutPaused)
				m_dMeshFadeData[i].m_meshFadeOutTimer += elapsed;
			float fLerp = m_dMeshFadeData[i].m_meshFadeOutTimer / m_dMeshFadeData[i].m_meshFadeOutTime;
			fLerp = MClamp(fLerp, 0.0f, 1.0f);
			if (m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel.IsResourceValid())
			{
				m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel->VisualHint_Tint(InterpValues(1.0f, 0.0f, fLerp), TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TRGBA(0.0f, 0.0f, 0.0f, 0.0f), false);
			}
			if (fLerp >= 1.0f)
			{
				m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel->SetVisible(false);
				m_dMeshFadeData.Remove(i);
			}
		}
		else
		{
			if (m_dMeshFadeData[i].m_meshFadeOutTimer == 0.0f)
				m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel->SetVisible(true);
			if (!m_bMeshFadeOutPaused)
				m_dMeshFadeData[i].m_meshFadeOutTimer += elapsed;
			float fLerp = m_dMeshFadeData[i].m_meshFadeOutTimer / m_dMeshFadeData[i].m_meshFadeOutTime;
			fLerp = MClamp(fLerp, 0.0f, 1.0f);
			if (m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel.IsResourceValid())
			{
				m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel->VisualHint_Tint(InterpValues(0.0f, 1.0f, fLerp), TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TRGBA(0.0f, 0.0f, 0.0f, 0.0f), false);
			}
			if (fLerp >= 1.0f)
				m_dMeshFadeData.Remove(i);
		}
	}
}








bool IInvestigationPuzzleController::MeshFading(TGMMesh* pMesh) // FUNCTION: SHH 0x10ea22a0
{
	// The original uses the movement list's length to scan the fade list.
	for (int i = m_dMeshMovementData.Length() - 1; i >= 0; --i)
	{

		if (m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh == pMesh)
			return true;
	}

	return false;
}

void IInvestigationPuzzleController::SetInvestigationObject(IInstancePtr<IInvestigation> pInvestigation) // FUNCTION: SHH 0x10ea2300
{
	m_pInvestigation = pInvestigation;
}
bool IInvestigationPuzzleController::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10ea2330
{
	IObject::SerializePersistentData(aArchive);

	aArchive << m_bSolved;

	return aArchive.errorMessage == 0;
}

void IInvestigationPuzzleController::ConvertToScreenBounds(TBoundBox& bounds, TVector2& min, TVector2& max) // FUNCTION: SHH 0x10ea2370
{
	TVector2 p1;
	TGO::WorldToScreen(p1, TVector(bounds.m_vMin), false);
	TVector2 p2;
	TGO::WorldToScreen(p2, TVector(bounds.m_vMax), false);
	min.x = MathMin(p1.x, p2.x);
	min.y = MathMin(p1.y, p2.y);
	max.x = MathMax(p1.x, p2.x);
	max.y = MathMax(p1.y, p2.y);
}

void TXMLPuzzleControllerData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ea2540
{
	f.XML_Element("puzzles:FocusPointGrid", m_focusPointGrid, 0, "id");
}

void TXMLPuzzleControllerData::Clear() // FUNCTION: SHH 0x10ea2580
{
	m_focusPointGrid.Clear();
}

bool TXMLPuzzleControllerData::ValidatePuzzleData() // FUNCTION: SHH 0x10ea25a0
{
	return m_focusPointGrid.ValidateXMLData();
}

void TXMLPuzzleControllerData::PreCacheDataFromXML() // FUNCTION: SHH 0x10ea25c0
{
}

void TXMLPuzzleControllerData::CreateXMLAssets() // FUNCTION: SHH 0x10ea25d0
{
	m_focusPointGrid.CreateXMLAssets();
}


void TXMLPuzzleControllerData::DebugRender() // FUNCTION: SHH 0x10ea25f0
{
	m_focusPointGrid.DebugRender();
}

void TXMLPuzzleControllerData::SlayEdRender(TArray<TInstRenderData*>& renderData, const TMatrix4& worldMat) // FUNCTION: SHH 0x10ea2610
{
	m_focusPointGrid.SlayEdRender(renderData, worldMat);
}









bool TXMLPuzzleControllerData::CreateFocusPoints(IInvestigation* pInvestigationObject) // FUNCTION: SHH 0x10ea2630
{
	ASSERT(pInvestigationObject);
	return m_focusPointGrid.CreateFocusPoints(m_eFocusPointType, pInvestigationObject);
}

void TXMLPuzzleControllerData::SetFocusPointParent(IObject* pParent) // FUNCTION: SHH 0x10ea2690
{
	m_focusPointGrid.SetFocusPointParent(pParent);
}

// FUNCTION: SHH 0x10ea4cf0 ?At@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QBEABU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z
template const IInstancePtr<IInvestigationFocusPoint>& TArray<IInstancePtr<IInvestigationFocusPoint> >::At(int) const;

// FUNCTION: SHH 0x10ea3280 ?Add@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEHABUTMeshMovementData@IInvestigationPuzzleController@@@Z
template int TArray<IInvestigationPuzzleController::TMeshMovementData>::Add(const IInvestigationPuzzleController::TMeshMovementData&);
// FUNCTION: SHH 0x10ea34d0 ?Remove@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAE_NH@Z
template bool TArray<IInvestigationPuzzleController::TMeshMovementData>::Remove(int);
// FUNCTION: SHH 0x10ea3540 ?Add@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAEHABUTMeshFadeData@IInvestigationPuzzleController@@@Z
template int TArray<IInvestigationPuzzleController::TMeshFadeData>::Add(const IInvestigationPuzzleController::TMeshFadeData&);
// FUNCTION: SHH 0x10ea36c0 ?Remove@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAE_NH@Z
template bool TArray<IInvestigationPuzzleController::TMeshFadeData>::Remove(int);
// FUNCTION: SHH 0x10ea44f0 ??$Prop_AddInstPtr@UIInvestigation@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIInvestigation@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IInvestigation>(const char*, IInstancePtr<IInvestigation>&, unsigned short);
// FUNCTION: SHH 0x10ea45b0 ??0TMeshMovementData@IInvestigationPuzzleController@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10ea4620 ?At@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEAAUTMeshMovementData@IInvestigationPuzzleController@@H@Z
template IInvestigationPuzzleController::TMeshMovementData& TArray<IInvestigationPuzzleController::TMeshMovementData>::At(int);
// FUNCTION: SHH 0x10ea4720 ?Erase@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEXPAUTMeshMovementData@IInvestigationPuzzleController@@0@Z
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::Erase(IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*);
// FUNCTION: SHH 0x10ea4840 ?Expand@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@AAEXH@Z
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::Expand(int);
// FUNCTION: SHH 0x10ea48e0 ?MoveToNewBuffer@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@AAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ea4960 ?At@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAEAAUTMeshFadeData@IInvestigationPuzzleController@@H@Z
template IInvestigationPuzzleController::TMeshFadeData& TArray<IInvestigationPuzzleController::TMeshFadeData>::At(int);
// FUNCTION: SHH 0x10ea4a50 ?Erase@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAEXPAUTMeshFadeData@IInvestigationPuzzleController@@0@Z
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::Erase(IInvestigationPuzzleController::TMeshFadeData*, IInvestigationPuzzleController::TMeshFadeData*);
// FUNCTION: SHH 0x10ea4b60 ?Expand@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@AAEXH@Z
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::Expand(int);
// FUNCTION: SHH 0x10ea4c00 ?MoveToNewBuffer@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@AAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ea5850 ?SetAllocLength@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEXH@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::SetAllocLength(int);
// FUNCTION: SHH 0x10ea5a00 ?Allocate@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@CAPAUTMeshMovementData@IInvestigationPuzzleController@@H@Z
template IInvestigationPuzzleController::TMeshMovementData* TArray<IInvestigationPuzzleController::TMeshMovementData>::Allocate(int);
// FUNCTION: SHH 0x10ea5a50 ??$UninitializedCopy@PAUTMeshMovementData@IInvestigationPuzzleController@@PAU12@@opt@@YAXPAUTMeshMovementData@IInvestigationPuzzleController@@00@Z
template void opt::UninitializedCopy<IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*>(IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*);
// FUNCTION: SHH 0x10ea5b20 ?SetAllocLength@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAEXH@Z
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::SetAllocLength(int);
// FUNCTION: SHH 0x10ea5d70 ?Allocate@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@CAPAUTMeshFadeData@IInvestigationPuzzleController@@H@Z
template IInvestigationPuzzleController::TMeshFadeData* TArray<IInvestigationPuzzleController::TMeshFadeData>::Allocate(int);
// FUNCTION: SHH 0x10ea6240 ??$Move@PAUTMeshMovementData@IInvestigationPuzzleController@@PAU12@@opt@@YAXPAUTMeshMovementData@IInvestigationPuzzleController@@00@Z
template void opt::Move<IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*>(IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*);

// FUNCTION: SHH 0x10ea6520 ??$Serialize@UTXMLPuzzleControllerData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TXMLPuzzleControllerData>(TXMLPropertyFormatter&, char const*, TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6860 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzleController@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IInvestigationPuzzleController>::CreateInstance();
// FUNCTION: SHH 0x10ea69e0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzleController@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IInvestigationPuzzleController>::GetTypeInfo();
// FUNCTION: SHH 0x10ea6a10 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzleController@@@@MAEPAUIInstance@@XZ // The emitted default factory reserves a different frame for the inline constructor.
template IInstance* TScriptDefTemplate<IInvestigationPuzzleController>::CreateDefaultInstance();

// FUNCTION: SHH 0x10ea6bb0 ??_G?$TScriptDefTemplate@UIInvestigationPuzzleController@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ea4de0 ??$Res_DeserializeBinary@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TXMLPuzzleControllerData>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10ea5320 ??$Res_DeserializeText@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TXMLPuzzleControllerData>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10ea5dc0 ??$XML_DeserializeBinary@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TXMLPuzzleControllerData>(TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6010 ??$XML_DeserializeText@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLPuzzleControllerData@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10ea6140 ??$XML_SerializeBinary@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TXMLPuzzleControllerData>(TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6310 ??$Serialize@UTXMLPuzzleControllerData@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6430 ??$XML_DeserializeText@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLPuzzleControllerData@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10ea6680 ??$Deserialize@UTXMLPuzzleControllerData@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLPuzzleControllerData@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10ea3730 ??$XML_Deserialize@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SA_NPBDAAUTXMLPuzzleControllerData@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TXMLPuzzleControllerData>(const char*, TXMLPuzzleControllerData&, const TFileName&, bool);
// FUNCTION: SHH 0x10ea4f80 ??$XML_DeserializeDelegate@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SA_NPBDAAUTXMLPuzzleControllerData@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TXMLPuzzleControllerData>(const char*, TXMLPuzzleControllerData&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10ea54e0 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SAXAAUTXMLPuzzleControllerData@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TXMLPuzzleControllerData>(TXMLPuzzleControllerData&, const TFileName&, unsigned int);
