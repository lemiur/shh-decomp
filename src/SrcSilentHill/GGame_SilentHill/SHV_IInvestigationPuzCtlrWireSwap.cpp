#include "StdDynArray.hpp"
#include "SHV_IInvestigationPuzCtlrWireSwap.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"

struct TGMMesh;
struct TXMLWirePuzzleMeshData;
struct TXMLPropertyFormatter;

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
