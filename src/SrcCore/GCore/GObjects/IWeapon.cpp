#include "StdDynArray.hpp"
#include "IWeapon.h"
#include "InstanceManager.h"
#include "WpnComShoot.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"

struct TWeaponComponentBase;
struct TFXHandle;
struct TWeaponAnimationData;
struct TShootRangeInformation;
struct TXMLPropertyFormatter;

// FUNCTION: SHH 0x104434a0 ??0?$TArray@I@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10443600 ??0?$TArray@PAUTWeaponComponentBase@@@@QAE@XZ
// FUNCTION: SHH 0x10443680 ??1?$TArray@PAUTWeaponComponentBase@@@@UAE@XZ
// FUNCTION: SHH 0x10443770 ?Reset@?$TArray@PAUTWeaponComponentBase@@@@QAEXXZ
// FUNCTION: SHH 0x10443820 ?OnHeapSwitch@?$TArray@PAUTWeaponComponentBase@@@@UAEXXZ
// FUNCTION: SHH 0x10443860 ?OnHeapReset@?$TArray@PAUTWeaponComponentBase@@@@UAEXXZ
// FUNCTION: SHH 0x10443920 ?Add@?$TArray@PAUTWeaponComponentBase@@@@QAEHABQAUTWeaponComponentBase@@@Z
// FUNCTION: SHH 0x10443d10 ??0?$TArray@PAUTFXHandle@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10443de0 ??1?$TArray@PAUTFXHandle@@@@UAE@XZ
// FUNCTION: SHH 0x10443ed0 ?OnHeapSwitch@?$TArray@PAUTFXHandle@@@@UAEXXZ
// FUNCTION: SHH 0x10443f10 ?OnHeapReset@?$TArray@PAUTFXHandle@@@@UAEXXZ
// FUNCTION: SHH 0x10446740 ??_G?$TArray@PAUTWeaponComponentBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104467c0 ??_E?$TArray@PAUTFXHandle@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10446880 ??$Add@PBI@?$TArray@I@@QAEXPBI0@Z
// FUNCTION: SHH 0x104468c0 ?At@?$TArray@PAUTWeaponComponentBase@@@@QAEAAPAUTWeaponComponentBase@@H@Z
// FUNCTION: SHH 0x104469b0 ?At@?$TArray@PAUTWeaponComponentBase@@@@QBEABQAUTWeaponComponentBase@@H@Z
// FUNCTION: SHH 0x10446aa0 ?Expand@?$TArray@PAUTWeaponComponentBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10446b40 ?MoveToNewBuffer@?$TArray@PAUTWeaponComponentBase@@@@AAEXXZ
// FUNCTION: SHH 0x104490a0 ?SetAllocLength@?$TArray@PAUTWeaponComponentBase@@@@QAEXH@Z
// FUNCTION: SHH 0x10449250 ?Allocate@?$TArray@PAUTWeaponComponentBase@@@@CAPAPAUTWeaponComponentBase@@H@Z
// FUNCTION: SHH 0x104493c0 ??$Add@PBQAUTFXHandle@@@?$TArray@PAUTFXHandle@@@@QAEXPBQAUTFXHandle@@0@Z
// FUNCTION: SHH 0x10449ee0 ?Erase@?$TArray@PAUTWeaponComponentBase@@@@QAEXPAPAUTWeaponComponentBase@@0@Z
// FUNCTION: SHH 0x1044a4f0 ?Add@?$TArray@PAUTFXHandle@@@@QAEHABQAUTFXHandle@@@Z
// FUNCTION: SHH 0x1044a650 ?SetAllocLength@?$TArray@PAUTFXHandle@@@@QAEXH@Z
// FUNCTION: SHH 0x1044c780 ??$Add@PBQAUTWeaponComponentBase@@@?$TArray@PAUTWeaponComponentBase@@@@QAEXPBQAUTWeaponComponentBase@@0@Z
// FUNCTION: SHH 0x1044c9c0 ?Erase@?$TArray@PAUTFXHandle@@@@QAEXPAPAUTFXHandle@@0@Z
// FUNCTION: SHH 0x1044caa0 ?Expand@?$TArray@PAUTFXHandle@@@@AAEXH@Z
// FUNCTION: SHH 0x1044cb40 ?Allocate@?$TArray@PAUTFXHandle@@@@CAPAPAUTFXHandle@@H@Z
// FUNCTION: SHH 0x1044cb90 ?MoveToNewBuffer@?$TArray@PAUTFXHandle@@@@AAEXXZ
// FUNCTION: SHH 0x1044d7e0 ?GetTypeInfo@?$TScriptDefTemplate@UIWeapon@@@@UAE?AUTTypeInfoPrim@@XZ

template TArray<unsigned int>::TArray(TArray<unsigned int> const&);
template TArray<TWeaponComponentBase*>::TArray();
template TArray<TWeaponComponentBase*>::~TArray();
template void TArray<TWeaponComponentBase*>::Reset();
template void TArray<TWeaponComponentBase*>::OnHeapSwitch();
template void TArray<TWeaponComponentBase*>::OnHeapReset();
template int TArray<TWeaponComponentBase*>::Add(TWeaponComponentBase* const&);
template TArray<TFXHandle*>::TArray(TArray<TFXHandle*> const&);
template TArray<TFXHandle*>::~TArray();
template void TArray<TFXHandle*>::OnHeapSwitch();
template void TArray<TFXHandle*>::OnHeapReset();
template void TArray<unsigned int>::Add<unsigned int const*>(unsigned int const*, unsigned int const*);
template TWeaponComponentBase*& TArray<TWeaponComponentBase*>::At(int);
template TWeaponComponentBase* const& TArray<TWeaponComponentBase*>::At(int)const ;
template void TArray<TWeaponComponentBase*>::Expand(int);
template void TArray<TWeaponComponentBase*>::MoveToNewBuffer();
template void TArray<TWeaponComponentBase*>::SetAllocLength(int);
template TWeaponComponentBase** TArray<TWeaponComponentBase*>::Allocate(int);
template void TArray<TFXHandle*>::Add<TFXHandle* const*>(TFXHandle* const*, TFXHandle* const*);
template void TArray<TWeaponComponentBase*>::Erase(TWeaponComponentBase**, TWeaponComponentBase**);
template int TArray<TFXHandle*>::Add(TFXHandle* const&);
template void TArray<TFXHandle*>::SetAllocLength(int);
template void TArray<TWeaponComponentBase*>::Add<TWeaponComponentBase* const*>(TWeaponComponentBase* const*, TWeaponComponentBase* const*);
template void TArray<TFXHandle*>::Erase(TFXHandle**, TFXHandle**);
template void TArray<TFXHandle*>::Expand(int);
template TFXHandle** TArray<TFXHandle*>::Allocate(int);
template void TArray<TFXHandle*>::MoveToNewBuffer();
template TTypeInfoPrim TScriptDefTemplate<IWeapon>::GetTypeInfo();
// FUNCTION: SHH 0x10443a80 ??0?$TArray@UTWeaponAnimationData@@@@QAE@XZ
template TArray<TWeaponAnimationData>::TArray();
// FUNCTION: SHH 0x10443b00 ??1?$TArray@UTWeaponAnimationData@@@@UAE@XZ
template TArray<TWeaponAnimationData>::~TArray();
// FUNCTION: SHH 0x10443c00 ?OnHeapSwitch@?$TArray@UTWeaponAnimationData@@@@UAEXXZ
template void TArray<TWeaponAnimationData>::OnHeapSwitch();
// FUNCTION: SHH 0x10443c40 ?OnHeapReset@?$TArray@UTWeaponAnimationData@@@@UAEXXZ
template void TArray<TWeaponAnimationData>::OnHeapReset();
// FUNCTION: SHH 0x10443fd0 ??0?$TArray@UTShootRangeInformation@@@@QAE@ABU0@@Z
template TArray<TShootRangeInformation>::TArray(TArray<TShootRangeInformation> const&);
// FUNCTION: SHH 0x104440a0 ??1?$TArray@UTShootRangeInformation@@@@UAE@XZ
template TArray<TShootRangeInformation>::~TArray();
// FUNCTION: SHH 0x104441b0 ?OnHeapSwitch@?$TArray@UTShootRangeInformation@@@@UAEXXZ
template void TArray<TShootRangeInformation>::OnHeapSwitch();
// FUNCTION: SHH 0x104441f0 ?OnHeapReset@?$TArray@UTShootRangeInformation@@@@UAEXXZ
template void TArray<TShootRangeInformation>::OnHeapReset();
// FUNCTION: SHH 0x10446bf0 ?At@?$TArray@UTWeaponAnimationData@@@@QAEAAUTWeaponAnimationData@@H@Z
template TWeaponAnimationData& TArray<TWeaponAnimationData>::At(int);
// FUNCTION: SHH 0x10446ce0 ??$Destroy@PAUTWeaponAnimationData@@@opt@@YAXPAUTWeaponAnimationData@@0@Z
template void opt::Destroy<TWeaponAnimationData*>(TWeaponAnimationData*, TWeaponAnimationData*);
// FUNCTION: SHH 0x104492a0 ?SetLength@?$TArray@UTWeaponAnimationData@@@@QAEXHABUTWeaponAnimationData@@@Z
template void TArray<TWeaponAnimationData>::SetLength(int, TWeaponAnimationData const&);
// FUNCTION: SHH 0x10449400 ??$Add@PBUTShootRangeInformation@@@?$TArray@UTShootRangeInformation@@@@QAEXPBUTShootRangeInformation@@0@Z
template void TArray<TShootRangeInformation>::Add<TShootRangeInformation const*>(TShootRangeInformation const*, TShootRangeInformation const*);
// FUNCTION: SHH 0x10449fc0 ?Add@?$TArray@UTWeaponAnimationData@@@@QAEHABUTWeaponAnimationData@@@Z
template int TArray<TWeaponAnimationData>::Add(TWeaponAnimationData const&);
// FUNCTION: SHH 0x1044a180 ?Erase@?$TArray@UTWeaponAnimationData@@@@QAEXPAUTWeaponAnimationData@@0@Z
template void TArray<TWeaponAnimationData>::Erase(TWeaponAnimationData*, TWeaponAnimationData*);
// FUNCTION: SHH 0x1044a270 ?SetAllocLength@?$TArray@UTWeaponAnimationData@@@@QAEXH@Z
template void TArray<TWeaponAnimationData>::SetAllocLength(int);
// FUNCTION: SHH 0x1044a450 ?Expand@?$TArray@UTWeaponAnimationData@@@@AAEXH@Z
template void TArray<TWeaponAnimationData>::Expand(int);
// FUNCTION: SHH 0x1044a800 ?Add@?$TArray@UTShootRangeInformation@@@@QAEHABUTShootRangeInformation@@@Z
template int TArray<TShootRangeInformation>::Add(TShootRangeInformation const&);
// FUNCTION: SHH 0x1044a970 ?SetAllocLength@?$TArray@UTShootRangeInformation@@@@QAEXH@Z
template void TArray<TShootRangeInformation>::SetAllocLength(int);
// FUNCTION: SHH 0x1044c7c0 ?Allocate@?$TArray@UTWeaponAnimationData@@@@CAPAUTWeaponAnimationData@@H@Z
template TWeaponAnimationData* TArray<TWeaponAnimationData>::Allocate(int);
// FUNCTION: SHH 0x1044c810 ?MoveToNewBuffer@?$TArray@UTWeaponAnimationData@@@@AAEXXZ
template void TArray<TWeaponAnimationData>::MoveToNewBuffer();
// FUNCTION: SHH 0x1044cc40 ?Erase@?$TArray@UTShootRangeInformation@@@@QAEXPAUTShootRangeInformation@@0@Z
template void TArray<TShootRangeInformation>::Erase(TShootRangeInformation*, TShootRangeInformation*);
// FUNCTION: SHH 0x1044cd50 ?Expand@?$TArray@UTShootRangeInformation@@@@AAEXH@Z
template void TArray<TShootRangeInformation>::Expand(int);
// FUNCTION: SHH 0x1044cdf0 ?Allocate@?$TArray@UTShootRangeInformation@@@@CAPAUTShootRangeInformation@@H@Z
template TShootRangeInformation* TArray<TShootRangeInformation>::Allocate(int);
// FUNCTION: SHH 0x1044ce40 ?MoveToNewBuffer@?$TArray@UTShootRangeInformation@@@@AAEXXZ
template void TArray<TShootRangeInformation>::MoveToNewBuffer();
// FUNCTION: SHH 0x10446780 ??_G?$TArray@UTWeaponAnimationData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10446800 ??_E?$TArray@UTShootRangeInformation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10443570 ?Add@?$TArray@I@@QAEXABU1@@Z
template void TArray<unsigned int>::Add(TArray<unsigned int> const&);
// FUNCTION: SHH 0x10446d40 ?Add@?$TArray@PAUTFXHandle@@@@QAEXABU1@@Z
template void TArray<TFXHandle*>::Add(TArray<TFXHandle*> const&);
// FUNCTION: SHH 0x10446dd0 ?Add@?$TArray@UTShootRangeInformation@@@@QAEXABU1@@Z
template void TArray<TShootRangeInformation>::Add(TArray<TShootRangeInformation> const&);
// FUNCTION: SHH 0x10449e50 ?Add@?$TArray@PAUTWeaponComponentBase@@@@QAEXABU1@@Z
template void TArray<TWeaponComponentBase*>::Add(TArray<TWeaponComponentBase*> const&);
// FUNCTION: SHH 0x10448fc0 ??4?$TArray@PAUTWeaponComponentBase@@@@QAEAAU0@ABU0@@Z
template TArray<TWeaponComponentBase*>& TArray<TWeaponComponentBase*>::operator=(TArray<TWeaponComponentBase*> const&);
// FUNCTION: SHH 0x10448520 ??$XML_ElementList@UTWeaponAnimationData@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponAnimationData@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TWeaponAnimationData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponAnimationData>&, int);
// FUNCTION: SHH 0x104486c0 ??$XML_ElementList@UTWeaponAnimationData@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponAnimationData@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TWeaponAnimationData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponAnimationData>&, int);
// FUNCTION: SHH 0x104487f0 ??$XML_ElementList@UTWeaponAnimationData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponAnimationData@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TWeaponAnimationData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponAnimationData>&, int);

// STUB: SHH 0x10445090 ??0?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAE@XZ
template TArray<TWeaponXMLPreCacher::TAnimation>::TArray();
// STUB: SHH 0x10445110 ??1?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@UAE@XZ
template TArray<TWeaponXMLPreCacher::TAnimation>::~TArray();
// STUB: SHH 0x10445210 ?OnHeapSwitch@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@UAEXXZ
template void TArray<TWeaponXMLPreCacher::TAnimation>::OnHeapSwitch();
// STUB: SHH 0x10445250 ?OnHeapReset@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@UAEXXZ
template void TArray<TWeaponXMLPreCacher::TAnimation>::OnHeapReset();
// STUB: SHH 0x104478a0 ??$Destroy@PAUTAnimation@TWeaponXMLPreCacher@@@opt@@YAXPAUTAnimation@TWeaponXMLPreCacher@@0@Z
template void opt::Destroy<TWeaponXMLPreCacher::TAnimation*>(TWeaponXMLPreCacher::TAnimation*, TWeaponXMLPreCacher::TAnimation*);
// STUB: SHH 0x104498c0 ??4?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEAAU0@ABU0@@Z
template TArray<TWeaponXMLPreCacher::TAnimation>& TArray<TWeaponXMLPreCacher::TAnimation>::operator=(TArray<TWeaponXMLPreCacher::TAnimation> const&);
// STUB: SHH 0x1044ace0 ?Reset@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXXZ
template void TArray<TWeaponXMLPreCacher::TAnimation>::Reset();
// STUB: SHH 0x1044ada0 ?Add@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXABU1@@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::Add(TArray<TWeaponXMLPreCacher::TAnimation> const&);
// STUB: SHH 0x1044ae30 ?Add@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEHABUTAnimation@TWeaponXMLPreCacher@@@Z
template int TArray<TWeaponXMLPreCacher::TAnimation>::Add(TWeaponXMLPreCacher::TAnimation const&);
// STUB: SHH 0x1044b020 ?Erase@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXPAUTAnimation@TWeaponXMLPreCacher@@0@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::Erase(TWeaponXMLPreCacher::TAnimation*, TWeaponXMLPreCacher::TAnimation*);
// STUB: SHH 0x1044b100 ?SetAllocLength@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXH@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::SetAllocLength(int);
// STUB: SHH 0x1044b270 ?Expand@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@AAEXH@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::Expand(int);
// STUB: SHH 0x1044ba80 ??$XML_ElementList@UTAnimation@TWeaponXMLPreCacher@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@H@Z
// blocked: TXMLPropertyTextStreamReader::XML_ElementList<TAnimation> at 10.8% (315/333 bytes), codegen differs
template void TXMLPropertyTextStreamReader::XML_ElementList<TWeaponXMLPreCacher::TAnimation>(TXMLPropertyFormatter&, char const*, TArray<TWeaponXMLPreCacher::TAnimation>&, int);
// STUB: SHH 0x1044bc20 ??$XML_ElementList@UTAnimation@TWeaponXMLPreCacher@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@H@Z
// blocked: TXMLPropertyBinaryStreamReader::XML_ElementList<TAnimation> at 96.4%, one codegen difference
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TWeaponXMLPreCacher::TAnimation>(TXMLPropertyFormatter&, char const*, TArray<TWeaponXMLPreCacher::TAnimation>&, int);
// STUB: SHH 0x1044bd40 ??$XML_ElementList@UTAnimation@TWeaponXMLPreCacher@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@H@Z
// blocked: TXMLPropertyTextStreamWriter::XML_ElementList<TAnimation> at 97.0%, one codegen difference
template void TXMLPropertyTextStreamWriter::XML_ElementList<TWeaponXMLPreCacher::TAnimation>(TXMLPropertyFormatter&, char const*, TArray<TWeaponXMLPreCacher::TAnimation>&, int);
// STUB: SHH 0x1044c450 ?SetLength@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXHABUTAnimation@TWeaponXMLPreCacher@@@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::SetLength(int, TWeaponXMLPreCacher::TAnimation const&);
// STUB: SHH 0x1044c5a0 ?At@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEAAUTAnimation@TWeaponXMLPreCacher@@H@Z
template TWeaponXMLPreCacher::TAnimation& TArray<TWeaponXMLPreCacher::TAnimation>::At(int);
// STUB: SHH 0x1044d080 ?Allocate@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@CAPAUTAnimation@TWeaponXMLPreCacher@@H@Z
template TWeaponXMLPreCacher::TAnimation* TArray<TWeaponXMLPreCacher::TAnimation>::Allocate(int);
// STUB: SHH 0x1044d0d0 ?MoveToNewBuffer@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@AAEXXZ
template void TArray<TWeaponXMLPreCacher::TAnimation>::MoveToNewBuffer();
// STUB: SHH 0x1044d150 ??$Add@PBUTAnimation@TWeaponXMLPreCacher@@@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXPBUTAnimation@TWeaponXMLPreCacher@@0@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::Add<TWeaponXMLPreCacher::TAnimation const*>(TWeaponXMLPreCacher::TAnimation const*, TWeaponXMLPreCacher::TAnimation const*);
// STUB: SHH 0x1044d660 ?CreateInstance@?$TScriptDefTemplate@UIWeapon@@@@UAEPAUIInstance@@XZ
// blocked: TScriptDefTemplate<IWeapon>::CreateInstance at 99.3%, codegen difference
template IInstance* TScriptDefTemplate<IWeapon>::CreateInstance();
// STUB: SHH 0x1044d810 ?CreateDefaultInstance@?$TScriptDefTemplate@UIWeapon@@@@MAEPAUIInstance@@XZ
// blocked: TScriptDefTemplate<IWeapon>::CreateDefaultInstance at 74.2% (353/332 bytes)
template IInstance* TScriptDefTemplate<IWeapon>::CreateDefaultInstance();
// STUB: SHH 0x10446840 ??_G?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@UAEPAXI@Z
