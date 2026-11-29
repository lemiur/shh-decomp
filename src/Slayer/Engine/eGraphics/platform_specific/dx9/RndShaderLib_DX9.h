#ifndef RNDSHADERLIB_DX9_H
#define RNDSHADERLIB_DX9_H

struct TRndVShader;
struct TRndPShader;

struct TRndShaderLib
{
private:
	static unsigned short m_maxDynamicVShaderIdx;
	static unsigned short m_maxDynamicPShaderIdx;
	static TRndVShader m_pVShaders[1024];
	static TRndPShader m_pPShaders[8192];
	static void LoadPixelShaderIntoSlot(int slot, const char* pFilename, const char* pFunctionName);
	static void LoadVertexShaderIntoSlot(int slot, const char* pFilename, const char* pFunctionName);
	TRndShaderLib();
	~TRndShaderLib();
public:
	static void Init();
	static void Shutdown();
	static void Reload();
	static void CleanupUnusedVShaders();
	static void CleanupUnusedPShaders();
	static TRndVShader* GetVShaderByName(const char* pFilename, const char* pFunctionName);
	static void ReleaseVShader(TRndVShader* pVShader);
	static TRndPShader* GetPShaderByName(const char* pFilename, const char* pFunctionName);
	static void ReleasePShader(TRndPShader* pPShader);
};

#endif
