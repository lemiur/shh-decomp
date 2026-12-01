#include "StdDynArray.hpp"
#include "SHV_BaseCharacter.h"
#include "StdRTTI.h"
#include "SHV_SmogCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

namespace scripting { struct TScriptCharacter; }
struct TRTTI;

// FUNCTION: SHH 0x109dbbe0 ??0?$TArray@PAUTScriptCharacter@scripting@@@@QAE@XZ
// FUNCTION: SHH 0x109dbc60 ??1?$TArray@PAUTScriptCharacter@scripting@@@@UAE@XZ
// FUNCTION: SHH 0x109dbd50 ?OnHeapSwitch@?$TArray@PAUTScriptCharacter@scripting@@@@UAEXXZ
// FUNCTION: SHH 0x109dbd90 ?OnHeapReset@?$TArray@PAUTScriptCharacter@scripting@@@@UAEXXZ
// FUNCTION: SHH 0x109dbe50 ?SetAllocLength@?$TArray@PAUTScriptCharacter@scripting@@@@QAEXH@Z
// FUNCTION: SHH 0x109dc000 ??$rtti_cast@Uchar_script_BaseCharacter@@@@YAPAUchar_script_BaseCharacter@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x109dc0b0 ?At@?$TArray@PAUTScriptCharacter@scripting@@@@QAEAAPAUTScriptCharacter@scripting@@H@Z
// FUNCTION: SHH 0x109dc1a0 ?Erase@?$TArray@PAUTScriptCharacter@scripting@@@@QAEXPAPAUTScriptCharacter@scripting@@0@Z
// FUNCTION: SHH 0x109dc280 ?Allocate@?$TArray@PAUTScriptCharacter@scripting@@@@CAPAPAUTScriptCharacter@scripting@@H@Z

template TArray<scripting::TScriptCharacter*>::TArray();
template TArray<scripting::TScriptCharacter*>::~TArray();
template void TArray<scripting::TScriptCharacter*>::OnHeapSwitch();
template void TArray<scripting::TScriptCharacter*>::OnHeapReset();
template void TArray<scripting::TScriptCharacter*>::SetAllocLength(int);
template char_script_BaseCharacter* rtti_cast<char_script_BaseCharacter>(TRTTI*);
template scripting::TScriptCharacter*& TArray<scripting::TScriptCharacter*>::At(int);
template void TArray<scripting::TScriptCharacter*>::Erase(scripting::TScriptCharacter**, scripting::TScriptCharacter**);
template scripting::TScriptCharacter** TArray<scripting::TScriptCharacter*>::Allocate(int);
// FUNCTION: SHH 0x109dc070 ??_E?$TArray@PAUTScriptCharacter@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109dc2d0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Smog@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Smog>::Construct();
