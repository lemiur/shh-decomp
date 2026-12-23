#ifndef RNDVISUALHINT_DEBUG_H
#define RNDVISUALHINT_DEBUG_H

#include "VisualHints/RndVisualHint.h"
#include "System/RndMemory.h"

template <class T> struct TResource;
struct TRndTexture;
struct TRndVisualHintP_Debug : public TRndVisualHint
{
private:
	bool m_WireFrame;
	bool m_NoTexture;
	bool m_NoLight;
	static TResource<TRndTexture> m_pWhiteTexture;
public:
	TRndVisualHintP_Debug();
	virtual ~TRndVisualHintP_Debug();
	static void Init();
	static void ShutDown();
	static TResource<TRndTexture>& GetDebugTexture();
	void SetWireFrame(bool w);
	bool IsWireFrame() { return m_WireFrame; }
	void SetNoTexture(bool t);
	bool IsNoTexture() { return m_NoTexture; }
	void SetNoLight(bool l);
	bool IsNoLight() { return m_NoLight; }
};

inline void TRndVisualHintP_Debug::SetWireFrame(bool w) { m_WireFrame = w; }
inline void TRndVisualHintP_Debug::SetNoTexture(bool t) { m_NoTexture = t; }
inline void TRndVisualHintP_Debug::SetNoLight(bool l) { m_NoLight = l; }

struct TRndVisualHintT_Debug : public TRndVisualHintP_Debug
{
	TRndVisualHintT_Debug() { m_lifespan = RND_VISUALHINTLIFE_TEMPORARY; }
	virtual ~TRndVisualHintT_Debug() {}
	static void* operator new(size_t size) { return TRndStackPool::Push(size, RND_MEM_ALIGN_16); }
	static void operator delete(void*) {} // FUNCTION: SHH 0x1115b360
};

#endif
