#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "SHV_IInvestigationPuzCtlrWireSwap.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"

#include "StdFileName.h"
#include "StdSimple.h"
#include "../../Slayer/StdGlobal/EGInterface.h"















































































































































































































































































































































































































































































































































































































































































































































































































































































void TXMLWirePuzzleMeshData::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10e90290 // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
{
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Attr("XDifference", m_xDifference);
}

void TXMLWirePuzzleMeshData::PreCacheDataFromXML() // STUB: SHH 0x10e902d0 // Open. The TFileName temporary layout and resource-manager call evaluation order still differ.
{
	IStandard->base.pIF->pRes->PreCache(TFileName(m_meshName, LOWERCASE), RESOURCETYPE_MODEL, 0);

}







void TXMLWirePuzzleMeshData::Init() // FUNCTION: SHH 0x10e903c0
{
}







void TXMLWirePuzzleWireData::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10e903d0 // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
{
	f.XML_Attr("TextureName", m_textureName);
	f.XML_Attr("Hidden", m_bHidden);
	f.XML_Element("From", m_from, 0, "id");
	f.XML_Element("To", m_to, 0, "id");
	f.XML_Element("Solution", m_solution, 0, "id");
}

void TXMLWirePuzzleWireData::PreCacheDataFromXML() // STUB: SHH 0x10e90460 // Open. The TFileName temporary layout and resource-manager call evaluation order still differ.
{
	IStandard->base.pIF->pRes->PreCache(TFileName(m_textureName, LOWERCASE), RESOURCETYPE_TEXTURE, 0);

}


























void TXMLWirePuzzleConnectorData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e905f0
{
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Element("puzzles:Location", m_location, 0, "id");
}





































TXMLWirePuzzleOnOffData::~TXMLWirePuzzleOnOffData() // FUNCTION: SHH 0x10e90800
{
	Clear();
}

void TXMLWirePuzzleOnOffData::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10e908c0 // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
{
	f.XML_Attr("OnMeshName", m_meshNameOn);
	f.XML_Attr("OffMeshName", m_meshNameOff);
	f.XML_Attr("OnTextureName", m_OnTextureName);
	f.XML_Attr("OffTextureName", m_OffTextureName);
	f.XML_Element("AssociatedLocation", m_location, 0, "id");
}








































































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
// STUB: SHH 0x10e98910 ??$rtti_cast@UTWireSwapMessageUnhideWire@@@@YAPAUTWireSwapMessageUnhideWire@@PAUTRTTI@@@Z
template TWireSwapMessageUnhideWire* rtti_cast<TWireSwapMessageUnhideWire>(TRTTI*);
