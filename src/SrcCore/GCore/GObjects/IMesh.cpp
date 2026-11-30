#include "StdDynArray.hpp"
#include "IMesh.h"
#include "InstanceManager.h"

struct TGMMesh;
namespace mesh { struct TPropertiesBaseContainer; }

// FUNCTION: SHH 0x10422ee0 ?Add@?$TArray@PAUTGMMesh@@@@QAEHABQAUTGMMesh@@@Z
template int TArray<TGMMesh*>::Add(TGMMesh* const&);
// FUNCTION: SHH 0x10424990 ?Expand@?$TArray@PAUTGMMesh@@@@AAEXH@Z
template void TArray<TGMMesh*>::Expand(int);
// FUNCTION: SHH 0x10424a30 ?MoveToNewBuffer@?$TArray@PAUTGMMesh@@@@AAEXXZ
template void TArray<TGMMesh*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10425a30 ?SetAllocLength@?$TArray@PAUTGMMesh@@@@QAEXH@Z
template void TArray<TGMMesh*>::SetAllocLength(int);
// FUNCTION: SHH 0x10425be0 ?Allocate@?$TArray@PAUTGMMesh@@@@CAPAPAUTGMMesh@@H@Z
template TGMMesh** TArray<TGMMesh*>::Allocate(int);
// FUNCTION: SHH 0x10428290 ?Erase@?$TArray@PAUTGMMesh@@@@QAEXPAPAUTGMMesh@@0@Z
template void TArray<TGMMesh*>::Erase(TGMMesh**, TGMMesh**);
// FUNCTION: SHH 0x10429040 ?CreateInstance@?$TScriptDefTemplate@UIMesh@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMesh>::CreateInstance();
// FUNCTION: SHH 0x104291c0 ?GetTypeInfo@?$TScriptDefTemplate@UIMesh@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IMesh>::GetTypeInfo();
// FUNCTION: SHH 0x104291f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMesh@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMesh>::CreateDefaultInstance();
// FUNCTION: SHH 0x104293e0 ??0?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAE@XZ
template TArray<mesh::TPropertiesBaseContainer*>::TArray();
// FUNCTION: SHH 0x10429460 ?OnHeapSwitch@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAEXXZ
template void TArray<mesh::TPropertiesBaseContainer*>::OnHeapSwitch();
// FUNCTION: SHH 0x104294a0 ?OnHeapReset@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAEXXZ
template void TArray<mesh::TPropertiesBaseContainer*>::OnHeapReset();
// FUNCTION: SHH 0x104295a0 ??1?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAE@XZ
template TArray<mesh::TPropertiesBaseContainer*>::~TArray();

#include "IMesh.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
// FUNCTION: SHH 0x10429560 ??_G?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAEPAXI@Z
