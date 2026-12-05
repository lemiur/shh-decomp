#ifndef RNDVISUALHINT_UVMOD_H
#define RNDVISUALHINT_UVMOD_H

#include "RndVisualHint.h"
#include "../../../Standard/StdMathVector.h"
#include "../system/RndMemory.h"

struct TMatrix3;
struct TVector2;

// Texture-coordinate transforms for up to four UV channels, two rows each; m_bUsed marks the channels set.
struct TRndVisualHint_UVMod : public TRndVisualHint
{
	TVector4 m_uvMod[8];
	bool m_bUsed[4];
	void Init(const TVector4* input);
	TRndVisualHint_UVMod(const TMatrix3& mtx, const unsigned int channel);
	TRndVisualHint_UVMod(const TVector2& translation, const unsigned int channel);
	TRndVisualHint_UVMod(const TMatrix3*);
	TRndVisualHint_UVMod(const TVector2*);
	TRndVisualHint_UVMod();
	TRndVisualHint_UVMod(TRndVisualHint_UVMod* pHint);
	virtual ~TRndVisualHint_UVMod();
	static void* operator new(unsigned int size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void* ptr) {}
	virtual TRndVisualHint* Duplicate();
};

#endif
