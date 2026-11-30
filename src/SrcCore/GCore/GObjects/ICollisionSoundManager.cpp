#include "StdDynArray.hpp"
#include "ICollisionSoundManager.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"

struct TCollisionSoundEntry;
struct TActiveCollisionSound;
struct TCollisionSound;
struct TXMLPropertyFormatter;

// FUNCTION: SHH 0x1083cff0 ??0?$TArray@PAUTCollisionSoundEntry@@@@QAE@XZ
// FUNCTION: SHH 0x1083d070 ??1?$TArray@PAUTCollisionSoundEntry@@@@UAE@XZ
// FUNCTION: SHH 0x1083d160 ?OnHeapSwitch@?$TArray@PAUTCollisionSoundEntry@@@@UAEXXZ
// FUNCTION: SHH 0x1083d1a0 ?OnHeapReset@?$TArray@PAUTCollisionSoundEntry@@@@UAEXXZ
// FUNCTION: SHH 0x1083d260 ?Add@?$TArray@PAUTCollisionSoundEntry@@@@QAEHABQAUTCollisionSoundEntry@@@Z
// FUNCTION: SHH 0x1083d3c0 ??0?$TArray@PAUTActiveCollisionSound@@@@QAE@XZ
// FUNCTION: SHH 0x1083d440 ??1?$TArray@PAUTActiveCollisionSound@@@@UAE@XZ
// FUNCTION: SHH 0x1083d530 ?OnHeapSwitch@?$TArray@PAUTActiveCollisionSound@@@@UAEXXZ
// FUNCTION: SHH 0x1083d570 ?OnHeapReset@?$TArray@PAUTActiveCollisionSound@@@@UAEXXZ
// FUNCTION: SHH 0x1083d630 ?Add@?$TArray@PAUTActiveCollisionSound@@@@QAEHABQAUTActiveCollisionSound@@@Z
// FUNCTION: SHH 0x1083d790 ?Remove@?$TArray@PAUTActiveCollisionSound@@@@QAE_NH@Z
// FUNCTION: SHH 0x1083ed00 ??_G?$TArray@PAUTCollisionSoundEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1083ed40 ??_G?$TArray@PAUTActiveCollisionSound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1083f6b0 ?Clear@?$TArray@PAUTCollisionSoundEntry@@@@QAEXXZ
// FUNCTION: SHH 0x1083f730 ?At@?$TArray@PAUTCollisionSoundEntry@@@@QAEAAPAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH 0x1083f820 ?At@?$TArray@PAUTCollisionSoundEntry@@@@QBEABQAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH 0x1083f910 ?Expand@?$TArray@PAUTCollisionSoundEntry@@@@AAEXH@Z
// FUNCTION: SHH 0x1083f9b0 ?MoveToNewBuffer@?$TArray@PAUTCollisionSoundEntry@@@@AAEXXZ
// FUNCTION: SHH 0x1083fa60 ?At@?$TArray@PAUTActiveCollisionSound@@@@QAEAAPAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH 0x1083fb50 ?At@?$TArray@PAUTActiveCollisionSound@@@@QBEABQAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH 0x1083fc40 ?Erase@?$TArray@PAUTActiveCollisionSound@@@@QAEXPAPAUTActiveCollisionSound@@0@Z
// FUNCTION: SHH 0x1083fd20 ?Expand@?$TArray@PAUTActiveCollisionSound@@@@AAEXH@Z
// FUNCTION: SHH 0x1083fdc0 ?MoveToNewBuffer@?$TArray@PAUTActiveCollisionSound@@@@AAEXXZ
// FUNCTION: SHH 0x10841e30 ?SetAllocLength@?$TArray@PAUTCollisionSoundEntry@@@@QAEXH@Z
// FUNCTION: SHH 0x10841fe0 ?Allocate@?$TArray@PAUTCollisionSoundEntry@@@@CAPAPAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH 0x10842030 ?SetAllocLength@?$TArray@PAUTActiveCollisionSound@@@@QAEXH@Z
// FUNCTION: SHH 0x108421e0 ?Allocate@?$TArray@PAUTActiveCollisionSound@@@@CAPAPAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH 0x10843950 ?Erase@?$TArray@PAUTCollisionSoundEntry@@@@QAEXPAPAUTCollisionSoundEntry@@0@Z

template TArray<TCollisionSoundEntry*>::TArray();
template TArray<TCollisionSoundEntry*>::~TArray();
template void TArray<TCollisionSoundEntry*>::OnHeapSwitch();
template void TArray<TCollisionSoundEntry*>::OnHeapReset();
template int TArray<TCollisionSoundEntry*>::Add(TCollisionSoundEntry* const&);
template TArray<TActiveCollisionSound*>::TArray();
template TArray<TActiveCollisionSound*>::~TArray();
template void TArray<TActiveCollisionSound*>::OnHeapSwitch();
template void TArray<TActiveCollisionSound*>::OnHeapReset();
template int TArray<TActiveCollisionSound*>::Add(TActiveCollisionSound* const&);
template bool TArray<TActiveCollisionSound*>::Remove(int);
template void TArray<TCollisionSoundEntry*>::Clear();
template TCollisionSoundEntry*& TArray<TCollisionSoundEntry*>::At(int);
template TCollisionSoundEntry* const& TArray<TCollisionSoundEntry*>::At(int)const ;
template void TArray<TCollisionSoundEntry*>::Expand(int);
template void TArray<TCollisionSoundEntry*>::MoveToNewBuffer();
template TActiveCollisionSound*& TArray<TActiveCollisionSound*>::At(int);
template TActiveCollisionSound* const& TArray<TActiveCollisionSound*>::At(int)const ;
template void TArray<TActiveCollisionSound*>::Erase(TActiveCollisionSound**, TActiveCollisionSound**);
template void TArray<TActiveCollisionSound*>::Expand(int);
template void TArray<TActiveCollisionSound*>::MoveToNewBuffer();
template void TArray<TCollisionSoundEntry*>::SetAllocLength(int);
template TCollisionSoundEntry** TArray<TCollisionSoundEntry*>::Allocate(int);
template void TArray<TActiveCollisionSound*>::SetAllocLength(int);
template TActiveCollisionSound** TArray<TActiveCollisionSound*>::Allocate(int);
template void TArray<TCollisionSoundEntry*>::Erase(TCollisionSoundEntry**, TCollisionSoundEntry**);
// FUNCTION: SHH 0x1083ed80 ?At@?$TArray@UTCollisionSound@@@@QAEAAUTCollisionSound@@H@Z
template TCollisionSound& TArray<TCollisionSound>::At(int);
// FUNCTION: SHH 0x1083f3b0 ??1?$TArray@UTCollisionSound@@@@UAE@XZ
template TArray<TCollisionSound>::~TArray();
// FUNCTION: SHH 0x1083f4b0 ?OnHeapSwitch@?$TArray@UTCollisionSound@@@@UAEXXZ
template void TArray<TCollisionSound>::OnHeapSwitch();
// FUNCTION: SHH 0x1083f4f0 ?OnHeapReset@?$TArray@UTCollisionSound@@@@UAEXXZ
template void TArray<TCollisionSound>::OnHeapReset();
// FUNCTION: SHH 0x1083f600 ??$Destroy@PAUTCollisionSound@@@opt@@YAXPAUTCollisionSound@@0@Z
template void opt::Destroy<TCollisionSound*>(TCollisionSound*, TCollisionSound*);
// FUNCTION: SHH 0x10841810 ??0?$TArray@UTCollisionSound@@@@QAE@XZ
template TArray<TCollisionSound>::TArray();
// FUNCTION: SHH 0x10841890 ?SetLength@?$TArray@UTCollisionSound@@@@QAEXHABUTCollisionSound@@@Z
template void TArray<TCollisionSound>::SetLength(int, TCollisionSound const&);
// FUNCTION: SHH 0x108426b0 ??0?$TArray@UTCollisionSound@@@@QAE@ABU0@@Z
template TArray<TCollisionSound>::TArray(TArray<TCollisionSound> const&);
// FUNCTION: SHH 0x10842780 ?Add@?$TArray@UTCollisionSound@@@@QAEHABUTCollisionSound@@@Z
template int TArray<TCollisionSound>::Add(TCollisionSound const&);
// FUNCTION: SHH 0x108429c0 ?Erase@?$TArray@UTCollisionSound@@@@QAEXPAUTCollisionSound@@0@Z
template void TArray<TCollisionSound>::Erase(TCollisionSound*, TCollisionSound*);
// FUNCTION: SHH 0x10842ac0 ?SetAllocLength@?$TArray@UTCollisionSound@@@@QAEXH@Z
template void TArray<TCollisionSound>::SetAllocLength(int);
// FUNCTION: SHH 0x10842c30 ?Expand@?$TArray@UTCollisionSound@@@@AAEXH@Z
template void TArray<TCollisionSound>::Expand(int);
// FUNCTION: SHH 0x10843da0 ?Allocate@?$TArray@UTCollisionSound@@@@CAPAUTCollisionSound@@H@Z
template TCollisionSound* TArray<TCollisionSound>::Allocate(int);
// FUNCTION: SHH 0x10843df0 ?MoveToNewBuffer@?$TArray@UTCollisionSound@@@@AAEXXZ
template void TArray<TCollisionSound>::MoveToNewBuffer();
// FUNCTION: SHH 0x108447a0 ?Reset@?$TArray@UTCollisionSound@@@@QAEXXZ
template void TArray<TCollisionSound>::Reset();
// FUNCTION: SHH 0x10844860 ??$Add@PBUTCollisionSound@@@?$TArray@UTCollisionSound@@@@QAEXPBUTCollisionSound@@0@Z
template void TArray<TCollisionSound>::Add<TCollisionSound const*>(TCollisionSound const*, TCollisionSound const*);
// FUNCTION: SHH 0x1083f5c0 ??_E?$TArray@UTCollisionSound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10843d10 ?Add@?$TArray@UTCollisionSound@@@@QAEXABU1@@Z
template void TArray<TCollisionSound>::Add(TArray<TCollisionSound> const&);
// FUNCTION: SHH 0x10843c30 ??4?$TArray@UTCollisionSound@@@@QAEAAU0@ABU0@@Z
template TArray<TCollisionSound>& TArray<TCollisionSound>::operator=(TArray<TCollisionSound> const&);
// FUNCTION: SHH 0x1083fe70 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionSound@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TCollisionSound>(TXMLPropertyFormatter&, char const*, TArray<TCollisionSound>&, int);
// FUNCTION: SHH 0x10840030 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionSound@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCollisionSound>(TXMLPropertyFormatter&, char const*, TArray<TCollisionSound>&, int);
// FUNCTION: SHH 0x10840180 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionSound@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCollisionSound>(TXMLPropertyFormatter&, char const*, TArray<TCollisionSound>&, int);
