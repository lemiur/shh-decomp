// include: c:\slayer\PC
#include <Slayer/standard/StdBitField.h>
#include "TNavMeshRenderer.h"
#include "StdDynArray.hpp"
#include "StdMathBound.h"
#include "StdMathTrig.h"
#include "StdContainerManager.h"
#include "../../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../../Slayer/Tools/HavokTools/GNavMesh/nm_area.h"
#include "../../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "GO.h"
#include <stdio.h>













TNavMeshRenderer::TNavMeshRenderer() : m_pNavMesh(0) // FUNCTION: SHH 0x106729a0
{
	TRGB dimgreen(0.3f, 1.0f, 0.3f);
	TRGB green(0.0f, 1.0f, 0.0f);
	TRGB orange(0.8f, 0.4f, 0.0f);

	m_edgeColor = dimgreen;
	m_highCostNodeColor = orange;
	m_lowCostNodeColor = green;

}


TNavMeshRenderer::~TNavMeshRenderer() // FUNCTION: SHH 0x10672b30
{
}


void TNavMeshRenderer::Initialize(TNavMesh* pNavMesh) // FUNCTION: SHH 0x10672b40
{
	m_pNavMesh = pNavMesh;
}


void TNavMeshRenderer::Render() // FUNCTION: SHH 0x10672b60
{
	if (!m_pNavMesh)
		return;



	if (!TNMPathNodeManager::AlreadyGeneratedList())
	{
		TNMPathNodeManager::GeneratePathNodeList();
	}



	if (m_renderBits.IsSet(NMRENDER_SHOWEDGES))
	{
		RenderEdges();
	}

	if (m_renderBits.IsSet(NMRENDER_SHOWNODES))
	{
		RenderNodes();
	}



	if (m_renderBits.IsSet(NMRENDER_SHOWBLOCKED) || m_renderBits.IsSet(NMRENDER_SHOWFACEIDS))
	{
		RenderFaces();
	}

	if (m_renderBits.IsSet(NMRENDER_SHOWSECTORS))
	{
		RenderSectors();
	}
}


void TNavMeshRenderer::RenderFaces() // FUNCTION: SHH 0x10672c00
{
	if (m_pNavMesh)
	{
		TArray<TNM_PathNode>& dNodeList = TNMPathNodeManager::GetPathNodeList();

		static TArray<TVector> dPoints;
		static TArray<TVector> dLineList;

		dLineList.Clear();
		dPoints.Clear();



		for (unsigned char iArea = 0; iArea < m_pNavMesh->m_AreaList.Length(); ++iArea)
		{
			TNMArea& area = m_pNavMesh->m_AreaList[iArea];

			for (unsigned short iFace = 0; iFace < area.m_FaceList.Length(); ++iFace)
			{
				TNMFace& face = area.m_FaceList.At(iFace);
				TNMFaceLocater faceLocator(iArea, iFace);

				if (m_renderBits.IsSet(NMRENDER_SHOWFACEIDS))
				{
					TVector vCenter;

					area.GetFaceCenter(iFace, vCenter);

					TRndCamera* pRndCamera = TRndCamera::GetCurrent();
					float fDistSq = (pRndCamera->GetMatrix().rl - face.GetCenter()).LengthSquared();

					if (fDistSq < 4000000.0)
					{
						if (TGO::InViewFrustum(vCenter, 0.0f))
						{
							char idText[16] = { 0 };
							sprintf(idText, "%d/%d", faceLocator.GetAreaIndex(), faceLocator.GetFaceIndex());
							const char* pBuffer[1] = { idText };
							TRndFont::DebugText3D(pRndCamera, 1, pBuffer, vCenter, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
						}
					}
				}


				bool bRenderBlocked = m_renderBits.IsSet(NMRENDER_SHOWBLOCKED) && m_pNavMesh->IsFaceBlocked(faceLocator);
				bool bDisabled = (face.GetFaceFlags() & 4) > 0;

				if (bDisabled || bRenderBlocked || m_renderBits.IsSet(NMRENDER_SHOWSHADED))
				{
					unsigned short edgeIndices[3];
					edgeIndices[0] = face.GetEdgeIdx(0);
					edgeIndices[1] = face.GetEdgeIdx(1);
					edgeIndices[2] = face.GetEdgeIdx(2);

					for (unsigned short iEdge = 0; iEdge < 3; ++iEdge)
					{
						unsigned int iVert1 = area.m_EdgeList[edgeIndices[iEdge]].m_nV[0];
						unsigned int iVert2 = area.m_EdgeList[edgeIndices[iEdge]].m_nV[1];

						if (TGO::InViewFrustum(area.m_VertList[iVert1], 0.0f) || TGO::InViewFrustum(area.m_VertList[iVert2], 0.0f))
						{
							TVector& end_a = area.m_VertList.At(iVert1);
							TVector& end_b = area.m_VertList.At(iVert2);

							dPoints.Clear();

							for (iEdge = 0; iEdge < 3; ++iEdge)
							{
								if (!dPoints.Contains(area.m_VertList[area.m_EdgeList[edgeIndices[iEdge]].m_nV[0]]))
									dPoints.Add(area.m_VertList[area.m_EdgeList[edgeIndices[iEdge]].m_nV[0]] + TVector(0.0f, 0.1f, 0.0f));
								if (!dPoints.Contains(area.m_VertList[area.m_EdgeList[edgeIndices[iEdge]].m_nV[1]]))
									dPoints.Add(area.m_VertList[area.m_EdgeList[edgeIndices[iEdge]].m_nV[1]] + TVector(0.0f, 0.1f, 0.0f));
							}




							if (bDisabled)
							{
								TRnd3DPrim::Polygon(dPoints, TRGBA(0.25f, 0.0f, 0.0f, 0.0f), false, -1, false);
							}
							else if (bRenderBlocked && (face.GetFaceFlags() & 2))
							{
								TRGBA faceColor(0.25f, 1.0f, 0.0f, 0.0f);
								TRnd3DPrim::Polygon(dPoints, faceColor, false, -1, false);
							}
							else
							{
								TRnd3DPrim::Polygon(dPoints, TRGBA(0.25f, 0.0f, 0.0f, 1.0f), false, -1, false);
							}

							break;
						}
					}
				}
			}
		}
	}





}


void TNavMeshRenderer::RenderSectors() // STUB: SHH 0x10673980 // body and locals agree with X360 _d (which also calls GetCenter at all three sites); retail calls TBoundBox::GetCenter at all three sites; ours expands the first and calls the other two (/Ob1 budget: retail has less) // /Ob1: matches with `const float _x` in TVector::Set(x, y, z) (StdMathVector.h:30), but X360 types that Set as (float, float, float) (the X360 records keep top-level const elsewhere, TVector4::Set(const TVector&, const float)); the same const also completes CalculateDecalVertexData 0x11105cb0
{
	static TArray<TVector> dRedLineList;
	dRedLineList.Reserve(500);
	dRedLineList.Clear();

	if (m_pNavMesh)
	{
		TArray<TNM_PathNode>& dNodeList = TNMPathNodeManager::GetPathNodeList();
		TRndCamera* pRndCamera = TRndCamera::GetCurrent();




		for (unsigned char areaidx = 0; areaidx < m_pNavMesh->m_AreaList.Length(); ++areaidx)
		{
			TNMArea* pArea = &m_pNavMesh->m_AreaList[areaidx];



			const TArray<TBoundBox>& dSectorBounds = pArea->GetSectorBounds();
			const TArray<TNMFaceSector>& dSectors = pArea->GetSectors();
			for (int iSector = 0; iSector < dSectorBounds.Length(); ++iSector)
			{
				const TBoundBox& box = dSectorBounds[iSector];
				TRnd3DPrim::Box(&TMatrix4::IDENTITY, box, TRGBA(TRGB(0.0f, 1.0f, 1.0f)), true, false, -1);

				if (TGO::InViewFrustum(box.GetCenter(), 0.0f))
				{
					const TNMFaceSector& sector = dSectors[iSector];
					for (int iFace = 0; iFace < sector.m_FaceList.Length(); ++iFace)
					{
						TNMFace* pFace = pArea->GetFace(sector.m_FaceList[iFace]);
						TNMEdge* pEdge1 = pArea->GetEdge(pFace->GetEdgeIdx(0));
						TNMEdge* pEdge2 = pArea->GetEdge(pFace->GetEdgeIdx(1));
						TNMEdge* pEdge3 = pArea->GetEdge(pFace->GetEdgeIdx(2));

						dRedLineList.Add(pFace->GetCenter());
						dRedLineList.Add(box.GetCenter());

						char idText[16] = { 0 };
						sprintf(idText, "Sector %d/%d", areaidx, iSector);
						const char* pBuffer[1] = { idText };

						TRndFont::DebugText3D(pRndCamera, 1, pBuffer, box.GetCenter(), TRGBA(1.0f, 0.5f, 0.2f, 0.2f));
					}
				}
			}
		}
	}

	if (dRedLineList.Length() > 0)
		TRnd3DPrim::List(TMatrix4::IDENTITY, dRedLineList, CONTEXTPRIM_LINELIST, TRGBA(TRGB(1.0f, 0.0f, 0.0f)), 1.0f, false, -1);

}


void TNavMeshRenderer::RenderEdges() // FUNCTION: SHH 0x106740d0
{
	static TArray<TVector> dLineList;
	dLineList.Reserve(500);
	dLineList.Clear();
	static TArray<TVector> dGrayLineList;
	dGrayLineList.Reserve(500);
	dGrayLineList.Clear();
	static TArray<TVector> dRedLineList;
	dRedLineList.Reserve(500);
	dRedLineList.Clear();

	TStdContainerManager::GetInstance()->Register(&dLineList);
	TStdContainerManager::GetInstance()->Register(&dGrayLineList);
	TStdContainerManager::GetInstance()->Register(&dRedLineList);

	if (m_pNavMesh)
	{
		TArray<TNM_PathNode>& dNodeList = TNMPathNodeManager::GetPathNodeList();




		for (unsigned char areaidx = 0; areaidx < m_pNavMesh->m_AreaList.Length(); ++areaidx)
		{
			TNMArea* pArea = &m_pNavMesh->m_AreaList[areaidx];

			for (unsigned short edgeidx = 0; edgeidx < pArea->m_EdgeList.Length(); ++edgeidx)
			{
				TNMEdge* pEdge = &pArea->m_EdgeList.At(edgeidx);
				unsigned short nEdgeAtrIdx = pEdge->GetAtrIdx();
				TNMEdgeAtr* pEdgeAtr = &pArea->m_EdgeAtrList.At(nEdgeAtrIdx);

				TNMEdgeLocater edgeloc(areaidx, edgeidx);







				unsigned int vert_a = pEdge->m_nV[0];
				unsigned int vert_b = pEdge->m_nV[1];

				TVector& end_a = pArea->m_VertList.At(vert_a);
				TVector& end_b = pArea->m_VertList.At(vert_b);


				if (TGO::InViewFrustum(end_a, 0.0f) || TGO::InViewFrustum(end_b, 0.0f))
				{

					TNMFace* pFace1 = m_pNavMesh->GetFace(pEdge->GetAreaFace1());
					TNMFace* pFace2 = m_pNavMesh->GetFace(pEdge->GetAreaFace2());
					TNMFaceAtr* pFace1Attr = m_pNavMesh->GetFaceAttribute(pEdge->GetAreaFace1());
					TNMFaceAtr* pFace2Attr = m_pNavMesh->GetFaceAttribute(pEdge->GetAreaFace2());

					if ((!pFace1 || !pFace1Attr || !pFace1->IsEnabled() || pFace1Attr->m_Flags.IsSet(2)) && (!pFace2 || !pFace2Attr || !pFace2->IsEnabled() || pFace2Attr->m_Flags.IsSet(2)))
					{
						dGrayLineList.Add(TVector(end_a.x, end_a.y + 0.5, end_a.z));
						dGrayLineList.Add(TVector(end_b.x, end_b.y + 0.5, end_b.z));
					}
					else
					{
						unsigned int nodeIndex;
						TNMPathNodeManager::GetPathNodeIdx(edgeloc, nodeIndex);
						TNM_PathNode& node = TNMPathNodeManager::GetPathNodeList()[nodeIndex];


						if (node.m_flags & 2)
						{
							dRedLineList.Add(TVector(end_a.x, end_a.y + 0.5, end_a.z));
							dRedLineList.Add(TVector(end_b.x, end_b.y + 0.5, end_b.z));
						}
						else
						{
							dLineList.Add(TVector(end_a.x, end_a.y + 0.5, end_a.z));
							dLineList.Add(TVector(end_b.x, end_b.y + 0.5, end_b.z));
						}
					}
				}
			}
		}



		TRnd3DPrim::List(TMatrix4::IDENTITY, dLineList, CONTEXTPRIM_LINELIST, TRGBA(m_edgeColor), 1.0f, false, -1);
		if (dGrayLineList.Length() > 0)
			TRnd3DPrim::List(TMatrix4::IDENTITY, dGrayLineList, CONTEXTPRIM_LINELIST, TRGBA(TRGB(0.5f, 0.5f, 0.5f)), 1.0f, false, -1);
		if (dRedLineList.Length() > 0)
			TRnd3DPrim::List(TMatrix4::IDENTITY, dRedLineList, CONTEXTPRIM_LINELIST, TRGBA(TRGB(1.0f, 0.0f, 0.0f)), 1.0f, false, -1);
	}
}


int ComparePnodes(const int* arg1, const int* arg2) // FUNCTION: SHH 0x10674b80
{
	if (!arg1 || !arg2)
		return 0;

	TRndCamera* pRndCamera = TRndCamera::GetCurrent();

	int n1 = *arg1;
	int n2 = *arg2;

	TArray<TNM_PathNode>& dNodeList = TNMPathNodeManager::GetPathNodeList();

	float fArg1DistSq = (pRndCamera->GetMatrix().rl - dNodeList[n1].m_vLocation).LengthSquared();
	float fArg2DistSq = (pRndCamera->GetMatrix().rl - dNodeList[n2].m_vLocation).LengthSquared();

	if (fArg1DistSq > fArg2DistSq)
	{
		return 1;
	}
	else if (fArg2DistSq > fArg1DistSq)
	{
		return -1;
	}

	return 0;
}


void TNavMeshRenderer::RenderNodes() // FUNCTION: SHH 0x10674c70
{
	static TArray<int> dNodes;
	dNodes.Clear();

	TArray<TNM_PathNode>& dNodeList = TNMPathNodeManager::GetPathNodeList();
	TRndCamera* pRndCamera = TRndCamera::GetCurrent();

	for (unsigned int i = 0; i < (unsigned int)dNodeList.Length(); ++i)
	{
		TNM_PathNode& pathNode = dNodeList.At(i);

		if (TGO::InViewFrustum(pathNode.m_vLocation, 0.0f))
		{

			dNodes.Add(i);
		}
	}

	dNodes.Sort(ComparePnodes);

	for (unsigned int j = 0; j < (unsigned int)MMin(dNodes.Length(), 200); ++j)
	{
		TNM_PathNode& pathNode = dNodeList[dNodes[j]];

		if (pathNode.m_flags & 2)
			continue;

		TMatrix4 mPosition = TMatrix4::IDENTITY;
		mPosition.rl = pathNode.m_vLocation;

		TRGB cColor = m_lowCostNodeColor;
		if (m_renderBits.IsSet(NMRENDER_COSTCOLOR))
		{
			if (pathNode.m_fCost >= GetHighCostThreshold())
				cColor = m_highCostNodeColor;
			else
				cColor = m_lowCostNodeColor;
		}

		float fDistSq = (pRndCamera->GetMatrix().rl - mPosition.rl).LengthSquared();
		if (fDistSq < 250000.0)
		{
			char idText[16] = { 0 };
			sprintf(idText, "%d (%.2f)", dNodes[j], pathNode.m_fHeat);
			const char* pBuffer[1] = { idText };












			TRndFont::DebugText3D(pRndCamera, 1, pBuffer, mPosition.rl, TRGBA(1.0f, 0.6f, 0.6f, 0.6f));
		}
	}


}

// FUNCTION: SHH 0x10675ce0 ?At@?$TArray@G@@QBEABGH@Z
// FUNCTION: SHH 0x10675ee0 ?At@?$TArray@UTBoundBox@@@@QBEABUTBoundBox@@H@Z
// FUNCTION: SHH 0x10675fd0 ?At@?$TArray@UTNMFaceSector@@@@QBEABUTNMFaceSector@@H@Z
// FUNCTION: SHH 0x10675bd0 ?Contains@?$TArray@UTVector@@@@QBE_NABUTVector@@@Z
// FUNCTION: SHH 0x10675cb0 ?Sort@?$TArray@H@@QAEXP6AHPBH0@Z@Z
// FUNCTION: SHH 0x10675dd0 ?Sort@?$TArray@H@@QAEXHHP6AHPBH0@Z@Z

template unsigned short const& TArray<unsigned short>::At(int)const ;
template TBoundBox const& TArray<TBoundBox>::At(int)const ;
template TNMFaceSector const& TArray<TNMFaceSector>::At(int)const ;
template bool TArray<TVector>::Contains(TVector const&)const ;
template void TArray<int>::Sort(int (*)(int const*, int const*));
template void TArray<int>::Sort(int, int, int (*)(int const*, int const*));

// FUNCTION: SHH 0x10675b50 ?IsSet@?$TBitField@$0EB@@@QBE_NI@Z
template bool TBitField<65>::IsSet(unsigned int) const;
