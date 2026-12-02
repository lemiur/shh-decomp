#include "StdDynArray.hpp"
#include "SHV_CamComGrapple.h"
#include "StdRTTI.h"
#include "SHV_CamComAlignedMelee.h"
struct TRTTI;

namespace scripting { struct TScriptCharacter; }

// FUNCTION: SHH 0x10de3840 ?Add@?$TArray@PAUTScriptCharacter@scripting@@@@QAEHABQAUTScriptCharacter@scripting@@@Z
// FUNCTION: SHH 0x10de3e80 ?Expand@?$TArray@PAUTScriptCharacter@scripting@@@@AAEXH@Z
// FUNCTION: SHH 0x10de3f20 ?MoveToNewBuffer@?$TArray@PAUTScriptCharacter@scripting@@@@AAEXXZ

template int TArray<scripting::TScriptCharacter*>::Add(scripting::TScriptCharacter* const&);
template void TArray<scripting::TScriptCharacter*>::Expand(int);
template void TArray<scripting::TScriptCharacter*>::MoveToNewBuffer();

// FUNCTION: SHH 0x10de3bd0 ??$rtti_cast@UTCamComGrapple@@@@YAPAUTCamComGrapple@@PAUTRTTI@@@Z
template TCamComGrapple* rtti_cast<TCamComGrapple>(TRTTI*);
// FUNCTION: SHH 0x10de3c40 ??$rtti_cast@UTCamComAlignedMelee@@@@YAPAUTCamComAlignedMelee@@PAUTRTTI@@@Z
template TCamComAlignedMelee* rtti_cast<TCamComAlignedMelee>(TRTTI*);
