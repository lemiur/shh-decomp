#include "SHV_IXboxPresence.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"

struct TSilentHillRP_LocationEntry;
struct TSilentHillRP_Mode;
struct TXMLPropertyFormatter;

// FUNCTION: SHH 0x10e45900 ??0?$TArray@UTSilentHillRP_LocationEntry@@@@QAE@XZ
template TArray<TSilentHillRP_LocationEntry>::TArray();
// FUNCTION: SHH 0x10e45980 ??1?$TArray@UTSilentHillRP_LocationEntry@@@@UAE@XZ
template TArray<TSilentHillRP_LocationEntry>::~TArray();
// FUNCTION: SHH 0x10e45a80 ?Clear@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXXZ
template void TArray<TSilentHillRP_LocationEntry>::Clear();
// FUNCTION: SHH 0x10e45b10 ?OnHeapSwitch@?$TArray@UTSilentHillRP_LocationEntry@@@@UAEXXZ
template void TArray<TSilentHillRP_LocationEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10e45b50 ?OnHeapReset@?$TArray@UTSilentHillRP_LocationEntry@@@@UAEXXZ
template void TArray<TSilentHillRP_LocationEntry>::OnHeapReset();
// FUNCTION: SHH 0x10e45c20 ??0?$TArray@UTSilentHillRP_Mode@@@@QAE@XZ
template TArray<TSilentHillRP_Mode>::TArray();
// FUNCTION: SHH 0x10e45ca0 ??1?$TArray@UTSilentHillRP_Mode@@@@UAE@XZ
template TArray<TSilentHillRP_Mode>::~TArray();
// FUNCTION: SHH 0x10e45da0 ?Clear@?$TArray@UTSilentHillRP_Mode@@@@QAEXXZ
template void TArray<TSilentHillRP_Mode>::Clear();
// FUNCTION: SHH 0x10e45e30 ?OnHeapSwitch@?$TArray@UTSilentHillRP_Mode@@@@UAEXXZ
template void TArray<TSilentHillRP_Mode>::OnHeapSwitch();
// FUNCTION: SHH 0x10e45e70 ?OnHeapReset@?$TArray@UTSilentHillRP_Mode@@@@UAEXXZ
template void TArray<TSilentHillRP_Mode>::OnHeapReset();
// FUNCTION: SHH 0x10e47180 ?At@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEAAUTSilentHillRP_LocationEntry@@H@Z
template TSilentHillRP_LocationEntry& TArray<TSilentHillRP_LocationEntry>::At(int);
// FUNCTION: SHH 0x10e47270 ??$Destroy@PAUTSilentHillRP_LocationEntry@@@opt@@YAXPAUTSilentHillRP_LocationEntry@@0@Z
template void opt::Destroy<TSilentHillRP_LocationEntry*>(TSilentHillRP_LocationEntry*, TSilentHillRP_LocationEntry*);
// FUNCTION: SHH 0x10e472e0 ?At@?$TArray@UTSilentHillRP_Mode@@@@QAEAAUTSilentHillRP_Mode@@H@Z
template TSilentHillRP_Mode& TArray<TSilentHillRP_Mode>::At(int);
// FUNCTION: SHH 0x10e473d0 ??$Destroy@PAUTSilentHillRP_Mode@@@opt@@YAXPAUTSilentHillRP_Mode@@0@Z
template void opt::Destroy<TSilentHillRP_Mode*>(TSilentHillRP_Mode*, TSilentHillRP_Mode*);
// FUNCTION: SHH 0x10e488d0 ?SetLength@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXHABUTSilentHillRP_LocationEntry@@@Z
template void TArray<TSilentHillRP_LocationEntry>::SetLength(int, TSilentHillRP_LocationEntry const&);
// FUNCTION: SHH 0x10e48b20 ?SetLength@?$TArray@UTSilentHillRP_Mode@@@@QAEXHABUTSilentHillRP_Mode@@@Z
template void TArray<TSilentHillRP_Mode>::SetLength(int, TSilentHillRP_Mode const&);
// FUNCTION: SHH 0x10e49110 ?Reset@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXXZ
template void TArray<TSilentHillRP_LocationEntry>::Reset();
// FUNCTION: SHH 0x10e49260 ?Add@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEHABUTSilentHillRP_LocationEntry@@@Z
template int TArray<TSilentHillRP_LocationEntry>::Add(TSilentHillRP_LocationEntry const&);
// FUNCTION: SHH 0x10e49480 ?Erase@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXPAUTSilentHillRP_LocationEntry@@0@Z
template void TArray<TSilentHillRP_LocationEntry>::Erase(TSilentHillRP_LocationEntry*, TSilentHillRP_LocationEntry*);
// FUNCTION: SHH 0x10e49580 ?SetAllocLength@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXH@Z
template void TArray<TSilentHillRP_LocationEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10e496f0 ?Expand@?$TArray@UTSilentHillRP_LocationEntry@@@@AAEXH@Z
template void TArray<TSilentHillRP_LocationEntry>::Expand(int);
// FUNCTION: SHH 0x10e49790 ?Reset@?$TArray@UTSilentHillRP_Mode@@@@QAEXXZ
template void TArray<TSilentHillRP_Mode>::Reset();
// FUNCTION: SHH 0x10e498e0 ?Add@?$TArray@UTSilentHillRP_Mode@@@@QAEHABUTSilentHillRP_Mode@@@Z
template int TArray<TSilentHillRP_Mode>::Add(TSilentHillRP_Mode const&);
// FUNCTION: SHH 0x10e49b00 ?Erase@?$TArray@UTSilentHillRP_Mode@@@@QAEXPAUTSilentHillRP_Mode@@0@Z
template void TArray<TSilentHillRP_Mode>::Erase(TSilentHillRP_Mode*, TSilentHillRP_Mode*);
// FUNCTION: SHH 0x10e49c00 ?SetAllocLength@?$TArray@UTSilentHillRP_Mode@@@@QAEXH@Z
template void TArray<TSilentHillRP_Mode>::SetAllocLength(int);
// FUNCTION: SHH 0x10e49d70 ?Expand@?$TArray@UTSilentHillRP_Mode@@@@AAEXH@Z
template void TArray<TSilentHillRP_Mode>::Expand(int);
// FUNCTION: SHH 0x10e4a010 ?Allocate@?$TArray@UTSilentHillRP_LocationEntry@@@@CAPAUTSilentHillRP_LocationEntry@@H@Z
template TSilentHillRP_LocationEntry* TArray<TSilentHillRP_LocationEntry>::Allocate(int);
// FUNCTION: SHH 0x10e4a060 ?MoveToNewBuffer@?$TArray@UTSilentHillRP_LocationEntry@@@@AAEXXZ
template void TArray<TSilentHillRP_LocationEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e4a0e0 ??$Add@PBUTSilentHillRP_LocationEntry@@@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXPBUTSilentHillRP_LocationEntry@@0@Z
template void TArray<TSilentHillRP_LocationEntry>::Add<TSilentHillRP_LocationEntry const*>(TSilentHillRP_LocationEntry const*, TSilentHillRP_LocationEntry const*);
// FUNCTION: SHH 0x10e4a210 ?Allocate@?$TArray@UTSilentHillRP_Mode@@@@CAPAUTSilentHillRP_Mode@@H@Z
template TSilentHillRP_Mode* TArray<TSilentHillRP_Mode>::Allocate(int);
// FUNCTION: SHH 0x10e4a260 ?MoveToNewBuffer@?$TArray@UTSilentHillRP_Mode@@@@AAEXXZ
template void TArray<TSilentHillRP_Mode>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e4a2e0 ??$Add@PBUTSilentHillRP_Mode@@@?$TArray@UTSilentHillRP_Mode@@@@QAEXPBUTSilentHillRP_Mode@@0@Z
template void TArray<TSilentHillRP_Mode>::Add<TSilentHillRP_Mode const*>(TSilentHillRP_Mode const*, TSilentHillRP_Mode const*);
// FUNCTION: SHH 0x10e47100 ??_G?$TArray@UTSilentHillRP_LocationEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e47140 ??_G?$TArray@UTSilentHillRP_Mode@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e491d0 ?Add@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXABU1@@Z
template void TArray<TSilentHillRP_LocationEntry>::Add(TArray<TSilentHillRP_LocationEntry> const&);
// FUNCTION: SHH 0x10e49850 ?Add@?$TArray@UTSilentHillRP_Mode@@@@QAEXABU1@@Z
template void TArray<TSilentHillRP_Mode>::Add(TArray<TSilentHillRP_Mode> const&);
// FUNCTION: SHH 0x10e487f0 ??4?$TArray@UTSilentHillRP_LocationEntry@@@@QAEAAU0@ABU0@@Z
template TArray<TSilentHillRP_LocationEntry>& TArray<TSilentHillRP_LocationEntry>::operator=(TArray<TSilentHillRP_LocationEntry> const&);
// FUNCTION: SHH 0x10e48a40 ??4?$TArray@UTSilentHillRP_Mode@@@@QAEAAU0@ABU0@@Z
template TArray<TSilentHillRP_Mode>& TArray<TSilentHillRP_Mode>::operator=(TArray<TSilentHillRP_Mode> const&);
// FUNCTION: SHH 0x10e47eb0 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillRP_Mode>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_Mode>&, int);
// FUNCTION: SHH 0x10e48040 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillRP_Mode>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_Mode>&, int);
// FUNCTION: SHH 0x10e48160 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillRP_Mode>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_Mode>&, int);
// FUNCTION: SHH 0x10e48330 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillRP_LocationEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_LocationEntry>&, int);
// FUNCTION: SHH 0x10e484c0 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillRP_LocationEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_LocationEntry>&, int);
// FUNCTION: SHH 0x10e485e0 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillRP_LocationEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_LocationEntry>&, int);
