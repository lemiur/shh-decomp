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
struct TRndVtxStream;
struct TArchive;
struct TRndGeometry : public TRndRenderable
{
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
private:
	unsigned int m_renderRangeStart;
	unsigned int m_renderRangeCount;
	unsigned int m_numVtx;
	unsigned int m_numVtxStreams;
	TRndVtxStream* m_pVtxStreams;
	bool m_useIndex16;
	unsigned int m_primitiveType;
	unsigned int m_numIndices;
	unsigned int m_numPrimitives;
	void* m_pIndexBuffer;
	TRndBlendShapeMapper m_blendShapeData;
	TRndGeometryBoundData m_boundData;
	bool BlendShapesActive();
	void LoadFromArchive(TArchive& archive);
	void LoadBlendShapeData(TArchive& archive);
	void LoadHackForVertexBufferSkinning();
	void SetFlags(unsigned int flags);
	unsigned int GetFlags(unsigned int) const;
	unsigned int GetNumVtx() const;
	unsigned int GetNumVtxStreams() const;
	const TRndVtxFormat* GetVtxFormat() const;
	void SetColorStream(unsigned short, void*);
	virtual void Render();
	virtual void PrepareRender();
	void MemoryImagePostLoad();
	void PreDeleteVtxStreamCleanup();
	static void* operator new(unsigned int s, void* addr);
};

#endif
