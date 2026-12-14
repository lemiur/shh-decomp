#include "StdMatrixList.h"

TParticlePool<TMatrix4List::TMatrix4Data> TMatrix4List::s_FixedMatrix4PoolMgr;
TMatrix4List::TMatrix4Data* TMatrix4List::s_pFixedMatrix4Pool = 0;
int TMatrix4List::s_nFixedMatrix4Count = 0;
int TMatrix4List::s_nPeakUsed = 0;
int TMatrix4List::s_nActive = 0;
