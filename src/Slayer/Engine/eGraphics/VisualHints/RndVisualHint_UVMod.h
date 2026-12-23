#ifndef RNDVISUALHINT_UVMOD_H
#define RNDVISUALHINT_UVMOD_H

#include "VisualHints/RndVisualHint.h"
#include "../../../Standard/StdMathVector.h"
#include "../../../Standard/StdMathMatrix.h"
#include "System/RndMemory.h"
struct TVector2;
// Texture-coordinate transforms for up to four UV channels, two rows each; m_bUsed marks the channels set.
struct TRndVisualHint_UVMod : public TRndVisualHint
{
RND_PRIVATE:
	TVector4 m_uvMod[8];
	bool m_bUsed[4];
	void Init(const TVector4* input)
	{
		m_type = RND_VISUALHINT_UVMOD;
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
		unsigned int i;
		for (i = 0; i < 8; ++i)
			m_uvMod[i] = input[i];
		for (i = 0; i < 4; ++i)
			m_bUsed[i] = true;
	}
public:
	TRndVisualHint_UVMod(const TMatrix3& mtx, const unsigned int channel)
	{
		m_type = RND_VISUALHINT_UVMOD;
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
		m_uvMod[channel * 2] = TVector4(mtx.rx.x, mtx.ry.x, mtx.rz.x, 0.0f);
		m_uvMod[channel * 2 + 1] = TVector4(mtx.rx.y, mtx.ry.y, mtx.rz.y, 0.0f);
		m_bUsed[channel] = true;
	}
	TRndVisualHint_UVMod(const TVector2& translation, const unsigned int channel) // FUNCTION: SHH 0x103d9000
	{
		m_type = RND_VISUALHINT_UVMOD;
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
		m_uvMod[channel * 2] = TVector4(1.0f, 0.0f, translation.x, 0.0f);
		m_uvMod[channel * 2 + 1] = TVector4(0.0f, 1.0f, translation.y, 0.0f);
		m_bUsed[channel] = true;
	}
	TRndVisualHint_UVMod(const TMatrix3*);
	TRndVisualHint_UVMod(const TVector2*);
	TRndVisualHint_UVMod();
	TRndVisualHint_UVMod(TRndVisualHint_UVMod* pHint)
	{
		Init(pHint->m_uvMod);
		for (unsigned int i = 0; i < 4; ++i)
			m_bUsed[i] = pHint->m_bUsed[i];
	}
	virtual ~TRndVisualHint_UVMod() {}
	static void* operator new(unsigned int size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void* ptr) {}
RND_PROTECTED:
	virtual TRndVisualHint* Duplicate()
	{
		TRndVisualHint_UVMod* pRet = new TRndVisualHint_UVMod(this);
		return pRet;
	}
};

#endif
