#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "StdDynArray.hpp"
#include "SHV_SepulcherCharacter.h"
#include "StdRTTI.h"
#include "SHV_AlexCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

struct TScrWatch;
struct TRTTI;

// FUNCTION: SHH 0x108cf340 ?Add@?$TArray@UTScrWatch@@@@QAEHABUTScrWatch@@@Z
// FUNCTION: SHH 0x108cf4c0 ??$rtti_cast@Uchar_script_Sepulcher@@@@YAPAUchar_script_Sepulcher@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x108cf530 ?Expand@?$TArray@UTScrWatch@@@@AAEXH@Z
// FUNCTION: SHH 0x108cf5d0 ?MoveToNewBuffer@?$TArray@UTScrWatch@@@@AAEXXZ
// FUNCTION: SHH 0x108cf6c0 ?SetAllocLength@?$TArray@UTScrWatch@@@@QAEXH@Z
// FUNCTION: SHH 0x108cf910 ?Allocate@?$TArray@UTScrWatch@@@@CAPAUTScrWatch@@H@Z
// FUNCTION: SHH 0x108cf960 ?Erase@?$TArray@UTScrWatch@@@@QAEXPAUTScrWatch@@0@Z

template int TArray<TScrWatch>::Add(TScrWatch const&);
template char_script_Sepulcher* rtti_cast<char_script_Sepulcher>(TRTTI*);
template void TArray<TScrWatch>::Expand(int);
template void TArray<TScrWatch>::MoveToNewBuffer();
template void TArray<TScrWatch>::SetAllocLength(int);
template TScrWatch* TArray<TScrWatch>::Allocate(int);
template void TArray<TScrWatch>::Erase(TScrWatch*, TScrWatch*);
