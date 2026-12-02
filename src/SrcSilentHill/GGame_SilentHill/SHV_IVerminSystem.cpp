#include "SHV_IVerminSystem.h"
// include: c:slayerPCSrcCoreGCoreGObjects
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
#include "InstanceManager.h"
struct TSplineCR;
struct IPointSpline;
struct IBound;

// FUNCTION: SHH 0x10eccb90 ?Reset@?$TArray@PAUTSplineCR@@@@QAEXXZ
template void TArray<TSplineCR*>::Reset();
// FUNCTION: SHH 0x10ed3d70 ??0?$TArray@PAUTSplineCR@@@@QAE@ABU0@@Z
template TArray<TSplineCR*>::TArray(TArray<TSplineCR*> const&);
// FUNCTION: SHH 0x10ed7be0 ??$Add@PBQAUTSplineCR@@@?$TArray@PAUTSplineCR@@@@QAEXPBQAUTSplineCR@@0@Z
template void TArray<TSplineCR*>::Add<TSplineCR* const*>(TSplineCR* const*, TSplineCR* const*);


// FUNCTION: SHH 0x10ecd2f0 ??0?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAE@XZ
template TArray<IInstancePtr<IPointSpline> >::TArray();
// FUNCTION: SHH 0x10ecd370 ??1?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAE@XZ
template TArray<IInstancePtr<IPointSpline> >::~TArray();
// FUNCTION: SHH 0x10ecd4a0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::OnHeapSwitch();
// FUNCTION: SHH 0x10ecd4e0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::OnHeapReset();
// FUNCTION: SHH 0x10ecd5e0 ?Remove@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAE_NH@Z
template bool TArray<IInstancePtr<IPointSpline> >::Remove(int);
// FUNCTION: SHH 0x10ecd650 ??0?$TArray@U?$IInstancePtr@UIBound@@@@@@QAE@XZ
template TArray<IInstancePtr<IBound> >::TArray();
// FUNCTION: SHH 0x10ecd6d0 ??1?$TArray@U?$IInstancePtr@UIBound@@@@@@UAE@XZ
template TArray<IInstancePtr<IBound> >::~TArray();
// FUNCTION: SHH 0x10ecd800 ?Clear@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXXZ
template void TArray<IInstancePtr<IBound> >::Clear();
// FUNCTION: SHH 0x10ecd8c0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIBound@@@@@@UAEXXZ
template void TArray<IInstancePtr<IBound> >::OnHeapSwitch();
// FUNCTION: SHH 0x10ecd900 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIBound@@@@@@UAEXXZ
template void TArray<IInstancePtr<IBound> >::OnHeapReset();
// FUNCTION: SHH 0x10ecfe40 ?At@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEAAU?$IInstancePtr@UIPointSpline@@@@H@Z
template IInstancePtr<IPointSpline>& TArray<IInstancePtr<IPointSpline> >::At(int);
// FUNCTION: SHH 0x10ecff30 ?Erase@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXPAU?$IInstancePtr@UIPointSpline@@@@0@Z
template void TArray<IInstancePtr<IPointSpline> >::Erase(IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*);
// FUNCTION: SHH 0x10ed0050 ?At@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEAAU?$IInstancePtr@UIBound@@@@H@Z
template IInstancePtr<IBound>& TArray<IInstancePtr<IBound> >::At(int);
// FUNCTION: SHH 0x10ed0140 ?Expand@?$TArray@U?$IInstancePtr@UIBound@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IBound> >::Expand(int);
// FUNCTION: SHH 0x10ed02c0 ??1?$IInstancePtr@UIBound@@@@QAE@XZ
template IInstancePtr<IBound>::~IInstancePtr();
// FUNCTION: SHH 0x10ed4760 ?Allocate@?$TArray@U?$IInstancePtr@UIBound@@@@@@CAPAU?$IInstancePtr@UIBound@@@@H@Z
template IInstancePtr<IBound>* TArray<IInstancePtr<IBound> >::Allocate(int);
// FUNCTION: SHH 0x10ed6ce0 ??0?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IPointSpline> >::TArray(TArray<IInstancePtr<IPointSpline> > const&);
// FUNCTION: SHH 0x10ed6db0 ?Reset@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::Reset();
// FUNCTION: SHH 0x10ed70d0 ??1?$IInstancePtr@UIPointSpline@@@@QAE@XZ
template IInstancePtr<IPointSpline>::~IInstancePtr();
// FUNCTION: SHH 0x10ed70e0 ??0?$TArray@U?$IInstancePtr@UIBound@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IBound> >::TArray(TArray<IInstancePtr<IBound> > const&);
// FUNCTION: SHH 0x10ed71b0 ?Reset@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXXZ
template void TArray<IInstancePtr<IBound> >::Reset();
// FUNCTION: SHH 0x10ed7330 ?Erase@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXPAU?$IInstancePtr@UIBound@@@@0@Z
template void TArray<IInstancePtr<IBound> >::Erase(IInstancePtr<IBound>*, IInstancePtr<IBound>*);
// FUNCTION: SHH 0x10ed8400 ?Expand@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IPointSpline> >::Expand(int);
// FUNCTION: SHH 0x10ed8580 ??$Add@PBU?$IInstancePtr@UIPointSpline@@@@@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXPBU?$IInstancePtr@UIPointSpline@@@@0@Z
template void TArray<IInstancePtr<IPointSpline> >::Add<IInstancePtr<IPointSpline> const*>(IInstancePtr<IPointSpline> const*, IInstancePtr<IPointSpline> const*);
// FUNCTION: SHH 0x10ed85c0 ??$Add@PBU?$IInstancePtr@UIBound@@@@@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXPBU?$IInstancePtr@UIBound@@@@0@Z
template void TArray<IInstancePtr<IBound> >::Add<IInstancePtr<IBound> const*>(IInstancePtr<IBound> const*, IInstancePtr<IBound> const*);
// FUNCTION: SHH 0x10ed9240 ?Allocate@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@CAPAU?$IInstancePtr@UIPointSpline@@@@H@Z
template IInstancePtr<IPointSpline>* TArray<IInstancePtr<IPointSpline> >::Allocate(int);
// FUNCTION: SHH 0x10ecf940 ??_E?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecf980 ??_E?$TArray@U?$IInstancePtr@UIBound@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ed58d0 ?Add@?$TArray@PAUTSplineCR@@@@QAEXABU1@@Z
template void TArray<TSplineCR*>::Add(TArray<TSplineCR*> const&);
// FUNCTION: SHH 0x10ed6ea0 ?Add@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IPointSpline> >::Add(TArray<IInstancePtr<IPointSpline> > const&);
// FUNCTION: SHH 0x10ed72a0 ?Add@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IBound> >::Add(TArray<IInstancePtr<IBound> > const&);
// FUNCTION: SHH 0x10ed3e40 ??4?$TArray@PAUTSplineCR@@@@QAEAAU0@ABU0@@Z
template TArray<TSplineCR*>& TArray<TSplineCR*>::operator=(TArray<TSplineCR*> const&);
// FUNCTION: SHH 0x10ed43d0 ??4?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IPointSpline> >& TArray<IInstancePtr<IPointSpline> >::operator=(TArray<IInstancePtr<IPointSpline> > const&);
// FUNCTION: SHH 0x10ed44b0 ??4?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IBound> >& TArray<IInstancePtr<IBound> >::operator=(TArray<IInstancePtr<IBound> > const&);

// FUNCTION: SHH 0x10ecda00 ?Add@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEHABU?$IInstancePtr@UIBound@@@@@Z
template int TArray<IInstancePtr<IBound> >::Add(IInstancePtr<IBound> const&);
// FUNCTION: SHH 0x10ed01e0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIBound@@@@@@AAEXXZ
template void TArray<IInstancePtr<IBound> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed4590 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IBound> >::SetAllocLength(int);
// FUNCTION: SHH 0x10ed6f30 ?Add@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEHABU?$IInstancePtr@UIPointSpline@@@@@Z
template int TArray<IInstancePtr<IPointSpline> >::Add(IInstancePtr<IPointSpline> const&);
// FUNCTION: SHH 0x10ed7450 ??$Move@PAU?$IInstancePtr@UIBound@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIBound@@@@00@Z
template void opt::Move<IInstancePtr<IBound>*, IInstancePtr<IBound>*>(IInstancePtr<IBound>*, IInstancePtr<IBound>*, IInstancePtr<IBound>*);
// FUNCTION: SHH 0x10ed84a0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@AAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed9070 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IPointSpline> >::SetAllocLength(int);
// FUNCTION: SHH 0x10ed9290 ??$Move@PAU?$IInstancePtr@UIPointSpline@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIPointSpline@@@@00@Z
template void opt::Move<IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*>(IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*);

// FUNCTION: SHH 0x10eccc40 ??0?$TArray@UTMesh@TVermin@IVerminManager@@@@QAE@XZ
template TArray<IVerminManager::TVermin::TMesh>::TArray();
// FUNCTION: SHH 0x10ecccc0 ??1?$TArray@UTMesh@TVermin@IVerminManager@@@@UAE@XZ
template TArray<IVerminManager::TVermin::TMesh>::~TArray();
// FUNCTION: SHH 0x10eccdc0 ?OnHeapSwitch@?$TArray@UTMesh@TVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin::TMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x10ecce00 ?OnHeapReset@?$TArray@UTMesh@TVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin::TMesh>::OnHeapReset();
// FUNCTION: SHH 0x10ecced0 ??0?$TArray@UTState@TVermin@IVerminManager@@@@QAE@XZ
template TArray<IVerminManager::TVermin::TState>::TArray();
// FUNCTION: SHH 0x10eccf50 ?OnHeapSwitch@?$TArray@UTState@TVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin::TState>::OnHeapSwitch();
// FUNCTION: SHH 0x10eccf90 ?OnHeapReset@?$TArray@UTState@TVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin::TState>::OnHeapReset();
// FUNCTION: SHH 0x10ecd060 ??0?$TArray@UTVermin@IVerminManager@@@@QAE@XZ
template TArray<IVerminManager::TVermin>::TArray();
// FUNCTION: SHH 0x10ecd0e0 ??1?$TArray@UTVermin@IVerminManager@@@@UAE@XZ
template TArray<IVerminManager::TVermin>::~TArray();
// FUNCTION: SHH 0x10ecd1e0 ?OnHeapSwitch@?$TArray@UTVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin>::OnHeapSwitch();
// FUNCTION: SHH 0x10ecd220 ?OnHeapReset@?$TArray@UTVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin>::OnHeapReset();
// FUNCTION: SHH 0x10ecdba0 ??0?$TArray@UTVerminTemplate@IVerminSystem@@@@QAE@XZ
template TArray<IVerminSystem::TVerminTemplate>::TArray();
// STUB: SHH 0x10ecdc20 ??1?$TArray@UTVerminTemplate@IVerminSystem@@@@UAE@XZ
template TArray<IVerminSystem::TVerminTemplate>::~TArray();
// FUNCTION: SHH 0x10ecdd20 ?OnHeapSwitch@?$TArray@UTVerminTemplate@IVerminSystem@@@@UAEXXZ
template void TArray<IVerminSystem::TVerminTemplate>::OnHeapSwitch();
// STUB: SHH 0x10ecdd60 ?OnHeapReset@?$TArray@UTVerminTemplate@IVerminSystem@@@@UAEXXZ
template void TArray<IVerminSystem::TVerminTemplate>::OnHeapReset();
// FUNCTION: SHH 0x10ecde30 ??0?$TArray@UTVermin@IVerminSystem@@@@QAE@XZ
template TArray<IVerminSystem::TVermin>::TArray();
// FUNCTION: SHH 0x10ecdeb0 ??1?$TArray@UTVermin@IVerminSystem@@@@UAE@XZ
template TArray<IVerminSystem::TVermin>::~TArray();
// FUNCTION: SHH 0x10ecdfb0 ?OnHeapSwitch@?$TArray@UTVermin@IVerminSystem@@@@UAEXXZ
template void TArray<IVerminSystem::TVermin>::OnHeapSwitch();
// FUNCTION: SHH 0x10ecdff0 ?OnHeapReset@?$TArray@UTVermin@IVerminSystem@@@@UAEXXZ
template void TArray<IVerminSystem::TVermin>::OnHeapReset();
// FUNCTION: SHH 0x10ece0c0 ?SetAllocLength@?$TArray@UTVermin@IVerminSystem@@@@QAEXH@Z
template void TArray<IVerminSystem::TVermin>::SetAllocLength(int);
// FUNCTION: SHH 0x10ecf800 ??1?$TArray@UTState@TVermin@IVerminManager@@@@UAE@XZ
template TArray<IVerminManager::TVermin::TState>::~TArray();
// FUNCTION: SHH 0x10ecfa40 ?At@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEAAUTMesh@TVermin@IVerminManager@@H@Z
template IVerminManager::TVermin::TMesh& TArray<IVerminManager::TVermin::TMesh>::At(int);
// FUNCTION: SHH 0x10ecfb30 ??$Destroy@PAUTMesh@TVermin@IVerminManager@@@opt@@YAXPAUTMesh@TVermin@IVerminManager@@0@Z
template void opt::Destroy<IVerminManager::TVermin::TMesh*>(IVerminManager::TVermin::TMesh*, IVerminManager::TVermin::TMesh*);
// FUNCTION: SHH 0x10ecfb90 ?At@?$TArray@UTState@TVermin@IVerminManager@@@@QAEAAUTState@TVermin@IVerminManager@@H@Z
template IVerminManager::TVermin::TState& TArray<IVerminManager::TVermin::TState>::At(int);
// FUNCTION: SHH 0x10ecfc80 ??$Destroy@PAUTState@TVermin@IVerminManager@@@opt@@YAXPAUTState@TVermin@IVerminManager@@0@Z
template void opt::Destroy<IVerminManager::TVermin::TState*>(IVerminManager::TVermin::TState*, IVerminManager::TVermin::TState*);
// FUNCTION: SHH 0x10ecfce0 ?At@?$TArray@UTVermin@IVerminManager@@@@QAEAAUTVermin@IVerminManager@@H@Z
template IVerminManager::TVermin& TArray<IVerminManager::TVermin>::At(int);
// FUNCTION: SHH 0x10ecfde0 ??$Destroy@PAUTVermin@IVerminManager@@@opt@@YAXPAUTVermin@IVerminManager@@0@Z
template void opt::Destroy<IVerminManager::TVermin*>(IVerminManager::TVermin*, IVerminManager::TVermin*);
// STUB: SHH 0x10ed02d0 ?At@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAEAAUTVerminTemplate@IVerminSystem@@H@Z
template IVerminSystem::TVerminTemplate& TArray<IVerminSystem::TVerminTemplate>::At(int);
// STUB: SHH 0x10ed03d0 ??$Destroy@PAUTVerminTemplate@IVerminSystem@@@opt@@YAXPAUTVerminTemplate@IVerminSystem@@0@Z
template void opt::Destroy<IVerminSystem::TVerminTemplate*>(IVerminSystem::TVerminTemplate*, IVerminSystem::TVerminTemplate*);
// FUNCTION: SHH 0x10ed0450 ?At@?$TArray@UTVermin@IVerminSystem@@@@QAEAAUTVermin@IVerminSystem@@H@Z
template IVerminSystem::TVermin& TArray<IVerminSystem::TVermin>::At(int);
// FUNCTION: SHH 0x10ed0550 ?Add@?$TArray@UTVermin@IVerminSystem@@@@QAEHABUTVermin@IVerminSystem@@@Z
template int TArray<IVerminSystem::TVermin>::Add(IVerminSystem::TVermin const&);
// FUNCTION: SHH 0x10ed07b0 ?Erase@?$TArray@UTVermin@IVerminSystem@@@@QAEXPAUTVermin@IVerminSystem@@0@Z
template void TArray<IVerminSystem::TVermin>::Erase(IVerminSystem::TVermin*, IVerminSystem::TVermin*);
// FUNCTION: SHH 0x10ed08b0 ?Allocate@?$TArray@UTVermin@IVerminSystem@@@@CAPAUTVermin@IVerminSystem@@H@Z
template IVerminSystem::TVermin* TArray<IVerminSystem::TVermin>::Allocate(int);
// FUNCTION: SHH 0x10ed0900 ??$Destroy@PAUTVermin@IVerminSystem@@@opt@@YAXPAUTVermin@IVerminSystem@@0@Z
template void opt::Destroy<IVerminSystem::TVermin*>(IVerminSystem::TVermin*, IVerminSystem::TVermin*);
// FUNCTION: SHH 0x10ed0a30 ??$XML_ElementList@UTMesh@TVermin@IVerminManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<IVerminManager::TVermin::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TMesh>&, int);
// FUNCTION: SHH 0x10ed0c00 ??$XML_ElementList@UTMesh@TVermin@IVerminManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IVerminManager::TVermin::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TMesh>&, int);
// FUNCTION: SHH 0x10ed0d60 ??$XML_ElementList@UTMesh@TVermin@IVerminManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<IVerminManager::TVermin::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TMesh>&, int);
// FUNCTION: SHH 0x10ed0f30 ??$XML_ElementList@UTState@TVermin@IVerminManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTState@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<IVerminManager::TVermin::TState>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TState>&, int);
// FUNCTION: SHH 0x10ed1100 ??$XML_ElementList@UTState@TVermin@IVerminManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTState@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IVerminManager::TVermin::TState>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TState>&, int);
// FUNCTION: SHH 0x10ed1260 ??$XML_ElementList@UTState@TVermin@IVerminManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTState@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<IVerminManager::TVermin::TState>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TState>&, int);
// FUNCTION: SHH 0x10ed1ec0 ??$XML_ElementList@UTVermin@IVerminManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<IVerminManager::TVermin>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin>&, int);
// FUNCTION: SHH 0x10ed2090 ??$XML_ElementList@UTVermin@IVerminManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVermin@IVerminManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IVerminManager::TVermin>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin>&, int);
// FUNCTION: SHH 0x10ed21f0 ??$XML_ElementList@UTVermin@IVerminManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<IVerminManager::TVermin>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin>&, int);
// FUNCTION: SHH 0x10ed2ee0 ??1?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UAE@XZ
template TProperty_GroupList<IVerminSystem::TVerminTemplate>::~TProperty_GroupList();
// FUNCTION: SHH 0x10ed3010 ?GetTypeInfo@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<IVerminSystem::TVerminTemplate>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10ed3040 ?IsTypeOf@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<IVerminSystem::TVerminTemplate>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10ed30c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<IVerminSystem::TVerminTemplate>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10ed30f0 ?GetTypeName@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UAEPBDXZ
template char const* TProperty_GroupList<IVerminSystem::TVerminTemplate>::GetTypeName();
// FUNCTION: SHH 0x10ed3110 ?NewProperty@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<IVerminSystem::TVerminTemplate>::NewProperty()const ;
// FUNCTION: SHH 0x10ed31f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<IVerminSystem::TVerminTemplate>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10ed3220 ?GetValue@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBEPAUTVerminTemplate@IVerminSystem@@QAXF@Z
template IVerminSystem::TVerminTemplate* TProperty_GroupList<IVerminSystem::TVerminTemplate>::GetValue(void* const, short)const ;
// STUB: SHH 0x10ed32c0 ?SetValue@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UAEXPAXABQAUTVerminTemplate@IVerminSystem@@F@Z
template void TProperty_GroupList<IVerminSystem::TVerminTemplate>::SetValue(void*, IVerminSystem::TVerminTemplate* const&, short);
// STUB: SHH 0x10ed33f0 ?SerializeList@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<IVerminSystem::TVerminTemplate>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10ed3550 ?SerializeItem@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<IVerminSystem::TVerminTemplate>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10ed35b0 ?ConstrainItem@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@MAEXPAXF@Z
template void TProperty_GroupList<IVerminSystem::TVerminTemplate>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10ed35f0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::NewProperty()const ;
// STUB: SHH 0x10ed36a0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10ed3790 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10ed37d0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10ed3810 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10ed3870 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10ed38f0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::Constrain(void*, short);
// FUNCTION: SHH 0x10ed39a0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTVerminTemplate@IVerminSystem@@@@QAX@Z
template TArray<IVerminSystem::TVerminTemplate>& TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10ed3a00 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTVerminTemplate@IVerminSystem@@QAXF@Z
template IVerminSystem::TVerminTemplate& TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10ed3ac0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10ed3f20 ?SetLength@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXHABUTMesh@TVermin@IVerminManager@@@Z
template void TArray<IVerminManager::TVermin::TMesh>::SetLength(int, IVerminManager::TVermin::TMesh const&);
// FUNCTION: SHH 0x10ed4060 ?SetLength@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXHABUTState@TVermin@IVerminManager@@@Z
template void TArray<IVerminManager::TVermin::TState>::SetLength(int, IVerminManager::TVermin::TState const&);
// FUNCTION: SHH 0x10ed41a0 ??4?$TArray@UTVermin@IVerminManager@@@@QAEAAU0@ABU0@@Z
template TArray<IVerminManager::TVermin>& TArray<IVerminManager::TVermin>::operator=(TArray<IVerminManager::TVermin> const&);
// FUNCTION: SHH 0x10ed4280 ?SetLength@?$TArray@UTVermin@IVerminManager@@@@QAEXHABUTVermin@IVerminManager@@@Z
template void TArray<IVerminManager::TVermin>::SetLength(int, IVerminManager::TVermin const&);
// STUB: SHH 0x10ed47b0 ?SetLength@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAEXHABUTVerminTemplate@IVerminSystem@@@Z
template void TArray<IVerminSystem::TVerminTemplate>::SetLength(int, IVerminSystem::TVerminTemplate const&);
// STUB: SHH 0x10ed4900 ?Add@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAEHABUTVerminTemplate@IVerminSystem@@@Z
template int TArray<IVerminSystem::TVerminTemplate>::Add(IVerminSystem::TVerminTemplate const&);
// STUB: SHH 0x10ed4b70 ?Remove@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAE_NH@Z
template bool TArray<IVerminSystem::TVerminTemplate>::Remove(int);
// FUNCTION: SHH 0x10ed4be0 ?Expand@?$TArray@UTVermin@IVerminSystem@@@@AAEXH@Z
template void TArray<IVerminSystem::TVermin>::Expand(int);
// STUB: SHH 0x10ed4c80 ?MoveToNewBuffer@?$TArray@UTVermin@IVerminSystem@@@@AAEXXZ
template void TArray<IVerminSystem::TVermin>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed5250 ??$rtti_cast@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@@@YAPAU?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@PAUTRTTI@@@Z
template TProperty_GroupList<IVerminSystem::TVerminTemplate>* rtti_cast<TProperty_GroupList<IVerminSystem::TVerminTemplate> >(TRTTI*);
// FUNCTION: SHH 0x10ed5960 ??0?$TArray@UTMesh@TVermin@IVerminManager@@@@QAE@ABU0@@Z
template TArray<IVerminManager::TVermin::TMesh>::TArray(TArray<IVerminManager::TVermin::TMesh> const&);
// STUB: SHH 0x10ed5a30 ?Add@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEHABUTMesh@TVermin@IVerminManager@@@Z
template int TArray<IVerminManager::TVermin::TMesh>::Add(IVerminManager::TVermin::TMesh const&);
// FUNCTION: SHH 0x10ed5c80 ?Erase@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXPAUTMesh@TVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin::TMesh>::Erase(IVerminManager::TVermin::TMesh*, IVerminManager::TVermin::TMesh*);
// STUB: SHH 0x10ed5d70 ?SetAllocLength@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXH@Z
template void TArray<IVerminManager::TVermin::TMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x10ed5ee0 ?Expand@?$TArray@UTMesh@TVermin@IVerminManager@@@@AAEXH@Z
template void TArray<IVerminManager::TVermin::TMesh>::Expand(int);
// FUNCTION: SHH 0x10ed5f80 ??0?$TArray@UTState@TVermin@IVerminManager@@@@QAE@ABU0@@Z
template TArray<IVerminManager::TVermin::TState>::TArray(TArray<IVerminManager::TVermin::TState> const&);
// FUNCTION: SHH 0x10ed6050 ?Add@?$TArray@UTState@TVermin@IVerminManager@@@@QAEHABUTState@TVermin@IVerminManager@@@Z
template int TArray<IVerminManager::TVermin::TState>::Add(IVerminManager::TVermin::TState const&);
// FUNCTION: SHH 0x10ed62b0 ?Erase@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXPAUTState@TVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin::TState>::Erase(IVerminManager::TVermin::TState*, IVerminManager::TVermin::TState*);
// FUNCTION: SHH 0x10ed63a0 ?SetAllocLength@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXH@Z
template void TArray<IVerminManager::TVermin::TState>::SetAllocLength(int);
// FUNCTION: SHH 0x10ed6510 ?Expand@?$TArray@UTState@TVermin@IVerminManager@@@@AAEXH@Z
template void TArray<IVerminManager::TVermin::TState>::Expand(int);
// FUNCTION: SHH 0x10ed65b0 ?Reset@?$TArray@UTVermin@IVerminManager@@@@QAEXXZ
template void TArray<IVerminManager::TVermin>::Reset();
// FUNCTION: SHH 0x10ed6670 ?Add@?$TArray@UTVermin@IVerminManager@@@@QAEXABU1@@Z
template void TArray<IVerminManager::TVermin>::Add(TArray<IVerminManager::TVermin> const&);
// FUNCTION: SHH 0x10ed6710 ?Add@?$TArray@UTVermin@IVerminManager@@@@QAEHABUTVermin@IVerminManager@@@Z
template int TArray<IVerminManager::TVermin>::Add(IVerminManager::TVermin const&);
// FUNCTION: SHH 0x10ed6980 ?Erase@?$TArray@UTVermin@IVerminManager@@@@QAEXPAUTVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin>::Erase(IVerminManager::TVermin*, IVerminManager::TVermin*);
// FUNCTION: SHH 0x10ed6a80 ?SetAllocLength@?$TArray@UTVermin@IVerminManager@@@@QAEXH@Z
template void TArray<IVerminManager::TVermin>::SetAllocLength(int);
// FUNCTION: SHH 0x10ed6c40 ?Expand@?$TArray@UTVermin@IVerminManager@@@@AAEXH@Z
template void TArray<IVerminManager::TVermin>::Expand(int);
// STUB: SHH 0x10ed74f0 ?Erase@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAEXPAUTVerminTemplate@IVerminSystem@@0@Z
template void TArray<IVerminSystem::TVerminTemplate>::Erase(IVerminSystem::TVerminTemplate*, IVerminSystem::TVerminTemplate*);
// FUNCTION: SHH 0x10ed75f0 ?Expand@?$TArray@UTVerminTemplate@IVerminSystem@@@@AAEXH@Z
template void TArray<IVerminSystem::TVerminTemplate>::Expand(int);
// STUB: SHH 0x10ed7690 ?MoveToNewBuffer@?$TArray@UTVerminTemplate@IVerminSystem@@@@AAEXXZ
template void TArray<IVerminSystem::TVerminTemplate>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed7c20 ??4?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEAAU0@ABU0@@Z
template TArray<IVerminManager::TVermin::TMesh>& TArray<IVerminManager::TVermin::TMesh>::operator=(TArray<IVerminManager::TVermin::TMesh> const&);
// FUNCTION: SHH 0x10ed7d00 ?Add@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXABU1@@Z
template void TArray<IVerminManager::TVermin::TMesh>::Add(TArray<IVerminManager::TVermin::TMesh> const&);
// FUNCTION: SHH 0x10ed7d90 ?Allocate@?$TArray@UTMesh@TVermin@IVerminManager@@@@CAPAUTMesh@TVermin@IVerminManager@@H@Z
template IVerminManager::TVermin::TMesh* TArray<IVerminManager::TVermin::TMesh>::Allocate(int);
// FUNCTION: SHH 0x10ed7de0 ?MoveToNewBuffer@?$TArray@UTMesh@TVermin@IVerminManager@@@@AAEXXZ
template void TArray<IVerminManager::TVermin::TMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed7f20 ??4?$TArray@UTState@TVermin@IVerminManager@@@@QAEAAU0@ABU0@@Z
template TArray<IVerminManager::TVermin::TState>& TArray<IVerminManager::TVermin::TState>::operator=(TArray<IVerminManager::TVermin::TState> const&);
// FUNCTION: SHH 0x10ed8000 ?Add@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXABU1@@Z
template void TArray<IVerminManager::TVermin::TState>::Add(TArray<IVerminManager::TVermin::TState> const&);
// FUNCTION: SHH 0x10ed8090 ?Allocate@?$TArray@UTState@TVermin@IVerminManager@@@@CAPAUTState@TVermin@IVerminManager@@H@Z
template IVerminManager::TVermin::TState* TArray<IVerminManager::TVermin::TState>::Allocate(int);
// FUNCTION: SHH 0x10ed80e0 ?MoveToNewBuffer@?$TArray@UTState@TVermin@IVerminManager@@@@AAEXXZ
template void TArray<IVerminManager::TVermin::TState>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed8220 ?Allocate@?$TArray@UTVermin@IVerminManager@@@@CAPAUTVermin@IVerminManager@@H@Z
template IVerminManager::TVermin* TArray<IVerminManager::TVermin>::Allocate(int);
// FUNCTION: SHH 0x10ed8270 ?MoveToNewBuffer@?$TArray@UTVermin@IVerminManager@@@@AAEXXZ
template void TArray<IVerminManager::TVermin>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed82f0 ??$Add@PBUTVermin@IVerminManager@@@?$TArray@UTVermin@IVerminManager@@@@QAEXPBUTVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin>::Add<IVerminManager::TVermin const*>(IVerminManager::TVermin const*, IVerminManager::TVermin const*);
// STUB: SHH 0x10ed8600 ?SetAllocLength@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAEXH@Z
template void TArray<IVerminSystem::TVerminTemplate>::SetAllocLength(int);
// STUB: SHH 0x10ed87c0 ?Allocate@?$TArray@UTVerminTemplate@IVerminSystem@@@@CAPAUTVerminTemplate@IVerminSystem@@H@Z
template IVerminSystem::TVerminTemplate* TArray<IVerminSystem::TVerminTemplate>::Allocate(int);
// FUNCTION: SHH 0x10ed8c20 ?Reset@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXXZ
template void TArray<IVerminManager::TVermin::TMesh>::Reset();
// FUNCTION: SHH 0x10ed8ce0 ??$Add@PBUTMesh@TVermin@IVerminManager@@@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXPBUTMesh@TVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin::TMesh>::Add<IVerminManager::TVermin::TMesh const*>(IVerminManager::TVermin::TMesh const*, IVerminManager::TVermin::TMesh const*);
// FUNCTION: SHH 0x10ed8de0 ?Reset@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXXZ
template void TArray<IVerminManager::TVermin::TState>::Reset();
// FUNCTION: SHH 0x10ed8ea0 ??$Add@PBUTState@TVermin@IVerminManager@@@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXPBUTState@TVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin::TState>::Add<IVerminManager::TVermin::TState const*>(IVerminManager::TVermin::TState const*, IVerminManager::TVermin::TState const*);
// STUB: SHH 0x10ed9400 ?CreateInstance@?$TScriptDefTemplate@UIVerminManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IVerminManager>::CreateInstance();
// FUNCTION: SHH 0x10ed9580 ?GetTypeInfo@?$TScriptDefTemplate@UIVerminManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IVerminManager>::GetTypeInfo();
// STUB: SHH 0x10ed95b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIVerminManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IVerminManager>::CreateDefaultInstance();
// STUB: SHH 0x10ed97a0 ?CreateInstance@?$TScriptDefTemplate@UIVerminSystem@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IVerminSystem>::CreateInstance();
// FUNCTION: SHH 0x10ed9920 ?GetTypeInfo@?$TScriptDefTemplate@UIVerminSystem@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IVerminSystem>::GetTypeInfo();
// STUB: SHH 0x10ed9950 ?CreateDefaultInstance@?$TScriptDefTemplate@UIVerminSystem@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IVerminSystem>::CreateDefaultInstance();
// FUNCTION: SHH 0x10ecf780 ??_G?$TArray@UTMesh@TVermin@IVerminManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecf7c0 ??_G?$TArray@UTState@TVermin@IVerminManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecf900 ??_G?$TArray@UTVermin@IVerminManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecf9c0 ??_G?$TArray@UTVerminTemplate@IVerminSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecfa00 ??_G?$TArray@UTVermin@IVerminSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ed3b40 ??_E?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UAEPAXI@Z
