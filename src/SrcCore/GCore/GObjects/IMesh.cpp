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

// FUNCTION: SHH 0x10429560 ??_G?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10422a60 ??0?$TArray@UTSubMeshLink@IMesh@@@@QAE@XZ
template TArray<IMesh::TSubMeshLink>::TArray();
// FUNCTION: SHH 0x10422ae0 ??1?$TArray@UTSubMeshLink@IMesh@@@@UAE@XZ
template TArray<IMesh::TSubMeshLink>::~TArray();
// FUNCTION: SHH 0x10422bf0 ?OnHeapSwitch@?$TArray@UTSubMeshLink@IMesh@@@@UAEXXZ
template void TArray<IMesh::TSubMeshLink>::OnHeapSwitch();
// FUNCTION: SHH 0x10422c30 ?OnHeapReset@?$TArray@UTSubMeshLink@IMesh@@@@UAEXXZ
template void TArray<IMesh::TSubMeshLink>::OnHeapReset();
// FUNCTION: SHH 0x10422d10 ?Add@?$TArray@UTSubMeshLink@IMesh@@@@QAEHABUTSubMeshLink@IMesh@@@Z
template int TArray<IMesh::TSubMeshLink>::Add(IMesh::TSubMeshLink const&);
// FUNCTION: SHH 0x10422e70 ?Remove@?$TArray@UTSubMeshLink@IMesh@@@@QAE_NH@Z
template bool TArray<IMesh::TSubMeshLink>::Remove(int);
// FUNCTION: SHH 0x10424620 ?At@?$TArray@UTSubMeshLink@IMesh@@@@QAEAAUTSubMeshLink@IMesh@@H@Z
template IMesh::TSubMeshLink& TArray<IMesh::TSubMeshLink>::At(int);
// FUNCTION: SHH 0x10424710 ?Erase@?$TArray@UTSubMeshLink@IMesh@@@@QAEXPAUTSubMeshLink@IMesh@@0@Z
template void TArray<IMesh::TSubMeshLink>::Erase(IMesh::TSubMeshLink*, IMesh::TSubMeshLink*);
// FUNCTION: SHH 0x10424810 ?Expand@?$TArray@UTSubMeshLink@IMesh@@@@AAEXH@Z
template void TArray<IMesh::TSubMeshLink>::Expand(int);
// FUNCTION: SHH 0x104248b0 ?MoveToNewBuffer@?$TArray@UTSubMeshLink@IMesh@@@@AAEXXZ
template void TArray<IMesh::TSubMeshLink>::MoveToNewBuffer();
// FUNCTION: SHH 0x104257b0 ?SetAllocLength@?$TArray@UTSubMeshLink@IMesh@@@@QAEXH@Z
template void TArray<IMesh::TSubMeshLink>::SetAllocLength(int);
// FUNCTION: SHH 0x104259e0 ?Allocate@?$TArray@UTSubMeshLink@IMesh@@@@CAPAUTSubMeshLink@IMesh@@H@Z
template IMesh::TSubMeshLink* TArray<IMesh::TSubMeshLink>::Allocate(int);

// FUNCTION: SHH 0x104240a0 ??_E?$TArray@UTSubMeshLink@IMesh@@@@UAEPAXI@Z
