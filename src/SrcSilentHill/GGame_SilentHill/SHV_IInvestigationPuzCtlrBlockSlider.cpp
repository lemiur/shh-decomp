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


void IInvestigationPuzzle_BlockSlider::Prop_Serialize() // FUNCTION: SHH 0x10e76900
{
	Parent::Prop_Serialize();
}





















































































































































































































































































































bool IInvestigationPuzzle_BlockSlider::ActionTick(float elapsed) // FUNCTION: SHH 0x10e77bc0
{
	return false;
}


bool IInvestigationPuzzle_BlockSlider::ProcessInterrupt() // FUNCTION: SHH 0x10e77bd0
{
	return true;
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
























// GLOBAL: SHH 0x118fc82c
static const char* g_pBlockSliderPieceOrientationStrings[] =
{
	"Forward",
	"Right",
	"Backward",
	"Left",
	0
};


EBlockSliderPieceOrientation TXMLBlockSliderPiece::GetOrientationFromString(const char* orientation) // FUNCTION: SHH 0x10e79cf0 // Open. The original-path check must resolve the file-local orientation string table.
{
	for (int i = 0; g_pBlockSliderPieceOrientationStrings[i]; ++i)
	{
		if (StrICmp(g_pBlockSliderPieceOrientationStrings[i], orientation) == 0)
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
// STUB: SHH 0x10e805d0 ?MoveToNewBuffer@?$TArray@UTXMLBlockSliderPiece@@@@AAEXXZ // Open. The retail template expansion differs in record copy, allocation or cleanup.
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


// STUB: SHH 0x10e7e290 ??$XML_ElementList@UTXMLBlockSliderPiece@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLBlockSliderPiece@@@@H@Z // Open. The block-slider controller XML serializer must emit this formatter instantiation.
// STUB: SHH 0x10e80650 ??$UninitializedCopy@PAUTXMLBlockSliderPiece@@PAU1@@opt@@YAXPAUTXMLBlockSliderPiece@@00@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
// STUB: SHH 0x10e80a00 ??$MoveOpt@PAUTXMLBlockSliderPiece@@PAU1@@detail@opt@@YAXPAUTXMLBlockSliderPiece@@00U?$IsPODTag@$0A@@01@@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.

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

IInvestigationPuzzle_BlockSlider::IInvestigationPuzzle_BlockSlider() : pMovingPiece(0), m_nDisplayState(0) // STUB: SHH 0x10e78ec0 // The inline frame and puzzle-data temporaries still differ from retail.
{
	m_pXMLData = new TXMLBlockSliderPuzzleControllerData();
	m_puzzleXMLFile.Set("CoffinPuzzle");
	GetPuzzleControllerData()->SetFocusPointType(TYPE_PUZZLE_BLOCK_SLIDER);
	m_pDebugInfo = new TBlockSliderDebugInfo(this);
}

void TXMLBlockSliderPuzzleControllerData::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10e7a3e0 // The XML formatter expansion still differs from retail.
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
