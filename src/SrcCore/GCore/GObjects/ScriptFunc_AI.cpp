#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "ICharacter.h"
#include "../../GScriptCore/ScriptCharacter.h"

struct TAIBranch;
struct IPartnerManager;

// FUNCTION: SHH 0x105a10d0 ?Add@?$TArray@PAUTAIBranch@@@@QAEHABQAUTAIBranch@@@Z
// FUNCTION: SHH 0x105a1230 ?At@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QBEABU?$IInstancePtr@UICharacter@@@@H@Z
// FUNCTION: SHH 0x105a1440 ?At@?$TArray@UTSequenceMapping@scripting@@@@QBEABUTSequenceMapping@scripting@@H@Z
// FUNCTION: SHH 0x105a1530 ?Expand@?$TArray@PAUTAIBranch@@@@AAEXH@Z
// FUNCTION: SHH 0x105a15d0 ?MoveToNewBuffer@?$TArray@PAUTAIBranch@@@@AAEXXZ
// FUNCTION: SHH 0x105a1680 ?At@?$TArray@PAUIPartnerManager@@@@QBEABQAUIPartnerManager@@H@Z
// FUNCTION: SHH 0x105a1a10 ?SetAllocLength@?$TArray@PAUTAIBranch@@@@QAEXH@Z
// FUNCTION: SHH 0x105a1bc0 ?Allocate@?$TArray@PAUTAIBranch@@@@CAPAPAUTAIBranch@@H@Z
// FUNCTION: SHH 0x105a1d70 ?Erase@?$TArray@PAUTAIBranch@@@@QAEXPAPAUTAIBranch@@0@Z

template int TArray<TAIBranch*>::Add(TAIBranch* const&);
template IInstancePtr<ICharacter> const& TArray<IInstancePtr<ICharacter> >::At(int)const ;
template scripting::TSequenceMapping const& TArray<scripting::TSequenceMapping>::At(int)const ;
template void TArray<TAIBranch*>::Expand(int);
template void TArray<TAIBranch*>::MoveToNewBuffer();
template IPartnerManager* const& TArray<IPartnerManager*>::At(int)const ;
template void TArray<TAIBranch*>::SetAllocLength(int);
template TAIBranch** TArray<TAIBranch*>::Allocate(int);
template void TArray<TAIBranch*>::Erase(TAIBranch**, TAIBranch**);
