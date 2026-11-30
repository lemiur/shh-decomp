#include "StdEmotion.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"

struct TEmotionSystem_Expression;
struct TEmotionSystem_FacialSequence;
struct TEmotionSystem_FacialMood;
struct TEmotionSystem_Pose;
struct TXMLPropertyFormatter;

// FUNCTION: SHH 0x10879d90 ??0?$TArray@UTEmotionSystem_Expression@@@@QAE@XZ
// FUNCTION: SHH 0x10879ff0 ?OnHeapSwitch@?$TArray@UTEmotionSystem_Expression@@@@UAEXXZ
// FUNCTION: SHH 0x1087b400 ?At@?$TArray@UTEmotionSystem_FacialMood@@@@QAEAAUTEmotionSystem_FacialMood@@H@Z
// FUNCTION: SHH 0x1087bfc0 ?Expand@?$TArray@UTEmotionSystem_Expression@@@@AAEXH@Z
// FUNCTION: SHH 0x1087c060 ?MoveToNewBuffer@?$TArray@UTEmotionSystem_Expression@@@@AAEXXZ
// FUNCTION: SHH 0x1087c140 ??$Add@PBUTEmotionSystem_Expression@@@?$TArray@UTEmotionSystem_Expression@@@@QAEXPBUTEmotionSystem_Expression@@0@Z
// FUNCTION: SHH 0x1087c9f0 ?Allocate@?$TArray@UTEmotionSystem_Expression@@@@CAPAUTEmotionSystem_Expression@@H@Z
// FUNCTION: SHH 0x1087cad0 ?Reset@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXXZ
// FUNCTION: SHH 0x1087cb90 ??$Destroy@PAUTEmotionSystem_FacialSequence@@@opt@@YAXPAUTEmotionSystem_FacialSequence@@0@Z
// FUNCTION: SHH 0x1087cc40 ??1?$TArray@UTEmotionSystem_Pose@@@@UAE@XZ
// FUNCTION: SHH 0x1087cd50 ?OnHeapSwitch@?$TArray@UTEmotionSystem_Pose@@@@UAEXXZ
// FUNCTION: SHH 0x1087cd90 ?OnHeapReset@?$TArray@UTEmotionSystem_Pose@@@@UAEXXZ
// FUNCTION: SHH 0x1087ce70 ??_G?$TArray@UTEmotionSystem_Pose@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1087cf40 ?Add@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEHABUTEmotionSystem_FacialSequence@@@Z
// FUNCTION: SHH 0x1087d210 ??0?$TArray@UTEmotionSystem_Pose@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1087d2e0 ?Erase@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXPAUTEmotionSystem_FacialSequence@@0@Z
// FUNCTION: SHH 0x1087d3f0 ?SetAllocLength@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXH@Z
// FUNCTION: SHH 0x1087d560 ?Expand@?$TArray@UTEmotionSystem_FacialSequence@@@@AAEXH@Z
// FUNCTION: SHH 0x1087d7c0 ?Add@?$TArray@UTEmotionSystem_FacialMood@@@@QAEHABUTEmotionSystem_FacialMood@@@Z
// FUNCTION: SHH 0x1087db20 ??0?$TArray@UTEmotionSystem_Expression@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1087dcf0 ?SetAllocLength@?$TArray@UTEmotionSystem_FacialMood@@@@QAEXH@Z
// FUNCTION: SHH 0x1087de70 ?Expand@?$TArray@UTEmotionSystem_FacialMood@@@@AAEXH@Z
// FUNCTION: SHH 0x1087e660 ??0?$TArray@UTEmotionSystem_Pose@@@@QAE@XZ
// FUNCTION: SHH 0x1087eda0 ?At@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEAAUTEmotionSystem_FacialSequence@@H@Z
// FUNCTION: SHH 0x108800f0 ?SetLength@?$TArray@UTEmotionSystem_Expression@@@@QAEXHABUTEmotionSystem_Expression@@@Z
// FUNCTION: SHH 0x10880200 ?SetLength@?$TArray@UTEmotionSystem_Pose@@@@QAEXHABUTEmotionSystem_Pose@@@Z
// FUNCTION: SHH 0x10880310 ?SetLength@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXHABUTEmotionSystem_FacialSequence@@@Z
// FUNCTION: SHH 0x10880490 ?SetLength@?$TArray@UTEmotionSystem_FacialMood@@@@QAEXHABUTEmotionSystem_FacialMood@@@Z
// FUNCTION: SHH 0x108805e0 ?At@?$TArray@UTEmotionSystem_Expression@@@@QAEAAUTEmotionSystem_Expression@@H@Z
// FUNCTION: SHH 0x108806d0 ?At@?$TArray@UTEmotionSystem_Pose@@@@QAEAAUTEmotionSystem_Pose@@H@Z
// FUNCTION: SHH 0x108807c0 ?Add@?$TArray@UTEmotionSystem_Pose@@@@QAEHABUTEmotionSystem_Pose@@@Z
// FUNCTION: SHH 0x10880930 ?Erase@?$TArray@UTEmotionSystem_Pose@@@@QAEXPAUTEmotionSystem_Pose@@0@Z
// FUNCTION: SHH 0x10880a40 ?SetAllocLength@?$TArray@UTEmotionSystem_Pose@@@@QAEXH@Z
// FUNCTION: SHH 0x10880c80 ?Expand@?$TArray@UTEmotionSystem_Pose@@@@AAEXH@Z
// FUNCTION: SHH 0x10881030 ?Allocate@?$TArray@UTEmotionSystem_Pose@@@@CAPAUTEmotionSystem_Pose@@H@Z
// FUNCTION: SHH 0x10881080 ?MoveToNewBuffer@?$TArray@UTEmotionSystem_Pose@@@@AAEXXZ
// FUNCTION: SHH 0x10881160 ??$Add@PBG@?$TArray@G@@QAEXPBG0@Z
// FUNCTION: SHH 0x108811a0 ?Allocate@?$TArray@UTEmotionSystem_FacialSequence@@@@CAPAUTEmotionSystem_FacialSequence@@H@Z
// FUNCTION: SHH 0x108811f0 ?MoveToNewBuffer@?$TArray@UTEmotionSystem_FacialSequence@@@@AAEXXZ
// FUNCTION: SHH 0x10881270 ??$Add@PBUTEmotionSystem_FacialSequence@@@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXPBUTEmotionSystem_FacialSequence@@0@Z
// FUNCTION: SHH 0x108813b0 ?Allocate@?$TArray@UTEmotionSystem_FacialMood@@@@CAPAUTEmotionSystem_FacialMood@@H@Z
// FUNCTION: SHH 0x10881400 ?MoveToNewBuffer@?$TArray@UTEmotionSystem_FacialMood@@@@AAEXXZ
// FUNCTION: SHH 0x10881480 ??$Add@PBUTEmotionSystem_FacialMood@@@?$TArray@UTEmotionSystem_FacialMood@@@@QAEXPBUTEmotionSystem_FacialMood@@0@Z
// FUNCTION: SHH 0x108818d0 ?Reset@?$TArray@UTEmotionSystem_Pose@@@@QAEXXZ
// FUNCTION: SHH 0x108819a0 ??$Add@PBUTEmotionSystem_Pose@@@?$TArray@UTEmotionSystem_Pose@@@@QAEXPBUTEmotionSystem_Pose@@0@Z
// FUNCTION: SHH 0x108819e0 ?Add@?$TArray@G@@QAEHABG@Z
// FUNCTION: SHH 0x10882080 ?Expand@?$TArray@G@@AAEXH@Z
// FUNCTION: SHH 0x10882120 ?Allocate@?$TArray@G@@CAPAGH@Z
// FUNCTION: SHH 0x10882350 ??0?$TArray@UTEmotionSystem_FacialSequence@@@@QAE@XZ
// FUNCTION: SHH 0x108823d0 ??1?$TArray@UTEmotionSystem_FacialSequence@@@@UAE@XZ
// FUNCTION: SHH 0x108824d0 ?OnHeapSwitch@?$TArray@UTEmotionSystem_FacialSequence@@@@UAEXXZ
// FUNCTION: SHH 0x10882510 ?OnHeapReset@?$TArray@UTEmotionSystem_FacialSequence@@@@UAEXXZ
// FUNCTION: SHH 0x108825e0 ??0?$TArray@UTEmotionSystem_FacialMood@@@@QAE@XZ
// FUNCTION: SHH 0x10882660 ?OnHeapSwitch@?$TArray@UTEmotionSystem_FacialMood@@@@UAEXXZ
// FUNCTION: SHH 0x10882770 ??_E?$TArray@UTEmotionSystem_FacialSequence@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108827b0 ??_G?$TArray@UTEmotionSystem_FacialMood@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108827f0 ??1?$TArray@UTEmotionSystem_FacialMood@@@@UAE@XZ

template TArray<TEmotionSystem_Expression>::TArray();
template void TArray<TEmotionSystem_Expression>::OnHeapSwitch();
template TEmotionSystem_FacialMood& TArray<TEmotionSystem_FacialMood>::At(int);
template void TArray<TEmotionSystem_Expression>::Expand(int);
template void TArray<TEmotionSystem_Expression>::MoveToNewBuffer();
template void TArray<TEmotionSystem_Expression>::Add<TEmotionSystem_Expression const*>(TEmotionSystem_Expression const*, TEmotionSystem_Expression const*);
template TEmotionSystem_Expression* TArray<TEmotionSystem_Expression>::Allocate(int);
template void TArray<TEmotionSystem_FacialSequence>::Reset();
template void opt::Destroy<TEmotionSystem_FacialSequence*>(TEmotionSystem_FacialSequence*, TEmotionSystem_FacialSequence*);
template TArray<TEmotionSystem_Pose>::~TArray();
template void TArray<TEmotionSystem_Pose>::OnHeapSwitch();
template void TArray<TEmotionSystem_Pose>::OnHeapReset();
template int TArray<TEmotionSystem_FacialSequence>::Add(TEmotionSystem_FacialSequence const&);
template TArray<TEmotionSystem_Pose>::TArray(TArray<TEmotionSystem_Pose> const&);
template void TArray<TEmotionSystem_FacialSequence>::Erase(TEmotionSystem_FacialSequence*, TEmotionSystem_FacialSequence*);
template void TArray<TEmotionSystem_FacialSequence>::SetAllocLength(int);
template void TArray<TEmotionSystem_FacialSequence>::Expand(int);
template int TArray<TEmotionSystem_FacialMood>::Add(TEmotionSystem_FacialMood const&);
template TArray<TEmotionSystem_Expression>::TArray(TArray<TEmotionSystem_Expression> const&);
template void TArray<TEmotionSystem_FacialMood>::SetAllocLength(int);
template void TArray<TEmotionSystem_FacialMood>::Expand(int);
template TArray<TEmotionSystem_Pose>::TArray();
template TEmotionSystem_FacialSequence& TArray<TEmotionSystem_FacialSequence>::At(int);
template void TArray<TEmotionSystem_Expression>::SetLength(int, TEmotionSystem_Expression const&);
template void TArray<TEmotionSystem_Pose>::SetLength(int, TEmotionSystem_Pose const&);
template void TArray<TEmotionSystem_FacialSequence>::SetLength(int, TEmotionSystem_FacialSequence const&);
template void TArray<TEmotionSystem_FacialMood>::SetLength(int, TEmotionSystem_FacialMood const&);
template TEmotionSystem_Expression& TArray<TEmotionSystem_Expression>::At(int);
template TEmotionSystem_Pose& TArray<TEmotionSystem_Pose>::At(int);
template int TArray<TEmotionSystem_Pose>::Add(TEmotionSystem_Pose const&);
template void TArray<TEmotionSystem_Pose>::Erase(TEmotionSystem_Pose*, TEmotionSystem_Pose*);
template void TArray<TEmotionSystem_Pose>::SetAllocLength(int);
template void TArray<TEmotionSystem_Pose>::Expand(int);
template TEmotionSystem_Pose* TArray<TEmotionSystem_Pose>::Allocate(int);
template void TArray<TEmotionSystem_Pose>::MoveToNewBuffer();
template void TArray<unsigned short>::Add<unsigned short const*>(unsigned short const*, unsigned short const*);
template TEmotionSystem_FacialSequence* TArray<TEmotionSystem_FacialSequence>::Allocate(int);
template void TArray<TEmotionSystem_FacialSequence>::MoveToNewBuffer();
template void TArray<TEmotionSystem_FacialSequence>::Add<TEmotionSystem_FacialSequence const*>(TEmotionSystem_FacialSequence const*, TEmotionSystem_FacialSequence const*);
template TEmotionSystem_FacialMood* TArray<TEmotionSystem_FacialMood>::Allocate(int);
template void TArray<TEmotionSystem_FacialMood>::MoveToNewBuffer();
template void TArray<TEmotionSystem_FacialMood>::Add<TEmotionSystem_FacialMood const*>(TEmotionSystem_FacialMood const*, TEmotionSystem_FacialMood const*);
template void TArray<TEmotionSystem_Pose>::Reset();
template void TArray<TEmotionSystem_Pose>::Add<TEmotionSystem_Pose const*>(TEmotionSystem_Pose const*, TEmotionSystem_Pose const*);
template int TArray<unsigned short>::Add(unsigned short const&);
template void TArray<unsigned short>::Expand(int);
template unsigned short* TArray<unsigned short>::Allocate(int);
template TArray<TEmotionSystem_FacialSequence>::TArray();
template TArray<TEmotionSystem_FacialSequence>::~TArray();
template void TArray<TEmotionSystem_FacialSequence>::OnHeapSwitch();
template void TArray<TEmotionSystem_FacialSequence>::OnHeapReset();
template TArray<TEmotionSystem_FacialMood>::TArray();
template void TArray<TEmotionSystem_FacialMood>::OnHeapSwitch();
template TArray<TEmotionSystem_FacialMood>::~TArray();
// FUNCTION: SHH 0x1087b0a0 ?Add@?$TArray@UTEmotionSystem_Expression@@@@QAEXABU1@@Z
template void TArray<TEmotionSystem_Expression>::Add(TArray<TEmotionSystem_Expression> const&);
// FUNCTION: SHH 0x1087ca40 ?Add@?$TArray@G@@QAEXABU1@@Z
template void TArray<unsigned short>::Add(TArray<unsigned short> const&);
// FUNCTION: SHH 0x1087ceb0 ?Add@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXABU1@@Z
template void TArray<TEmotionSystem_FacialSequence>::Add(TArray<TEmotionSystem_FacialSequence> const&);
// FUNCTION: SHH 0x1087d720 ?Add@?$TArray@UTEmotionSystem_FacialMood@@@@QAEXABU1@@Z
template void TArray<TEmotionSystem_FacialMood>::Add(TArray<TEmotionSystem_FacialMood> const&);
// FUNCTION: SHH 0x10880fa0 ?Add@?$TArray@UTEmotionSystem_Pose@@@@QAEXABU1@@Z
template void TArray<TEmotionSystem_Pose>::Add(TArray<TEmotionSystem_Pose> const&);
// FUNCTION: SHH 0x1087c180 ??4?$TArray@UTEmotionSystem_FacialSequence@@@@QAEAAU0@ABU0@@Z
template TArray<TEmotionSystem_FacialSequence>& TArray<TEmotionSystem_FacialSequence>::operator=(TArray<TEmotionSystem_FacialSequence> const&);
// FUNCTION: SHH 0x10880ec0 ??4?$TArray@UTEmotionSystem_Pose@@@@QAEAAU0@ABU0@@Z
template TArray<TEmotionSystem_Pose>& TArray<TEmotionSystem_Pose>::operator=(TArray<TEmotionSystem_Pose> const&);
