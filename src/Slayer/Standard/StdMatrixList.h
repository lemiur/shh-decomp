#ifndef STDMATRIXLIST_H
#define STDMATRIXLIST_H

#include "StdMathMatrix.h"
#include "StdList.h"

struct TMatrix4List
{
	struct TMatrix4Data
{
		TMatrix4 m_tmMatrix;
		int m_nNextIndex;
		TMatrix4Data* Next() { if (m_nNextIndex > s_nFixedMatrix4Count - 1) return 0; return s_pFixedMatrix4Pool + m_nNextIndex; }
		void SetNextIndex(int nNext) { m_nNextIndex = nNext; }
		TMatrix4& GetMatrix() { return m_tmMatrix; }


	};
	static TParticlePool<TMatrix4List::TMatrix4Data> s_FixedMatrix4PoolMgr;
	static TMatrix4List::TMatrix4Data* s_pFixedMatrix4Pool;
	static int s_nFixedMatrix4Count;
	static int s_nPeakUsed;
	static int s_nActive;
	static TParticlePool<TMatrix4List::TMatrix4Data>* GetPoolPointerMgr() { return &s_FixedMatrix4PoolMgr; }
	static bool InitPool(unsigned short nQty);
	static void DeinitPool();
	static TMatrix4List::TMatrix4Data* AllocMatrix();
	static TMatrix4List::TMatrix4Data* FreeMatrix(TMatrix4List::TMatrix4Data* pMatrix) { return s_FixedMatrix4PoolMgr.Free(pMatrix); }
	static int GetMax() { return s_nFixedMatrix4Count; }
	static int GetPeak();
	static int GetActive();
};


















inline bool TMatrix4List::InitPool(unsigned short nQty)
{
	s_nFixedMatrix4Count = nQty;
	s_FixedMatrix4PoolMgr.Init(nQty);
	s_nPeakUsed = 0;
	s_pFixedMatrix4Pool = GetPoolPointerMgr()->GetMasterList();
	return true;
}

#endif
