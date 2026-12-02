#include "StdRTTI.h"
#include "SHV_IInvestigationPuzCtlrBlockSlider.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"


INSTANCE_IMPLEMENT(IInvestigationPuzzle_BlockSlider, IInvestigationPuzzleController) // FUNCTION: SHH 0x10e767d0 // FUNCTION: SHH 0x10e767e0 // FUNCTION: SHH 0x10e767f0 // FUNCTION: SHH 0x10e76800 // FUNCTION: SHH 0x10e76810







IInvestigationPuzzle_BlockSlider::~IInvestigationPuzzle_BlockSlider() // FUNCTION: SHH 0x10e76850
{
	delete m_pXMLData;
	m_pXMLData = 0;
	delete m_pDebugInfo;
	m_pDebugInfo = 0;
}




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

























void TXMLBlockSliderPiece::PreCacheDataFromXML() // STUB: SHH 0x10e79660 // Open. The TFileName temporary layout and resource-manager call evaluation order still differ.
{
	IStandard->base.pIF->pRes->PreCache(TFileName(m_meshName, LOWERCASE), RESOURCETYPE_MODEL, 0);

}














































bool TXMLBlockSliderPiece::ValidateXMLData() // FUNCTION: SHH 0x10e79b20
{
	return m_location.IsValidLocation() && m_shape.ValidateXMLData();
}

































































































bool TXMLBlockSliderPiece::IsSolved() // FUNCTION: SHH 0x10e79fb0
{
	if (m_solution.IsValidLocation())
		return m_location == m_solution;
	return true;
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
// STUB: SHH 0x10e7f7a0 ?SetLength@?$TArray@UTXMLBlockSliderPiece@@@@QAEXHABUTXMLBlockSliderPiece@@@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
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
// STUB: SHH 0x10e7cf50 ??1TXMLPuzzleControllerData@@UAE@XZ // Open. The block-slider controller-data constructor is needed to emit the retail copy.
// STUB: SHH 0x10e7cfd0 ?Init@TXMLPuzzleControllerData@@UAE_NXZ // Open. The block-slider controller-data constructor is needed to emit the retail copy.
// STUB: SHH 0x10e7cfe0 ??_ETXMLPuzzleControllerData@@UAEPAXI@Z // Open. The block-slider controller-data constructor is needed to emit the retail copy.
// FUNCTION: SHH 0x10e7efc0 ??0TXMLBlockSliderPiece@@QAE@XZ
// STUB: SHH 0x10e7f8f0 ??0TXMLBlockSliderPiece@@QAE@ABU0@@Z // Open. The current body emits different instructions or relocation targets.
// FUNCTION: SHH 0x10e7fb20 ??0TXMLFocusPointGrid@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e80310 ??4TXMLBlockSliderPiece@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10e7c670 ??_EIInvestigationPuzzle_BlockSlider@@UAEPAXI@Z
// FUNCTION: SHH 0x10e80cd0 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e80e50 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e80e80 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e81020 ??_G?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@UAEPAXI@Z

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
