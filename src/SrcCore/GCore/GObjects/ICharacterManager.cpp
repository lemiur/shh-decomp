#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "ICharacter.h"
#include "ITriggerForceTarget.h"
#include "ICharacterManager.h"
#include "IObject.h"
#include "InstanceManager.h"
#include "StdSequenceOptimizers.hpp"
struct IAIHint;
struct ICharacterGoto;
struct IContainmentRegion;
struct ICharacterSpawnLocation;
struct ICharacter;
struct ITriggerForceTarget;

// FUNCTION: SHH 0x1026d530 ?Reset@?$TArray@I@@QAEXXZ
// FUNCTION: SHH 0x1026d5e0 ?Contains@?$TArray@I@@QBE_NABI@Z
// FUNCTION: SHH 0x1026d930 ??0?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAE@XZ
// FUNCTION: SHH 0x1026d9b0 ??1?$TArray@U?$IInstancePtr@UICharacter@@@@@@UAE@XZ
// FUNCTION: SHH 0x1026dae0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UICharacter@@@@@@UAEXXZ
// FUNCTION: SHH 0x1026db20 ?OnHeapReset@?$TArray@U?$IInstancePtr@UICharacter@@@@@@UAEXXZ
// FUNCTION: SHH 0x1026e7d0 ??0?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAE@XZ
// FUNCTION: SHH 0x1026e850 ??1?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@UAE@XZ
// FUNCTION: SHH 0x1026e980 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@UAEXXZ
// FUNCTION: SHH 0x1026e9c0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@UAEXXZ
// FUNCTION: SHH 0x102704c0 ??1?$IInstancePtr@UICharacterManager@@@@QAE@XZ
// FUNCTION: SHH 0x102708d0 ??_E?$TArray@U?$IInstancePtr@UICharacter@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102709d0 ??_G?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102711c0 ?At@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEAAU?$IInstancePtr@UICharacter@@@@H@Z
// FUNCTION: SHH 0x10271a20 ??0?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10271af0 ?At@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEAAU?$IInstancePtr@UITriggerForceTarget@@@@H@Z
// FUNCTION: SHH 0x1027aa10 ??0?$TArray@U?$IInstancePtr@UIObject@@@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1027aae0 ??0?$TArray@H@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1027abb0 ?Reset@?$TArray@H@@QAEXXZ
// FUNCTION: SHH 0x1027b0f0 ??0?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1027b1c0 ?Reset@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXXZ
// FUNCTION: SHH 0x1027b4e0 ?Erase@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXPAU?$IInstancePtr@UICharacter@@@@0@Z
// FUNCTION: SHH 0x1027bf10 ?Reset@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEXXZ
// FUNCTION: SHH 0x1027c1a0 ?Erase@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEXPAU?$IInstancePtr@UITriggerForceTarget@@@@0@Z
// FUNCTION: SHH 0x1027c2c0 ??$Add@PBU?$IInstancePtr@UITriggerForceTarget@@@@@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEXPBU?$IInstancePtr@UITriggerForceTarget@@@@0@Z
// FUNCTION: SHH 0x1027c300 ??1?$IInstancePtr@UITriggerForceTarget@@@@QAE@XZ
// FUNCTION: SHH 0x1027d500 ??$Add@PBH@?$TArray@H@@QAEXPBH0@Z
// FUNCTION: SHH 0x1027d890 ?Expand@?$TArray@U?$IInstancePtr@UICharacter@@@@@@AAEXH@Z
// FUNCTION: SHH 0x1027da10 ??$Add@PBU?$IInstancePtr@UICharacter@@@@@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXPBU?$IInstancePtr@UICharacter@@@@0@Z
// FUNCTION: SHH 0x1027e090 ?Expand@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@AAEXH@Z
// FUNCTION: SHH 0x1027f080 ?Allocate@?$TArray@U?$IInstancePtr@UICharacter@@@@@@CAPAU?$IInstancePtr@UICharacter@@@@H@Z
// FUNCTION: SHH 0x1027f1c0 ?Allocate@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@CAPAU?$IInstancePtr@UITriggerForceTarget@@@@H@Z
// FUNCTION: SHH 0x1027fd70 ?CreateInstance@?$TScriptDefTemplate@UICharacterManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1027fef0 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterManager@@@@UAE?AUTTypeInfoPrim@@XZ

template void TArray<unsigned int>::Reset();
template bool TArray<unsigned int>::Contains(unsigned int const&)const ;
template TArray<IInstancePtr<ICharacter> >::TArray();
template TArray<IInstancePtr<ICharacter> >::~TArray();
template void TArray<IInstancePtr<ICharacter> >::OnHeapSwitch();
template void TArray<IInstancePtr<ICharacter> >::OnHeapReset();
template TArray<IInstancePtr<ITriggerForceTarget> >::TArray();
template TArray<IInstancePtr<ITriggerForceTarget> >::~TArray();
template void TArray<IInstancePtr<ITriggerForceTarget> >::OnHeapSwitch();
template void TArray<IInstancePtr<ITriggerForceTarget> >::OnHeapReset();
template IInstancePtr<ICharacterManager>::~IInstancePtr();
template IInstancePtr<ICharacter>& TArray<IInstancePtr<ICharacter> >::At(int);
template TArray<IInstancePtr<ITriggerForceTarget> >::TArray(TArray<IInstancePtr<ITriggerForceTarget> > const&);
template IInstancePtr<ITriggerForceTarget>& TArray<IInstancePtr<ITriggerForceTarget> >::At(int);
template TArray<IInstancePtr<IObject> >::TArray(TArray<IInstancePtr<IObject> > const&);
template TArray<int>::TArray(TArray<int> const&);
template void TArray<int>::Reset();
template TArray<IInstancePtr<ICharacter> >::TArray(TArray<IInstancePtr<ICharacter> > const&);
template void TArray<IInstancePtr<ICharacter> >::Reset();
template void TArray<IInstancePtr<ICharacter> >::Erase(IInstancePtr<ICharacter>*, IInstancePtr<ICharacter>*);
template void TArray<IInstancePtr<ITriggerForceTarget> >::Reset();
template void TArray<IInstancePtr<ITriggerForceTarget> >::Erase(IInstancePtr<ITriggerForceTarget>*, IInstancePtr<ITriggerForceTarget>*);
template void TArray<IInstancePtr<ITriggerForceTarget> >::Add<IInstancePtr<ITriggerForceTarget> const*>(IInstancePtr<ITriggerForceTarget> const*, IInstancePtr<ITriggerForceTarget> const*);
template IInstancePtr<ITriggerForceTarget>::~IInstancePtr();
template void TArray<int>::Add<int const*>(int const*, int const*);
template void TArray<IInstancePtr<ICharacter> >::Expand(int);
template void TArray<IInstancePtr<ICharacter> >::Add<IInstancePtr<ICharacter> const*>(IInstancePtr<ICharacter> const*, IInstancePtr<ICharacter> const*);
template void TArray<IInstancePtr<ITriggerForceTarget> >::Expand(int);
template IInstancePtr<ICharacter>* TArray<IInstancePtr<ICharacter> >::Allocate(int);
template IInstancePtr<ITriggerForceTarget>* TArray<IInstancePtr<ITriggerForceTarget> >::Allocate(int);
template IInstance* TScriptDefTemplate<ICharacterManager>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<ICharacterManager>::GetTypeInfo();
// FUNCTION: SHH 0x1026d640 ??0?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAE@XZ
template TArray<IInstancePtr<IAIHint> >::TArray();
// FUNCTION: SHH 0x1026d6c0 ??1?$TArray@U?$IInstancePtr@UIAIHint@@@@@@UAE@XZ
template TArray<IInstancePtr<IAIHint> >::~TArray();
// FUNCTION: SHH 0x1026d7f0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAIHint> >::OnHeapSwitch();
// FUNCTION: SHH 0x1026d830 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAIHint> >::OnHeapReset();
// FUNCTION: SHH 0x1026e4c0 ??1?$IInstancePtr@UICharacterGoto@@@@QAE@XZ
template IInstancePtr<ICharacterGoto>::~IInstancePtr();
// FUNCTION: SHH 0x1026e4d0 ??1?$IInstancePtr@UIContainmentRegion@@@@QAE@XZ
template IInstancePtr<IContainmentRegion>::~IInstancePtr();
// FUNCTION: SHH 0x1026e4e0 ??0?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAE@XZ
template TArray<IInstancePtr<IContainmentRegion> >::TArray();
// FUNCTION: SHH 0x1026e560 ??1?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@UAE@XZ
template TArray<IInstancePtr<IContainmentRegion> >::~TArray();
// FUNCTION: SHH 0x1026e690 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@UAEXXZ
template void TArray<IInstancePtr<IContainmentRegion> >::OnHeapSwitch();
// FUNCTION: SHH 0x1026e6d0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@UAEXXZ
template void TArray<IInstancePtr<IContainmentRegion> >::OnHeapReset();
// FUNCTION: SHH 0x1026edb0 ??0?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAE@XZ
template TArray<IInstancePtr<ICharacterSpawnLocation> >::TArray();
// FUNCTION: SHH 0x1026ee30 ??1?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@UAE@XZ
template TArray<IInstancePtr<ICharacterSpawnLocation> >::~TArray();
// FUNCTION: SHH 0x1026ef60 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@UAEXXZ
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::OnHeapSwitch();
// FUNCTION: SHH 0x1026efa0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@UAEXXZ
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::OnHeapReset();
// FUNCTION: SHH 0x10271000 ??0?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IAIHint> >::TArray(TArray<IInstancePtr<IAIHint> > const&);
// FUNCTION: SHH 0x102710d0 ?At@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEAAU?$IInstancePtr@UIAIHint@@@@H@Z
template IInstancePtr<IAIHint>& TArray<IInstancePtr<IAIHint> >::At(int);
// FUNCTION: SHH 0x10271860 ??0?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IContainmentRegion> >::TArray(TArray<IInstancePtr<IContainmentRegion> > const&);
// FUNCTION: SHH 0x10271930 ?At@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEAAU?$IInstancePtr@UIContainmentRegion@@@@H@Z
template IInstancePtr<IContainmentRegion>& TArray<IInstancePtr<IContainmentRegion> >::At(int);
// FUNCTION: SHH 0x10271da0 ?At@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEAAU?$IInstancePtr@UICharacterSpawnLocation@@@@H@Z
template IInstancePtr<ICharacterSpawnLocation>& TArray<IInstancePtr<ICharacterSpawnLocation> >::At(int);
// FUNCTION: SHH 0x1027acf0 ?Reset@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXXZ
template void TArray<IInstancePtr<IAIHint> >::Reset();
// FUNCTION: SHH 0x1027af80 ?Erase@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXPAU?$IInstancePtr@UIAIHint@@@@0@Z
template void TArray<IInstancePtr<IAIHint> >::Erase(IInstancePtr<IAIHint>*, IInstancePtr<IAIHint>*);
// FUNCTION: SHH 0x1027b0a0 ??$Add@PBU?$IInstancePtr@UIAIHint@@@@@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXPBU?$IInstancePtr@UIAIHint@@@@0@Z
template void TArray<IInstancePtr<IAIHint> >::Add<IInstancePtr<IAIHint> const*>(IInstancePtr<IAIHint> const*, IInstancePtr<IAIHint> const*);
// FUNCTION: SHH 0x1027b0e0 ??1?$IInstancePtr@UIAIHint@@@@QAE@XZ
template IInstancePtr<IAIHint>::~IInstancePtr();
// FUNCTION: SHH 0x1027bb20 ?Reset@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEXXZ
template void TArray<IInstancePtr<IContainmentRegion> >::Reset();
// FUNCTION: SHH 0x1027bdb0 ?Erase@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEXPAU?$IInstancePtr@UIContainmentRegion@@@@0@Z
template void TArray<IInstancePtr<IContainmentRegion> >::Erase(IInstancePtr<IContainmentRegion>*, IInstancePtr<IContainmentRegion>*);
// FUNCTION: SHH 0x1027bed0 ??$Add@PBU?$IInstancePtr@UIContainmentRegion@@@@@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEXPBU?$IInstancePtr@UIContainmentRegion@@@@0@Z
template void TArray<IInstancePtr<IContainmentRegion> >::Add<IInstancePtr<IContainmentRegion> const*>(IInstancePtr<IContainmentRegion> const*, IInstancePtr<IContainmentRegion> const*);
// FUNCTION: SHH 0x1027c700 ??0?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<ICharacterSpawnLocation> >::TArray(TArray<IInstancePtr<ICharacterSpawnLocation> > const&);
// FUNCTION: SHH 0x1027c7d0 ?Reset@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEXXZ
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::Reset();
// FUNCTION: SHH 0x1027caf0 ?Erase@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEXPAU?$IInstancePtr@UICharacterSpawnLocation@@@@0@Z
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::Erase(IInstancePtr<ICharacterSpawnLocation>*, IInstancePtr<ICharacterSpawnLocation>*);
// FUNCTION: SHH 0x1027cc10 ??1?$IInstancePtr@UICharacterSpawnLocation@@@@QAE@XZ
template IInstancePtr<ICharacterSpawnLocation>::~IInstancePtr();
// FUNCTION: SHH 0x1027d710 ?Expand@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IAIHint> >::Expand(int);
// FUNCTION: SHH 0x1027dd40 ?Expand@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IContainmentRegion> >::Expand(int);
// FUNCTION: SHH 0x1027e400 ?Expand@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@AAEXH@Z
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::Expand(int);
// FUNCTION: SHH 0x1027e580 ??$Add@PBU?$IInstancePtr@UICharacterSpawnLocation@@@@@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEXPBU?$IInstancePtr@UICharacterSpawnLocation@@@@0@Z
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::Add<IInstancePtr<ICharacterSpawnLocation> const*>(IInstancePtr<ICharacterSpawnLocation> const*, IInstancePtr<ICharacterSpawnLocation> const*);
// FUNCTION: SHH 0x1027edc0 ?Allocate@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@CAPAU?$IInstancePtr@UIAIHint@@@@H@Z
template IInstancePtr<IAIHint>* TArray<IInstancePtr<IAIHint> >::Allocate(int);
// FUNCTION: SHH 0x1027f0d0 ?Allocate@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@CAPAU?$IInstancePtr@UIContainmentRegion@@@@H@Z
template IInstancePtr<IContainmentRegion>* TArray<IInstancePtr<IContainmentRegion> >::Allocate(int);
// FUNCTION: SHH 0x1027f500 ?Allocate@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@CAPAU?$IInstancePtr@UICharacterSpawnLocation@@@@H@Z
template IInstancePtr<ICharacterSpawnLocation>* TArray<IInstancePtr<ICharacterSpawnLocation> >::Allocate(int);
// FUNCTION: SHH 0x10270890 ??_E?$TArray@U?$IInstancePtr@UIAIHint@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270990 ??_E?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270a50 ??_G?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10277c90 ?Add@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IAIHint> >::Add(TArray<IInstancePtr<IAIHint> > const&);
// FUNCTION: SHH 0x10278640 ?Add@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IContainmentRegion> >::Add(TArray<IInstancePtr<IContainmentRegion> > const&);
// FUNCTION: SHH 0x102787b0 ?Add@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<ITriggerForceTarget> >::Add(TArray<IInstancePtr<ITriggerForceTarget> > const&);
// FUNCTION: SHH 0x1027ac60 ?Add@?$TArray@H@@QAEXABU1@@Z
template void TArray<int>::Add(TArray<int> const&);
// FUNCTION: SHH 0x1027b2b0 ?Add@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<ICharacter> >::Add(TArray<IInstancePtr<ICharacter> > const&);
// FUNCTION: SHH 0x1027c8c0 ?Add@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::Add(TArray<IInstancePtr<ICharacterSpawnLocation> > const&);
// FUNCTION: SHH 0x10277ad0 ??4?$TArray@H@@QAEAAU0@ABU0@@Z
template TArray<int>& TArray<int>::operator=(TArray<int> const&);
// FUNCTION: SHH 0x10277bb0 ??4?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IAIHint> >& TArray<IInstancePtr<IAIHint> >::operator=(TArray<IInstancePtr<IAIHint> > const&);
// FUNCTION: SHH 0x10277d20 ??4?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<ICharacter> >& TArray<IInstancePtr<ICharacter> >::operator=(TArray<IInstancePtr<ICharacter> > const&);
// FUNCTION: SHH 0x10278560 ??4?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IContainmentRegion> >& TArray<IInstancePtr<IContainmentRegion> >::operator=(TArray<IInstancePtr<IContainmentRegion> > const&);
// FUNCTION: SHH 0x102786d0 ??4?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<ITriggerForceTarget> >& TArray<IInstancePtr<ITriggerForceTarget> >::operator=(TArray<IInstancePtr<ITriggerForceTarget> > const&);
// FUNCTION: SHH 0x10278db0 ??4?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<ICharacterSpawnLocation> >& TArray<IInstancePtr<ICharacterSpawnLocation> >::operator=(TArray<IInstancePtr<ICharacterSpawnLocation> > const&);

// FUNCTION: SHH 0x1027ade0 ?Add@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEHABU?$IInstancePtr@UIAIHint@@@@@Z
template int TArray<IInstancePtr<IAIHint> >::Add(IInstancePtr<IAIHint> const&);
// FUNCTION: SHH 0x1027b340 ?Add@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEHABU?$IInstancePtr@UICharacter@@@@@Z
template int TArray<IInstancePtr<ICharacter> >::Add(IInstancePtr<ICharacter> const&);
// FUNCTION: SHH 0x1027bc10 ?Add@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEHABU?$IInstancePtr@UIContainmentRegion@@@@@Z
template int TArray<IInstancePtr<IContainmentRegion> >::Add(IInstancePtr<IContainmentRegion> const&);
// FUNCTION: SHH 0x1027c000 ?Add@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEHABU?$IInstancePtr@UITriggerForceTarget@@@@@Z
template int TArray<IInstancePtr<ITriggerForceTarget> >::Add(IInstancePtr<ITriggerForceTarget> const&);
// FUNCTION: SHH 0x1027c950 ?Add@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEHABU?$IInstancePtr@UICharacterSpawnLocation@@@@@Z
template int TArray<IInstancePtr<ICharacterSpawnLocation> >::Add(IInstancePtr<ICharacterSpawnLocation> const&);
// FUNCTION: SHH 0x1027d540 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IAIHint> >::SetAllocLength(int);
// FUNCTION: SHH 0x1027d7b0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@AAEXXZ
template void TArray<IInstancePtr<IAIHint> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1027d930 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UICharacter@@@@@@AAEXXZ
template void TArray<IInstancePtr<ICharacter> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1027db70 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IContainmentRegion> >::SetAllocLength(int);
// FUNCTION: SHH 0x1027dde0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@AAEXXZ
template void TArray<IInstancePtr<IContainmentRegion> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1027dec0 ?SetAllocLength@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEXH@Z
template void TArray<IInstancePtr<ITriggerForceTarget> >::SetAllocLength(int);
// FUNCTION: SHH 0x1027e130 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@AAEXXZ
template void TArray<IInstancePtr<ITriggerForceTarget> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1027e4a0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@AAEXXZ
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1027ee10 ??$Move@PAU?$IInstancePtr@UIAIHint@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIAIHint@@@@00@Z
template void opt::Move<IInstancePtr<IAIHint>*, IInstancePtr<IAIHint>*>(IInstancePtr<IAIHint>*, IInstancePtr<IAIHint>*, IInstancePtr<IAIHint>*);
// FUNCTION: SHH 0x1027eeb0 ?SetAllocLength@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXH@Z
template void TArray<IInstancePtr<ICharacter> >::SetAllocLength(int);
// FUNCTION: SHH 0x1027f120 ??$Move@PAU?$IInstancePtr@UIContainmentRegion@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIContainmentRegion@@@@00@Z
template void opt::Move<IInstancePtr<IContainmentRegion>*, IInstancePtr<IContainmentRegion>*>(IInstancePtr<IContainmentRegion>*, IInstancePtr<IContainmentRegion>*, IInstancePtr<IContainmentRegion>*);
// FUNCTION: SHH 0x1027f210 ??$Move@PAU?$IInstancePtr@UITriggerForceTarget@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UITriggerForceTarget@@@@00@Z
template void opt::Move<IInstancePtr<ITriggerForceTarget>*, IInstancePtr<ITriggerForceTarget>*>(IInstancePtr<ITriggerForceTarget>*, IInstancePtr<ITriggerForceTarget>*, IInstancePtr<ITriggerForceTarget>*);
// FUNCTION: SHH 0x1027f330 ?SetAllocLength@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEXH@Z
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::SetAllocLength(int);
// FUNCTION: SHH 0x1027f5d0 ??$Move@PAU?$IInstancePtr@UICharacter@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UICharacter@@@@00@Z
template void opt::Move<IInstancePtr<ICharacter>*, IInstancePtr<ICharacter>*>(IInstancePtr<ICharacter>*, IInstancePtr<ICharacter>*, IInstancePtr<ICharacter>*);
// FUNCTION: SHH 0x1027f700 ??$Move@PAU?$IInstancePtr@UICharacterSpawnLocation@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UICharacterSpawnLocation@@@@00@Z
template void opt::Move<IInstancePtr<ICharacterSpawnLocation>*, IInstancePtr<ICharacterSpawnLocation>*>(IInstancePtr<ICharacterSpawnLocation>*, IInstancePtr<ICharacterSpawnLocation>*, IInstancePtr<ICharacterSpawnLocation>*);
