#include "StdString.h"
#include "StdList.h"
#include "IInstancePtr.hpp"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "IMesh.h"
#include "StdRTTI.h"
#include "GameNetDebug.h"

struct TString;
struct TRTTI;
struct TGameNetDebugAttachedClient;

// FUNCTION: SHH 0x1020a0c0 ??1?$TSList@UTString@@@@QAE@XZ
// FUNCTION: SHH 0x1020a0e0 ?Clear@?$TSList@UTString@@@@QAEXXZ
// FUNCTION: SHH 0x1020a2e0 ?PushBack@?$TSList@UTString@@@@QAEXABUTString@@@Z
// FUNCTION: SHH 0x1020a5a0 ??0?$TArray@U?$IInstancePtr@UIObject@@@@@@QAE@XZ
// FUNCTION: SHH 0x1020a620 ?Clear@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXXZ
// FUNCTION: SHH 0x1020a6e0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIObject@@@@@@UAEXXZ
// FUNCTION: SHH 0x1020a720 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIObject@@@@@@UAEXXZ
// FUNCTION: SHH 0x1020a820 ??$rtti_cast@UIMesh@@@@YAPAUIMesh@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1020a890 ??_G?$TArray@U?$IInstancePtr@UIObject@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1020a8d0 ??1?$TArray@U?$IInstancePtr@UIObject@@@@@@UAE@XZ

template TSList<TString>::~TSList();
template void TSList<TString>::Clear();
template void TSList<TString>::PushBack(TString const&);
template TArray<IInstancePtr<IObject> >::TArray();
template void TArray<IInstancePtr<IObject> >::Clear();
template void TArray<IInstancePtr<IObject> >::OnHeapSwitch();
template void TArray<IInstancePtr<IObject> >::OnHeapReset();
template IMesh* rtti_cast<IMesh>(TRTTI*);
template TArray<IInstancePtr<IObject> >::~TArray();
// FUNCTION: SHH 0x1020a3e0 ??1?$TSList@PAUTGameNetDebugAttachedClient@@@@QAE@XZ
template TSList<TGameNetDebugAttachedClient*>::~TSList();
// FUNCTION: SHH 0x1020a510 ?PushBack@?$TSList@PAUTGameNetDebugAttachedClient@@@@QAEXABQAUTGameNetDebugAttachedClient@@@Z
template void TSList<TGameNetDebugAttachedClient*>::PushBack(TGameNetDebugAttachedClient* const&);
// FUNCTION: SHH 0x1020aa00 ?Clear@?$TSList@PAUTGameNetDebugAttachedClient@@@@QAEXXZ
template void TSList<TGameNetDebugAttachedClient*>::Clear();
