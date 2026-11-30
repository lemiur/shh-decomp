#include "ScriptBind.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"

struct TInteractiveMeshScriptBind;
struct TAnimBind;
struct TScriptBind;
struct TXMLPropertyFormatter;

// FUNCTION: SHH 0x11191c90 ??0?$TArray@UTInteractiveMeshScriptBind@@@@QAE@XZ
template TArray<TInteractiveMeshScriptBind>::TArray();
// FUNCTION: SHH 0x11193c80 ??1?$TArray@UTAnimBind@@@@UAE@XZ
template TArray<TAnimBind>::~TArray();
// FUNCTION: SHH 0x11193d80 ?OnHeapSwitch@?$TArray@UTAnimBind@@@@UAEXXZ
template void TArray<TAnimBind>::OnHeapSwitch();
// FUNCTION: SHH 0x11193dc0 ?OnHeapReset@?$TArray@UTAnimBind@@@@UAEXXZ
template void TArray<TAnimBind>::OnHeapReset();
// FUNCTION: SHH 0x111940d0 ?At@?$TArray@UTInteractiveMeshScriptBind@@@@QAEAAUTInteractiveMeshScriptBind@@H@Z
template TInteractiveMeshScriptBind& TArray<TInteractiveMeshScriptBind>::At(int);
// FUNCTION: SHH 0x111941c0 ?Add@?$TArray@UTInteractiveMeshScriptBind@@@@QAEHABUTInteractiveMeshScriptBind@@@Z
template int TArray<TInteractiveMeshScriptBind>::Add(TInteractiveMeshScriptBind const&);
// FUNCTION: SHH 0x11195ec0 ?At@?$TArray@UTAnimBind@@@@QAEAAUTAnimBind@@H@Z
template TAnimBind& TArray<TAnimBind>::At(int);
// FUNCTION: SHH 0x11195fb0 ?Add@?$TArray@UTAnimBind@@@@QAEHABUTAnimBind@@@Z
template int TArray<TAnimBind>::Add(TAnimBind const&);
// FUNCTION: SHH 0x11196170 ??$Destroy@PAUTAnimBind@@@opt@@YAXPAUTAnimBind@@0@Z
template void opt::Destroy<TAnimBind*>(TAnimBind*, TAnimBind*);
// FUNCTION: SHH 0x11196770 ?SetLength@?$TArray@UTScriptBind@@@@QAEXHABUTScriptBind@@@Z
template void TArray<TScriptBind>::SetLength(int, TScriptBind const&);
// FUNCTION: SHH 0x11196990 ?SetLength@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXHABUTInteractiveMeshScriptBind@@@Z
template void TArray<TInteractiveMeshScriptBind>::SetLength(int, TInteractiveMeshScriptBind const&);
// FUNCTION: SHH 0x11196b10 ?Expand@?$TArray@UTInteractiveMeshScriptBind@@@@AAEXH@Z
template void TArray<TInteractiveMeshScriptBind>::Expand(int);
// FUNCTION: SHH 0x11196bb0 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshScriptBind@@@@AAEXXZ
template void TArray<TInteractiveMeshScriptBind>::MoveToNewBuffer();
// FUNCTION: SHH 0x11197440 ?Expand@?$TArray@UTAnimBind@@@@AAEXH@Z
template void TArray<TAnimBind>::Expand(int);
// FUNCTION: SHH 0x111974e0 ?MoveToNewBuffer@?$TArray@UTAnimBind@@@@AAEXXZ
template void TArray<TAnimBind>::MoveToNewBuffer();
// FUNCTION: SHH 0x111975d0 ?Reset@?$TArray@UTScriptBind@@@@QAEXXZ
template void TArray<TScriptBind>::Reset();
// FUNCTION: SHH 0x11197740 ?Reset@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXXZ
template void TArray<TInteractiveMeshScriptBind>::Reset();
// FUNCTION: SHH 0x11197890 ?Erase@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXPAUTInteractiveMeshScriptBind@@0@Z
template void TArray<TInteractiveMeshScriptBind>::Erase(TInteractiveMeshScriptBind*, TInteractiveMeshScriptBind*);
// FUNCTION: SHH 0x11197990 ?SetAllocLength@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXH@Z
template void TArray<TInteractiveMeshScriptBind>::SetAllocLength(int);
// FUNCTION: SHH 0x11197b00 ?Allocate@?$TArray@UTInteractiveMeshScriptBind@@@@CAPAUTInteractiveMeshScriptBind@@H@Z
template TInteractiveMeshScriptBind* TArray<TInteractiveMeshScriptBind>::Allocate(int);
// FUNCTION: SHH 0x11197f80 ?SetAllocLength@?$TArray@UTAnimBind@@@@QAEXH@Z
template void TArray<TAnimBind>::SetAllocLength(int);
// FUNCTION: SHH 0x11198160 ?Allocate@?$TArray@UTAnimBind@@@@CAPAUTAnimBind@@H@Z
template TAnimBind* TArray<TAnimBind>::Allocate(int);
// FUNCTION: SHH 0x111981b0 ??$Add@PBUTScriptBind@@@?$TArray@UTScriptBind@@@@QAEXPBUTScriptBind@@0@Z
template void TArray<TScriptBind>::Add<TScriptBind const*>(TScriptBind const*, TScriptBind const*);
// FUNCTION: SHH 0x111981f0 ??$Add@PBUTInteractiveMeshScriptBind@@@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXPBUTInteractiveMeshScriptBind@@0@Z
template void TArray<TInteractiveMeshScriptBind>::Add<TInteractiveMeshScriptBind const*>(TInteractiveMeshScriptBind const*, TInteractiveMeshScriptBind const*);
// FUNCTION: SHH 0x111985f0 ?Erase@?$TArray@UTAnimBind@@@@QAEXPAUTAnimBind@@0@Z
template void TArray<TAnimBind>::Erase(TAnimBind*, TAnimBind*);
// FUNCTION: SHH 0x11194090 ??_E?$TArray@UTAnimBind@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111976b0 ?Add@?$TArray@UTScriptBind@@@@QAEXABU1@@Z
template void TArray<TScriptBind>::Add(TArray<TScriptBind> const&);
// FUNCTION: SHH 0x11197800 ?Add@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshScriptBind>::Add(TArray<TInteractiveMeshScriptBind> const&);
// FUNCTION: SHH 0x11196690 ??4?$TArray@UTScriptBind@@@@QAEAAU0@ABU0@@Z
template TArray<TScriptBind>& TArray<TScriptBind>::operator=(TArray<TScriptBind> const&);
// FUNCTION: SHH 0x111968b0 ??4?$TArray@UTInteractiveMeshScriptBind@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshScriptBind>& TArray<TInteractiveMeshScriptBind>::operator=(TArray<TInteractiveMeshScriptBind> const&);
// FUNCTION: SHH 0x11194420 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTScriptBind@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TScriptBind>&, int);
// FUNCTION: SHH 0x111945d0 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTScriptBind@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TScriptBind>&, int);
// FUNCTION: SHH 0x11194710 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTScriptBind@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TScriptBind>&, int);
// FUNCTION: SHH 0x111961d0 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveMeshScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshScriptBind>&, int);
// FUNCTION: SHH 0x11196390 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveMeshScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshScriptBind>&, int);
// FUNCTION: SHH 0x111964c0 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveMeshScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshScriptBind>&, int);
