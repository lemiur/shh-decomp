#include "StdHashString.h"
#include "StdDynArray.hpp"
#include "StdContainerManager.h"
#include "IObject.h"
#include "StdRTTI.h"
#include "IPickup.h"
#include "IStatic.h"
#include "../../Slayer/StdOS/PC/pcStdFile.h"
#include "IWeapon.h"
#include "IInstancePtr.hpp"

struct ICutscene;
struct IStreamedCinematicManager;
struct TRTTI;
struct TRefFile;

// FUNCTION: SHH 0x101588b0 ??1?$THashString@I$0GF@@@UAE@XZ
// FUNCTION: SHH 0x10158970 ?AccumulateNames@?$THashString@I$0GF@@@QBEXAAU?$TArray@PBD@@@Z
// FUNCTION: SHH 0x10158c60 ??_E?$THashString@I$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10158ca0 ?HashKey@?$THashString@I$0GF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10158d70 ?Clear@?$THashString@I$0GF@@@QAEXXZ
// FUNCTION: SHH 0x10158ec0 ??1?$THashAllocator@I@@QAE@XZ
// FUNCTION: SHH 0x10158fe0 ?Free@?$THashAllocator@I@@QAEPAU?$THashNode@I@@PAU2@@Z
// FUNCTION: SHH 0x10159060 ??0?$TArray@PAUICutscene@@@@QAE@XZ
// FUNCTION: SHH 0x101590e0 ??1?$TArray@PAUICutscene@@@@UAE@XZ
// FUNCTION: SHH 0x101591d0 ?OnHeapSwitch@?$TArray@PAUICutscene@@@@UAEXXZ
// FUNCTION: SHH 0x10159210 ?OnHeapReset@?$TArray@PAUICutscene@@@@UAEXXZ
// FUNCTION: SHH 0x101592d0 ??1?$TArray@PAUIStreamedCinematicManager@@@@UAE@XZ
// FUNCTION: SHH 0x101593c0 ?OnHeapSwitch@?$TArray@PAUIStreamedCinematicManager@@@@UAEXXZ
// FUNCTION: SHH 0x10159400 ?OnHeapReset@?$TArray@PAUIStreamedCinematicManager@@@@UAEXXZ
// FUNCTION: SHH 0x101594c0 ?Remove@?$TArray@PAUIStreamedCinematicManager@@@@QAE_NH@Z
// FUNCTION: SHH 0x10159530 ??$rtti_cast@UIObject@@@@YAPAUIObject@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101595a0 ??$rtti_cast@UIPickup@@@@YAPAUIPickup@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10159610 ??$rtti_cast@UIStatic@@@@YAPAUIStatic@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101596f0 ??0?$TArray@PAUTRefFile@@@@QAE@XZ
// FUNCTION: SHH 0x10159770 ??1?$TArray@PAUTRefFile@@@@UAE@XZ
// FUNCTION: SHH 0x10159860 ?OnHeapSwitch@?$TArray@PAUTRefFile@@@@UAEXXZ
// FUNCTION: SHH 0x101598a0 ?OnHeapReset@?$TArray@PAUTRefFile@@@@UAEXXZ
// FUNCTION: SHH 0x10159960 ??$ClearAndDelete@U?$TArray@PAUTRefFile@@@@@@YAXAAU?$TArray@PAUTRefFile@@@@@Z
// FUNCTION: SHH 0x10159cf0 ??$rtti_cast@UIWeapon@@@@YAPAUIWeapon@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10159d60 ??_G?$TArray@PAUICutscene@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10159da0 ??_E?$TArray@PAUIStreamedCinematicManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10159de0 ??_G?$TArray@PAUTRefFile@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10159e60 ?At@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEAAU?$IInstancePtr@UIObject@@@@H@Z
// FUNCTION: SHH 0x10159f50 ?At@?$TArray@PAUICutscene@@@@QAEAAPAUICutscene@@H@Z
// FUNCTION: SHH 0x1015a040 ?At@?$TArray@PAUIStreamedCinematicManager@@@@QAEAAPAUIStreamedCinematicManager@@H@Z
// FUNCTION: SHH 0x1015a130 ?Erase@?$TArray@PAUIStreamedCinematicManager@@@@QAEXPAPAUIStreamedCinematicManager@@0@Z
// FUNCTION: SHH 0x1015a300 ?Clear@?$TArray@PAUTRefFile@@@@QAEXXZ
// FUNCTION: SHH 0x1015a380 ?At@?$TArray@PAUTRefFile@@@@QAEAAPAUTRefFile@@H@Z

template THashString<unsigned int, 101>::~THashString();
template void THashString<unsigned int, 101>::AccumulateNames(TArray<char const*>&)const ;
template unsigned int THashString<unsigned int, 101>::HashKey(char const*)const ;
template void THashString<unsigned int, 101>::Clear();
template THashAllocator<unsigned int>::~THashAllocator();
template THashNode<unsigned int>* THashAllocator<unsigned int>::Free(THashNode<unsigned int>*);
template TArray<ICutscene*>::TArray();
template TArray<ICutscene*>::~TArray();
template void TArray<ICutscene*>::OnHeapSwitch();
template void TArray<ICutscene*>::OnHeapReset();
template TArray<IStreamedCinematicManager*>::~TArray();
template void TArray<IStreamedCinematicManager*>::OnHeapSwitch();
template void TArray<IStreamedCinematicManager*>::OnHeapReset();
template bool TArray<IStreamedCinematicManager*>::Remove(int);
template IObject* rtti_cast<IObject>(TRTTI*);
template IPickup* rtti_cast<IPickup>(TRTTI*);
template IStatic* rtti_cast<IStatic>(TRTTI*);
template TArray<TRefFile*>::TArray();
template TArray<TRefFile*>::~TArray();
template void TArray<TRefFile*>::OnHeapSwitch();
template void TArray<TRefFile*>::OnHeapReset();
template void ClearAndDelete<TArray<TRefFile*> >(TArray<TRefFile*>&);
template IWeapon* rtti_cast<IWeapon>(TRTTI*);
template IInstancePtr<IObject>& TArray<IInstancePtr<IObject> >::At(int);
template ICutscene*& TArray<ICutscene*>::At(int);
template IStreamedCinematicManager*& TArray<IStreamedCinematicManager*>::At(int);
template void TArray<IStreamedCinematicManager*>::Erase(IStreamedCinematicManager**, IStreamedCinematicManager**);
template void TArray<TRefFile*>::Clear();
template TRefFile*& TArray<TRefFile*>::At(int);
