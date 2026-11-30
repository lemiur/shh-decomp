#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "ICharacter.h"
#include "ITriggerForceTarget.h"
#include "ICharacterManager.h"
#include "IObject.h"
#include "InstanceManager.h"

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
