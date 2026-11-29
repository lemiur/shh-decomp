#ifndef NM_AREA_H
#define NM_AREA_H

#include "nm_edge.h"
#include "nm_face.h"
#include "../../../Standard/StdDynArray.h"

#include "../../../../SrcCore/GScriptCore/Scripting.h"
#include "../../../Standard/StdString.h"

struct TNMFaceSector
{
	TArray<unsigned short> m_FaceList;
};

struct IObject;

struct TNMFaceAtr
{
	float m_vertspace;
	TBitField<64> m_Flags;
	TBitField<64> m_DisallowCharFlags;
	TVector m_windforce;
	TVector m_surfaceforce;
	IObject* m_pAdvNavObj;
};

struct TNMEdgeAtr
{
	TBitField<64> m_Flags;
	float m_Cost;
	TString m_Link1;
};

struct TNMArea
{
private:
	unsigned char m_areaidx;
	TBoundBox m_AreaBound;
	TArray<TBoundBox> m_AreaSectors;
	TArray<TBoundBox> m_SectorFaceBounds;
	TArray<TNMFaceSector> m_SectorList;
	float m_fSmallestFaceArea;

public:
	TArray<TVector> m_VertList;
	TArray<TNMEdge> m_EdgeList;
	TArray<TNMFace> m_FaceList;
	TArray<TNMFaceAtr> m_FaceAtrList;
	TArray<TNMEdgeAtr> m_EdgeAtrList;
	TArray<TArray<unsigned short> > m_VertEdgeList;

	TNMEdge* GetEdge(unsigned short edgeidx)
	{
		return edgeidx == TNMEdge::INVALID_INDEX ? 0 : &m_EdgeList.At(edgeidx);
	}
};

#endif
