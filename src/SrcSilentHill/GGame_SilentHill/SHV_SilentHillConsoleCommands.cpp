#include "StdDynArray.hpp"

struct TDialogueTreeResponse;

// FUNCTION: SHH 0x10df73c0 ?Reset@?$TArray@PAUTDialogueTreeResponse@@@@QAEXXZ
// FUNCTION: SHH 0x10df7500 ??$Add@PBQAUTDialogueTreeResponse@@@?$TArray@PAUTDialogueTreeResponse@@@@QAEXPBQAUTDialogueTreeResponse@@0@Z

template void TArray<TDialogueTreeResponse*>::Reset();
template void TArray<TDialogueTreeResponse*>::Add<TDialogueTreeResponse* const*>(TDialogueTreeResponse* const*, TDialogueTreeResponse* const*);
// FUNCTION: SHH 0x10df7470 ?Add@?$TArray@PAUTDialogueTreeResponse@@@@QAEXABU1@@Z
template void TArray<TDialogueTreeResponse*>::Add(TArray<TDialogueTreeResponse*> const&);
// FUNCTION: SHH 0x10df7270 ??4?$TArray@PAUTDialogueTreeResponse@@@@QAEAAU0@ABU0@@Z
template TArray<TDialogueTreeResponse*>& TArray<TDialogueTreeResponse*>::operator=(TArray<TDialogueTreeResponse*> const&);

#include "SHV_DialogueTreeSystem.h"
#include "StdRTTI.h"

// FUNCTION: SHH 0x10df7350 ??$rtti_cast@UIDialogueTree@@@@YAPAUIDialogueTree@@PAUTRTTI@@@Z
template IDialogueTree* rtti_cast<IDialogueTree>(TRTTI*);

#include "SHV_SilentHillConsoleCommands.h"
#include "../../SrcCore/GCore/GOPhysics.h"

bool TConsoleCommandPhysicsSnapshot::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6350
{
	return physics::debug::SnapshotWorld();
}

bool TConsoleCommandCreateMapScreenshots::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6370
{
	return true;
}
