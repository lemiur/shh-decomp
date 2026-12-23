#ifndef RNDIMM_H
#define RNDIMM_H

#include "Geometry/rndRenderable.h"
#include "Material/RndMaterial.h"
#include "../platform_specific/dx9/RndIMM_DX9.h"
#include "System/RndMemory.h"

struct TColor; struct TRndColor; struct TRndImmPByte;
struct TRndImmMaterial; struct TRndImmStream;
struct TRndImmBankPool;
struct TRndImmHandleCoordinator;
struct TRndInstancedImmGeometry;
enum eRndCoordSystem;
struct TRndImmPrim { unsigned int m_primitiveType; float m_scale; int m_add; void SetData(const unsigned int primType, const float scale, const int add) { m_primitiveType = primType; m_scale = scale; m_add = add; } }; struct TRndVtxFormat; enum TRndVtxAttributeUsage;
enum eIMMStream { IMMSTREAM_VERTEX = 0, IMMSTREAM_CONTROL = 1, IMMSTREAM_MAX = 2 };
// Where one vertex attribute sits inside a vertex, and how many bytes it takes.
struct TRndImmVtxElementData
{
	unsigned char m_offset;
	unsigned char m_size;
};

enum { IMM_INVALID_OFFSET = 0xFF }; enum { IMMMATERIAL_INVALID = -1 };
// The memory layout of one vertex: the place of every attribute, and the vertex size in bytes.
struct TRndImmStreamFormat
{
	TRndImmVtxElementData m_element[13][4];
	unsigned char m_stride;
	TRndImmStreamFormat() { Clean(); }
	void Clean();
	void SetStreamFormat(TRndVtxFormat* pVtxFormat, unsigned short streamID);
};
// A vertex format together with its precomputed layout for writing vertices.
struct TRndImmVtxFormat
{
	TRndVtxFormat* m_pVtxFormat;
	TRndImmStreamFormat m_streamData;
	TRndImmVtxFormat() { m_pVtxFormat = 0; } void Destroy() { m_pVtxFormat = 0; } void SetFormat(TRndVtxFormat* pVtxFmt) { m_streamData.SetStreamFormat(pVtxFmt, 0); m_pVtxFormat = pVtxFmt; }
};
// The writer that code uses to fill a batch: set the attributes of a vertex, then call Next().
struct TRndImmStreamAPI : public TRndImmPlatformStream
{
	void SetPosition(const TVector& position);
	void SetPosition(float x, float y, float z);
	void SetUV(float u, float v); void SetUV(const TVector2& uv);
	void SetColor(const TRGBA& color);
	void SetColor(const TColor& color);
	void SetColor(unsigned int r, unsigned int g, unsigned int b, unsigned int a);
	void Next();
	void BreakStrip();
	void NextAndBreakStrip(); void SetData(void* pData); void SetAttribute(TRndVtxAttributeUsage usage, const TVector& value, unsigned int index = 0); void SetAttribute(TRndVtxAttributeUsage usage, const TVector2& attribute, unsigned int ordinal); void SetAttribute(TRndVtxAttributeUsage usage, const TRndImmPByte& attribute, unsigned int ordinal); void SetAttribute(TRndVtxAttributeUsage usage, const TRndColor& attribute, unsigned int ordinal); void SetAttribute(TRndVtxAttributeUsage usage, const TColor& attribute, unsigned int ordinal); void SetPointSprite(const TVectorP& pos, const TColor& color, float size);
protected: friend struct TRndParticleGeom;
	operator TRndImmStream*(); // rndimm.h:115
	TRndImmStreamFormat m_format;
	unsigned int m_numVertsAllocated;
	unsigned int m_bufferType;
	bool m_bIsMultiStrip;
	bool m_bIsIndexed;
};
struct TRndImmStream : public TRndImmStreamAPI
{
private:
	void Clean(); bool Create(); void* RawLock(unsigned int vertexCount); void UpdateEditable();
	void Destroy(); void Prepare(unsigned int buffType, bool bMultiStripped, unsigned int numVerts, const TRndImmStreamFormat* pFormat);
	static void Init(int memoryAllowance); void RawUnlock();
	static void ShutDown();
	static void OnMapUnload();
public: static TRndImmBankPool s_bankPool[2][1];
	static bool s_bDiscardDynamicBuffer[1];
	friend struct TRndImmGeometry;
public: bool Lock(int rangeStart, int rangeLength); void Unlock(); void Share(TRndImmStream* pStream); void SetElementCount(const unsigned short num); unsigned int GetElementCount() { return m_numVertsAllocated; } // rndimm.hpp:243, rndimm.h:197
};
struct TRndImmGeometry : public TRndDynamicRenderable
{
private:
	friend struct TRndInstancedImmGeometry;
	friend struct TRndImmGeometryBatch; friend struct TRndImm;
	static TRndImmHandleCoordinator s_handleCoordinator[];
	static TRndImmVtxFormat s_vtxFormats[]; static unsigned char s_vtxFmtLookup[]; static TMatrix4 s_coordSysMtx[]; static TRndImmPrim s_primTranslate[]; static TRndImmVtxFormat* GetVertexFormat(unsigned int vtxComponents);
	static TRndImmMaterial* CreateMaterial(TRndTexture*, unsigned int, TRndFinalBlendType, TRndAlphaTestType, float);
	void SetMaterial(const TResource<TRndMaterial>&, TRndImmMaterial*);
	void FreeMaterial();
	void (*m_setConstants)();
	TRndImmGeometry* m_pNextFree;
	TRndImmGeometry* m_pNextToDie;
	unsigned int m_renderRangeStart;
	unsigned int m_renderRangeCount;

public: virtual void Render();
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

	void FreeVtxData();
	void InitialiseBatch(unsigned int, int, unsigned int, unsigned int, eRndCoordSystem);
	static TRndImmGeometry* CreateBatch(unsigned int, int, unsigned int, unsigned int, eRndCoordSystem);
public: TRndImmGeometry();
	virtual ~TRndImmGeometry();

public:
	static TRndImmGeometry* Create(const unsigned int primType, const int maxVertices, const unsigned char buffType, const unsigned int vtxComponents, const eRndCoordSystem coordSystem) { return CreateBatch(primType, maxVertices, buffType | 1, vtxComponents, coordSystem); }
	static void Init(int, int, int, int, int, int, int, int); void SetCreateVertexBufferCallback(void* (*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&, TMutex**));
	static void ShutDown(); void SetCreateControlBufferCallback(void* (*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&, TMutex**));
	static void OnMapUnload(); void SetCreateIndexBufferCallback(void* (*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&));
	// Handles come from the coordinator batches: placement new hands back the pooled slot and delete frees nothing (rndimm.h:332-339).
	static void* operator new(unsigned int, const char*, int);
	static void* operator new(unsigned int s);
	static void* operator new(unsigned int s, void* addr) { return addr; }
	static void* operator new[](unsigned int, const char*, int);
	static void* operator new[](unsigned int);
	static void* operator new[](unsigned int, void*);
	static void operator delete(void*, const char*, int);
	static void operator delete(void* p) {}
	static void operator delete[](void*, const char*, int);
	static void operator delete[](void*);
	static void SwapBuffers(); void SetDestroyVertexBufferCallback(void (*callBack)(void*, TRndPool*));
	void SetWorldMtx(const TMatrix4* pMatrix); void SetDestroyControlBufferCallback(void (*callBack)(void*, TRndPool*));
	void SetBound(const TBoundSphere& bound); void SetDestroyIndexBufferCallback(void (*callBack)(void*, TRndPool*));
	void AddSquare(const TVector&, const TVector&, const TVector&, const TVector&, const TColor&, const TColor&, const TColor&, const TColor&, const TVector2&, const TVector2&, const TVector2&, const TVector2&);
	virtual void MarkForDeletion();
	bool IsLightAsStatic(); const TMatrix4* GetWorldMtx() { return (m_flags & 0x4) ? &m_worldTransform[m_renderBufferIndex] : 0; } bool IsLightReceiver() { return (m_flags & 0x1) != 0; } // rndimm.h:382-383
	void SetVertexFormat(const TRndVtxFormat* pFormat);
	unsigned int GetPrimType() { return m_primType; } TResource<TRndMaterial>& GetMaterial() { return m_pMaterial; } bool SetMaterial(TResource<TRndMaterial> material) { SetMaterial(material, 0); return true; } bool SetMaterial(TRndTexture* pTexture, const unsigned int materialType, TRndFinalBlendType blendMode, TRndAlphaTestType alphaTestType, float alphaTestThreshold); bool SetMaterial(TResource<TRndTexture> pTexture, const unsigned int materialType, TRndFinalBlendType blendMode, TRndAlphaTestType alphaTestType, float alphaTestThreshold) { bool bRet; TRndImmMaterial* pImmMaterial = CreateMaterial(pTexture.GetPtr(), materialType, blendMode, alphaTestType, alphaTestThreshold); if (pImmMaterial) { SetMaterial(TResource<TRndMaterial>::Null, pImmMaterial); bRet = true; } else bRet = false; return bRet; }
	TRndImmStream& GetStream(eIMMStream streamID) { return m_dataStream[m_renderBufferIndex][streamID]; } // rndimm.h:372
	void AddToRenderList(int renderList, int sortGroup); TResource<TRndTexture> GetLightmap() const { return m_pLightmap; } void SetLightmap(const TResource<TRndTexture>& pLightmap) { m_pLightmap = pLightmap; }
};
// Returns whether the batch is lit like a static object, which primitive type flag 0x100 asks for.
inline bool TRndImmGeometry::IsLightAsStatic()
{
	enum { LIGHT_AS_STATIC = 0x2 };
	return (m_flags & LIGHT_AS_STATIC) != 0;
}

// An instance of a template batch, drawn with its own world matrix (rndimm.h:467-485). Instances are allocated
// on the render stack pool for one frame, so delete frees nothing.
struct TRndInstancedImmGeometry : public TRndDynamicRenderable
{
	TRndImmGeometry* m_pTemplateGeometry;
	TRndInstancedImmGeometry();
	virtual ~TRndInstancedImmGeometry() {}
	static void* operator new(unsigned int size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void* p) {} // FUNCTION: SHH 0x10fe9e10
	void AddToRenderList(int renderPipeID);
	virtual void Render();
	virtual void PrepareRender();
	virtual void SynchronizeForMultiThreading();
};
// Starts as a static, never culled instance without a template, and without radiance grid lighting.
inline TRndInstancedImmGeometry::TRndInstancedImmGeometry() // FUNCTION: SHH 0x10fe8c50
{
	SetRenderableType(RND_RENDERABLE_INSTANCEDIMMBATCH);
	ClearCalcRadianceAndLightingFlag();
	SetDisableRadianceGridFlag();
	DisableFrustumCulling();
	DisableSectorable();
	SetAsStatic();
	m_pTemplateGeometry = 0;
}

enum eRndCoordSystem;
// Draws simple geometry in one go: SetMaterial(), Begin(), write the vertices, End().
struct TRndImm : protected TRndImmGeometry
{
	struct TRndImmHelperData
	{
		TRndImmHelperData();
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
	static void AddSquare(const TVector&, const TVector&, const TVector&, const TVector&, const TColor&, const TColor&, const TColor&, const TColor&, const TVector2&, const TVector2&, const TVector2&, const TVector2&);
	static void End();
	static void SetWorldMtx(const TMatrix4* pMatrix);
	static void SetDebugVisualHintWireFrame(bool w);
	static void SetMaterial(TResource<TRndMaterial> material);
	static void SetTextureOverride(TResource<TRndTexture>& pTexture);
	static void SetMaterial(TResource<TRndTexture> pTexture, unsigned int materialType, TRndFinalBlendType blendType, TRndAlphaTestType alphaTestType, float alphaTestThreshold); static void SetMaterial(TRndTexture* pTexture, unsigned int materialType, TRndFinalBlendType blendType, TRndAlphaTestType alphaTestType, float alphaTestThreshold);
	static void EndAndRenderNow(); static TRndImmStreamAPI* GetCurrentStream() { TRndImmHelperData& tmpData = s_helperData[0]; return tmpData.m_pIMMStream; }
};

#include "RndImm.hpp"
#include "RndImm_DX9.hpp"
// Gives access to the full stream behind this vertex writer.
inline TRndImmStreamAPI::operator TRndImmStream*()
{
	return static_cast<TRndImmStream*>(this);
}































































































































#include "../../../Standard/StdMem_Track.h"
inline void* TRndImmGeometry::operator new(unsigned int s) { return __Mem_Allocate(s, 16, __FILE__, __LINE__); }
#endif
