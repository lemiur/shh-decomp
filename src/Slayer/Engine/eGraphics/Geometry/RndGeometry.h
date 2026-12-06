#ifndef RNDGEOMETRY_H
#define RNDGEOMETRY_H

#include "RndRenderable.h"
#include "../../../Standard/StdMathBound.h"

struct TRndBlendShape;
struct TRndBlendShapeMapper
{
	unsigned int m_numBlendShapes;
	TRndBlendShape* m_pBlendShapes;
	unsigned int m_positionOffset;
	unsigned int m_normalAndAOOffset;
	unsigned int m_binormalOffset;
	unsigned int m_tangentOffset;
	TRndBlendShapeMapper();
};

struct TTRndMiniBBox;
struct TRndGeometryBoundData
{
	TBoundSphere m_boundSphere;
	TBoundBox m_boundBox;
	unsigned int m_numMiniBBoxes;
	TTRndMiniBBox* m_pMiniBBoxes;
	TRndGeometryBoundData();
};

struct TRndVtxFormat;
struct TRndVertexBufferResource;
struct TRndVtxStream
{
	unsigned int m_vtxSize;
	unsigned int m_vertexBufferOffset;
	TRndVertexBufferResource* m_pVertexBuffer;
	unsigned int m_originalVtxDataLength;
	unsigned char* m_pOriginalVtxData;
	unsigned int m_originalVertexBufferOffset;
	TRndVertexBufferResource* m_pOriginalVertexBuffer;

	TRndVtxStream();
	~TRndVtxStream();
};
struct TArchive;
struct TRndGeometry : public TRndRenderable
{
	friend struct TRndModel;
	friend struct TRndProcGeometryAgent;
	friend struct TRndSortingAgent;
	friend struct TRndConcatBatch;
protected:
	unsigned int m_flags;
	TRndVtxFormat* m_pVtxFormat;
	TRndGeometry(const TRndGeometry&);
public:
	TRndGeometry();
	void ApplyBlendShapes();
	virtual ~TRndGeometry();
	unsigned int m_profileNumPolys;
	virtual const TRndBlendShapeMapper* GetBlendShapeMapper() const;
	bool IsSkinned();
private: friend struct TRndMeshStatic; friend struct TRndMesh; friend struct TRndClothMesh;
	unsigned int m_renderRangeStart;
	unsigned int m_renderRangeCount;
	unsigned int m_numVtx;
	unsigned int m_numVtxStreams;
	TRndVtxStream* m_pVtxStreams;
	bool m_useIndex16;
	unsigned int m_primitiveType;
	unsigned int m_numIndices;
	unsigned int unk90; // Vertex count passed to the PC indexed draw.
	unsigned int m_numPrimitives;
	void* m_pIndexBuffer;
	TRndBlendShapeMapper m_blendShapeData;
	TRndGeometryBoundData m_boundData;
public:
	bool BlendShapesActive();
public:
	void LoadFromArchive(TArchive& archive);
	void LoadBlendShapeData(TArchive& archive);
	void LoadHackForVertexBufferSkinning();
	void SetFlags(unsigned int flags) { m_flags |= flags; }
	unsigned int GetFlags(unsigned int) const;
	unsigned int GetNumVtx() const;
	unsigned int GetNumVtxStreams() const;
	const TRndVtxFormat* GetVtxFormat() const { return m_pVtxFormat; }
	void SetColorStream(unsigned short, void*);
	virtual void Render();
	virtual void PrepareRender();
	void MemoryImagePostLoad();
	void PreDeleteVtxStreamCleanup();
	static void* operator new(unsigned int s, void* addr);
};

struct TRndGeometryRef : public TRndRenderable
{
	TRndGeometry* m_pTemplate; void SetTemplate(TRndGeometry* pTemplate) { m_pTemplate = pTemplate; }
	TRndGeometryRef();
	virtual ~TRndGeometryRef() {}
	virtual void PrepareRender();
	virtual void Render();
};

inline TRndGeometryBoundData::TRndGeometryBoundData() // STUB: SHH 0x11044950 // The bound-data constructor needs the original caller to emit it.
	: m_numMiniBBoxes(0), m_pMiniBBoxes(0)
{
}

inline const TRndBlendShapeMapper* TRndGeometry::GetBlendShapeMapper() const // STUB: SHH 0x11044a60 // The blend-shape accessor needs the PC object layout and an emitting caller.
{
	return &m_blendShapeData;
}

inline TRndBlendShapeMapper::TRndBlendShapeMapper()
	: m_numBlendShapes(0), m_pBlendShapes(0), m_positionOffset(0),
	  m_normalAndAOOffset(0), m_binormalOffset(0), m_tangentOffset(0)
{
}

#endif
