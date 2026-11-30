#include "SHV_AchievementSystem.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"

struct TSilentHillAchievementEntry;
struct TXMLPropertyFormatter;

// FUNCTION: SHH 0x10e1aee0 ??0?$TArray@UTSilentHillAchievementEntry@@@@QAE@XZ
template TArray<TSilentHillAchievementEntry>::TArray();
// FUNCTION: SHH 0x10e1af60 ??1?$TArray@UTSilentHillAchievementEntry@@@@UAE@XZ
template TArray<TSilentHillAchievementEntry>::~TArray();
// FUNCTION: SHH 0x10e1b060 ?OnHeapSwitch@?$TArray@UTSilentHillAchievementEntry@@@@UAEXXZ
template void TArray<TSilentHillAchievementEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10e1b0a0 ?OnHeapReset@?$TArray@UTSilentHillAchievementEntry@@@@UAEXXZ
template void TArray<TSilentHillAchievementEntry>::OnHeapReset();
// FUNCTION: SHH 0x10e1c170 ?At@?$TArray@UTSilentHillAchievementEntry@@@@QAEAAUTSilentHillAchievementEntry@@H@Z
template TSilentHillAchievementEntry& TArray<TSilentHillAchievementEntry>::At(int);
// FUNCTION: SHH 0x10e1c260 ??$Destroy@PAUTSilentHillAchievementEntry@@@opt@@YAXPAUTSilentHillAchievementEntry@@0@Z
template void opt::Destroy<TSilentHillAchievementEntry*>(TSilentHillAchievementEntry*, TSilentHillAchievementEntry*);
// FUNCTION: SHH 0x10e1d360 ?SetLength@?$TArray@UTSilentHillAchievementEntry@@@@QAEXHABUTSilentHillAchievementEntry@@@Z
template void TArray<TSilentHillAchievementEntry>::SetLength(int, TSilentHillAchievementEntry const&);
// FUNCTION: SHH 0x10e1d9d0 ?Reset@?$TArray@UTSilentHillAchievementEntry@@@@QAEXXZ
template void TArray<TSilentHillAchievementEntry>::Reset();
// FUNCTION: SHH 0x10e1db20 ?Add@?$TArray@UTSilentHillAchievementEntry@@@@QAEHABUTSilentHillAchievementEntry@@@Z
template int TArray<TSilentHillAchievementEntry>::Add(TSilentHillAchievementEntry const&);
// FUNCTION: SHH 0x10e1dd00 ?Erase@?$TArray@UTSilentHillAchievementEntry@@@@QAEXPAUTSilentHillAchievementEntry@@0@Z
template void TArray<TSilentHillAchievementEntry>::Erase(TSilentHillAchievementEntry*, TSilentHillAchievementEntry*);
// FUNCTION: SHH 0x10e1ddf0 ?SetAllocLength@?$TArray@UTSilentHillAchievementEntry@@@@QAEXH@Z
template void TArray<TSilentHillAchievementEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10e1df60 ?Expand@?$TArray@UTSilentHillAchievementEntry@@@@AAEXH@Z
template void TArray<TSilentHillAchievementEntry>::Expand(int);
// FUNCTION: SHH 0x10e1e260 ?Allocate@?$TArray@UTSilentHillAchievementEntry@@@@CAPAUTSilentHillAchievementEntry@@H@Z
template TSilentHillAchievementEntry* TArray<TSilentHillAchievementEntry>::Allocate(int);
// FUNCTION: SHH 0x10e1e2b0 ?MoveToNewBuffer@?$TArray@UTSilentHillAchievementEntry@@@@AAEXXZ
template void TArray<TSilentHillAchievementEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e1e330 ??$Add@PBUTSilentHillAchievementEntry@@@?$TArray@UTSilentHillAchievementEntry@@@@QAEXPBUTSilentHillAchievementEntry@@0@Z
template void TArray<TSilentHillAchievementEntry>::Add<TSilentHillAchievementEntry const*>(TSilentHillAchievementEntry const*, TSilentHillAchievementEntry const*);
// FUNCTION: SHH 0x10e1c130 ??_E?$TArray@UTSilentHillAchievementEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1da90 ?Add@?$TArray@UTSilentHillAchievementEntry@@@@QAEXABU1@@Z
template void TArray<TSilentHillAchievementEntry>::Add(TArray<TSilentHillAchievementEntry> const&);
// FUNCTION: SHH 0x10e1d280 ??4?$TArray@UTSilentHillAchievementEntry@@@@QAEAAU0@ABU0@@Z
template TArray<TSilentHillAchievementEntry>& TArray<TSilentHillAchievementEntry>::operator=(TArray<TSilentHillAchievementEntry> const&);
// FUNCTION: SHH 0x10e1cd70 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillAchievementEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillAchievementEntry>&, int);
// FUNCTION: SHH 0x10e1cf10 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillAchievementEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillAchievementEntry>&, int);
// FUNCTION: SHH 0x10e1d040 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillAchievementEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillAchievementEntry>&, int);
