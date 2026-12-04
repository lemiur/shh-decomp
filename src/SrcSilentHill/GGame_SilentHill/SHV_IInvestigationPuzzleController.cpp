#include "SHV_IInvestigationPuzzleController.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdSequenceOptimizers.hpp"











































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

















































































void IInvestigationPuzzleController::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x10ea0a10
{



	unk330 = unk331;
	IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
	UpdateFPLocations(input);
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



































INSTANCE_IMPLEMENT(IInvestigationPuzzleController, IEntity) // FUNCTION: SHH 0x10ea0e80 // FUNCTION: SHH 0x10ea0e90 // FUNCTION: SHH 0x10ea0ea0 // FUNCTION: SHH 0x10ea0eb0 // FUNCTION: SHH 0x10ea0ec0

































































































void IInvestigationPuzzleController::PreCacheDataFromXML() // FUNCTION: SHH 0x10ea13b0
{
	m_pXMLData->PreCacheDataFromXML();
}

void IInvestigationPuzzleController::CreateXMLAssets() // FUNCTION: SHH 0x10ea13e0
{
	m_pXMLData->CreateXMLAssets();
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

































































bool IInvestigationPuzzleController::MeshMoving(TGMMesh* pMesh) // FUNCTION: SHH 0x10ea1b80
{
	for (int i = m_dMeshMovementData.Length() - 1; i >= 0; --i)
	{

		if (m_dMeshMovementData[i].m_pCurrentlyMovingMesh == pMesh)
			return true;
	}

	return false;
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



void TXMLPuzzleControllerData::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10ea2540 // Open. The XML_Element referent agrees, but the declined inlining leaves different frame operands.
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
// STUB: SHH 0x10ea5850 ?SetAllocLength@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEXH@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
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
// STUB: SHH 0x10ea4de0 ??$Res_DeserializeBinary@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TXMLPuzzleControllerData>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10ea5320 ??$Res_DeserializeText@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TXMLPuzzleControllerData>(TArchive&, int, TFileName const&, void*);
// STUB: SHH 0x10ea5dc0 ??$XML_DeserializeBinary@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TXMLPuzzleControllerData>(TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6010 ??$XML_DeserializeText@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLPuzzleControllerData@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TArchive&, int, TSaxParserInterface*);
// STUB: SHH 0x10ea6140 ??$XML_SerializeBinary@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TXMLPuzzleControllerData>(TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6310 ??$Serialize@UTXMLPuzzleControllerData@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6430 ??$XML_DeserializeText@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLPuzzleControllerData@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10ea6680 ??$Deserialize@UTXMLPuzzleControllerData@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLPuzzleControllerData@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TXMLPropNodeLink const*);
