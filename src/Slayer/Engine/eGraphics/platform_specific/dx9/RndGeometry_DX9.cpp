#include "RenderAPI.h"
#include "../../Geometry/RndGeometry.h"
#include "../../Geometry/RndVtxFormat.h"
#include "RndResource_DX9.h"
#include "../../../../Standard/StdTimer.h"
#include "../../../../Standard/StdStatistics.h"
#include "../../../../Standard/StdMem_Track.h"
#include "../../../../Standard/StdAssert.h"
#include <string.h>
// path: Slayer\Engine\eGraphics\platform_specific\Dx9\RndGeometry_DX9.cpp
#include <d3d9.h>

















































































// Adds the model's weighted blend shapes to a copy of the original vertices and uploads the result to the
// vertex buffer. The weights fade with the mesh's level of detail, unless the model turns that off. Shapes with
// almost no weight are skipped, and tangents are only changed when the vertices have both tangents and
// binormals.
void TRndGeometry::ApplyBlendShapes() // FUNCTION: SHH 0x11164420 // MATCH-PENDING: R4, the vertex addresses are a runtime stride (vtxID * stride) into the scratch vertex buffer, not fixed struct offsets
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "BlendShapes");

	bool updatedVertexBuffer = false;

	float lodBlendAmount = 0.0f;


	if (m_pTransformParent->m_pTransformParent->IsDisabledBlendShapeFade())
		lodBlendAmount = 1.0f;
	else
		lodBlendAmount = m_pParent->m_lodBlendAmount;


	float* modelWeights = m_pTransformParent->m_pTransformParent->m_pBlendShapeData->GetBlendShapeWeights();
	bool doTangentSpaceMorphing = true;
	unsigned char* scratchMem = new unsigned char[m_pVtxStreams[0].m_originalVtxDataLength];



	memcpy(scratchMem, m_pVtxStreams[0].m_pOriginalVtxData, m_pVtxStreams[0].m_originalVtxDataLength);





	unsigned int stride = m_pVtxFormat->CalculateVtxSizeForStream(0);
	TVector* destPositions = (TVector*)(scratchMem + m_blendShapeData.m_positionOffset);
	unsigned int* destNormalsAndAO = (unsigned int*)(scratchMem + m_blendShapeData.m_normalAndAOOffset);
	unsigned int* destBinormals = (unsigned int*)(scratchMem + m_blendShapeData.m_binormalOffset);
	unsigned int* destTangents = (unsigned int*)(scratchMem + m_blendShapeData.m_tangentOffset);

	if (m_blendShapeData.m_binormalOffset == -1 || m_blendShapeData.m_tangentOffset == -1)
		doTangentSpaceMorphing = false;


	for (unsigned int j = 0; j < m_blendShapeData.m_numBlendShapes; j++)
	{

		float weight = modelWeights[m_blendShapeData.m_pBlendShapes[j].m_modelBlendShapeID] * lodBlendAmount;







		if (weight > 0.0001f)
		{

			TRndBlendVector* pBlendVectors = m_blendShapeData.m_pBlendShapes[j].m_pVectors;

			{ static TIDString __s_statName("Geometries_NumBlendShapeVtx"); static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0; __s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_GEOMETRY, m_blendShapeData.m_pBlendShapes[j].m_numVectors); }

			if (doTangentSpaceMorphing)
			{








				for (unsigned int i = 0; i < m_blendShapeData.m_pBlendShapes[j].m_numVectors; i++)
				{
					unsigned int vtxID = pBlendVectors[i].m_vtxIDToAffect;
					unsigned int vtxAddressOffset = vtxID * stride;







					TVector posDiff = pBlendVectors[i].m_posDiff;
					TVector* posToAffect = (TVector*)((unsigned char*)destPositions + vtxAddressOffset);
					posToAffect->x += weight * posDiff.x;
					posToAffect->y += weight * posDiff.y;
					posToAffect->z += weight * posDiff.z;



					unsigned int nrmDiffUlong = pBlendVectors[i].m_normalAndAODiff;
					unsigned int* normalAndAOToAffectP = (unsigned int*)((unsigned char*)destNormalsAndAO + vtxAddressOffset);






					unsigned int normalAndAOToAffect = *normalAndAOToAffectP;




					TVector normal;
					normal.x = ((normalAndAOToAffect & 0xff) - 127.5f) * (1.0f / 127.5f);
					normal.y = (((normalAndAOToAffect >> 8) & 0xff) - 127.5f) * (1.0f / 127.5f);
					normal.z = (((normalAndAOToAffect >> 16) & 0xff) - 127.5f) * (1.0f / 127.5f);
					float ao = ((normalAndAOToAffect >> 24) & 0xff) * (1.0f / 255.0f);

					TVector nrmDiff;
					nrmDiff.x = ((nrmDiffUlong & 0xff) - 127.5f) * (1.0f / 127.5f);
					nrmDiff.y = (((nrmDiffUlong >> 8) & 0xff) - 127.5f) * (1.0f / 127.5f);
					nrmDiff.z = (((nrmDiffUlong >> 16) & 0xff) - 127.5f) * (1.0f / 127.5f);
					float aoDiff = ((nrmDiffUlong >> 24) & 0xff) * (1.0f / 255.0f);

					normal.x += weight * nrmDiff.x;
					normal.y += weight * nrmDiff.y;
					normal.z += weight * nrmDiff.z;
					normal.Normalize();
					ao += weight * aoDiff;
					if (ao > 1.0f)
						ao = 1.0f;

					unsigned char nx = (unsigned char)((normal.x + 1.0f) * 127.5f);
					unsigned char ny = (unsigned char)((normal.y + 1.0f) * 127.5f);
					unsigned char nz = (unsigned char)((normal.z + 1.0f) * 127.5f);
					unsigned char aoByte = (unsigned char)(ao * 255.0f);
					*normalAndAOToAffectP = ((aoByte & 0xff) << 24) | ((nz & 0xff) << 16) | ((ny & 0xff) << 8) | (nx & 0xff);



					unsigned int binrmDiffUlong = pBlendVectors[i].m_binormalDiff;
					unsigned int* binormalToAffectP = (unsigned int*)((unsigned char*)destBinormals + vtxAddressOffset);






					unsigned int binormalToAffect = *binormalToAffectP;


					TVector binormal;
					binormal.x = ((binormalToAffect & 0xff) - 127.5f) * (1.0f / 127.5f);
					binormal.y = (((binormalToAffect >> 8) & 0xff) - 127.5f) * (1.0f / 127.5f);
					binormal.z = (((binormalToAffect >> 16) & 0xff) - 127.5f) * (1.0f / 127.5f);
					TVector binrmDiff;
					binrmDiff.x = ((binrmDiffUlong & 0xff) - 127.5f) * (1.0f / 127.5f);
					binrmDiff.y = (((binrmDiffUlong >> 8) & 0xff) - 127.5f) * (1.0f / 127.5f);
					binrmDiff.z = (((binrmDiffUlong >> 16) & 0xff) - 127.5f) * (1.0f / 127.5f);

					binormal.x += weight * binrmDiff.x;
					binormal.y += weight * binrmDiff.y;
					binormal.z += weight * binrmDiff.z;
					binormal.Normalize();

					nx = (unsigned char)((binormal.x + 1.0f) * 127.5f);
					ny = (unsigned char)((binormal.y + 1.0f) * 127.5f);
					nz = (unsigned char)((binormal.z + 1.0f) * 127.5f);
					*binormalToAffectP = ((nz & 0xff) << 16) | ((ny & 0xff) << 8) | (nx & 0xff);



					unsigned int tangentDiffUlong = pBlendVectors[i].m_tangentDiff;
					unsigned int* tangentToAffectP = (unsigned int*)((unsigned char*)destTangents + vtxAddressOffset);






					unsigned int tangentToAffect = *tangentToAffectP;


					TVector tangent;
					tangent.x = ((tangentToAffect & 0xff) - 127.5f) * (1.0f / 127.5f);
					tangent.y = (((tangentToAffect >> 8) & 0xff) - 127.5f) * (1.0f / 127.5f);
					tangent.z = (((tangentToAffect >> 16) & 0xff) - 127.5f) * (1.0f / 127.5f);
					TVector tangentDiff;
					tangentDiff.x = ((tangentDiffUlong & 0xff) - 127.5f) * (1.0f / 127.5f);
					tangentDiff.y = (((tangentDiffUlong >> 8) & 0xff) - 127.5f) * (1.0f / 127.5f);
					tangentDiff.z = (((tangentDiffUlong >> 16) & 0xff) - 127.5f) * (1.0f / 127.5f);

					tangent.x += weight * tangentDiff.x;
					tangent.y += weight * tangentDiff.y;
					tangent.z += weight * tangentDiff.z;
					tangent.Normalize();

					nx = (unsigned char)((tangent.x + 1.0f) * 127.5f);
					ny = (unsigned char)((tangent.y + 1.0f) * 127.5f);
					nz = (unsigned char)((tangent.z + 1.0f) * 127.5f);
					*tangentToAffectP = ((nz & 0xff) << 16) | ((ny & 0xff) << 8) | (nx & 0xff);

				}
			}
			else
			{
				for (unsigned int i = 0; i < m_blendShapeData.m_pBlendShapes[j].m_numVectors; i++)
				{
					unsigned int vtxID = pBlendVectors[i].m_vtxIDToAffect;
					unsigned int vtxAddressOffset = vtxID * stride;







					TVector posDiff = pBlendVectors[i].m_posDiff;
					TVector* posToAffect = (TVector*)((unsigned char*)destPositions + vtxAddressOffset);
					posToAffect->x += weight * posDiff.x;
					posToAffect->y += weight * posDiff.y;
					posToAffect->z += weight * posDiff.z;



					unsigned int nrmDiffUlong = pBlendVectors[i].m_normalAndAODiff;
					unsigned int* normalAndAOToAffectP = (unsigned int*)((unsigned char*)destNormalsAndAO + vtxAddressOffset);
					unsigned int normalAndAOToAffect = *normalAndAOToAffectP;










					TVector normal;
					normal.x = ((normalAndAOToAffect & 0xff) - 127.5f) * (1.0f / 127.5f);
					normal.y = (((normalAndAOToAffect >> 8) & 0xff) - 127.5f) * (1.0f / 127.5f);
					normal.z = (((normalAndAOToAffect >> 16) & 0xff) - 127.5f) * (1.0f / 127.5f);
					float ao = ((normalAndAOToAffect >> 24) & 0xff) * (1.0f / 255.0f);

					TVector nrmDiff;
					nrmDiff.x = ((nrmDiffUlong & 0xff) - 127.5f) * (1.0f / 127.5f);
					nrmDiff.y = (((nrmDiffUlong >> 8) & 0xff) - 127.5f) * (1.0f / 127.5f);
					nrmDiff.z = (((nrmDiffUlong >> 16) & 0xff) - 127.5f) * (1.0f / 127.5f);
					float aoDiff = ((nrmDiffUlong >> 24) & 0xff) * (1.0f / 255.0f);

					normal.x += weight * nrmDiff.x;
					normal.y += weight * nrmDiff.y;
					normal.z += weight * nrmDiff.z;
					normal.Normalize();
					ao += weight * aoDiff;
					if (ao > 1.0f)
						ao = 1.0f;

					unsigned char nx = (unsigned char)((normal.x + 1.0f) * 127.5f);
					unsigned char ny = (unsigned char)((normal.y + 1.0f) * 127.5f);
					unsigned char nz = (unsigned char)((normal.z + 1.0f) * 127.5f);
					unsigned char aoByte = (unsigned char)(ao * 255.0f);
					*normalAndAOToAffectP = ((aoByte & 0xff) << 24) | ((nz & 0xff) << 16) | ((ny & 0xff) << 8) | (nx & 0xff);

				}
			}
		}
	}



	void* vtxBufferData;
	int result = m_pVtxStreams[0].m_pVertexBuffer->Lock(m_pVtxStreams[0].m_vertexBufferOffset, m_pVtxStreams[0].m_vtxSize * m_numVtx, &vtxBufferData, 0);





	ASSERT(result == D3D_OK);

	memcpy(vtxBufferData, scratchMem, m_pVtxStreams[0].m_originalVtxDataLength);



	m_pVtxStreams[0].m_pVertexBuffer->Unlock();
	updatedVertexBuffer = true;

	delete[] scratchMem;

	TTimerManager::PopTimer(__FILE__, __LINE__);
}
