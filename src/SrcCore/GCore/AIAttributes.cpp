#include "IInstancePtr.hpp"
#include "AIXML.h"
#include "StdDynArray.hpp"
#include "AIConfidence.h"
#include "StdSequenceOptimizers.hpp"
struct TEventConfidenceEffect;
struct TXMLCustomField;

struct IAIHintRegion;

// FUNCTION: SHH 0x105f11d0 ??1?$IInstancePtr@UIAIHintRegion@@@@QAE@XZ
template IInstancePtr<IAIHintRegion>::~IInstancePtr();

// FUNCTION: SHH 0x105f2780 ??1?$TArray@UTXMLCustomField@@@@UAE@XZ
template TArray<TXMLCustomField>::~TArray();
// FUNCTION: SHH 0x105f28a0 ?OnHeapSwitch@?$TArray@UTXMLCustomField@@@@UAEXXZ
template void TArray<TXMLCustomField>::OnHeapSwitch();
// FUNCTION: SHH 0x105f28e0 ?OnHeapReset@?$TArray@UTXMLCustomField@@@@UAEXXZ
template void TArray<TXMLCustomField>::OnHeapReset();
// FUNCTION: SHH 0x105f2c00 ?Clear@?$TArray@UTXMLCustomField@@@@QAEXXZ
template void TArray<TXMLCustomField>::Clear();
// FUNCTION: SHH 0x105f2cb0 ?Add@?$TArray@UTXMLCustomField@@@@QAEXABU1@@Z
template void TArray<TXMLCustomField>::Add(TArray<TXMLCustomField> const&);
// FUNCTION: SHH 0x105f2ea0 ??0?$TArray@UTXMLCustomField@@@@QAE@ABU0@@Z
template TArray<TXMLCustomField>::TArray(TArray<TXMLCustomField> const&);
// FUNCTION: SHH 0x105f2f70 ??4?$TArray@UTXMLCustomField@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLCustomField>& TArray<TXMLCustomField>::operator=(TArray<TXMLCustomField> const&);
// FUNCTION: SHH 0x105f3050 ?Add@?$TArray@UTXMLCustomField@@@@QAEHABUTXMLCustomField@@@Z
template int TArray<TXMLCustomField>::Add(TXMLCustomField const&);
// FUNCTION: SHH 0x105f3390 ?Expand@?$TArray@UTXMLCustomField@@@@AAEXH@Z
template void TArray<TXMLCustomField>::Expand(int);
// FUNCTION: SHH 0x105f3430 ?MoveToNewBuffer@?$TArray@UTXMLCustomField@@@@AAEXXZ
template void TArray<TXMLCustomField>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f34b0 ??$Add@PBUTXMLCustomField@@@?$TArray@UTXMLCustomField@@@@QAEXPBUTXMLCustomField@@0@Z
template void TArray<TXMLCustomField>::Add<TXMLCustomField const*>(TXMLCustomField const*, TXMLCustomField const*);
// FUNCTION: SHH 0x105f3c40 ??0?$TArray@UTXMLCustomField@@@@QAE@XZ
template TArray<TXMLCustomField>::TArray();
// FUNCTION: SHH 0x105f3fd0 ?Reset@?$TArray@UTXMLCustomField@@@@QAEXXZ
template void TArray<TXMLCustomField>::Reset();
// FUNCTION: SHH 0x105f40b0 ?Erase@?$TArray@UTXMLCustomField@@@@QAEXPAUTXMLCustomField@@0@Z
template void TArray<TXMLCustomField>::Erase(TXMLCustomField*, TXMLCustomField*);
// FUNCTION: SHH 0x105f41d0 ?SetAllocLength@?$TArray@UTXMLCustomField@@@@QAEXH@Z
template void TArray<TXMLCustomField>::SetAllocLength(int);
// FUNCTION: SHH 0x105f4330 ?Allocate@?$TArray@UTXMLCustomField@@@@CAPAUTXMLCustomField@@H@Z
template TXMLCustomField* TArray<TXMLCustomField>::Allocate(int);

// FUNCTION: SHH 0x105f29d0 ??_E?$TArray@UTXMLCustomField@@@@UAEPAXI@Z

// FUNCTION: SHH 0x105f0130 ??0?$TArray@UTEventConfidenceEffect@@@@QAE@XZ
template TArray<TEventConfidenceEffect>::TArray();
// FUNCTION: SHH 0x105f01b0 ??1?$TArray@UTEventConfidenceEffect@@@@UAE@XZ
template TArray<TEventConfidenceEffect>::~TArray();
// FUNCTION: SHH 0x105f02b0 ??4?$TArray@UTEventConfidenceEffect@@@@QAEAAU0@ABU0@@Z
template TArray<TEventConfidenceEffect>& TArray<TEventConfidenceEffect>::operator=(TArray<TEventConfidenceEffect> const&);
// FUNCTION: SHH 0x105f0390 ?OnHeapSwitch@?$TArray@UTEventConfidenceEffect@@@@UAEXXZ
template void TArray<TEventConfidenceEffect>::OnHeapSwitch();
// FUNCTION: SHH 0x105f03d0 ?OnHeapReset@?$TArray@UTEventConfidenceEffect@@@@UAEXXZ
template void TArray<TEventConfidenceEffect>::OnHeapReset();
// FUNCTION: SHH 0x105f12e0 ?Reset@?$TArray@UTEventConfidenceEffect@@@@QAEXXZ
template void TArray<TEventConfidenceEffect>::Reset();
// FUNCTION: SHH 0x105f13a0 ?Add@?$TArray@UTEventConfidenceEffect@@@@QAEXABU1@@Z
template void TArray<TEventConfidenceEffect>::Add(TArray<TEventConfidenceEffect> const&);
// FUNCTION: SHH 0x105f1430 ?Add@?$TArray@UTEventConfidenceEffect@@@@QAEHABUTEventConfidenceEffect@@@Z
template int TArray<TEventConfidenceEffect>::Add(TEventConfidenceEffect const&);
// FUNCTION: SHH 0x105f1680 ?Erase@?$TArray@UTEventConfidenceEffect@@@@QAEXPAUTEventConfidenceEffect@@0@Z
template void TArray<TEventConfidenceEffect>::Erase(TEventConfidenceEffect*, TEventConfidenceEffect*);
// FUNCTION: SHH 0x105f1770 ??$Destroy@PAUTEventConfidenceEffect@@@opt@@YAXPAUTEventConfidenceEffect@@0@Z
template void opt::Destroy<TEventConfidenceEffect*>(TEventConfidenceEffect*, TEventConfidenceEffect*);
// FUNCTION: SHH 0x105f2d40 ?Expand@?$TArray@UTEventConfidenceEffect@@@@AAEXH@Z
template void TArray<TEventConfidenceEffect>::Expand(int);
// FUNCTION: SHH 0x105f2de0 ?MoveToNewBuffer@?$TArray@UTEventConfidenceEffect@@@@AAEXXZ
template void TArray<TEventConfidenceEffect>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f2e60 ??$Add@PBUTEventConfidenceEffect@@@?$TArray@UTEventConfidenceEffect@@@@QAEXPBUTEventConfidenceEffect@@0@Z
template void TArray<TEventConfidenceEffect>::Add<TEventConfidenceEffect const*>(TEventConfidenceEffect const*, TEventConfidenceEffect const*);
// FUNCTION: SHH 0x105f3d50 ?SetAllocLength@?$TArray@UTEventConfidenceEffect@@@@QAEXH@Z
template void TArray<TEventConfidenceEffect>::SetAllocLength(int);
// FUNCTION: SHH 0x105f3ec0 ?Allocate@?$TArray@UTEventConfidenceEffect@@@@CAPAUTEventConfidenceEffect@@H@Z
template TEventConfidenceEffect* TArray<TEventConfidenceEffect>::Allocate(int);

// FUNCTION: SHH 0x105f11e0 ??_G?$TArray@UTEventConfidenceEffect@@@@UAEPAXI@Z
