#include "RenderAPI.h"
#include "RndShaderLib_DX9.h"
#include "RndDriver_DX9.hpp"
#include "../../../../Standard/StdMathVector.h"
#include "../../system/rndDeviceManager.h"
#include "../../../../Standard/StdTimer.h"
#include "../../../../Standard/StdSimple.h"
#include <d3d9.h>
#include "../../../../Standard/StdAssert.h"
#include "StdFile.h"
#include "../../../../Standard/StdMemory.h"
#include "../../../../Standard/StdMem_Track.h"
#include "../../../../StdGlobal/EGInterface.h"
#include "../../../../StdGlobal/StdGlobalParams.h"
#include "../../system/RndShaderPak.h"
// path: Slayer\Engine\eGraphics\platform_specific\Dx9\RndShaderLib_DX9.cpp
enum
{
	RNDDX9_SHADERLIB_MAX_VSHADERS = 1024,
	RNDDX9_SHADERLIB_MAX_PSHADERS = 8192
};
unsigned short TRndShaderLib::m_maxDynamicVShaderIdx;
unsigned short TRndShaderLib::m_maxDynamicPShaderIdx;
TRndVShader TRndShaderLib::m_pVShaders[1024];
TRndPShader TRndShaderLib::m_pPShaders[8192];
static inline TEInterface* IEngine() { return IStandard->base.pIF; }










// Empties the shader tables, sets the default shader folder and gives the fog constants default values.
void TRndShaderLib::Init() // FUNCTION: SHH 0x1116fd10
{
	m_maxDynamicVShaderIdx = 0;
	m_maxDynamicPShaderIdx = 0;
	for (unsigned short i = 0; i < RNDDX9_SHADERLIB_MAX_VSHADERS; ++i)
	{
		m_pVShaders[i].m_pFilename = 0;
		m_pVShaders[i].m_pFunctionName = 0;
		m_pVShaders[i].m_numRefs = 0;
		m_pVShaders[i].m_pDX9Handle = 0;
		m_pVShaders[i].m_pVtxFormat = 0;
	}
	for (unsigned short j = 0; j < RNDDX9_SHADERLIB_MAX_PSHADERS; ++j)
	{
		m_pPShaders[j].m_pFilename = 0;
		m_pPShaders[j].m_pFunctionName = 0;
		m_pPShaders[j].m_numRefs = 0;
		m_pPShaders[j].m_pDX9Handle = 0;
	}

	StrCpy(TRndDeviceManager::s_shaderPath, "..\\Engine\\Shaders\\");
	TVector4 dummyFogCoeff(0.0f, 0.0f, 0.0f, 0.0f);
	TVector4 dummyFogCol(0.0f, 0.0f, 0.0f, 0.0f);
	TVector4 dummyFogConstants(1.0f, 1.0f, 1.0f, 1.0f);
	enum { VS_FOG_COEFFICIENTS = 211, PS_FOG_COLOR = 93, PS_FOG_CONSTANTS = 94 };
	TRndDriver::SetVertexShaderConstant(VS_FOG_COEFFICIENTS, &dummyFogCoeff.x, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_FOG_COLOR, &dummyFogCol.x, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_FOG_CONSTANTS, &dummyFogConstants.x, 0, 1, 1);






















}
void TRndShaderLib::Shutdown() // FUNCTION: SHH 0x1116ff90
{
	for (unsigned short i = 0; i < RNDDX9_SHADERLIB_MAX_VSHADERS; ++i)
	{
		if (m_pVShaders[i].m_numRefs)
			Warning(WARNING_Programming, TString("Cannot delete vertex shader. Its still referenced"));
		if (!m_pVShaders[i].m_numRefs && m_pVShaders[i].m_pDX9Handle)
		{
			m_pVShaders[i].m_pDX9Handle->Release();
			m_pVShaders[i].m_pDX9Handle = 0;
		}
	}
	for (unsigned short j = 0; j < RNDDX9_SHADERLIB_MAX_PSHADERS; ++j)
	{
		if (m_pPShaders[j].m_numRefs)
			Warning(WARNING_Programming, TString("Cannot delete pixel shader. Its still referenced"));
		if (!m_pPShaders[j].m_numRefs && m_pPShaders[j].m_pDX9Handle)
		{
			m_pPShaders[j].m_pDX9Handle->Release();
			m_pPShaders[j].m_pDX9Handle = 0;
		}
	}
}
void TRndShaderLib::CleanupUnusedVShaders() // FUNCTION: SHH 0x11170200
{
	for (unsigned short i = 0; i < 1024; ++i)
	{
		if (m_pVShaders[i].m_pDX9Handle && !m_pVShaders[i].m_numRefs)
		{
			m_pVShaders[i].m_pDX9Handle->Release();
			m_pVShaders[i].m_pDX9Handle = 0;
		}
	}
}
void TRndShaderLib::CleanupUnusedPShaders() // FUNCTION: SHH 0x11170280
{
	for (unsigned short i = 0; i < 8192; ++i)
	{
		if (m_pPShaders[i].m_pDX9Handle && !m_pPShaders[i].m_numRefs)
		{
			m_pPShaders[i].m_pDX9Handle->Release();
			m_pPShaders[i].m_pDX9Handle = 0;
		}
	}
}
TRndVShader* TRndShaderLib::GetVShaderByName(const char* pFilename, const char* pFunctionName) // FUNCTION: SHH 0x11170300
{
	unsigned short firstUnusedShaderSlot = 0;
	for (unsigned short i = 0; i < m_maxDynamicVShaderIdx; ++i)
	{
		if (StrICmp(m_pVShaders[i].m_pFilename, pFilename) == 0
			&& StrICmp(m_pVShaders[i].m_pFunctionName, pFunctionName) == 0)
		{
			++m_pVShaders[i].m_numRefs;
			return &m_pVShaders[i];
		}
		if (i < firstUnusedShaderSlot && !m_pVShaders[i].m_numRefs)
			firstUnusedShaderSlot = i;
	}
	TTimerManager::PushTimer(__FILE__, __LINE__, "LoadAndCompileShader");
	if (!firstUnusedShaderSlot)
	{
		firstUnusedShaderSlot = m_maxDynamicVShaderIdx;
		++m_maxDynamicVShaderIdx;
	}


	ASSERTMSG(firstUnusedShaderSlot<RNDDX9_SHADERLIB_MAX_VSHADERS, TString("Too many vertex shaders loaded. Increase RNDDX9_SHADERLIB_MAX_VSHADERS"));
	LoadVertexShaderIntoSlot(firstUnusedShaderSlot, pFilename, pFunctionName);

	if (firstUnusedShaderSlot > m_maxDynamicVShaderIdx)
		m_maxDynamicVShaderIdx = firstUnusedShaderSlot;
	++m_pVShaders[firstUnusedShaderSlot].m_numRefs;


	TTimerManager::PopTimer(__FILE__, __LINE__);
	return &m_pVShaders[firstUnusedShaderSlot];



}
void TRndShaderLib::ReleaseVShader(TRndVShader* pVShader) // FUNCTION: SHH 0x11170540
{
	ASSERTMSG(pVShader, TString("Trying to release NULL vertex shader"));
	ASSERTMSG(pVShader->m_numRefs, TString("Trying to release vertex shader with num refs=0"));
	--pVShader->m_numRefs;
}

// Returns the pixel shader of that file and entry point, loading it on first use, and adds a reference to it.
// Slots of unused shaders are never filled again: each newly loaded shader takes the next slot.
TRndPShader* TRndShaderLib::GetPShaderByName(const char* pFilename, const char* pFunctionName) // FUNCTION: SHH 0x111706d0
{
	unsigned short firstUnusedShaderSlot = 0;
	for (unsigned short i = 0; i < m_maxDynamicPShaderIdx; ++i)
	{
		if (StrICmp(m_pPShaders[i].m_pFilename, pFilename) == 0
			&& StrICmp(m_pPShaders[i].m_pFunctionName, pFunctionName) == 0)
		{
			++m_pPShaders[i].m_numRefs;
			return &m_pPShaders[i];
		}
		if (i < firstUnusedShaderSlot && !m_pVShaders[i].m_numRefs)
			firstUnusedShaderSlot = i;
	}
	if (!firstUnusedShaderSlot)
	{
		firstUnusedShaderSlot = m_maxDynamicPShaderIdx;
		++m_maxDynamicPShaderIdx;
	}








	ASSERTMSG(firstUnusedShaderSlot<RNDDX9_SHADERLIB_MAX_PSHADERS, TString("Too many pixel shaders loaded. Increase RNDDX9_SHADERLIB_MAX_PSHADERS"));
	LoadPixelShaderIntoSlot(firstUnusedShaderSlot, pFilename, pFunctionName);

	if (firstUnusedShaderSlot > m_maxDynamicPShaderIdx)
		m_maxDynamicPShaderIdx = firstUnusedShaderSlot;
	++m_pPShaders[firstUnusedShaderSlot].m_numRefs;
	return &m_pPShaders[firstUnusedShaderSlot];
































}
// Loads a compiled pixel shader, from the shader pack or a .pso file, into the slot; aborts if that fails.
void TRndShaderLib::LoadPixelShaderIntoSlot(int slot, const char* pFilename, const char* pFunctionName) // FUNCTION: SHH 0x111708f0
{
	m_pPShaders[slot].m_pFilename = pFilename;
	m_pPShaders[slot].m_pFunctionName = pFunctionName;

	char pFullFilename[512];
	pFullFilename[0] = 0;
	if (TRndDeviceManager::s_shaderPath[0])
		StrCat(pFullFilename, TRndDeviceManager::s_shaderPath);

	bool bLowQualityShaders = false;
	if (IStandard && IStandard->base.pIF && IStandard->base.pIF->pDynamicParams)
		bLowQualityShaders = IStandard->base.pIF->pDynamicParams->LowQualityShaders;
	if (IStandard->base.pIF->pStaticParams->relaunch)
		bLowQualityShaders = IStandard->base.pIF->pStaticParams->reloadLowQualityShaders;

	if (bLowQualityShaders)
		StrCat(pFullFilename, "DX9_Low\\");
	else
		StrCat(pFullFilename, "DX9\\");
	StrCat(pFullFilename, pFilename);

	char pFilenameAndFunctionEntryName[512];
	char* pShaderData;

	if (IStandard && IEngine() && IEngine()->pStaticParams && IEngine()->pStaticParams->setPackMode)
	{
		StrCpy(pFilenameAndFunctionEntryName, pFilename);
		StrCat(pFilenameAndFunctionEntryName, "_");
		StrCat(pFilenameAndFunctionEntryName, pFunctionName);

		unsigned int fileSize = TRndShaderPak::GetEntrySize(pFilenameAndFunctionEntryName);




		ASSERTMSG(fileSize, TString("Could not open pixel shader file from pak: %s", pFilenameAndFunctionEntryName));
		pShaderData = new char[fileSize];
		TRndShaderPak::ReadEntry(pFilenameAndFunctionEntryName, pShaderData);
	}
	else
	{
		StrCpy(pFilenameAndFunctionEntryName, pFullFilename);
		StrCat(pFilenameAndFunctionEntryName, "_");
		StrCat(pFilenameAndFunctionEntryName, pFunctionName);
		StrCat(pFilenameAndFunctionEntryName, ".pso");
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, pFilenameAndFunctionEntryName, false);



		ASSERTMSG(fileHandle, TString("Could not open pixel shader file: %s!", pFilenameAndFunctionEntryName));
		TArchiveReadFile shaderArchive(fileHandle, false);
		unsigned int fileSize = shaderArchive.Length();
		pShaderData = new char[fileSize];
		shaderArchive.Serialize(pShaderData, fileSize);
		StdFile::Close(fileHandle);
	}
	Mem_PushCategory("Shaders", (TMemoryGroup)8);
	HRESULT res = gpD3DDevice->CreatePixelShader((const DWORD*)pShaderData, &m_pPShaders[slot].m_pDX9Handle);
	Mem_PopCategory("Shaders");



	ASSERTMSG(res == D3D_OK, TString("Couldnt create pixel shader"));
	if (res != D3D_OK)
		Abort(TErrorString("Failed to create pixel shader because we ran out of video memory. Try decreasing the quality settings."));
	delete[] pShaderData;
}
















// Loads a compiled vertex shader into the slot, from the shader pack or from a .vso file on disk. The low
// quality setting picks the folder for files on disk. Aborts when Direct3D can't create the shader.
void TRndShaderLib::LoadVertexShaderIntoSlot(int slot, const char* pFilename, const char* pFunctionName) // FUNCTION: SHH 0x11170f80
{
	m_pVShaders[slot].m_pFilename = pFilename;
	m_pVShaders[slot].m_pFunctionName = pFunctionName;

	char pFullFilename[512];
	pFullFilename[0] = 0;
	if (TRndDeviceManager::s_shaderPath[0])
		StrCat(pFullFilename, TRndDeviceManager::s_shaderPath);

	bool bLowQualityShaders = false;
	if (IStandard && IStandard->base.pIF && IStandard->base.pIF->pDynamicParams)
		bLowQualityShaders = IStandard->base.pIF->pDynamicParams->LowQualityShaders;
	if (IStandard->base.pIF->pStaticParams->relaunch)
		bLowQualityShaders = IStandard->base.pIF->pStaticParams->reloadLowQualityShaders;

	if (bLowQualityShaders)
		StrCat(pFullFilename, "DX9_Low\\");
	else
		StrCat(pFullFilename, "DX9\\");
	StrCat(pFullFilename, pFilename);

	char pFilenameAndFunctionEntryName[512];
	char* pShaderData;

	if (IStandard && IEngine() && IEngine()->pStaticParams && IEngine()->pStaticParams->setPackMode)
	{
		StrCpy(pFilenameAndFunctionEntryName, pFilename);
		StrCat(pFilenameAndFunctionEntryName, "_");
		StrCat(pFilenameAndFunctionEntryName, pFunctionName);

		unsigned int fileSize = TRndShaderPak::GetEntrySize(pFilenameAndFunctionEntryName);
























		ASSERTMSG(fileSize, TString("Could not open vertex shader file from pak: %s", pFilenameAndFunctionEntryName));
		pShaderData = new char[fileSize];
		TRndShaderPak::ReadEntry(pFilenameAndFunctionEntryName, pShaderData);
	}
	else
	{
		StrCpy(pFilenameAndFunctionEntryName, pFullFilename);
		StrCat(pFilenameAndFunctionEntryName, "_");
		StrCat(pFilenameAndFunctionEntryName, pFunctionName);
		StrCat(pFilenameAndFunctionEntryName, ".vso");
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, pFilenameAndFunctionEntryName, false);


		ASSERTMSG(fileHandle, TString("Could not open vertex shader file %s!", pFilenameAndFunctionEntryName));
		TArchiveReadFile shaderArchive(fileHandle, false);
		unsigned int fileSize = shaderArchive.Length();
		pShaderData = new char[fileSize];
		shaderArchive.Serialize(pShaderData, fileSize);
		StdFile::Close(fileHandle);
	}
	Mem_PushCategory("Shaders", (TMemoryGroup)8);
	HRESULT res = gpD3DDevice->CreateVertexShader((const DWORD*)pShaderData, &m_pVShaders[slot].m_pDX9Handle);
	Mem_PopCategory("Shaders");



	ASSERTMSG(res == D3D_OK, TString("Couldnt create vertex shader"));
	if (res != D3D_OK)
		Abort(TErrorString("Failed to create vertex shader because we ran out of video memory. Try decreasing the quality settings."));
	delete[] pShaderData;
}








// Gives back one reference to a pixel shader. The shader stays loaded until CleanupUnusedPShaders runs.
void TRndShaderLib::ReleasePShader(TRndPShader* pPShader) // FUNCTION: SHH 0x11171610
{
	ASSERTMSG(pPShader, TString("Trying to release NULL pixel shader"));
	ASSERTMSG(pPShader->m_numRefs, TString("Trying to release pixel shader with num refs=0"));
	--pPShader->m_numRefs;
}

// Frees unused shaders and loads the shaders in use again from disk, so that changed files take effect. Aborts
// in pack mode, because the pack is closed by then. The replaced Direct3D objects are not released.
void TRndShaderLib::Reload() // FUNCTION: SHH 0x111717a0
{
	CleanupUnusedVShaders();
	CleanupUnusedPShaders();

	for (unsigned short i = 0; i < m_maxDynamicVShaderIdx; ++i)
	{
		if (m_pVShaders[i].m_numRefs)
			LoadVertexShaderIntoSlot(i, m_pVShaders[i].m_pFilename, m_pVShaders[i].m_pFunctionName);
	}
	for (unsigned short j = 0; j < m_maxDynamicPShaderIdx; ++j)
	{
		if (m_pPShaders[j].m_numRefs)
			LoadPixelShaderIntoSlot(j, m_pPShaders[j].m_pFilename, m_pPShaders[j].m_pFunctionName);
	}










}
