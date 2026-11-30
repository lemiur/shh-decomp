#include "IAnimatedMesh.h"
#include "StdDynArray.hpp"
#include "InstanceManager.h"

struct TMesh_HitReaction;
struct TMesh_Sequence;

// FUNCTION: SHH 0x1034e910 ??0?$TArray@UTMesh_Sequence@@@@QAE@XZ
// FUNCTION: SHH 0x1034e990 ??1?$TArray@UTMesh_Sequence@@@@UAE@XZ
// FUNCTION: SHH 0x1034eab0 ?OnHeapSwitch@?$TArray@UTMesh_Sequence@@@@UAEXXZ
// FUNCTION: SHH 0x1034eaf0 ?OnHeapReset@?$TArray@UTMesh_Sequence@@@@UAEXXZ
// FUNCTION: SHH 0x1034ebe0 ??0?$TArray@UTMesh_HitReaction@@@@QAE@XZ
// FUNCTION: SHH 0x1034ec60 ??1?$TArray@UTMesh_HitReaction@@@@UAE@XZ
// FUNCTION: SHH 0x1034ed80 ?OnHeapSwitch@?$TArray@UTMesh_HitReaction@@@@UAEXXZ
// FUNCTION: SHH 0x1034edc0 ?OnHeapReset@?$TArray@UTMesh_HitReaction@@@@UAEXXZ
// FUNCTION: SHH 0x1034eeb0 ?Remove@?$TArray@UTMesh_HitReaction@@@@QAE_NH@Z
// FUNCTION: SHH 0x1034ef90 ??_E?$TArray@UTMesh_Sequence@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034efd0 ??_E?$TArray@UTMesh_HitReaction@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034f010 ?At@?$TArray@UTMesh_Sequence@@@@QAEAAUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x1034f100 ?At@?$TArray@UTMesh_Sequence@@@@QBEABUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x1034f1f0 ?At@?$TArray@UTMesh_HitReaction@@@@QAEAAUTMesh_HitReaction@@H@Z
// FUNCTION: SHH 0x1034f2e0 ?Erase@?$TArray@UTMesh_HitReaction@@@@QAEXPAUTMesh_HitReaction@@0@Z
// FUNCTION: SHH 0x103517e0 ?Remove@?$TArray@UTMesh_Sequence@@@@QAE_NH@Z
// FUNCTION: SHH 0x10351850 ?SetLength@?$TArray@UTMesh_HitReaction@@@@QAEXHABUTMesh_HitReaction@@@Z
// FUNCTION: SHH 0x10351990 ?Add@?$TArray@UTMesh_HitReaction@@@@QAEHABUTMesh_HitReaction@@@Z
// FUNCTION: SHH 0x10351fd0 ?Erase@?$TArray@UTMesh_Sequence@@@@QAEXPAUTMesh_Sequence@@0@Z
// FUNCTION: SHH 0x103520f0 ?Expand@?$TArray@UTMesh_Sequence@@@@AAEXH@Z
// FUNCTION: SHH 0x10352210 ?Expand@?$TArray@UTMesh_HitReaction@@@@AAEXH@Z
// FUNCTION: SHH 0x103522b0 ?MoveToNewBuffer@?$TArray@UTMesh_HitReaction@@@@AAEXXZ
// FUNCTION: SHH 0x10352330 ?SetAllocLength@?$TArray@UTMesh_Sequence@@@@QAEXH@Z
// FUNCTION: SHH 0x10352490 ?Allocate@?$TArray@UTMesh_Sequence@@@@CAPAUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x103525a0 ?SetAllocLength@?$TArray@UTMesh_HitReaction@@@@QAEXH@Z
// FUNCTION: SHH 0x10352700 ?Allocate@?$TArray@UTMesh_HitReaction@@@@CAPAUTMesh_HitReaction@@H@Z
// FUNCTION: SHH 0x103529b0 ?CreateInstance@?$TScriptDefTemplate@UIAnimatedMesh@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10352b30 ?GetTypeInfo@?$TScriptDefTemplate@UIAnimatedMesh@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10352b60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAnimatedMesh@@@@MAEPAUIInstance@@XZ

template TArray<TMesh_Sequence>::TArray();
template TArray<TMesh_Sequence>::~TArray();
template void TArray<TMesh_Sequence>::OnHeapSwitch();
template void TArray<TMesh_Sequence>::OnHeapReset();
template TArray<TMesh_HitReaction>::TArray();
template TArray<TMesh_HitReaction>::~TArray();
template void TArray<TMesh_HitReaction>::OnHeapSwitch();
template void TArray<TMesh_HitReaction>::OnHeapReset();
template bool TArray<TMesh_HitReaction>::Remove(int);
template TMesh_Sequence& TArray<TMesh_Sequence>::At(int);
template TMesh_Sequence const& TArray<TMesh_Sequence>::At(int)const ;
template TMesh_HitReaction& TArray<TMesh_HitReaction>::At(int);
template void TArray<TMesh_HitReaction>::Erase(TMesh_HitReaction*, TMesh_HitReaction*);
template bool TArray<TMesh_Sequence>::Remove(int);
template void TArray<TMesh_HitReaction>::SetLength(int, TMesh_HitReaction const&);
template int TArray<TMesh_HitReaction>::Add(TMesh_HitReaction const&);
template void TArray<TMesh_Sequence>::Erase(TMesh_Sequence*, TMesh_Sequence*);
template void TArray<TMesh_Sequence>::Expand(int);
template void TArray<TMesh_HitReaction>::Expand(int);
template void TArray<TMesh_HitReaction>::MoveToNewBuffer();
template void TArray<TMesh_Sequence>::SetAllocLength(int);
template TMesh_Sequence* TArray<TMesh_Sequence>::Allocate(int);
template void TArray<TMesh_HitReaction>::SetAllocLength(int);
template TMesh_HitReaction* TArray<TMesh_HitReaction>::Allocate(int);
template IInstance* TScriptDefTemplate<IAnimatedMesh>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IAnimatedMesh>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IAnimatedMesh>::CreateDefaultInstance();
