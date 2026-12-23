#include "RenderAPI.h"
#include "RndRadianceAgent.h"
#include "Scene/RndScene.h"
#include "RndPortalAgent.h"
#include "RndSector.h"
#include "RndRadiance.h"
#include "Geometry/rndRenderable.h"
#include "../RndColor.h"
#include "System/RndMemory.h"
#include "../material/RndTexture.h"
static const char* gpVShaderCaseNames[1] = { "VS_Radiance" }; static const char* gpPShaderCaseNames[1] = { "PS_Radiance" }; // no retail code reads them
// Name inferred from the constructor and destructor.
static unsigned int s_refCounter; // GLOBAL: SHH 0x11e55f60
static TMatrix4 s_lightMatrices[6]; // GLOBAL: SHH 0x11e55f70
static TResource<TRndTexture> s_falloffTexture; // GLOBAL: SHH 0x11e55f68
static TRndStructPool<TRndTexture> s_radianceTexturePool; // GLOBAL: SHH 0x11e560f0






















































































TRndRadianceAgent::TRndRadianceAgent() // FUNCTION: SHH 0x111231c0
{
	InitLists(2, 0, 1);
	++s_refCounter;
}


























TRndRadianceAgent::~TRndRadianceAgent() // FUNCTION: SHH 0x11123230
{
	--s_refCounter;
}








void TRndRadianceAgent::LoadShaders() // FUNCTION: SHH 0x11123260
{
}














void TRndRadianceAgent::UnloadShaders() // FUNCTION: SHH 0x11123270
{
}























void TRndRadianceAgent::Init() // FUNCTION: SHH 0x11123280
{
}


















































































































































void TRndRadianceAgent::CreateCubeMap(TRndTexture* pRadianceTexture, TRndColor* pColors) // FUNCTION: SHH 0x11123290
{
}














































































void TRndRadianceAgent::FactorInBeautyLightTint(TRndRenderable* pRenderable, TRGB& beautyLightCol) // FUNCTION: SHH 0x111232a0
{
}



void TRndRadianceAgent::Execute() // FUNCTION: SHH 0x111232b0
{
	TRndSceneList* pList = m_pInputLists[1];
	TRndSMData visMask(0);
	visMask.SetBit(0x7f);
	if (pList)
	{
		TRndSceneLink* pLink = pList->m_renderableList.GetHead();
		while (pLink)
		{
			TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
			TRndDynamicRenderable* pDynamic = const_cast<TRndDynamicRenderable*>(pRenderable->GetTransformParent());
			bool bUseRadianceGrid = !pDynamic->IsDisabledRadianceGrid();
			if (bUseRadianceGrid)
			{
				unsigned int beautyLit = 0;
				float beautyStrength = 0.0f;
				TRndVisualHintP_AddLight* pHint = pDynamic->GetRadianceHint();
				if (pDynamic->GetSceneManagementFlags() & visMask)
				{
					bool bGotRadiance = false;
					if (pDynamic->IsRequiringRadianceAndLightingCalc())
					{
						TRndSector* pSector;
						for (unsigned int i = 0; i < 8; ++i)
						{
							pSector = TRndPortalAgent::GetSector(pDynamic->m_currentSectors, i);
							if (!pSector)
								break;
							else if (pSector->m_pRadianceData)
								break;
						}
						if (pSector)
						{
							TRndRadiance* pRadiance = pSector->m_pRadianceData;
							if (pRadiance)
							{
								const TBoundSphere& boundSphere = pDynamic->m_boundSphere[0];
								TRndRadianceNodeHiRes radianceNode;
								float sunlightIntensity;
								if (pRadiance->GetNode(boundSphere.GetCenter(), radianceNode, sunlightIntensity, beautyLit))
								{
									if (!pHint)
									{
										pHint = pDynamic->VisualHintPersist_Light(0, 0, 0.0f, 6);
									}
									pHint->SetSunStrength(sunlightIntensity);
									if (bUseRadianceGrid)
									{
										TRndRadianceColourHiRes* pSrc = radianceNode.m_light;
										TRndColor* pDst = pHint->GetAmbient();
										unsigned int count = 6;
										while (count--)
										{
											*pDst = pSrc->GetRGB();
											++pDst;
											++pSrc;
										}
										bGotRadiance = true;
									}
								}
							}
						}
						pDynamic->ClearCalcRadianceAndLightingFlag();
					}
				}
			}
			pLink = pLink->m_pNext;
		}
	}
}











































































































// FUNCTION: SHH 0x11123a70

// FUNCTION: SHH 0x11123ab0

// FUNCTION: SHH 0x11123bf0

// FUNCTION: SHH 0x11123cb0

// FUNCTION: SHH 0x11123d40 ?Shutdown@?$TRndStructPool@UTRndTexture@@@@QAEXXZ
