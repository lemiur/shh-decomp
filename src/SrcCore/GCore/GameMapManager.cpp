#include "GameMapManager.h"
#include "StdDynArray.hpp"
#include "IObject.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../Slayer/StdGlobal/EGInterface.h"



















































































































































































































































































































































































































































































































































































































































































































































































// TGameMapManager::TGameMapManager
TGameMapManager::TGameMapManager() // FUNCTION: SHH 0x101f0600
	: m_fJustLoadedMap(false)
{
	m_isValid = false;
	m_bReinitializing = false;
	m_pLevelProperties = 0;
	m_queueMapChange = false;
	m_queueMainMenu = false;
	m_debugNextmap = false;
	m_sameMap = false;



}
TGameMapManager::~TGameMapManager() // FUNCTION: SHH 0x101f0700
{
}














































































































































































































































































































































































void TGameMapManager::ManageMap_ResetPersistentObject(IObject* pPersistent) // FUNCTION: SHH 0x101f1c00
{
	if (pPersistent)
	{
		pPersistent->id = -1;
		pPersistent->m_pObjectPrev = 0;
		pPersistent->m_pObjectNext = 0;
		pPersistent->m_lPrioritized_Tick.inList = 0;
	}
	TGO::Object_UpdateManagerFlags(pPersistent, true);
}
































































































































































































































void TGameMapManager::Console_Save() // FUNCTION: SHH 0x101f2700
{
	IStandard->base.pIF->lpConsole->SavePreferences();
	IStandard->base.pIF->lpConsole->SaveVariables();
}
// TGameMapManager::SortTimer
int TGameMapManager::SortTimer(const TGameMapManager::TLoadTimer* p1, const TGameMapManager::TLoadTimer* p2) // FUNCTION: SHH 0x101f2750
{
	if (p1->elapsed > p2->elapsed)
		return -1;
	if (p1->elapsed < p2->elapsed)
		return 1;
	return 0;
}


































// TGameDecalsXMLPreCacher::TSurface::XML_GetInstName
const char* TGameDecalsXMLPreCacher::TSurface::XML_GetInstName() const // FUNCTION: SHH 0x10203990
{
	return XML_GetName();
}




























// TGameDecalsXMLPreCacher::TGenericDecalTemplate::XML_GetInstName
const char* TGameDecalsXMLPreCacher::TGenericDecalTemplate::XML_GetInstName() const // FUNCTION: SHH 0x101f6a70
{
	return XML_GetName();
}




// TGameDecalsXMLPreCacher::TGenericDecalTemplate::~TGenericDecalTemplate
inline TGameDecalsXMLPreCacher::TGenericDecalTemplate::~TGenericDecalTemplate() // STUB: SHH 0x102035d0 // Inlined by ClearAndDelete; the standalone copy needs its retail caller.
{
	ClearAndDelete(tempArray);
}




















// TGameDecalsXMLPreCacher::~TGameDecalsXMLPreCacher
TGameDecalsXMLPreCacher::~TGameDecalsXMLPreCacher() // FUNCTION: SHH 0x101f50c0
{
	ClearAndDelete(tempProjTemplates);
}


















































// TProjectilePreCacher::TWPTemplate::XML_GetInstName
const char* TProjectilePreCacher::TWPTemplate::XML_GetInstName() const // FUNCTION: SHH 0x102016d0
{
	return XML_GetName();
}

























// TProjectilePreCacher::~TProjectilePreCacher
TProjectilePreCacher::~TProjectilePreCacher() // FUNCTION: SHH 0x101f5130
{
	ClearAndDelete(tempProjTemplates);
}




// TSurfacePropsPreCacher::TBasePropertyGroupPreCache::XML_GetInstName
const char* TSurfacePropsPreCacher::TBasePropertyGroupPreCache::XML_GetInstName() const // FUNCTION: SHH 0x101f7360
{
	return XML_GetName();
}
const char* TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache::XML_GetInstName() const // FUNCTION: SHH 0x10200240
{
	return XML_GetName();
}




























































// TSurfacePropsPreCacher::~TSurfacePropsPreCacher
inline TSurfacePropsPreCacher::TBasePropertyGroupPreCache::~TBasePropertyGroupPreCache()
{
	ClearAndDelete(tempArray);
}

TSurfacePropsPreCacher::~TSurfacePropsPreCacher() // FUNCTION: SHH 0x101f51a0
{
	ClearAndDelete(tempArray);
}

#include "ISectorInfo.h"
#include "StdRTTI.h"
#include "IStreamGroup.h"
#include "IStreamBucket.h"

struct ISectorInfo;
struct IInstance;
struct IStreamGroup;
struct TRTTI;
struct IInteractiveMeshTrigger;

// FUNCTION: SHH 0x101f5620 ??0?$TArray@PAUISectorInfo@@@@QAE@XZ
// FUNCTION: SHH 0x101f56a0 ??1?$TArray@PAUISectorInfo@@@@UAE@XZ
// FUNCTION: SHH 0x101f5790 ?Clear@?$TArray@PAUISectorInfo@@@@QAEXXZ
// FUNCTION: SHH 0x101f5810 ?OnHeapSwitch@?$TArray@PAUISectorInfo@@@@UAEXXZ
// FUNCTION: SHH 0x101f5850 ?OnHeapReset@?$TArray@PAUISectorInfo@@@@UAEXXZ
// FUNCTION: SHH 0x101f5910 ?SetLength@?$TArray@PAUISectorInfo@@@@QAEXHABQAUISectorInfo@@@Z
// FUNCTION: SHH 0x101f5e50 ?Clear@?$TArray@PAUIInstance@@@@QAEXXZ
// FUNCTION: SHH 0x101f5ed0 ?Remove@?$TArray@PAUIInstance@@@@QAE_NH@Z
// FUNCTION: SHH 0x101f5f40 ??0?$TArray@PAUIStreamGroup@@@@QAE@XZ
// FUNCTION: SHH 0x101f5fc0 ??1?$TArray@PAUIStreamGroup@@@@UAE@XZ
// FUNCTION: SHH 0x101f60b0 ?OnHeapSwitch@?$TArray@PAUIStreamGroup@@@@UAEXXZ
// FUNCTION: SHH 0x101f60f0 ?OnHeapReset@?$TArray@PAUIStreamGroup@@@@UAEXXZ
// FUNCTION: SHH 0x101f6220 ??$rtti_cast@UISectorInfo@@@@YAPAUISectorInfo@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101f6290 ??$rtti_cast@UIStreamGroup@@@@YAPAUIStreamGroup@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101f6300 ??$rtti_cast@UIStreamBucket@@@@YAPAUIStreamBucket@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101f6370 ??0?$TArray@PAUIInteractiveMeshTrigger@@@@QAE@XZ
// FUNCTION: SHH 0x101f63f0 ??1?$TArray@PAUIInteractiveMeshTrigger@@@@UAE@XZ
// FUNCTION: SHH 0x101f64e0 ?OnHeapSwitch@?$TArray@PAUIInteractiveMeshTrigger@@@@UAEXXZ
// FUNCTION: SHH 0x101f6520 ?OnHeapReset@?$TArray@PAUIInteractiveMeshTrigger@@@@UAEXXZ
// FUNCTION: SHH 0x101f9f90 ??_G?$TArray@PAUISectorInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa010 ??_E?$TArray@PAUIStreamGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa050 ??_E?$TArray@PAUIInteractiveMeshTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa440 ?At@?$TArray@PAUISectorInfo@@@@QAEAAPAUISectorInfo@@H@Z
// FUNCTION: SHH 0x101fa530 ?Erase@?$TArray@PAUISectorInfo@@@@QAEXPAPAUISectorInfo@@0@Z
// FUNCTION: SHH 0x101fa610 ?Expand@?$TArray@PAUISectorInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x101faa30 ?At@?$TArray@PAUIInstance@@@@QAEAAPAUIInstance@@H@Z
// FUNCTION: SHH 0x101fab20 ?At@?$TArray@PAUIInteractiveMeshTrigger@@@@QAEAAPAUIInteractiveMeshTrigger@@H@Z
// FUNCTION: SHH 0x101fcfd0 ?SetAllocLength@?$TArray@PAUISectorInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x101fee30 ?Allocate@?$TArray@PAUISectorInfo@@@@CAPAPAUISectorInfo@@H@Z

template TArray<ISectorInfo*>::TArray();
template TArray<ISectorInfo*>::~TArray();
template void TArray<ISectorInfo*>::Clear();
template void TArray<ISectorInfo*>::OnHeapSwitch();
template void TArray<ISectorInfo*>::OnHeapReset();
template void TArray<ISectorInfo*>::SetLength(int, ISectorInfo* const&);
template void TArray<IInstance*>::Clear();
template bool TArray<IInstance*>::Remove(int);
template TArray<IStreamGroup*>::TArray();
template TArray<IStreamGroup*>::~TArray();
template void TArray<IStreamGroup*>::OnHeapSwitch();
template void TArray<IStreamGroup*>::OnHeapReset();
template ISectorInfo* rtti_cast<ISectorInfo>(TRTTI*);
template IStreamGroup* rtti_cast<IStreamGroup>(TRTTI*);
template IStreamBucket* rtti_cast<IStreamBucket>(TRTTI*);
template TArray<IInteractiveMeshTrigger*>::TArray();
template TArray<IInteractiveMeshTrigger*>::~TArray();
template void TArray<IInteractiveMeshTrigger*>::OnHeapSwitch();
template void TArray<IInteractiveMeshTrigger*>::OnHeapReset();
template ISectorInfo*& TArray<ISectorInfo*>::At(int);
template void TArray<ISectorInfo*>::Erase(ISectorInfo**, ISectorInfo**);
template void TArray<ISectorInfo*>::Expand(int);
template IInstance*& TArray<IInstance*>::At(int);
template IInteractiveMeshTrigger*& TArray<IInteractiveMeshTrigger*>::At(int);
template void TArray<ISectorInfo*>::SetAllocLength(int);
template ISectorInfo** TArray<ISectorInfo*>::Allocate(int);



// FUNCTION: SHH 0x101f5210 ??0?$TArray@UTNode@TPerformanceTracker@@@@QAE@XZ
template TArray<TPerformanceTracker::TNode>::TArray();
// FUNCTION: SHH 0x101f5290 ??1?$TArray@UTNode@TPerformanceTracker@@@@UAE@XZ
template TArray<TPerformanceTracker::TNode>::~TArray();
// FUNCTION: SHH 0x101f53a0 ?OnHeapSwitch@?$TArray@UTNode@TPerformanceTracker@@@@UAEXXZ
template void TArray<TPerformanceTracker::TNode>::OnHeapSwitch();
// FUNCTION: SHH 0x101f53e0 ?OnHeapReset@?$TArray@UTNode@TPerformanceTracker@@@@UAEXXZ
template void TArray<TPerformanceTracker::TNode>::OnHeapReset();
// FUNCTION: SHH 0x101f54c0 ?Add@?$TArray@UTNode@TPerformanceTracker@@@@QAEHABUTNode@TPerformanceTracker@@@Z
template int TArray<TPerformanceTracker::TNode>::Add(TPerformanceTracker::TNode const&);
// FUNCTION: SHH 0x101f5a10 ??0?$TArray@UTLoadTimer@TGameMapManager@@@@QAE@XZ
template TArray<TGameMapManager::TLoadTimer>::TArray();
// FUNCTION: SHH 0x101f5a90 ??1?$TArray@UTLoadTimer@TGameMapManager@@@@UAE@XZ
template TArray<TGameMapManager::TLoadTimer>::~TArray();
// FUNCTION: SHH 0x101f5ba0 ?OnHeapSwitch@?$TArray@UTLoadTimer@TGameMapManager@@@@UAEXXZ
template void TArray<TGameMapManager::TLoadTimer>::OnHeapSwitch();
// FUNCTION: SHH 0x101f5be0 ?OnHeapReset@?$TArray@UTLoadTimer@TGameMapManager@@@@UAEXXZ
template void TArray<TGameMapManager::TLoadTimer>::OnHeapReset();
// FUNCTION: SHH 0x101f5cc0 ?Add@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEHABUTLoadTimer@TGameMapManager@@@Z
template int TArray<TGameMapManager::TLoadTimer>::Add(TGameMapManager::TLoadTimer const&);
// FUNCTION: SHH 0x101f5e20 ?Sort@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEXP6AHPBUTLoadTimer@TGameMapManager@@0@Z@Z
template void TArray<TGameMapManager::TLoadTimer>::Sort(int (__cdecl*)(TGameMapManager::TLoadTimer const*, TGameMapManager::TLoadTimer const*));
// FUNCTION: SHH 0x101f9f50 ??_E?$TArray@UTNode@TPerformanceTracker@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101f9fd0 ??_G?$TArray@UTLoadTimer@TGameMapManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa1d0 ?At@?$TArray@UTNode@TPerformanceTracker@@@@QAEAAUTNode@TPerformanceTracker@@H@Z
template TPerformanceTracker::TNode& TArray<TPerformanceTracker::TNode>::At(int);
// FUNCTION: SHH 0x101fa2c0 ?Expand@?$TArray@UTNode@TPerformanceTracker@@@@AAEXH@Z
template void TArray<TPerformanceTracker::TNode>::Expand(int);
// FUNCTION: SHH 0x101fa360 ?MoveToNewBuffer@?$TArray@UTNode@TPerformanceTracker@@@@AAEXXZ
template void TArray<TPerformanceTracker::TNode>::MoveToNewBuffer();
// STUB: SHH 0x101fa6b0 ?At@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEAAUTLoadTimer@TGameMapManager@@H@Z // VC8 rejects the protected return type in an explicit instantiation. The retail LogLoad caller remains open.
// FUNCTION: SHH 0x101fa7a0 ?Sort@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEXHHP6AHPBUTLoadTimer@TGameMapManager@@0@Z@Z
template void TArray<TGameMapManager::TLoadTimer>::Sort(int, int, int (__cdecl*)(TGameMapManager::TLoadTimer const*, TGameMapManager::TLoadTimer const*));
// FUNCTION: SHH 0x101fa8b0 ?Expand@?$TArray@UTLoadTimer@TGameMapManager@@@@AAEXH@Z
template void TArray<TGameMapManager::TLoadTimer>::Expand(int);
// FUNCTION: SHH 0x101fa950 ?MoveToNewBuffer@?$TArray@UTLoadTimer@TGameMapManager@@@@AAEXXZ
template void TArray<TGameMapManager::TLoadTimer>::MoveToNewBuffer();
// FUNCTION: SHH 0x101fcd50 ?SetAllocLength@?$TArray@UTNode@TPerformanceTracker@@@@QAEXH@Z
template void TArray<TPerformanceTracker::TNode>::SetAllocLength(int);
// FUNCTION: SHH 0x101fcf80 ?Allocate@?$TArray@UTNode@TPerformanceTracker@@@@CAPAUTNode@TPerformanceTracker@@H@Z
template TPerformanceTracker::TNode* TArray<TPerformanceTracker::TNode>::Allocate(int);
// FUNCTION: SHH 0x101fd180 ?SetAllocLength@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEXH@Z
template void TArray<TGameMapManager::TLoadTimer>::SetAllocLength(int);
// FUNCTION: SHH 0x101fd3b0 ?Allocate@?$TArray@UTLoadTimer@TGameMapManager@@@@CAPAUTLoadTimer@TGameMapManager@@H@Z
// FUNCTION: SHH 0x101fed20 ?Erase@?$TArray@UTNode@TPerformanceTracker@@@@QAEXPAUTNode@TPerformanceTracker@@0@Z
template void TArray<TPerformanceTracker::TNode>::Erase(TPerformanceTracker::TNode*, TPerformanceTracker::TNode*);
// FUNCTION: SHH 0x101fee80 ?Erase@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEXPAUTLoadTimer@TGameMapManager@@0@Z
template void TArray<TGameMapManager::TLoadTimer>::Erase(TGameMapManager::TLoadTimer*, TGameMapManager::TLoadTimer*);

// FUNCTION: SHH 0x101f66c0 ??0?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAE@XZ
template TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::TArray();
// FUNCTION: SHH 0x101f6740 ??1?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@UAE@XZ
template TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::~TArray();
// FUNCTION: SHH 0x101f6830 ?OnHeapSwitch@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@UAEXXZ
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::OnHeapSwitch();
// FUNCTION: SHH 0x101f6870 ?OnHeapReset@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@UAEXXZ
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::OnHeapReset();
// FUNCTION: SHH 0x101f6930 ??$ClearAndDelete@U?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@@@YAXAAU?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@@Z
template void ClearAndDelete<TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*> >(TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>&);
// FUNCTION: SHH 0x101f6a90 ??1?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@UAE@XZ
template TArray<TGameDecalsXMLPreCacher::TSurface*>::~TArray();
// FUNCTION: SHH 0x101f6b80 ?OnHeapSwitch@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@UAEXXZ
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::OnHeapSwitch();
// FUNCTION: SHH 0x101f6bc0 ?OnHeapReset@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@UAEXXZ
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::OnHeapReset();
// FUNCTION: SHH 0x101f6c80 ??$ClearAndDelete@U?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@@@YAXAAU?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@@Z
template void ClearAndDelete<TArray<TGameDecalsXMLPreCacher::TSurface*> >(TArray<TGameDecalsXMLPreCacher::TSurface*>&);
// FUNCTION: SHH 0x101f6d20 ??1?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@UAE@XZ
template TArray<TProjectilePreCacher::TWPTemplate*>::~TArray();
// FUNCTION: SHH 0x101f6e10 ?OnHeapSwitch@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@UAEXXZ
template void TArray<TProjectilePreCacher::TWPTemplate*>::OnHeapSwitch();
// FUNCTION: SHH 0x101f6e50 ?OnHeapReset@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@UAEXXZ
template void TArray<TProjectilePreCacher::TWPTemplate*>::OnHeapReset();
// FUNCTION: SHH 0x101f6f10 ??$ClearAndDelete@U?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@@@YAXAAU?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@@Z
template void ClearAndDelete<TArray<TProjectilePreCacher::TWPTemplate*> >(TArray<TProjectilePreCacher::TWPTemplate*>&);
// FUNCTION: SHH 0x101f6fb0 ??0?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAE@XZ
template TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::TArray();
// FUNCTION: SHH 0x101f7030 ??1?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAE@XZ
template TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::~TArray();
// FUNCTION: SHH 0x101f7120 ?OnHeapSwitch@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEXXZ
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::OnHeapSwitch();
// FUNCTION: SHH 0x101f7160 ?OnHeapReset@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEXXZ
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::OnHeapReset();
// FUNCTION: SHH 0x101f7220 ??$ClearAndDelete@U?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@@@YAXAAU?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@@Z
template void ClearAndDelete<TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*> >(TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>&);
// FUNCTION: SHH 0x101f7380 ??1?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAE@XZ
template TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::~TArray();
// FUNCTION: SHH 0x101f7470 ?OnHeapSwitch@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEXXZ
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::OnHeapSwitch();
// FUNCTION: SHH 0x101f74b0 ?OnHeapReset@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEXXZ
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::OnHeapReset();
// FUNCTION: SHH 0x101f7570 ??$ClearAndDelete@U?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@@@YAXAAU?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@@Z
template void ClearAndDelete<TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*> >(TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>&);
// FUNCTION: SHH 0x101fa090 ??_G?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa0d0 ??_E?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa110 ??_E?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa150 ??_E?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa190 ??_G?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fac10 ?Clear@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAEXXZ
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::Clear();
// FUNCTION: SHH 0x101fac90 ?Clear@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXXZ
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Clear();
// FUNCTION: SHH 0x101fad10 ?Clear@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXXZ
template void TArray<TProjectilePreCacher::TWPTemplate*>::Clear();
// FUNCTION: SHH 0x101fad90 ?Clear@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXXZ
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::Clear();
// FUNCTION: SHH 0x101fae10 ?Clear@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXXZ
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Clear();
// FUNCTION: SHH 0x101fd400 ?At@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAEAAPAUTSurface@TGameDecalsXMLPreCacher@@H@Z
template TGameDecalsXMLPreCacher::TSurface*& TArray<TGameDecalsXMLPreCacher::TSurface*>::At(int);
// FUNCTION: SHH 0x101fd4f0 ??4?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEAAU0@ABU0@@Z
template TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>& TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::operator=(TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*> const&);
// FUNCTION: SHH 0x101fd5d0 ?At@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEAAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@H@Z
template TGameDecalsXMLPreCacher::TGenericDecalTemplate*& TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::At(int);
// FUNCTION: SHH 0x101fd6c0 ?Add@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEHABQAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@Z
template int TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Add(TGameDecalsXMLPreCacher::TGenericDecalTemplate* const&);
// FUNCTION: SHH 0x101fd820 ??4?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEAAU0@ABU0@@Z
template TArray<TProjectilePreCacher::TWPTemplate*>& TArray<TProjectilePreCacher::TWPTemplate*>::operator=(TArray<TProjectilePreCacher::TWPTemplate*> const&);
// FUNCTION: SHH 0x101fd900 ?At@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEAAPAUTWPTemplate@TProjectilePreCacher@@H@Z
template TProjectilePreCacher::TWPTemplate*& TArray<TProjectilePreCacher::TWPTemplate*>::At(int);
// FUNCTION: SHH 0x101fd9f0 ?Add@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEHABQAUTWPTemplate@TProjectilePreCacher@@@Z
template int TArray<TProjectilePreCacher::TWPTemplate*>::Add(TProjectilePreCacher::TWPTemplate* const&);
// FUNCTION: SHH 0x101fdb50 ?At@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEAAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@H@Z
template TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*& TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::At(int);
// FUNCTION: SHH 0x101fdc40 ??4?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEAAU0@ABU0@@Z
template TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>& TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::operator=(TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*> const&);
// FUNCTION: SHH 0x101fdd20 ?At@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEAAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@H@Z
template TSurfacePropsPreCacher::TBasePropertyGroupPreCache*& TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::At(int);
// FUNCTION: SHH 0x101fde10 ?Add@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEHABQAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@Z
template int TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Add(TSurfacePropsPreCacher::TBasePropertyGroupPreCache* const&);
// FUNCTION: SHH 0x101fef80 ?Reset@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXXZ
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Reset();
// FUNCTION: SHH 0x101ff030 ?Add@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXABU1@@Z
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Add(TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*> const&);
// FUNCTION: SHH 0x101ff0c0 ?Erase@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@0@Z
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Erase(TGameDecalsXMLPreCacher::TGenericDecalTemplate**, TGameDecalsXMLPreCacher::TGenericDecalTemplate**);
// FUNCTION: SHH 0x101ff1a0 ?Expand@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@AAEXH@Z
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Expand(int);
// FUNCTION: SHH 0x101ff240 ?MoveToNewBuffer@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@AAEXXZ
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101ff2f0 ?Reset@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXXZ
template void TArray<TProjectilePreCacher::TWPTemplate*>::Reset();
// FUNCTION: SHH 0x101ff3a0 ?Add@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXABU1@@Z
template void TArray<TProjectilePreCacher::TWPTemplate*>::Add(TArray<TProjectilePreCacher::TWPTemplate*> const&);
// FUNCTION: SHH 0x101ff430 ?Erase@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXPAPAUTWPTemplate@TProjectilePreCacher@@0@Z
template void TArray<TProjectilePreCacher::TWPTemplate*>::Erase(TProjectilePreCacher::TWPTemplate**, TProjectilePreCacher::TWPTemplate**);
// FUNCTION: SHH 0x101ff510 ?Expand@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@AAEXH@Z
template void TArray<TProjectilePreCacher::TWPTemplate*>::Expand(int);
// FUNCTION: SHH 0x101ff5b0 ?MoveToNewBuffer@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@AAEXXZ
template void TArray<TProjectilePreCacher::TWPTemplate*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101ff660 ?Reset@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXXZ
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Reset();
// FUNCTION: SHH 0x101ff710 ?Add@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXABU1@@Z
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Add(TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*> const&);
// FUNCTION: SHH 0x101ff7a0 ?Erase@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@0@Z
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Erase(TSurfacePropsPreCacher::TBasePropertyGroupPreCache**, TSurfacePropsPreCacher::TBasePropertyGroupPreCache**);
// FUNCTION: SHH 0x101ff880 ?Expand@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@AAEXH@Z
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Expand(int);
// FUNCTION: SHH 0x101ff920 ?MoveToNewBuffer@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@AAEXXZ
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101ffec0 ??0?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAE@XZ
template TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::TArray();
// FUNCTION: SHH 0x10200f10 ?Add@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEHABQAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@Z
template int TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::Add(TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache* const&);
// FUNCTION: SHH 0x10201070 ?Expand@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@AAEXH@Z
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::Expand(int);
// FUNCTION: SHH 0x10201110 ?MoveToNewBuffer@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@AAEXXZ
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10203650 ??0?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAE@XZ
template TArray<TGameDecalsXMLPreCacher::TSurface*>::TArray();
// FUNCTION: SHH 0x10204570 ?Add@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAEHABQAUTSurface@TGameDecalsXMLPreCacher@@@Z
template int TArray<TGameDecalsXMLPreCacher::TSurface*>::Add(TGameDecalsXMLPreCacher::TSurface* const&);
// FUNCTION: SHH 0x102046d0 ?Expand@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@AAEXH@Z
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::Expand(int);
// FUNCTION: SHH 0x10204770 ?MoveToNewBuffer@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@AAEXXZ
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10204910 ?SetAllocLength@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAEXH@Z
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::SetAllocLength(int);
// FUNCTION: SHH 0x10204ac0 ?Allocate@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@CAPAPAUTSurface@TGameDecalsXMLPreCacher@@H@Z
template TGameDecalsXMLPreCacher::TSurface** TArray<TGameDecalsXMLPreCacher::TSurface*>::Allocate(int);
// FUNCTION: SHH 0x10204b10 ?SetAllocLength@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXH@Z
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::SetAllocLength(int);
// FUNCTION: SHH 0x10204cc0 ?Allocate@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@CAPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@H@Z
template TGameDecalsXMLPreCacher::TGenericDecalTemplate** TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Allocate(int);
// FUNCTION: SHH 0x10204d10 ??$Add@PBQAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXPBQAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@0@Z
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Add<TGameDecalsXMLPreCacher::TGenericDecalTemplate* const*>(TGameDecalsXMLPreCacher::TGenericDecalTemplate* const*, TGameDecalsXMLPreCacher::TGenericDecalTemplate* const*);
// FUNCTION: SHH 0x10204d50 ?SetAllocLength@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXH@Z
template void TArray<TProjectilePreCacher::TWPTemplate*>::SetAllocLength(int);
// FUNCTION: SHH 0x10204f00 ?Allocate@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@CAPAPAUTWPTemplate@TProjectilePreCacher@@H@Z
template TProjectilePreCacher::TWPTemplate** TArray<TProjectilePreCacher::TWPTemplate*>::Allocate(int);
// FUNCTION: SHH 0x10204f50 ??$Add@PBQAUTWPTemplate@TProjectilePreCacher@@@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXPBQAUTWPTemplate@TProjectilePreCacher@@0@Z
template void TArray<TProjectilePreCacher::TWPTemplate*>::Add<TProjectilePreCacher::TWPTemplate* const*>(TProjectilePreCacher::TWPTemplate* const*, TProjectilePreCacher::TWPTemplate* const*);
// FUNCTION: SHH 0x10204f90 ?SetAllocLength@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXH@Z
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::SetAllocLength(int);
// FUNCTION: SHH 0x10205140 ?Allocate@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@CAPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@H@Z
template TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache** TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::Allocate(int);
// FUNCTION: SHH 0x10205190 ?SetAllocLength@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXH@Z
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::SetAllocLength(int);
// FUNCTION: SHH 0x10205340 ?Allocate@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@CAPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@H@Z
template TSurfacePropsPreCacher::TBasePropertyGroupPreCache** TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Allocate(int);
// FUNCTION: SHH 0x10205390 ??$Add@PBQAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXPBQAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@0@Z
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Add<TSurfacePropsPreCacher::TBasePropertyGroupPreCache* const*>(TSurfacePropsPreCacher::TBasePropertyGroupPreCache* const*, TSurfacePropsPreCacher::TBasePropertyGroupPreCache* const*);
// FUNCTION: SHH 0x10205e20 ?Erase@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAEXPAPAUTSurface@TGameDecalsXMLPreCacher@@0@Z
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::Erase(TGameDecalsXMLPreCacher::TSurface**, TGameDecalsXMLPreCacher::TSurface**);
// FUNCTION: SHH 0x10205f00 ?Erase@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@0@Z
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::Erase(TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache**, TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache**);
