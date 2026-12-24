#include "RenderAPI.h"
#include "RndKDTreeAgent.h"
#include "RndPortalAgent.h"
#include "RndSector.h"
#include "Scene/RndLight.hpp"
#include "RndVolumetric.h"
#include "RndReflectionPlane.h"
#include "Geometry/rndModel.h"
#include "../Geometry/RndMesh.h"
#include "../system/RndCameraState.h"
#include "System/RndDisplayManager.h"
// path: Slayer\Engine\eGraphics\scene\RndKDTreeAgent.cpp
struct TTmpLink
{
	TRndSector* m_pSector;
	TRndSceneList* m_pOutputList;
	TTmpLink* m_pNext;
};
static inline bool IsDebugRenderModeSkipping(TRndCameraBase* pCamera, TRndDebugMode mode)
{
	return !pCamera->IsLight() && TRndDisplayManager::DebugRenderModeEnabled(mode);
}



// Creates the three output lists that Execute() fills: world geometry (with reflection planes), skybox geometry
// and volumetrics. The portal agent must be set before the first Execute().
TRndKDTreeAgent::TRndKDTreeAgent() // FUNCTION: SHH 0x1110bf80
{
	InitLists(1, 3, 1);
	m_pPortalAgent = 0;
}


// Nothing to release beyond the members.
TRndKDTreeAgent::~TRndKDTreeAgent() // FUNCTION: SHH 0x1110bff0
{
}

// Lists the sectors' visible static models and, if no light is viewing, volumetrics and reflection planes.
void TRndKDTreeAgent::Execute() // FUNCTION: SHH 0x1110c010
{

	ASSERT(m_pPortalAgent);

	int hullCount;
	TRndPortalHull* pHull = m_pPortalAgent->GetHullBase(hullCount);
	TRndCameraBase* pCamera = TRndCameraState::GetCurrentBase();
	bool bIsLight = pCamera->IsLight();
	unsigned int camID = pCamera->GetID();
	TRndSMData camIDMask(0);
	TRndSceneList* pOutputList = GetOutputList(0, 0);
	ePlaneClipTest visibilityThreshold = m_pPortalAgent->m_visibilityThreshold;
	TRndSector** ppSkyBoxes;
	unsigned int numSkyBoxes = m_pPortalAgent->GetSkyBoxSectors(ppSkyBoxes);
	unsigned int sunOr = 0xffffffff;
	unsigned int portalAgentExecutionHints = m_pPortalAgent->GetExecutionHints();
	bool bDisableVolumetricsAndReflections = bIsLight || (portalAgentExecutionHints & 8);
	bool bDisableConditionalCull = (TRndDisplayManager::DebugRenderModeEnabled(static_cast<TRndDebugMode>(1)) != 0) || bDisableVolumetricsAndReflections || pCamera->IsReflection();

	TTmpLink* pVisibleSectors = 0;
	TTmpLink** ppVisibleSectors = &pVisibleSectors;
	TTmpLink* pVisibleConditionalSectors = 0;
	TTmpLink** ppVisibleConditionalSectors = &pVisibleConditionalSectors;
	TRndSMData sectorAddedMask(0);
	sectorAddedMask.SetBit(0x7e);

	ClearOutputLists();
	camIDMask.SetBit(camID);
	TRndSMData exclusionMask = m_pPortalAgent->m_exclusionCameras;
	exclusionMask |= camIDMask;
	camIDMask |= m_pPortalAgent->m_eyeMask;

	unsigned int lodActive = m_pPortalAgent->GetLODLevel();
	unsigned int isImpostored = 0x20;
	TMatrix4 camMtx;
	float yProj;
	if (lodActive != 0xffffffff)
	{
		camMtx = pCamera->GetViewMatrix();
		yProj = static_cast<TRndCamera*>(pCamera)->GetProjMatrix().ry.y;
	}

	if (pCamera->IsProjector())
	{
		TRndProjectorLight* pLight = static_cast<TRndProjectorLight*>(pCamera);
		if (pLight->m_flags & 0x400000)
		{
			isImpostored = 0;
		}
		if (pLight->m_flags & 0x800080)
		{
			sunOr = 0;
		}
	}

	while (hullCount--)
	{
		TRndConvexHull& hull = pHull->m_hull;
		TRndSector** ppSector = pHull->m_ppSector;
		unsigned int numSectors = pHull->m_numSectors;
		bool outDoorSector = false;

		if (TRndPortalAgent::GetNumValidSectors() == 0 && numSkyBoxes != 0)
		{
			ppSector = ppSkyBoxes;
			numSectors = 1;
			outDoorSector = false;
		}

		while (numSectors--)
		{
			TRndSector* pSector = *ppSector;
			if ((pSector->m_smFlags & isImpostored) == 0 && ((pSector->m_flags & 4) | sunOr) != 0)
			{
				pOutputList = GetOutputList(0, 0);
				if (pSector->m_type == 1 || pSector->m_type == 4)
				{
					outDoorSector = true;
				}
				else if (pSector->m_type == 2)
				{
					pOutputList = GetOutputList(1, 0);
				}

				if (!pSector->IsGhosted())
				{
					unsigned int numModels = pSector->m_numModels;
					TResource<TRndModel>* ppModel = pSector->m_pModels;

					if (false)
					{
						if ((pSector->m_smFlags & sectorAddedMask) == 0)
						{
							pSector->m_smFlags |= sectorAddedMask;
							TTmpLink* pLink = static_cast<TTmpLink*>(TRndStackPool::Alloc(sizeof(TTmpLink), RND_MEM_ALIGN_16));
							pLink->m_pSector = pSector;
							pLink->m_pOutputList = pOutputList;
							pLink->m_pNext = 0;

							if ((pSector->m_pPortalGeometry && (pSector->m_smFlags & 0x2002) == 0) ||
								(pSector->m_pHullGeometry && (pSector->m_smFlags & 0x40) == 0))
							{
								pSector->m_conditionalRenderID = 0xfe;
								*ppVisibleSectors = pLink;
								ppVisibleSectors = &pLink->m_pNext;
							}
							else
							{
								*ppVisibleConditionalSectors = pLink;
								ppVisibleConditionalSectors = &pLink->m_pNext;
							}
						}
					}

					if (!bDisableVolumetricsAndReflections)
					{
						for (unsigned int volumetricID = 0; volumetricID < pSector->m_numVolumetrics; ++volumetricID)
						{
							unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;
							TRndVolumetric* pVolumetric = &pSector->m_pVolumetrics[volumetricID];
							if ((pVolumetric->m_smFlags & exclusionMask) == 0 &&
								(hull.TestSphere(pVolumetric->m_bound, coherency) & VISIBILITY_NOT_INVISIBLE))
							{
								pVolumetric->m_smFlags |= camIDMask;
								GetOutputList(2, 0)->AddRenderable(pVolumetric, 1);
							}
						}

						for (unsigned int reflectionPlaneID = 0; reflectionPlaneID < pSector->m_numReflectionPlanes; ++reflectionPlaneID)
						{
							unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;
							TRndReflectionPlane* pReflectionPlane = &pSector->m_pReflectionPlanes[reflectionPlaneID];
							if ((pReflectionPlane->m_smFlags & exclusionMask) == 0 &&
								(hull.TestSphere(pReflectionPlane->m_bound, coherency) & VISIBILITY_NOT_INVISIBLE))
							{
								pReflectionPlane->m_smFlags |= camIDMask;
								GetOutputList(0, 0)->AddReflectionPlane(pReflectionPlane, RND_SCENELINK_REFLECTIONPLANE);
							}
						}
					}

					while (numModels--)
					{
						TResource<TRndModel> pModel = *ppModel;
						bool bSomethingVisible = false;

						if (lodActive != 0xffffffff)
						{
							pModel->CalculateLODAndBlendScale(camMtx, yProj);
						}

						if (pModel->m_flags & 1)
						{
							if ((pModel->m_flags & 2) == 0 && ((pModel->m_flags & 0x20) | sunOr) != 0)
							{
								if (!IsDebugRenderModeSkipping(pCamera, static_cast<TRndDebugMode>(8)))
								{
									if (pModel->IsCullable())
									{
										unsigned int numMeshes = pModel->m_numMeshes;
										for (unsigned int meshIdx = 0; meshIdx < numMeshes; ++meshIdx)
										{
											TRndMeshStatic* pMesh = pModel->GetMesh(static_cast<unsigned short>(meshIdx));
											unsigned int meshFlags = pMesh->m_flags;
											if ((pMesh->m_lodBitField & lodActive) &&
												(pMesh->m_smFlags & exclusionMask) == 0 &&
												((meshFlags & 0x60) | sunOr) != 0)
											{
												const TBoundBox& meshBound = pMesh->m_boundBox[0];
												TRndPlaneCache& clipCache = pMesh->m_clipCache;
												unsigned char clipCoherency = clipCache.GetPlane(camID);
												unsigned char newClipCoherency = clipCoherency;

												if (hull.TestBox(meshBound, newClipCoherency) & visibilityThreshold)
												{
													if (true)
													{
														pOutputList->AddRenderable(pMesh, 1);
													}
													bSomethingVisible = true;
													pMesh->m_smFlags |= camIDMask;
												}

												if (newClipCoherency != clipCoherency)
												{
													clipCache.SetPlane(camID, newClipCoherency);
												}
											}
										}
									}
									else
									{
										unsigned int numMeshes = pModel->m_numMeshes;
										for (unsigned int meshIdx = 0; meshIdx < numMeshes; ++meshIdx)
										{
											TRndMeshStatic* pMesh = pModel->GetMesh(static_cast<unsigned short>(meshIdx));
											unsigned int meshFlags = pMesh->m_flags;
											if ((pMesh->m_lodBitField & lodActive) &&
												(pMesh->m_smFlags & exclusionMask) == 0 &&
												((meshFlags & 0x60) | sunOr) != 0)
											{
												if (true)
												{
													pOutputList->AddRenderable(pMesh, 1);
												}
												bSomethingVisible = true;
												pMesh->m_smFlags |= camIDMask;
											}
										}
									}
								}
							}
							else
							{
								if (!IsDebugRenderModeSkipping(pCamera, static_cast<TRndDebugMode>(0x10)))
								{
									if ((pModel->m_smFlags & exclusionMask) == 0 && ((pModel->m_flags & 0x20) | sunOr) != 0)
									{
										if (pModel->IsCullable())
										{
											TRndPlaneCache& clipCache = pModel->m_clipCache;
											unsigned char clipCoherency = clipCache.GetPlane(camID);
											unsigned char newClipCoherency = clipCoherency;
											const TBoundBox& box = pModel->m_boundBox[0];

											if (hull.TestBox(box, newClipCoherency) & visibilityThreshold)
											{
												if (true)
												{
													pOutputList->AddRenderable(&(*pModel), 1);
												}
												pModel->m_smFlags |= camIDMask;
											}

											if (newClipCoherency != clipCoherency)
											{
												clipCache.SetPlane(camID, newClipCoherency);
											}
										}
										else
										{
											if (true)
											{
												pOutputList->AddRenderable(&(*pModel), 1);
											}
											pModel->m_smFlags |= camIDMask;
										}
									}
								}
							}

							if (bSomethingVisible)
							{
								pModel->m_smFlags |= camIDMask;
							}
						}

						++ppModel;
					}
				}
			}

			++ppSector;
			if (numSectors == 0 && outDoorSector && numSkyBoxes != 0)
			{
				ppSector = ppSkyBoxes;
				numSectors = 1;
				outDoorSector = false;
			}
		}

		++pHull;
	}

	if (false)
	{
		*ppVisibleSectors = pVisibleConditionalSectors;
		TTmpLink* pSectorLink = pVisibleSectors;
		while (pSectorLink)
		{
			TRndSector* pSector = pSectorLink->m_pSector;
			TRndSceneList* pOutputList = pSectorLink->m_pOutputList;
			unsigned int numModels = pSector->m_numModels;
			TResource<TRndModel>* ppModel = pSector->m_pModels;

			pSector->m_smFlags &= sectorAddedMask;

			while (numModels--)
			{
				TResource<TRndModel> pModel = *ppModel;
				if ((pModel->m_flags & 2) == 0)
				{
					unsigned int numMeshes = pModel->m_numMeshes;
					for (unsigned int meshIdx = 0; meshIdx < numMeshes; ++meshIdx)
					{
						TRndMeshStatic* pMesh = pModel->GetMesh(static_cast<unsigned short>(meshIdx));
						unsigned int meshFlags = pMesh->m_flags;
						if (pMesh->m_smFlags & camIDMask)
						{
							pOutputList->AddRenderable(pMesh, 1);
						}
					}
				}
				else
				{
					if (pModel->m_smFlags & camIDMask)
					{
						pOutputList->AddRenderable(pModel.GetPtr(), 1);
					}
				}

				++ppModel;
			}

			pSectorLink = pSectorLink->m_pNext;
		}
	}
}































































































































































































































































// FUNCTION: SHH 0x1110d850
