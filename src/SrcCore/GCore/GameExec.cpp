#include "StdDynArray.hpp"
#include "IPoint.h"
#include "StdRTTI.h"
#include "../GScriptCore/ScriptBind.h"
#include "Manager_Base.h"
#include "StdSequenceOptimizers.hpp"
#include "../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "../../Slayer/StdGlobal/StdMapSequencer.h"
#include "GOTypes.h"
#include "GameConsoleDebugDisplays.h"

struct IInstance;
struct TResource_Base;
struct TString;
struct TManager_Base;
struct IObject;
struct ISectorInfo;
struct TRTTI;
struct TInteractiveMeshScriptBind;

// FUNCTION: SHH 0x101e2420 ??0?$TArray@PAUIInstance@@@@QAE@XZ
template TArray<IInstance*>::TArray();
// FUNCTION: SHH 0x101e24a0 ??1?$TArray@PAUIInstance@@@@UAE@XZ
template TArray<IInstance*>::~TArray();
// FUNCTION: SHH 0x101e2670 ?OnHeapSwitch@?$TArray@PAUIInstance@@@@UAEXXZ
template void TArray<IInstance*>::OnHeapSwitch();
// FUNCTION: SHH 0x101e26b0 ?OnHeapReset@?$TArray@PAUIInstance@@@@UAEXXZ
template void TArray<IInstance*>::OnHeapReset();
// FUNCTION: SHH 0x101e2770 ??0?$TArray@PAUTResource_Base@@@@QAE@XZ
template TArray<TResource_Base*>::TArray();
// FUNCTION: SHH 0x101e27f0 ??1?$TArray@PAUTResource_Base@@@@UAE@XZ
template TArray<TResource_Base*>::~TArray();
// FUNCTION: SHH 0x101e28e0 ?Clear@?$TArray@PAUTResource_Base@@@@QAEXXZ
template void TArray<TResource_Base*>::Clear();
// FUNCTION: SHH 0x101e2960 ?OnHeapSwitch@?$TArray@PAUTResource_Base@@@@UAEXXZ
template void TArray<TResource_Base*>::OnHeapSwitch();
// FUNCTION: SHH 0x101e29a0 ?OnHeapReset@?$TArray@PAUTResource_Base@@@@UAEXXZ
template void TArray<TResource_Base*>::OnHeapReset();
// FUNCTION: SHH 0x101e2a60 ??0?$TArray@PAUTString@@@@QAE@XZ
template TArray<TString*>::TArray();
// FUNCTION: SHH 0x101e2ae0 ??1?$TArray@PAUTString@@@@UAE@XZ
template TArray<TString*>::~TArray();
// FUNCTION: SHH 0x101e2bd0 ?Clear@?$TArray@PAUTString@@@@QAEXXZ
template void TArray<TString*>::Clear();
// FUNCTION: SHH 0x101e2c50 ?OnHeapSwitch@?$TArray@PAUTString@@@@UAEXXZ
template void TArray<TString*>::OnHeapSwitch();
// FUNCTION: SHH 0x101e2c90 ?OnHeapReset@?$TArray@PAUTString@@@@UAEXXZ
template void TArray<TString*>::OnHeapReset();
// FUNCTION: SHH 0x101e2d50 ??0?$TArray@PAUTManager_Base@@@@QAE@XZ
template TArray<TManager_Base*>::TArray();
// FUNCTION: SHH 0x101e2dd0 ??1?$TArray@PAUTManager_Base@@@@UAE@XZ
template TArray<TManager_Base*>::~TArray();
// FUNCTION: SHH 0x101e2ec0 ?OnHeapSwitch@?$TArray@PAUTManager_Base@@@@UAEXXZ
template void TArray<TManager_Base*>::OnHeapSwitch();
// FUNCTION: SHH 0x101e2f00 ?OnHeapReset@?$TArray@PAUTManager_Base@@@@UAEXXZ
template void TArray<TManager_Base*>::OnHeapReset();
// FUNCTION: SHH 0x101e2fc0 ?Add@?$TArray@PAUTManager_Base@@@@QAEHABQAUTManager_Base@@@Z
template int TArray<TManager_Base*>::Add(TManager_Base* const&);
// FUNCTION: SHH 0x101e3120 ?Contains@?$TArray@PAUIObject@@@@QBE_NABQAUIObject@@@Z
template bool TArray<IObject*>::Contains(IObject* const&)const ;
// FUNCTION: SHH 0x101e3180 ?Reset@?$TArray@PAUISectorInfo@@@@QAEXXZ
template void TArray<ISectorInfo*>::Reset();
// FUNCTION: SHH 0x101e5a60 ??$rtti_cast@UIPointSpawnPlayer@@@@YAPAUIPointSpawnPlayer@@PAUTRTTI@@@Z
template IPointSpawnPlayer* rtti_cast<IPointSpawnPlayer>(TRTTI*);
// FUNCTION: SHH 0x101e5dc0 ?Reset@?$TArray@PAUIInstance@@@@QAEXXZ
template void TArray<IInstance*>::Reset();
// FUNCTION: SHH 0x101e5f00 ?Add@?$TArray@PAUIInstance@@@@QAEHABQAUIInstance@@@Z
template int TArray<IInstance*>::Add(IInstance* const&);
// FUNCTION: SHH 0x101e6060 ?Erase@?$TArray@PAUIInstance@@@@QAEXPAPAUIInstance@@0@Z
template void TArray<IInstance*>::Erase(IInstance**, IInstance**);
// FUNCTION: SHH 0x101e6140 ?At@?$TArray@PAUTResource_Base@@@@QAEAAPAUTResource_Base@@H@Z
template TResource_Base*& TArray<TResource_Base*>::At(int);
// FUNCTION: SHH 0x101e6230 ?Clear@?$TArray@PAUTManager_Base@@@@QAEXXZ
template void TArray<TManager_Base*>::Clear();
// FUNCTION: SHH 0x101e62b0 ?At@?$TArray@PAUTManager_Base@@@@QAEAAPAUTManager_Base@@H@Z
template TManager_Base*& TArray<TManager_Base*>::At(int);
// FUNCTION: SHH 0x101e63a0 ?Expand@?$TArray@PAUTManager_Base@@@@AAEXH@Z
template void TArray<TManager_Base*>::Expand(int);
// FUNCTION: SHH 0x101e6440 ?MoveToNewBuffer@?$TArray@PAUTManager_Base@@@@AAEXXZ
template void TArray<TManager_Base*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101e82c0 ?Expand@?$TArray@PAUIInstance@@@@AAEXH@Z
template void TArray<IInstance*>::Expand(int);
// FUNCTION: SHH 0x101e8360 ?MoveToNewBuffer@?$TArray@PAUIInstance@@@@AAEXXZ
template void TArray<IInstance*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101e8410 ??$Add@PBQAUIInstance@@@?$TArray@PAUIInstance@@@@QAEXPBQAUIInstance@@0@Z
template void TArray<IInstance*>::Add<IInstance* const*>(IInstance* const*, IInstance* const*);
// FUNCTION: SHH 0x101e8450 ?SetAllocLength@?$TArray@PAUTManager_Base@@@@QAEXH@Z
template void TArray<TManager_Base*>::SetAllocLength(int);
// FUNCTION: SHH 0x101e8600 ?Allocate@?$TArray@PAUTManager_Base@@@@CAPAPAUTManager_Base@@H@Z
template TManager_Base** TArray<TManager_Base*>::Allocate(int);
// FUNCTION: SHH 0x101e9970 ?SetAllocLength@?$TArray@PAUIInstance@@@@QAEXH@Z
template void TArray<IInstance*>::SetAllocLength(int);
// FUNCTION: SHH 0x101e9b20 ?Allocate@?$TArray@PAUIInstance@@@@CAPAPAUIInstance@@H@Z
template IInstance** TArray<IInstance*>::Allocate(int);
// FUNCTION: SHH 0x101e9b70 ?Erase@?$TArray@PAUTManager_Base@@@@QAEXPAPAUTManager_Base@@0@Z
template void TArray<TManager_Base*>::Erase(TManager_Base**, TManager_Base**);
// FUNCTION: SHH 0x101e5b40 ??_G?$TArray@PAUIInstance@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5b80 ??_E?$TArray@PAUTResource_Base@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5bc0 ??_E?$TArray@PAUTString@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5c00 ??_G?$TArray@PAUTManager_Base@@@@UAEPAXI@Z



// FUNCTION: SHH 0x101e3bc0 ??0?$TArray@UTScriptBind@@@@QAE@XZ
template TArray<TScriptBind>::TArray();
// FUNCTION: SHH 0x101e3c40 ??1?$TArray@UTScriptBind@@@@UAE@XZ
template TArray<TScriptBind>::~TArray();
// FUNCTION: SHH 0x101e3d60 ?OnHeapSwitch@?$TArray@UTScriptBind@@@@UAEXXZ
template void TArray<TScriptBind>::OnHeapSwitch();
// FUNCTION: SHH 0x101e3da0 ?OnHeapReset@?$TArray@UTScriptBind@@@@UAEXXZ
template void TArray<TScriptBind>::OnHeapReset();
// FUNCTION: SHH 0x101e4be0 ??$ClearAndDelete@U?$TArray@PAUTManager_Base@@@@@@YAXAAU?$TArray@PAUTManager_Base@@@@@Z
template void ClearAndDelete<TArray<TManager_Base*> >(TArray<TManager_Base*>&);
// FUNCTION: SHH 0x101ec1c0 ??1?$TArray@UTInteractiveMeshScriptBind@@@@UAE@XZ
template TArray<TInteractiveMeshScriptBind>::~TArray();
// FUNCTION: SHH 0x101ec2c0 ?OnHeapSwitch@?$TArray@UTInteractiveMeshScriptBind@@@@UAEXXZ
template void TArray<TInteractiveMeshScriptBind>::OnHeapSwitch();
// FUNCTION: SHH 0x101ec300 ?OnHeapReset@?$TArray@UTInteractiveMeshScriptBind@@@@UAEXXZ
template void TArray<TInteractiveMeshScriptBind>::OnHeapReset();
// FUNCTION: SHH 0x101ec410 ??$Destroy@PAUTInteractiveMeshScriptBind@@@opt@@YAXPAUTInteractiveMeshScriptBind@@0@Z
template void opt::Destroy<TInteractiveMeshScriptBind*>(TInteractiveMeshScriptBind*, TInteractiveMeshScriptBind*);
// FUNCTION: SHH 0x101e5d80 ??_G?$TArray@UTScriptBind@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101ec3d0 ??_G?$TArray@UTInteractiveMeshScriptBind@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5e70 ?Add@?$TArray@PAUIInstance@@@@QAEXABU1@@Z
template void TArray<IInstance*>::Add(TArray<IInstance*> const&);
// FUNCTION: SHH 0x101e2590 ??4?$TArray@PAUIInstance@@@@QAEAAU0@ABU0@@Z
template TArray<IInstance*>& TArray<IInstance*>::operator=(TArray<IInstance*> const&);

// FUNCTION: SHH 0x101e4080 ??1?$TArray@UTAttachment@TMeshAttachmentInfo@@@@UAE@XZ
template TArray<TMeshAttachmentInfo::TAttachment>::~TArray();
// FUNCTION: SHH 0x101e4180 ?OnHeapSwitch@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@UAEXXZ
template void TArray<TMeshAttachmentInfo::TAttachment>::OnHeapSwitch();
// FUNCTION: SHH 0x101e41c0 ?OnHeapReset@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@UAEXXZ
template void TArray<TMeshAttachmentInfo::TAttachment>::OnHeapReset();
// FUNCTION: SHH 0x101e44f0 ??0?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAE@XZ
template TArray<TMeshCapsuleInfo::TCapsule>::TArray();
// FUNCTION: SHH 0x101e4570 ??1?$TArray@UTCapsule@TMeshCapsuleInfo@@@@UAE@XZ
template TArray<TMeshCapsuleInfo::TCapsule>::~TArray();
// FUNCTION: SHH 0x101e4670 ?OnHeapSwitch@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@UAEXXZ
template void TArray<TMeshCapsuleInfo::TCapsule>::OnHeapSwitch();
// FUNCTION: SHH 0x101e46b0 ?OnHeapReset@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@UAEXXZ
template void TArray<TMeshCapsuleInfo::TCapsule>::OnHeapReset();
// FUNCTION: SHH 0x101e64f0 ??0?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAE@XZ
template TArray<TMeshAttachmentInfo::TAttachment>::TArray();
// FUNCTION: SHH 0x101e6570 ??$Destroy@PAUTAttachment@TMeshAttachmentInfo@@@opt@@YAXPAUTAttachment@TMeshAttachmentInfo@@0@Z
template void opt::Destroy<TMeshAttachmentInfo::TAttachment*>(TMeshAttachmentInfo::TAttachment*, TMeshAttachmentInfo::TAttachment*);
// FUNCTION: SHH 0x101e6620 ??$Destroy@PAUTCapsule@TMeshCapsuleInfo@@@opt@@YAXPAUTCapsule@TMeshCapsuleInfo@@0@Z
template void opt::Destroy<TMeshCapsuleInfo::TCapsule*>(TMeshCapsuleInfo::TCapsule*, TMeshCapsuleInfo::TCapsule*);
// FUNCTION: SHH 0x101e66d0 ?At@?$TArray@UTEntry@TMapSequencer@@@@QAEAAUTEntry@TMapSequencer@@H@Z
template TMapSequencer::TEntry& TArray<TMapSequencer::TEntry>::At(int);

// FUNCTION: SHH 0x101e5c40 ??_G?$TArray@UTAttachment@TMeshAttachmentInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5c80 ??_G?$TArray@UTCapsule@TMeshCapsuleInfo@@@@UAEPAXI@Z

// FUNCTION: SHH 0x101e3230 ?Clear@?$TArray@UTTriggerInfo@@@@QAEXXZ
template void TArray<TTriggerInfo>::Clear();
// FUNCTION: SHH 0x101e32e0 ??0?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@QAE@XZ
template TArray<TConsoleDebugDisplaySpawner::TObject>::TArray();
// FUNCTION: SHH 0x101e3360 ??1?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@UAE@XZ
template TArray<TConsoleDebugDisplaySpawner::TObject>::~TArray();
// FUNCTION: SHH 0x101e3470 ?OnHeapSwitch@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@UAEXXZ
template void TArray<TConsoleDebugDisplaySpawner::TObject>::OnHeapSwitch();
// FUNCTION: SHH 0x101e34b0 ?OnHeapReset@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@UAEXXZ
template void TArray<TConsoleDebugDisplaySpawner::TObject>::OnHeapReset();
// FUNCTION: SHH 0x101e3590 ?Reset@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@QAEXXZ
template void TArray<TConsoleDebugDisplayDamage::TDamageInfo>::Reset();
// FUNCTION: SHH 0x101e3660 ??0?$TArray@UTShowInfo@@@@QAE@XZ
template TArray<TShowInfo>::TArray();
// FUNCTION: SHH 0x101e36e0 ??1?$TArray@UTShowInfo@@@@UAE@XZ
template TArray<TShowInfo>::~TArray();
// FUNCTION: SHH 0x101e37f0 ?OnHeapSwitch@?$TArray@UTShowInfo@@@@UAEXXZ
template void TArray<TShowInfo>::OnHeapSwitch();
// FUNCTION: SHH 0x101e3830 ?OnHeapReset@?$TArray@UTShowInfo@@@@UAEXXZ
template void TArray<TShowInfo>::OnHeapReset();
// FUNCTION: SHH 0x101e3910 ??0?$TArray@UTTraceInfo@TConsoleDebugDisplayTrace@@@@QAE@XZ
template TArray<TConsoleDebugDisplayTrace::TTraceInfo>::TArray();
// FUNCTION: SHH 0x101e3990 ??1?$TArray@UTTraceInfo@TConsoleDebugDisplayTrace@@@@UAE@XZ
template TArray<TConsoleDebugDisplayTrace::TTraceInfo>::~TArray();
// FUNCTION: SHH 0x101e3aa0 ?OnHeapSwitch@?$TArray@UTTraceInfo@TConsoleDebugDisplayTrace@@@@UAEXXZ
template void TArray<TConsoleDebugDisplayTrace::TTraceInfo>::OnHeapSwitch();
// FUNCTION: SHH 0x101e3ae0 ?OnHeapReset@?$TArray@UTTraceInfo@TConsoleDebugDisplayTrace@@@@UAEXXZ
template void TArray<TConsoleDebugDisplayTrace::TTraceInfo>::OnHeapReset();

// FUNCTION: SHH 0x101e5cc0 ??_G?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5d00 ??_G?$TArray@UTShowInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5d40 ??_E?$TArray@UTTraceInfo@TConsoleDebugDisplayTrace@@@@UAEPAXI@Z
