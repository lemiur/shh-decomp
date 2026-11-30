#include "StdDynArray.hpp"

struct ICutscene;
struct IStreamedCinematicManager;

// FUNCTION: SHH 0x1075b080 ?Clear@?$TArray@PAUICutscene@@@@QAEXXZ
// FUNCTION: SHH 0x1075b190 ?Add@?$TArray@PAUICutscene@@@@QAEHABQAUICutscene@@@Z
// FUNCTION: SHH 0x1075b2f0 ?Contains@?$TArray@PAUIStreamedCinematicManager@@@@QBE_NABQAUIStreamedCinematicManager@@@Z
// FUNCTION: SHH 0x1075bc80 ?Expand@?$TArray@PAUICutscene@@@@AAEXH@Z
// FUNCTION: SHH 0x1075bd20 ?MoveToNewBuffer@?$TArray@PAUICutscene@@@@AAEXXZ
// FUNCTION: SHH 0x1075bdd0 ??$Add@PBQAUICutscene@@@?$TArray@PAUICutscene@@@@QAEXPBQAUICutscene@@0@Z
// FUNCTION: SHH 0x1075be10 ?Idx@?$TArray@PAUIStreamedCinematicManager@@@@QBEHABQAUIStreamedCinematicManager@@@Z
// FUNCTION: SHH 0x1075c5c0 ?SetAllocLength@?$TArray@PAUICutscene@@@@QAEXH@Z
// FUNCTION: SHH 0x1075c770 ?Allocate@?$TArray@PAUICutscene@@@@CAPAPAUICutscene@@H@Z
// FUNCTION: SHH 0x1075ca70 ?Erase@?$TArray@PAUICutscene@@@@QAEXPAPAUICutscene@@0@Z

template void TArray<ICutscene*>::Clear();
template int TArray<ICutscene*>::Add(ICutscene* const&);
template bool TArray<IStreamedCinematicManager*>::Contains(IStreamedCinematicManager* const&)const ;
template void TArray<ICutscene*>::Expand(int);
template void TArray<ICutscene*>::MoveToNewBuffer();
template void TArray<ICutscene*>::Add<ICutscene* const*>(ICutscene* const*, ICutscene* const*);
template int TArray<IStreamedCinematicManager*>::Idx(IStreamedCinematicManager* const&)const ;
template void TArray<ICutscene*>::SetAllocLength(int);
template ICutscene** TArray<ICutscene*>::Allocate(int);
template void TArray<ICutscene*>::Erase(ICutscene**, ICutscene**);
// FUNCTION: SHH 0x1075b100 ?Add@?$TArray@PAUICutscene@@@@QAEXABU1@@Z
template void TArray<ICutscene*>::Add(TArray<ICutscene*> const&);
