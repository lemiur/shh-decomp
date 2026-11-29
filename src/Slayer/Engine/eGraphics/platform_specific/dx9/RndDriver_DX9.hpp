#ifndef RNDDRIVER_DX9_HPP
#define RNDDRIVER_DX9_HPP

#include "RndDriver_DX9.h"
#include <d3d9.h>

extern IDirect3DDevice9* gpD3DDevice;




























































































































































inline void TRndDriver::SetVertexShaderConstant(const unsigned int registerID, const float* pConstantData,
	const int offset, const int count, const int elementSize) // STUB: SHH 0x110765c0 // Execute needs Standard TSList before it can instantiate this inline helper.
{
	const int registerOffset = offset * elementSize;
	const int registerCount = count * elementSize;
	gpD3DDevice->SetVertexShaderConstantF(registerID + registerOffset, pConstantData, registerCount);
}

inline void TRndDriver::SetPixelShaderConstant(const unsigned int registerID, const float* pConstantData,
	const int offset, const int count, const int elementSize)
{
	const int registerOffset = offset * elementSize;
	const int registerCount = count * elementSize;
	gpD3DDevice->SetPixelShaderConstantF(registerID + registerOffset, pConstantData, registerCount);
}

#endif
