#ifndef RNDGEOMETRY_H
#define RNDGEOMETRY_H

#include "Geometry/rndRenderable.h"
#include "../../../Standard/StdMathBound.h"
struct TRndBlendVector { unsigned int m_vtxIDToAffect; unsigned int m_normalAndAODiff; unsigned int m_binormalDiff; unsigned int m_tangentDiff; TVector m_posDiff; };
struct TRndBlendShape { unsigned int m_modelBlendShapeID; unsigned int m_numVectors; TRndBlendVector* m_pVectors; };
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

struct TTRndMiniBBox { TVectorP m_vMin; unsigned int m_firstPrimitiveID; TVectorP m_vMax; unsigned int m_numPrimitives; };
struct TRndGeometryBoundData
{
	TBoundSphere m_boundSphere;
	TBoundBox m_boundBox;
	unsigned int m_numMiniBBoxes;
	TTRndMiniBBox* m_pMiniBBoxes;
	TRndGeometryBoundData();
};

struct TRndVtxFormat;
struct TRndVertexBufferResource; struct TRndIndexBufferResource; typedef TRndVertexBufferResource* TRndVertexBufferHandle;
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
struct DecalWorkData;
struct TRndGeometry : public TRndRenderable
{
	friend struct TRndModel;
	friend struct TRndProcGeometryAgent;
	friend struct TRndSortingAgent;
	friend struct TRndConcatBatch;
	friend struct TRndConcatenatedGeometry;
	friend bool ReadVertexComponentOffsets(DecalWorkData& workData, const TRndGeometry* geometry); friend struct TRndDecalAgent;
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
	TRndIndexBufferResource* m_pIndexBuffer;
	TRndBlendShapeMapper m_blendShapeData;
public: // CheckGeometryMiniBoundingBoxes reads the bounds; the X360 eGraphics record of this class has no access labels.
	TRndGeometryBoundData m_boundData;
	bool BlendShapesActive();
public:
	void LoadFromArchive(TArchive& archive);
	void LoadBlendShapeData(TArchive& archive);
	void LoadHackForVertexBufferSkinning();
	void SetFlags(unsigned int flags) { m_flags |= flags; }
	unsigned int GetFlags(unsigned int) const;
	unsigned int GetNumVtx() const;
	unsigned int GetNumVtxStreams() const { return m_numVtxStreams; }
	const TRndVtxFormat* GetVtxFormat() const { return m_pVtxFormat; }
	void SetColorStream(unsigned short, void*);
	virtual void Render();
	virtual void PrepareRender();
	void MemoryImagePostLoad();
	void PreDeleteVtxStreamCleanup();
	static void* operator new(unsigned int s, void* addr) { return addr; }
};
// A lightweight stand-in that draws another geometry at its own position, without copying any vertex data.
struct TRndGeometryRef : public TRndRenderable
{
	TRndGeometry* m_pTemplate; void SetTemplate(TRndGeometry* pTemplate) { m_pTemplate = pTemplate; }
	TRndGeometryRef();
	virtual ~TRndGeometryRef() {}
	virtual void PrepareRender();
	virtual void Render();
};
// Starts without small bounding boxes.
inline TRndGeometryBoundData::TRndGeometryBoundData() // FUNCTION: SHH 0x11044950
	: m_numMiniBBoxes(0), m_pMiniBBoxes(0)
{
}
// Returns the blend shapes of this geometry; the list is empty if it has none.
inline const TRndBlendShapeMapper* TRndGeometry::GetBlendShapeMapper() const // FUNCTION: SHH 0x11044a60
{
	return &m_blendShapeData;
}
// Starts without blend shapes and with all vertex offsets at zero.
inline TRndBlendShapeMapper::TRndBlendShapeMapper()
	: m_numBlendShapes(0), m_pBlendShapes(0), m_positionOffset(0),
	  m_normalAndAOOffset(0), m_binormalOffset(0), m_tangentOffset(0)
{
}

#endif
