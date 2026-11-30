#include "IMesh.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "IMaterialBlendControl.h"
#include "StdSequenceOptimizers.hpp"
#include "InstanceManager.h"

struct TRndRenderable;
struct TMaterialBlendMesh;

// FUNCTION: SHH 0x102acca0 ??1?$IInstancePtr@UIMesh@@@@QAE@XZ
// FUNCTION: SHH 0x102accb0 ??0?$TArray@PAUTRndRenderable@@@@QAE@XZ
// FUNCTION: SHH 0x102acd30 ??1?$TArray@PAUTRndRenderable@@@@UAE@XZ
// FUNCTION: SHH 0x102ace20 ?Clear@?$TArray@PAUTRndRenderable@@@@QAEXXZ
// FUNCTION: SHH 0x102acea0 ?OnHeapSwitch@?$TArray@PAUTRndRenderable@@@@UAEXXZ
// FUNCTION: SHH 0x102acee0 ?OnHeapReset@?$TArray@PAUTRndRenderable@@@@UAEXXZ
// FUNCTION: SHH 0x102acfa0 ?SetLength@?$TArray@PAUTRndRenderable@@@@QAEXHABQAUTRndRenderable@@@Z
// FUNCTION: SHH 0x102ad0a0 ??0?$TArray@UTMaterialBlendMesh@@@@QAE@XZ
// FUNCTION: SHH 0x102ad120 ??1?$TArray@UTMaterialBlendMesh@@@@UAE@XZ
// FUNCTION: SHH 0x102ad220 ?OnHeapSwitch@?$TArray@UTMaterialBlendMesh@@@@UAEXXZ
// FUNCTION: SHH 0x102ad260 ?OnHeapReset@?$TArray@UTMaterialBlendMesh@@@@UAEXXZ
// FUNCTION: SHH 0x102ad330 ??_E?$TArray@PAUTRndRenderable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102ad370 ??_G?$TArray@UTMaterialBlendMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102ad3b0 ?At@?$TArray@PAUTRndRenderable@@@@QAEAAPAUTRndRenderable@@H@Z
// FUNCTION: SHH 0x102ad4a0 ?Erase@?$TArray@PAUTRndRenderable@@@@QAEXPAPAUTRndRenderable@@0@Z
// FUNCTION: SHH 0x102ad580 ?Expand@?$TArray@PAUTRndRenderable@@@@AAEXH@Z
// FUNCTION: SHH 0x102ad620 ?At@?$TArray@UTMaterialBlendMesh@@@@QAEAAUTMaterialBlendMesh@@H@Z
// FUNCTION: SHH 0x102ad720 ??$Destroy@PAUTMaterialBlendMesh@@@opt@@YAXPAUTMaterialBlendMesh@@0@Z
// FUNCTION: SHH 0x102ae970 ?SetAllocLength@?$TArray@PAUTRndRenderable@@@@QAEXH@Z
// FUNCTION: SHH 0x102aeee0 ?Remove@?$TArray@UTMaterialBlendMesh@@@@QAE_NH@Z
// FUNCTION: SHH 0x102af180 ??0?$TArray@PAUTRndRenderable@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x102af250 ?Reset@?$TArray@PAUTRndRenderable@@@@QAEXXZ
// FUNCTION: SHH 0x102af390 ?Add@?$TArray@PAUTRndRenderable@@@@QAEHABQAUTRndRenderable@@@Z
// FUNCTION: SHH 0x102af4f0 ?Allocate@?$TArray@PAUTRndRenderable@@@@CAPAPAUTRndRenderable@@H@Z
// FUNCTION: SHH 0x102af540 ?Erase@?$TArray@UTMaterialBlendMesh@@@@QAEXPAUTMaterialBlendMesh@@0@Z
// FUNCTION: SHH 0x102af640 ?Expand@?$TArray@UTMaterialBlendMesh@@@@AAEXH@Z
// FUNCTION: SHH 0x102af760 ?MoveToNewBuffer@?$TArray@PAUTRndRenderable@@@@AAEXXZ
// FUNCTION: SHH 0x102af810 ??$Add@PBQAUTRndRenderable@@@?$TArray@PAUTRndRenderable@@@@QAEXPBQAUTRndRenderable@@0@Z
// FUNCTION: SHH 0x102af850 ?SetAllocLength@?$TArray@UTMaterialBlendMesh@@@@QAEXH@Z
// FUNCTION: SHH 0x102afa10 ?Allocate@?$TArray@UTMaterialBlendMesh@@@@CAPAUTMaterialBlendMesh@@H@Z
// FUNCTION: SHH 0x102afc00 ?CreateInstance@?$TScriptDefTemplate@UIMaterialBlendControl@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x102afd80 ?GetTypeInfo@?$TScriptDefTemplate@UIMaterialBlendControl@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102afdb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMaterialBlendControl@@@@MAEPAUIInstance@@XZ

template IInstancePtr<IMesh>::~IInstancePtr();
template TArray<TRndRenderable*>::TArray();
template TArray<TRndRenderable*>::~TArray();
template void TArray<TRndRenderable*>::Clear();
template void TArray<TRndRenderable*>::OnHeapSwitch();
template void TArray<TRndRenderable*>::OnHeapReset();
template void TArray<TRndRenderable*>::SetLength(int, TRndRenderable* const&);
template TArray<TMaterialBlendMesh>::TArray();
template TArray<TMaterialBlendMesh>::~TArray();
template void TArray<TMaterialBlendMesh>::OnHeapSwitch();
template void TArray<TMaterialBlendMesh>::OnHeapReset();
template TRndRenderable*& TArray<TRndRenderable*>::At(int);
template void TArray<TRndRenderable*>::Erase(TRndRenderable**, TRndRenderable**);
template void TArray<TRndRenderable*>::Expand(int);
template TMaterialBlendMesh& TArray<TMaterialBlendMesh>::At(int);
template void opt::Destroy<TMaterialBlendMesh*>(TMaterialBlendMesh*, TMaterialBlendMesh*);
template void TArray<TRndRenderable*>::SetAllocLength(int);
template bool TArray<TMaterialBlendMesh>::Remove(int);
template TArray<TRndRenderable*>::TArray(TArray<TRndRenderable*> const&);
template void TArray<TRndRenderable*>::Reset();
template int TArray<TRndRenderable*>::Add(TRndRenderable* const&);
template TRndRenderable** TArray<TRndRenderable*>::Allocate(int);
template void TArray<TMaterialBlendMesh>::Erase(TMaterialBlendMesh*, TMaterialBlendMesh*);
template void TArray<TMaterialBlendMesh>::Expand(int);
template void TArray<TRndRenderable*>::MoveToNewBuffer();
template void TArray<TRndRenderable*>::Add<TRndRenderable* const*>(TRndRenderable* const*, TRndRenderable* const*);
template void TArray<TMaterialBlendMesh>::SetAllocLength(int);
template TMaterialBlendMesh* TArray<TMaterialBlendMesh>::Allocate(int);
template IInstance* TScriptDefTemplate<IMaterialBlendControl>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IMaterialBlendControl>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IMaterialBlendControl>::CreateDefaultInstance();
// FUNCTION: SHH 0x102af300 ?Add@?$TArray@PAUTRndRenderable@@@@QAEXABU1@@Z
template void TArray<TRndRenderable*>::Add(TArray<TRndRenderable*> const&);
// FUNCTION: SHH 0x102ae890 ??4?$TArray@PAUTRndRenderable@@@@QAEAAU0@ABU0@@Z
template TArray<TRndRenderable*>& TArray<TRndRenderable*>::operator=(TArray<TRndRenderable*> const&);
