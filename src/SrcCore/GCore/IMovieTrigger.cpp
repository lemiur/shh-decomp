#include "../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"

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
