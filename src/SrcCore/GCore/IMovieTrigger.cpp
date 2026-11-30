#include "../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "IMovieTrigger.h"
struct TMovieMesh;

// FUNCTION: SHH 0x10378050 ??0?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAE@XZ
// FUNCTION: SHH 0x103780d0 ??1?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAE@XZ
// FUNCTION: SHH 0x103781d0 ?Clear@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXXZ
// FUNCTION: SHH 0x10378260 ?OnHeapSwitch@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAEXXZ
// FUNCTION: SHH 0x103782a0 ?OnHeapReset@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAEXXZ
// FUNCTION: SHH 0x10378680 ?At@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEAAUTLineEntry@TMovieSubtitleManager@@H@Z
// FUNCTION: SHH 0x10378770 ??$Destroy@PAUTLineEntry@TMovieSubtitleManager@@@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@0@Z

template TArray<TMovieSubtitleManager::TLineEntry>::TArray();
template TArray<TMovieSubtitleManager::TLineEntry>::~TArray();
template void TArray<TMovieSubtitleManager::TLineEntry>::Clear();
template void TArray<TMovieSubtitleManager::TLineEntry>::OnHeapSwitch();
template void TArray<TMovieSubtitleManager::TLineEntry>::OnHeapReset();
template TMovieSubtitleManager::TLineEntry& TArray<TMovieSubtitleManager::TLineEntry>::At(int);
template void opt::Destroy<TMovieSubtitleManager::TLineEntry*>(TMovieSubtitleManager::TLineEntry*, TMovieSubtitleManager::TLineEntry*);
// FUNCTION: SHH 0x10378370 ??0?$TArray@UTMovieMesh@@@@QAE@XZ
template TArray<TMovieMesh>::TArray();
// FUNCTION: SHH 0x103783f0 ??1?$TArray@UTMovieMesh@@@@UAE@XZ
template TArray<TMovieMesh>::~TArray();
// FUNCTION: SHH 0x103784f0 ?OnHeapSwitch@?$TArray@UTMovieMesh@@@@UAEXXZ
template void TArray<TMovieMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x10378530 ?OnHeapReset@?$TArray@UTMovieMesh@@@@UAEXXZ
template void TArray<TMovieMesh>::OnHeapReset();
// FUNCTION: SHH 0x103787e0 ?At@?$TArray@UTMovieMesh@@@@QAEAAUTMovieMesh@@H@Z
template TMovieMesh& TArray<TMovieMesh>::At(int);
// FUNCTION: SHH 0x103788d0 ??$Destroy@PAUTMovieMesh@@@opt@@YAXPAUTMovieMesh@@0@Z
template void opt::Destroy<TMovieMesh*>(TMovieMesh*, TMovieMesh*);
// FUNCTION: SHH 0x10379910 ?SetLength@?$TArray@UTMovieMesh@@@@QAEXHABUTMovieMesh@@@Z
template void TArray<TMovieMesh>::SetLength(int, TMovieMesh const&);
// FUNCTION: SHH 0x10379a50 ?Add@?$TArray@UTMovieMesh@@@@QAEHABUTMovieMesh@@@Z
template int TArray<TMovieMesh>::Add(TMovieMesh const&);
// FUNCTION: SHH 0x10379ca0 ?Remove@?$TArray@UTMovieMesh@@@@QAE_NH@Z
template bool TArray<TMovieMesh>::Remove(int);
// FUNCTION: SHH 0x10379e50 ?Erase@?$TArray@UTMovieMesh@@@@QAEXPAUTMovieMesh@@0@Z
template void TArray<TMovieMesh>::Erase(TMovieMesh*, TMovieMesh*);
// FUNCTION: SHH 0x10379f40 ?Expand@?$TArray@UTMovieMesh@@@@AAEXH@Z
template void TArray<TMovieMesh>::Expand(int);
// FUNCTION: SHH 0x10379fe0 ?MoveToNewBuffer@?$TArray@UTMovieMesh@@@@AAEXXZ
template void TArray<TMovieMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x1037a060 ?SetAllocLength@?$TArray@UTMovieMesh@@@@QAEXH@Z
template void TArray<TMovieMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x1037a1d0 ?Allocate@?$TArray@UTMovieMesh@@@@CAPAUTMovieMesh@@H@Z
template TMovieMesh* TArray<TMovieMesh>::Allocate(int);
// FUNCTION: SHH 0x10378640 ??_E?$TArray@UTMovieMesh@@@@UAEPAXI@Z
