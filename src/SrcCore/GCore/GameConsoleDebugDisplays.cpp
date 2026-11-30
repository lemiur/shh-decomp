#include "StdDynArray.hpp"
#include "StdSimple.h"
#include "StdColor.h"
#include "StdFuncProfiler.h"
#include "ICharacterManager.h"
#include "StdRTTI.h"
#include "StdStatistics.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "StdMathVector.h"
#include "../../Slayer/StdAudio/StdAudioHierarchy.h"
#include "GameConsoleDebugDisplays.h"

struct IObject;
struct TTimer;
struct TProfiler;
struct IStreamedCinematicManager;
struct IPickup;
struct TAIActionBase;
struct TRectangle;
struct TColor;
struct TAIDebugMsg;
struct TRTTI;
struct TScriptDef;
struct TFXParticleTemplate;
struct TVector2;
struct TAI;
struct TFXHandle;
namespace scripting { struct TStyle; }
namespace scripting { struct TScriptState; }
struct TCharacterProfile;
struct TAIPlanStep;
struct TAIWMFact;
struct TProfRecord;
struct TFXHandleRecord;

// FUNCTION: SHH 0x1019afc0 ??0?$TArray@M@@QAE@XZ
// FUNCTION: SHH 0x1019b040 ?SetLength@?$TArray@PAUIObject@@@@QAEXHABQAUIObject@@@Z
// FUNCTION: SHH 0x1019b140 ?Sort@?$TArray@PAUIObject@@@@QAEXP6AHPBQAUIObject@@0@Z@Z
// FUNCTION: SHH 0x1019b170 ??0?$TArray@PAUTTimer@@@@QAE@XZ
// FUNCTION: SHH 0x1019b1f0 ??1?$TArray@PAUTTimer@@@@UAE@XZ
// FUNCTION: SHH 0x1019b2e0 ?OnHeapSwitch@?$TArray@PAUTTimer@@@@UAEXXZ
// FUNCTION: SHH 0x1019b320 ?OnHeapReset@?$TArray@PAUTTimer@@@@UAEXXZ
// FUNCTION: SHH 0x1019b3e0 ?Clear@?$TArray@H@@QAEXXZ
// FUNCTION: SHH 0x1019b460 ??1?$TArray@PAUTProfiler@@@@UAE@XZ
// FUNCTION: SHH 0x1019b550 ?Clear@?$TArray@PAUTProfiler@@@@QAEXXZ
// FUNCTION: SHH 0x1019b5d0 ?OnHeapSwitch@?$TArray@PAUTProfiler@@@@UAEXXZ
// FUNCTION: SHH 0x1019b610 ?OnHeapReset@?$TArray@PAUTProfiler@@@@UAEXXZ
// FUNCTION: SHH 0x1019b760 ?Add@?$TArray@PAUTProfiler@@@@QAEHABQAUTProfiler@@@Z
// FUNCTION: SHH 0x1019bb50 ??0?$TArray@PAUIStreamedCinematicManager@@@@QAE@XZ
// FUNCTION: SHH 0x1019bf90 ??0?$TArray@PAUIPickup@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1019c060 ??1?$TArray@PAUIPickup@@@@UAE@XZ
// FUNCTION: SHH 0x1019c150 ?OnHeapSwitch@?$TArray@PAUIPickup@@@@UAEXXZ
// FUNCTION: SHH 0x1019c190 ?OnHeapReset@?$TArray@PAUIPickup@@@@UAEXXZ
// FUNCTION: SHH 0x1019c250 ??0?$TArray@PAUTAIActionBase@@@@QAE@XZ
// FUNCTION: SHH 0x1019c2d0 ??1?$TArray@PAUTAIActionBase@@@@UAE@XZ
// FUNCTION: SHH 0x1019c3c0 ?OnHeapSwitch@?$TArray@PAUTAIActionBase@@@@UAEXXZ
// FUNCTION: SHH 0x1019c400 ?OnHeapReset@?$TArray@PAUTAIActionBase@@@@UAEXXZ
// FUNCTION: SHH 0x1019c4c0 ?Add@?$TArray@PAUTAIActionBase@@@@QAEHABQAUTAIActionBase@@@Z
// FUNCTION: SHH 0x1019c620 ??0?$TArray@UTRectangle@@@@QAE@XZ
// FUNCTION: SHH 0x1019c6a0 ??1?$TArray@UTRectangle@@@@UAE@XZ
// FUNCTION: SHH 0x1019c7b0 ?Clear@?$TArray@UTRectangle@@@@QAEXXZ
// FUNCTION: SHH 0x1019c850 ?OnHeapSwitch@?$TArray@UTRectangle@@@@UAEXXZ
// FUNCTION: SHH 0x1019c890 ?OnHeapReset@?$TArray@UTRectangle@@@@UAEXXZ
// FUNCTION: SHH 0x1019c970 ?Add@?$TArray@UTRectangle@@@@QAEHABUTRectangle@@@Z
// FUNCTION: SHH 0x1019cb70 ??0?$TArray@UTColor@@@@QAE@XZ
// FUNCTION: SHH 0x1019cd60 ?OnHeapSwitch@?$TArray@UTColor@@@@UAEXXZ
// FUNCTION: SHH 0x1019d9c0 ??0?$TArray@PAUTEntry@TFunctionProfiler@@@@QAE@XZ
// FUNCTION: SHH 0x1019da40 ?Clear@?$TArray@PAUTEntry@TFunctionProfiler@@@@QAEXXZ
// FUNCTION: SHH 0x1019f920 ??0?$TArray@PAUTAIDebugMsg@@@@QAE@XZ
// FUNCTION: SHH 0x1019f9a0 ??1?$TArray@PAUTAIDebugMsg@@@@UAE@XZ
// FUNCTION: SHH 0x1019fa90 ?OnHeapSwitch@?$TArray@PAUTAIDebugMsg@@@@UAEXXZ
// FUNCTION: SHH 0x1019fad0 ?OnHeapReset@?$TArray@PAUTAIDebugMsg@@@@UAEXXZ
// FUNCTION: SHH 0x1019fb90 ?Add@?$TArray@PAUTAIDebugMsg@@@@QAEHABQAUTAIDebugMsg@@@Z
// FUNCTION: SHH 0x1019fd60 ??$rtti_cast@UICharacterManager@@@@YAPAUICharacterManager@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1019fdd0 ??1?$TArray@PAUTScriptDef@@@@UAE@XZ
// FUNCTION: SHH 0x1019fec0 ?OnHeapSwitch@?$TArray@PAUTScriptDef@@@@UAEXXZ
// FUNCTION: SHH 0x1019ff00 ?OnHeapReset@?$TArray@PAUTScriptDef@@@@UAEXXZ
// FUNCTION: SHH 0x1019ffc0 ?Add@?$TArray@PAUTScriptDef@@@@QAEHABQAUTScriptDef@@@Z
// FUNCTION: SHH 0x101a0200 ??0?$TArray@PAUTFXParticleTemplate@@@@QAE@XZ
// FUNCTION: SHH 0x101a0280 ??1?$TArray@PAUTFXParticleTemplate@@@@UAE@XZ
// FUNCTION: SHH 0x101a0370 ?OnHeapSwitch@?$TArray@PAUTFXParticleTemplate@@@@UAEXXZ
// FUNCTION: SHH 0x101a03b0 ?OnHeapReset@?$TArray@PAUTFXParticleTemplate@@@@UAEXXZ
// FUNCTION: SHH 0x101a0470 ?Add@?$TArray@PAUTFXParticleTemplate@@@@QAEHABQAUTFXParticleTemplate@@@Z
// FUNCTION: SHH 0x101a05d0 ??0?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAE@XZ
// FUNCTION: SHH 0x101a0650 ?Clear@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAEXXZ
// FUNCTION: SHH 0x101a06d0 ?OnHeapSwitch@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@UAEXXZ
// FUNCTION: SHH 0x101a0710 ?OnHeapReset@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@UAEXXZ
// FUNCTION: SHH 0x101a07d0 ?Add@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAEHABQBUTStatisticsNode@TStatisticsManager@@@Z
// FUNCTION: SHH 0x101a0930 ??0?$TArray@UStreamingStatusAttributes@@@@QAE@XZ
// FUNCTION: SHH 0x101a09b0 ??1?$TArray@UStreamingStatusAttributes@@@@UAE@XZ
// FUNCTION: SHH 0x101a0ac0 ?OnHeapSwitch@?$TArray@UStreamingStatusAttributes@@@@UAEXXZ
// FUNCTION: SHH 0x101a0b00 ?OnHeapReset@?$TArray@UStreamingStatusAttributes@@@@UAEXXZ
// FUNCTION: SHH 0x101a0db0 ??0?$TArray@UTVector2@@@@QAE@XZ
// FUNCTION: SHH 0x101a0f20 ?OnHeapSwitch@?$TArray@UTVector2@@@@UAEXXZ
// FUNCTION: SHH 0x101a1020 ?SetLength@?$TArray@UTVector2@@@@QAEXHABUTVector2@@@Z
// FUNCTION: SHH 0x101a1140 ??_E?$TArray@PAUTTimer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1180 ??_G?$TArray@PAUTProfiler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1240 ??_E?$TArray@PAUIPickup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1280 ??_G?$TArray@PAUTAIActionBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a12c0 ??_E?$TArray@UTRectangle@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1870 ??_G?$TArray@PAUTAIDebugMsg@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a18b0 ??_G?$TArray@PAUTScriptDef@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a18f0 ??_E?$TArray@PAUTFXParticleTemplate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1970 ??1?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@UAE@XZ
// FUNCTION: SHH 0x101a1a60 ??_E?$TArray@UStreamingStatusAttributes@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1ae0 ?Sort@?$TArray@PAUIObject@@@@QAEXHHP6AHPBQAUIObject@@0@Z@Z
// FUNCTION: SHH 0x101a1bf0 ?At@?$TArray@PAUTTimer@@@@QAEAAPAUTTimer@@H@Z
// FUNCTION: SHH 0x101a1dd0 ?At@?$TArray@PAUTAI@@@@QBEABQAUTAI@@H@Z
// FUNCTION: SHH 0x101a1ec0 ?At@?$TArray@PAUTProfiler@@@@QAEAAPAUTProfiler@@H@Z
// FUNCTION: SHH 0x101a1fb0 ?Expand@?$TArray@PAUTProfiler@@@@AAEXH@Z
// FUNCTION: SHH 0x101a2050 ?MoveToNewBuffer@?$TArray@PAUTProfiler@@@@AAEXXZ
// FUNCTION: SHH 0x101a2100 ??$Add@PBQAUTProfiler@@@?$TArray@PAUTProfiler@@@@QAEXPBQAUTProfiler@@0@Z
// FUNCTION: SHH 0x101a2230 ?At@?$TArray@PAUTFXHandle@@@@QBEABQAUTFXHandle@@H@Z
// FUNCTION: SHH 0x101a2410 ?At@?$TArray@PAUTStyle@scripting@@@@QAEAAPAUTStyle@scripting@@H@Z
// FUNCTION: SHH 0x101a2500 ?At@?$TArray@PAUTScriptState@scripting@@@@QBEABQAUTScriptState@scripting@@H@Z
// FUNCTION: SHH 0x101a2830 ?At@?$TArray@PAUTCharacterProfile@@@@QBEABQAUTCharacterProfile@@H@Z
// FUNCTION: SHH 0x101a2ba0 ?At@?$TArray@PAUTAIPlanStep@@@@QAEAAPAUTAIPlanStep@@H@Z
// FUNCTION: SHH 0x101a2c90 ?Expand@?$TArray@PAUTAIActionBase@@@@AAEXH@Z
// FUNCTION: SHH 0x101a2d30 ?MoveToNewBuffer@?$TArray@PAUTAIActionBase@@@@AAEXXZ
// FUNCTION: SHH 0x101a2de0 ?At@?$TArray@PAUTAIWMFact@@@@QBEABQAUTAIWMFact@@H@Z
// FUNCTION: SHH 0x101a2fc0 ?At@?$TArray@UTRectangle@@@@QAEAAUTRectangle@@H@Z
// FUNCTION: SHH 0x101a30b0 ?Expand@?$TArray@UTRectangle@@@@AAEXH@Z
// FUNCTION: SHH 0x101a3150 ?MoveToNewBuffer@?$TArray@UTRectangle@@@@AAEXXZ
// FUNCTION: SHH 0x101a31d0 ?At@?$TArray@UTColor@@@@QAEAAUTColor@@H@Z
// FUNCTION: SHH 0x101a32c0 ?Expand@?$TArray@UTColor@@@@AAEXH@Z
// FUNCTION: SHH 0x101a51e0 ?At@?$TArray@UStdAudioHierarchy@StdAudio@@@@QBEABUStdAudioHierarchy@StdAudio@@H@Z
// FUNCTION: SHH 0x101a5ff0 ?At@?$TArray@PAUTAIDebugMsg@@@@QAEAAPAUTAIDebugMsg@@H@Z
// FUNCTION: SHH 0x101a60e0 ?Expand@?$TArray@PAUTAIDebugMsg@@@@AAEXH@Z
// FUNCTION: SHH 0x101a6180 ?MoveToNewBuffer@?$TArray@PAUTAIDebugMsg@@@@AAEXXZ
// FUNCTION: SHH 0x101a6230 ?At@?$TArray@PAUTScriptDef@@@@QAEAAPAUTScriptDef@@H@Z
// FUNCTION: SHH 0x101a6320 ?Expand@?$TArray@PAUTScriptDef@@@@AAEXH@Z
// FUNCTION: SHH 0x101a63c0 ?MoveToNewBuffer@?$TArray@PAUTScriptDef@@@@AAEXXZ
// FUNCTION: SHH 0x101a6470 ?At@?$TArray@PAUTFXParticleTemplate@@@@QAEAAPAUTFXParticleTemplate@@H@Z
// FUNCTION: SHH 0x101a6560 ?Expand@?$TArray@PAUTFXParticleTemplate@@@@AAEXH@Z
// FUNCTION: SHH 0x101a6600 ?MoveToNewBuffer@?$TArray@PAUTFXParticleTemplate@@@@AAEXXZ
// FUNCTION: SHH 0x101a66b0 ?At@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAEAAPBUTStatisticsNode@TStatisticsManager@@H@Z
// FUNCTION: SHH 0x101a67a0 ?Expand@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@AAEXH@Z
// FUNCTION: SHH 0x101a6840 ?MoveToNewBuffer@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@AAEXXZ
// FUNCTION: SHH 0x101a68f0 ?At@?$TArray@UStreamingStatusAttributes@@@@QAEAAUStreamingStatusAttributes@@H@Z
// FUNCTION: SHH 0x101a69e0 ?At@?$TArray@UTVector2@@@@QAEAAUTVector2@@H@Z
// FUNCTION: SHH 0x101a6bb0 ?Expand@?$TArray@UTVector2@@@@AAEXH@Z
// FUNCTION: SHH 0x101a6de0 ?SetAllocLength@?$TArray@PAUTProfiler@@@@QAEXH@Z
// FUNCTION: SHH 0x101a6f90 ?Allocate@?$TArray@PAUTProfiler@@@@CAPAPAUTProfiler@@H@Z
// FUNCTION: SHH 0x101a6fe0 ??$Add@PBQAUIPickup@@@?$TArray@PAUIPickup@@@@QAEXPBQAUIPickup@@0@Z
// FUNCTION: SHH 0x101a7020 ?SetAllocLength@?$TArray@PAUTAIActionBase@@@@QAEXH@Z
// FUNCTION: SHH 0x101a71d0 ?Allocate@?$TArray@PAUTAIActionBase@@@@CAPAPAUTAIActionBase@@H@Z
// FUNCTION: SHH 0x101a7220 ?SetAllocLength@?$TArray@UTRectangle@@@@QAEXH@Z
// FUNCTION: SHH 0x101a7380 ?Allocate@?$TArray@UTRectangle@@@@CAPAUTRectangle@@H@Z
// FUNCTION: SHH 0x101a7640 ?Allocate@?$TArray@UTColor@@@@CAPAUTColor@@H@Z
// FUNCTION: SHH 0x101a92c0 ?SetAllocLength@?$TArray@PAUTAIDebugMsg@@@@QAEXH@Z
// FUNCTION: SHH 0x101a9470 ?Allocate@?$TArray@PAUTAIDebugMsg@@@@CAPAPAUTAIDebugMsg@@H@Z
// FUNCTION: SHH 0x101a94c0 ?SetAllocLength@?$TArray@PAUTScriptDef@@@@QAEXH@Z
// FUNCTION: SHH 0x101a9670 ?Allocate@?$TArray@PAUTScriptDef@@@@CAPAPAUTScriptDef@@H@Z
// FUNCTION: SHH 0x101a96c0 ?SetAllocLength@?$TArray@PAUTFXParticleTemplate@@@@QAEXH@Z
// FUNCTION: SHH 0x101a9870 ?Allocate@?$TArray@PAUTFXParticleTemplate@@@@CAPAPAUTFXParticleTemplate@@H@Z
// FUNCTION: SHH 0x101a98c0 ?SetAllocLength@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAEXH@Z
// FUNCTION: SHH 0x101a9a70 ?Allocate@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@CAPAPBUTStatisticsNode@TStatisticsManager@@H@Z
// FUNCTION: SHH 0x101a9d20 ?Erase@?$TArray@PAUTProfiler@@@@QAEXPAPAUTProfiler@@0@Z
// FUNCTION: SHH 0x101a9e00 ?Add@?$TArray@PAUIPickup@@@@QAEHABQAUIPickup@@@Z
// FUNCTION: SHH 0x101a9f60 ?SetAllocLength@?$TArray@PAUIPickup@@@@QAEXH@Z
// FUNCTION: SHH 0x101aa110 ?Erase@?$TArray@PAUTAIActionBase@@@@QAEXPAPAUTAIActionBase@@0@Z
// FUNCTION: SHH 0x101aa1f0 ?Erase@?$TArray@UTRectangle@@@@QAEXPAUTRectangle@@0@Z
// FUNCTION: SHH 0x101ab250 ?Erase@?$TArray@PAUTAIDebugMsg@@@@QAEXPAPAUTAIDebugMsg@@0@Z
// FUNCTION: SHH 0x101ab330 ?Erase@?$TArray@PAUTScriptDef@@@@QAEXPAPAUTScriptDef@@0@Z
// FUNCTION: SHH 0x101ab410 ?Erase@?$TArray@PAUTFXParticleTemplate@@@@QAEXPAPAUTFXParticleTemplate@@0@Z
// FUNCTION: SHH 0x101ab4f0 ?Erase@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAEXPAPBUTStatisticsNode@TStatisticsManager@@0@Z
// FUNCTION: SHH 0x101ab5d0 ?Allocate@?$TArray@UTVector2@@@@CAPAUTVector2@@H@Z
// FUNCTION: SHH 0x101ab620 ?Erase@?$TArray@PAUIPickup@@@@QAEXPAPAUIPickup@@0@Z
// FUNCTION: SHH 0x101ab700 ?Expand@?$TArray@PAUIPickup@@@@AAEXH@Z
// FUNCTION: SHH 0x101ab7a0 ?Allocate@?$TArray@PAUIPickup@@@@CAPAPAUIPickup@@H@Z
// FUNCTION: SHH 0x101ab7f0 ?MoveToNewBuffer@?$TArray@PAUIPickup@@@@AAEXXZ

template TArray<float>::TArray();
template void TArray<IObject*>::SetLength(int, IObject* const&);
template void TArray<IObject*>::Sort(int (__cdecl*)(IObject* const*, IObject* const*));
template TArray<TTimer*>::TArray();
template TArray<TTimer*>::~TArray();
template void TArray<TTimer*>::OnHeapSwitch();
template void TArray<TTimer*>::OnHeapReset();
template void TArray<int>::Clear();
template TArray<TProfiler*>::~TArray();
template void TArray<TProfiler*>::Clear();
template void TArray<TProfiler*>::OnHeapSwitch();
template void TArray<TProfiler*>::OnHeapReset();
template int TArray<TProfiler*>::Add(TProfiler* const&);
template TArray<IStreamedCinematicManager*>::TArray();
template TArray<IPickup*>::TArray(TArray<IPickup*> const&);
template TArray<IPickup*>::~TArray();
template void TArray<IPickup*>::OnHeapSwitch();
template void TArray<IPickup*>::OnHeapReset();
template TArray<TAIActionBase*>::TArray();
template TArray<TAIActionBase*>::~TArray();
template void TArray<TAIActionBase*>::OnHeapSwitch();
template void TArray<TAIActionBase*>::OnHeapReset();
template int TArray<TAIActionBase*>::Add(TAIActionBase* const&);
template TArray<TRectangle>::TArray();
template TArray<TRectangle>::~TArray();
template void TArray<TRectangle>::Clear();
template void TArray<TRectangle>::OnHeapSwitch();
template void TArray<TRectangle>::OnHeapReset();
template int TArray<TRectangle>::Add(TRectangle const&);
template TArray<TColor>::TArray();
template void TArray<TColor>::OnHeapSwitch();
template TArray<TFunctionProfiler::TEntry*>::TArray();
template void TArray<TFunctionProfiler::TEntry*>::Clear();
template TArray<TAIDebugMsg*>::TArray();
template TArray<TAIDebugMsg*>::~TArray();
template void TArray<TAIDebugMsg*>::OnHeapSwitch();
template void TArray<TAIDebugMsg*>::OnHeapReset();
template int TArray<TAIDebugMsg*>::Add(TAIDebugMsg* const&);
template ICharacterManager* rtti_cast<ICharacterManager>(TRTTI*);
template TArray<TScriptDef*>::~TArray();
template void TArray<TScriptDef*>::OnHeapSwitch();
template void TArray<TScriptDef*>::OnHeapReset();
template int TArray<TScriptDef*>::Add(TScriptDef* const&);
template TArray<TFXParticleTemplate*>::TArray();
template TArray<TFXParticleTemplate*>::~TArray();
template void TArray<TFXParticleTemplate*>::OnHeapSwitch();
template void TArray<TFXParticleTemplate*>::OnHeapReset();
template int TArray<TFXParticleTemplate*>::Add(TFXParticleTemplate* const&);
template TArray<TStatisticsManager::TStatisticsNode const*>::TArray();
template void TArray<TStatisticsManager::TStatisticsNode const*>::Clear();
template void TArray<TStatisticsManager::TStatisticsNode const*>::OnHeapSwitch();
template void TArray<TStatisticsManager::TStatisticsNode const*>::OnHeapReset();
template int TArray<TStatisticsManager::TStatisticsNode const*>::Add(TStatisticsManager::TStatisticsNode const* const&);
template TArray<StreamingStatusAttributes>::TArray();
template TArray<StreamingStatusAttributes>::~TArray();
template void TArray<StreamingStatusAttributes>::OnHeapSwitch();
template void TArray<StreamingStatusAttributes>::OnHeapReset();
template TArray<TVector2>::TArray();
template void TArray<TVector2>::OnHeapSwitch();
template void TArray<TVector2>::SetLength(int, TVector2 const&);
template TArray<TStatisticsManager::TStatisticsNode const*>::~TArray();
template void TArray<IObject*>::Sort(int, int, int (__cdecl*)(IObject* const*, IObject* const*));
template TTimer*& TArray<TTimer*>::At(int);
template TAI* const& TArray<TAI*>::At(int)const ;
template TProfiler*& TArray<TProfiler*>::At(int);
template void TArray<TProfiler*>::Expand(int);
template void TArray<TProfiler*>::MoveToNewBuffer();
template void TArray<TProfiler*>::Add<TProfiler* const*>(TProfiler* const*, TProfiler* const*);
template TFXHandle* const& TArray<TFXHandle*>::At(int)const ;
template scripting::TStyle*& TArray<scripting::TStyle*>::At(int);
template scripting::TScriptState* const& TArray<scripting::TScriptState*>::At(int)const ;
template TCharacterProfile* const& TArray<TCharacterProfile*>::At(int)const ;
template TAIPlanStep*& TArray<TAIPlanStep*>::At(int);
template void TArray<TAIActionBase*>::Expand(int);
template void TArray<TAIActionBase*>::MoveToNewBuffer();
template TAIWMFact* const& TArray<TAIWMFact*>::At(int)const ;
template TRectangle& TArray<TRectangle>::At(int);
template void TArray<TRectangle>::Expand(int);
template void TArray<TRectangle>::MoveToNewBuffer();
template TColor& TArray<TColor>::At(int);
template void TArray<TColor>::Expand(int);
template StdAudio::StdAudioHierarchy const& TArray<StdAudio::StdAudioHierarchy>::At(int)const ;
template TAIDebugMsg*& TArray<TAIDebugMsg*>::At(int);
template void TArray<TAIDebugMsg*>::Expand(int);
template void TArray<TAIDebugMsg*>::MoveToNewBuffer();
template TScriptDef*& TArray<TScriptDef*>::At(int);
template void TArray<TScriptDef*>::Expand(int);
template void TArray<TScriptDef*>::MoveToNewBuffer();
template TFXParticleTemplate*& TArray<TFXParticleTemplate*>::At(int);
template void TArray<TFXParticleTemplate*>::Expand(int);
template void TArray<TFXParticleTemplate*>::MoveToNewBuffer();
template TStatisticsManager::TStatisticsNode const*& TArray<TStatisticsManager::TStatisticsNode const*>::At(int);
template void TArray<TStatisticsManager::TStatisticsNode const*>::Expand(int);
template void TArray<TStatisticsManager::TStatisticsNode const*>::MoveToNewBuffer();
template StreamingStatusAttributes& TArray<StreamingStatusAttributes>::At(int);
template TVector2& TArray<TVector2>::At(int);
template void TArray<TVector2>::Expand(int);
template void TArray<TProfiler*>::SetAllocLength(int);
template TProfiler** TArray<TProfiler*>::Allocate(int);
template void TArray<IPickup*>::Add<IPickup* const*>(IPickup* const*, IPickup* const*);
template void TArray<TAIActionBase*>::SetAllocLength(int);
template TAIActionBase** TArray<TAIActionBase*>::Allocate(int);
template void TArray<TRectangle>::SetAllocLength(int);
template TRectangle* TArray<TRectangle>::Allocate(int);
template TColor* TArray<TColor>::Allocate(int);
template void TArray<TAIDebugMsg*>::SetAllocLength(int);
template TAIDebugMsg** TArray<TAIDebugMsg*>::Allocate(int);
template void TArray<TScriptDef*>::SetAllocLength(int);
template TScriptDef** TArray<TScriptDef*>::Allocate(int);
template void TArray<TFXParticleTemplate*>::SetAllocLength(int);
template TFXParticleTemplate** TArray<TFXParticleTemplate*>::Allocate(int);
template void TArray<TStatisticsManager::TStatisticsNode const*>::SetAllocLength(int);
template TStatisticsManager::TStatisticsNode const** TArray<TStatisticsManager::TStatisticsNode const*>::Allocate(int);
template void TArray<TProfiler*>::Erase(TProfiler**, TProfiler**);
template int TArray<IPickup*>::Add(IPickup* const&);
template void TArray<IPickup*>::SetAllocLength(int);
template void TArray<TAIActionBase*>::Erase(TAIActionBase**, TAIActionBase**);
template void TArray<TRectangle>::Erase(TRectangle*, TRectangle*);
template void TArray<TAIDebugMsg*>::Erase(TAIDebugMsg**, TAIDebugMsg**);
template void TArray<TScriptDef*>::Erase(TScriptDef**, TScriptDef**);
template void TArray<TFXParticleTemplate*>::Erase(TFXParticleTemplate**, TFXParticleTemplate**);
template void TArray<TStatisticsManager::TStatisticsNode const*>::Erase(TStatisticsManager::TStatisticsNode const**, TStatisticsManager::TStatisticsNode const**);
template TVector2* TArray<TVector2>::Allocate(int);
template void TArray<IPickup*>::Erase(IPickup**, IPickup**);
template void TArray<IPickup*>::Expand(int);
template IPickup** TArray<IPickup*>::Allocate(int);
template void TArray<IPickup*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101a1930 ??_E?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1019edc0 ??0?$TArray@UTProfRecord@@@@QAE@XZ
template TArray<TProfRecord>::TArray();
// FUNCTION: SHH 0x1019ee40 ?Clear@?$TArray@UTProfRecord@@@@QAEXXZ
template void TArray<TProfRecord>::Clear();
// FUNCTION: SHH 0x1019eee0 ?OnHeapSwitch@?$TArray@UTProfRecord@@@@UAEXXZ
template void TArray<TProfRecord>::OnHeapSwitch();
// FUNCTION: SHH 0x1019ef20 ?OnHeapReset@?$TArray@UTProfRecord@@@@UAEXXZ
template void TArray<TProfRecord>::OnHeapReset();
// FUNCTION: SHH 0x1019f000 ?Add@?$TArray@UTProfRecord@@@@QAEHABUTProfRecord@@@Z
template int TArray<TProfRecord>::Add(TProfRecord const&);
// FUNCTION: SHH 0x1019f160 ?Sort@?$TArray@UTProfRecord@@@@QAEXP6AHPBUTProfRecord@@0@Z@Z
template void TArray<TProfRecord>::Sort(int (__cdecl*)(TProfRecord const*, TProfRecord const*));
// FUNCTION: SHH 0x1019f530 ??0?$TArray@UTFXHandleRecord@@@@QAE@XZ
template TArray<TFXHandleRecord>::TArray();
// FUNCTION: SHH 0x1019f5b0 ?Clear@?$TArray@UTFXHandleRecord@@@@QAEXXZ
template void TArray<TFXHandleRecord>::Clear();
// FUNCTION: SHH 0x1019f650 ?OnHeapSwitch@?$TArray@UTFXHandleRecord@@@@UAEXXZ
template void TArray<TFXHandleRecord>::OnHeapSwitch();
// FUNCTION: SHH 0x1019f690 ?OnHeapReset@?$TArray@UTFXHandleRecord@@@@UAEXXZ
template void TArray<TFXHandleRecord>::OnHeapReset();
// FUNCTION: SHH 0x1019f770 ?Add@?$TArray@UTFXHandleRecord@@@@QAEHABUTFXHandleRecord@@@Z
template int TArray<TFXHandleRecord>::Add(TFXHandleRecord const&);
// FUNCTION: SHH 0x1019f8f0 ?Sort@?$TArray@UTFXHandleRecord@@@@QAEXP6AHPBUTFXHandleRecord@@0@Z@Z
template void TArray<TFXHandleRecord>::Sort(int (__cdecl*)(TFXHandleRecord const*, TFXHandleRecord const*));
// FUNCTION: SHH 0x101a14c0 ??1?$TArray@UTProfRecord@@@@UAE@XZ
template TArray<TProfRecord>::~TArray();
// FUNCTION: SHH 0x101a1760 ??1?$TArray@UTFXHandleRecord@@@@UAE@XZ
template TArray<TFXHandleRecord>::~TArray();
// FUNCTION: SHH 0x101a5670 ?At@?$TArray@UTProfRecord@@@@QAEAAUTProfRecord@@H@Z
template TProfRecord& TArray<TProfRecord>::At(int);
// FUNCTION: SHH 0x101a5760 ?Sort@?$TArray@UTProfRecord@@@@QAEXHHP6AHPBUTProfRecord@@0@Z@Z
template void TArray<TProfRecord>::Sort(int, int, int (__cdecl*)(TProfRecord const*, TProfRecord const*));
// FUNCTION: SHH 0x101a5870 ?Expand@?$TArray@UTProfRecord@@@@AAEXH@Z
template void TArray<TProfRecord>::Expand(int);
// FUNCTION: SHH 0x101a5910 ?MoveToNewBuffer@?$TArray@UTProfRecord@@@@AAEXXZ
template void TArray<TProfRecord>::MoveToNewBuffer();
// FUNCTION: SHH 0x101a5c60 ?At@?$TArray@UTFXHandleRecord@@@@QAEAAUTFXHandleRecord@@H@Z
template TFXHandleRecord& TArray<TFXHandleRecord>::At(int);
// FUNCTION: SHH 0x101a5d50 ?Sort@?$TArray@UTFXHandleRecord@@@@QAEXHHP6AHPBUTFXHandleRecord@@0@Z@Z
template void TArray<TFXHandleRecord>::Sort(int, int, int (__cdecl*)(TFXHandleRecord const*, TFXHandleRecord const*));
// FUNCTION: SHH 0x101a5e60 ?Expand@?$TArray@UTFXHandleRecord@@@@AAEXH@Z
template void TArray<TFXHandleRecord>::Expand(int);
// FUNCTION: SHH 0x101a5f00 ?MoveToNewBuffer@?$TArray@UTFXHandleRecord@@@@AAEXXZ
template void TArray<TFXHandleRecord>::MoveToNewBuffer();
// FUNCTION: SHH 0x101a8b20 ?SetAllocLength@?$TArray@UTProfRecord@@@@QAEXH@Z
template void TArray<TProfRecord>::SetAllocLength(int);
// FUNCTION: SHH 0x101a8d50 ?Allocate@?$TArray@UTProfRecord@@@@CAPAUTProfRecord@@H@Z
template TProfRecord* TArray<TProfRecord>::Allocate(int);
// FUNCTION: SHH 0x101a9020 ?SetAllocLength@?$TArray@UTFXHandleRecord@@@@QAEXH@Z
template void TArray<TFXHandleRecord>::SetAllocLength(int);
// FUNCTION: SHH 0x101a9270 ?Allocate@?$TArray@UTFXHandleRecord@@@@CAPAUTFXHandleRecord@@H@Z
template TFXHandleRecord* TArray<TFXHandleRecord>::Allocate(int);
// FUNCTION: SHH 0x101aaf40 ?Erase@?$TArray@UTProfRecord@@@@QAEXPAUTProfRecord@@0@Z
template void TArray<TProfRecord>::Erase(TProfRecord*, TProfRecord*);
// FUNCTION: SHH 0x101ab140 ?Erase@?$TArray@UTFXHandleRecord@@@@QAEXPAUTFXHandleRecord@@0@Z
template void TArray<TFXHandleRecord>::Erase(TFXHandleRecord*, TFXHandleRecord*);
// FUNCTION: SHH 0x101a1480 ??_E?$TArray@UTProfRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1720 ??_E?$TArray@UTFXHandleRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1019b6d0 ?Add@?$TArray@PAUTProfiler@@@@QAEXABU1@@Z
template void TArray<TProfiler*>::Add(TArray<TProfiler*> const&);
// FUNCTION: SHH 0x101a2a10 ?Add@?$TArray@PAUIPickup@@@@QAEXABU1@@Z
template void TArray<IPickup*>::Add(TArray<IPickup*> const&);
