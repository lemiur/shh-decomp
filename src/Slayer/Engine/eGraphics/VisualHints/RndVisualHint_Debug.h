#ifndef RNDVISUALHINT_DEBUG_H
#define RNDVISUALHINT_DEBUG_H

#include "RndVisualHint.h"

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
	bool IsWireFrame();
	void SetNoTexture(bool t);
	bool IsNoTexture();
	void SetNoLight(bool l);
	bool IsNoLight();
};

#endif
