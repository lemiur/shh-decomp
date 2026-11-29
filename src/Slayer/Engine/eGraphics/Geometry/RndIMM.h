#ifndef RNDIMM_H
#define RNDIMM_H

#include "RndRenderable.h"
#include "../material/RndMaterial.h"
#include "../platform_specific/dx9/RndIMM_DX9.h"

struct TRndImmMaterial;
struct TRndVtxFormat;

struct TRndImmVtxElementData
{
	unsigned char m_offset;
	unsigned char m_size;
};

struct TRndImmStreamFormat
{
	TRndImmVtxElementData m_element[13][4];
	unsigned char m_stride;
	void Clean();
};

struct TRndImmStreamAPI : public TRndImmPlatformStream
{
	void SetPosition(const TVector& position);
	void SetPosition(float x, float y, float z);
	void SetUV(float u, float v);
	void SetColor(const TRGBA& color);
	void Next();
protected:
	TRndImmStreamFormat m_format;
	unsigned int m_numVertsAllocated;
	unsigned int m_bufferType;
	bool m_bIsMultiStrip;
	bool m_bIsIndexed;
};

struct TRndImmStream : public TRndImmStreamAPI
{
private:
	void Clean();
	void Destroy();
};

struct TRndImmGeometry : public TRndDynamicRenderable
{
private:
	void (*m_setConstants)();
	TRndImmGeometry* m_pNextFree;
	TRndImmGeometry* m_pNextToDie;
	unsigned int m_renderRangeStart;
	unsigned int m_renderRangeCount;

	virtual void Render();
	virtual void PrepareRender();
	virtual void SynchronizeForMultiThreading();

protected:
	TRndImmStream m_dataStream[1][2];
	TResource<TRndMaterial> m_pMaterial;
	TRndImmMaterial* m_pImmMaterial;
	TResource<TRndTexture> m_pLightmap;
	TRndVtxFormat* m_pVtxFmt;
	unsigned int m_primType;
	unsigned short m_flags;
	unsigned short m_coordSystem;
	unsigned char m_handlePoolIndex;
	unsigned char m_renderBufferIndex;

	TRndImmGeometry();
	virtual ~TRndImmGeometry();

public:
	virtual void MarkForDeletion();
	bool IsLightAsStatic();
	void SetVertexFormat(const TRndVtxFormat* pFormat);
	void AddToRenderList(int renderList, int sortGroup);
};

inline bool TRndImmGeometry::IsLightAsStatic()
{
	enum { LIGHT_AS_STATIC = 0x2 };
	return (m_flags & LIGHT_AS_STATIC) != 0;
}

enum eRndCoordSystem;

struct TRndImm : protected TRndImmGeometry
{
	struct TRndImmHelperData
	{
		TResource<TRndMaterial> m_pIMMGeomMaterial;
		TRndTexture* m_pIMMTexture;
		unsigned int m_IMMMaterialType;
		TRndImmGeometry* m_pIMMGeom;
		unsigned int m_IMMRenderPipe;
		TRndImmStream* m_pIMMStream;
		TRndFinalBlendType m_FinalBlendType;
		TRndAlphaTestType m_alphaTestType;
		float m_alphaTestThreshold;
	};

protected:
	static TRndImmHelperData s_helperData[];

public:
	static TRndImmStreamAPI* Begin(int renderPipeID, unsigned int primType, int maxVertices, eRndCoordSystem coordSystem, unsigned int vertexFormat);
	static void End();
	static void SetWorldMtx(const TMatrix4* pMatrix);
	static void SetDebugVisualHintWireFrame(bool w);
	static void SetMaterial(TResource<TRndTexture> pTexture, unsigned int materialType, TRndFinalBlendType blendType, TRndAlphaTestType alphaTestType, float alphaTestThreshold);
	static void EndAndRenderNow();
};

#endif
