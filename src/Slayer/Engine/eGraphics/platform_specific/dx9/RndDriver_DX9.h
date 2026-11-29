#ifndef RNDDRIVER_DX9_H
#define RNDDRIVER_DX9_H

#include "../../RndMode.h"

struct TRndVShader;
struct TRndPShader;

// Static shader interface used by materials.
struct TRndDriver
{
private:
	static TRndMode m_currentRenderMode;
public:
	static TRndMode GetRenderMode() { return m_currentRenderMode; }
	static void SetVertexShader(TRndVShader* pShader);
	static void SetPixelShader(TRndPShader* pShader);
};

#endif
