#include "StdDynArray.hpp"
#include "SHV_Swarm.h"
#include "SHV_IAlex.h"
struct TRndLight;
struct IPointSpawnPlayer;

// FUNCTION: SHH 0x10cd1a70 ?Contains@?$TArray@PAUTRndLight@@@@QBE_NABQAUTRndLight@@@Z
// FUNCTION: SHH 0x10cd1ad0 ?Clear@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAEXXZ
// FUNCTION: SHH 0x10cd1b60 ??0?$TArray@PAUIPointSpawnPlayer@@@@QAE@XZ
// FUNCTION: SHH 0x10cd1be0 ??1?$TArray@PAUIPointSpawnPlayer@@@@UAE@XZ
// FUNCTION: SHH 0x10cd1cd0 ?OnHeapSwitch@?$TArray@PAUIPointSpawnPlayer@@@@UAEXXZ
// FUNCTION: SHH 0x10cd1d10 ?OnHeapReset@?$TArray@PAUIPointSpawnPlayer@@@@UAEXXZ
// FUNCTION: SHH 0x10cd1f20 ??_G?$TArray@PAUIPointSpawnPlayer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd1f60 ??$Destroy@PAUTSwarmBone@TSwarmAttachmentManager@@@opt@@YAXPAUTSwarmBone@TSwarmAttachmentManager@@0@Z
// FUNCTION: SHH 0x10cd1fd0 ?At@?$TArray@PAUIPointSpawnPlayer@@@@QAEAAPAUIPointSpawnPlayer@@H@Z

template bool TArray<TRndLight*>::Contains(TRndLight* const&)const ;
template void TArray<TSwarmAttachmentManager::TSwarmBone>::Clear();
template TArray<IPointSpawnPlayer*>::TArray();
template TArray<IPointSpawnPlayer*>::~TArray();
template void TArray<IPointSpawnPlayer*>::OnHeapSwitch();
template void TArray<IPointSpawnPlayer*>::OnHeapReset();
template void opt::Destroy<TSwarmAttachmentManager::TSwarmBone*>(TSwarmAttachmentManager::TSwarmBone*, TSwarmAttachmentManager::TSwarmBone*);
template IPointSpawnPlayer*& TArray<IPointSpawnPlayer*>::At(int);

void IAlex::RenderReticle() // FUNCTION: SHH 0x10ccca90
{
}

void IAlex::XML_ConstructDefaults() // FUNCTION: SHH 0x10cd18b0
{
}

void IAlex::Replace_Mesh(int meshIndex) // FUNCTION: SHH 0x10cc9940
{
}

bool IAlex::Load_Mesh() // FUNCTION: SHH 0x10cc9920
{
	bool unk1 = ICharacter::Load_Mesh();
	return unk1;
}

bool IAlex::InitFlashlight() // FUNCTION: SHH 0x10ccc700
{
	m_LightFlashlight.Init();
	return true;
}

bool IAlex::Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence) // FUNCTION: SHH 0x10cce780
{
	bool unk1 = ICharacterSilentHill::Reaction_Call(params, data, ppSequence);
	return unk1;
}

void IAlex::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10ccc790
{
	ICharacter::RenderSetup(params);
	RenderReticle();
}
#include "SHV_IType.h"
#include "StdTrivialMemoryPool.h"
#include "../../SrcCore/GCore/GObjects/IStreamedCinematicManager.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "../../SrcCore/GCore/GObjects/IMessenger.h"
int IAlex::m_sCostumeIndex = 0; // GLOBAL: SHH 0x11de6480
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
IAlex::IAlex() // FUNCTION: SHH 0x10cc90d0
	: m_bSecondaryModelSet(false), m_bTertiaryModelSet(false), m_pInvestigationBound(0), m_pModelMemoryPool(0), m_bArtistFlashlightMode(false),
	  m_additionalHeadPitchDeg(0.0f), m_additionalHeadPitchDegOrig(0.0f), m_additionalHeadYawDeg(0.0f), m_additionalHeadYawDegOrig(0.0f),
	  m_additionalHeadCountdown(0.0f), m_additionalHeadCountdownOrig(0.0f), unk2378(false), unk2379(false), unk237A(false), unk237B(false), unk237C(false)
{
	pBaseInformation = &Info_Alex;
	m_UseHiResShadows = true;
	m_pSwarmAttachmentManager = new TSwarmAttachmentManager(GetID());
}
IAlex::~IAlex() // FUNCTION: SHH 0x10cc9310
{
	delete m_pModelMemoryPool;
	m_pModelMemoryPool = 0;

	if (m_pSecondaryModel.IsPtrValid() && m_pSecondaryModel.GetResourceBase()->m_flags & RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD)
	{
		m_pSecondaryModel.Free(false);
		m_pSecondaryModel = 0;
	}

	if (m_pTertiaryModel.IsPtrValid() && m_pTertiaryModel.GetResourceBase()->m_flags & RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD)
	{
		m_pTertiaryModel.Free(false);
		m_pTertiaryModel = 0;
	}
}

#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../SrcCore/GCore/GObjects/TWeaponManager.h"
#include "../../Slayer/StdGlobal/StdSlayEdStreamingCache.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
void IAlex::PreCache() // FUNCTION: SHH 0x10cc94d0
{
	ICharacter::PreCache();

	TSlayEdStreamingCacheManager* pCacheManager = 0;
	if (TGO::RunningEditor())
		pCacheManager = IStandard->base.pIF->pRes->GetSlayEdStreamingCacheManager();
	if (pCacheManager)
		pCacheManager->PushArtificialGroup("Alex Inventory");

	PrecachePickupsFromRelaunch();

	TWeaponManager::GetInstance()->PreCache("barehands");
	TWeaponManager::GetInstance()->PreCache("largeknife");
	TWeaponManager::GetInstance()->PreCache("ceremonialdagger");
	TWeaponManager::GetInstance()->PreCache("pipe");
	TWeaponManager::GetInstance()->PreCache("crowbar");
	TWeaponManager::GetInstance()->PreCache("axe");
	TWeaponManager::GetInstance()->PreCache("pulaskiaxe");
	TWeaponManager::GetInstance()->PreCache("saw");
	TWeaponManager::GetInstance()->PreCache("upgrade_pistol");
	TWeaponManager::GetInstance()->PreCache("upgrade_shotgun");
	TWeaponManager::GetInstance()->PreCache("upgrade_rifle");
	TWeaponManager::GetInstance()->PreCache("pistol");
	TWeaponManager::GetInstance()->PreCache("shotgun");
	TWeaponManager::GetInstance()->PreCache("rifle");
	TWeaponManager::GetInstance()->PreCache("laser");
	TWeaponManager::GetInstance()->PreCache("beef_jerky");
	TWeaponManager::GetInstance()->PreCache("M01_Bunny");
	TWeaponManager::GetInstance()->PreCache("M05_SpecialKey");

	if (TGO::RunningEditor())
	{
		if (pCacheManager)
			pCacheManager->PopArtificialGroup();

		TSlayEdStreamingCacheManager* pLevelCacheManager = IStandard->base.pIF->pRes->GetSlayEdStreamingCacheManager();
		if (pLevelCacheManager)
			pLevelCacheManager->PushArtificialGroup("Level-Specific Pickups");
		TWeaponManager::GetInstance()->PreCache();
		if (pLevelCacheManager)
			pLevelCacheManager->PopArtificialGroup();
	}
}















































































































































































































































































































































































































































































































































































































































void IAlex::AddLightEffectToFlashlight() // FUNCTION: SHH 0x10ccc720
{
	m_LightFlashlight.ClearSourceLightEffect();

	for (int i = 0; i < m_dLightEffects.Length() && i < 3; i++)
		m_LightFlashlight.AddSourceLightEffect(&m_dLightEffects.At(i));
}










































































































































static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}

#include "../../Slayer/Engine/eShellManager/input/input.h"
#include <dinput.h>
#include "../../SrcCore/GCore/GameExec.h"

void IAlex::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ccc7c0
{


	if (L_HoldingControl() && L_HoldingShift() && L_HoldingAlt() && IEngine()->Input()->DebugKeyState(DIK_SLASH) == 1)
	{
		if (!m_bArtistFlashlightMode)
		{
			IObject* pCamera = TGO::GetCamera();

			m_saveSource.Copy(m_LightFlashlight.m_SourceMtx);
			m_saveTarget.Copy(m_LightFlashlight.m_TargetMtx);
			m_LightFlashlight.m_SourceMtx.ConvertToObjectRelative(pCamera);
			m_LightFlashlight.m_TargetMtx.ConvertToObjectRelative(pCamera);
			m_bArtistFlashlightMode = true;
		}
		else
		{
			m_LightFlashlight.m_SourceMtx.Copy(m_saveSource);
			m_LightFlashlight.m_TargetMtx.Copy(m_saveTarget);
			m_bArtistFlashlightMode = false;
		}
	}


	ICharacterSilentHill::Tick(params);












	if (m_additionalHeadCountdown > 0.0)
	{
		float fRatio = m_additionalHeadCountdown / m_additionalHeadCountdownOrig;
		m_additionalHeadPitchDeg = m_additionalHeadPitchDegOrig * MSin(fRatio * (3.1415927f / 2.0f));
		m_additionalHeadYawDeg = m_additionalHeadYawDegOrig * MSin(fRatio * (3.1415927f / 2.0f));




		m_additionalHeadCountdown -= params.elapsed;
		if (m_additionalHeadCountdown < 0.0)
		{
			m_additionalHeadCountdownOrig = 0.0f;
			m_additionalHeadCountdown = 0.0f;
			m_additionalHeadPitchDegOrig = 0.0f;
			m_additionalHeadPitchDeg = 0.0f;
			m_additionalHeadYawDegOrig = 0.0f;
			m_additionalHeadYawDeg = 0.0f;
		}
	}
}
void IAlex::ReceiveMessage(TTriggerMessage* pMessage) // FUNCTION: SHH 0x10ccd270
{
	static TIDString tidRenderFlashlight = TIDStringLiteral("RENDER_FLASHLIGHT");
	if (tidRenderFlashlight == pMessage->m_tag)
	{
		m_LightFlashlight.RenderAtEndOfFrame();
	}

}














static IStreamedCinematicManager* s_pCinematic = 0;


void IAlex::Event_CineStart(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10ccd3d0
{
	ICharacterSilentHill::Event_CineStart(pCine);
	m_pMesh->m_updateIK = false;
	s_pCinematic = pCine;
}




void IAlex::Event_CineEnd() // FUNCTION: SHH 0x10ccd410
{
	ICharacterSilentHill::Event_CineEnd();
	m_pMesh->m_updateIK = true;
	if (s_pCinematic && s_pCinematic->m_strCinematicStream == "m14_030_010")
		ExecuteScript(TIDStringLiteral("SwitchToIdle"), 0.0f, 0);
	s_pCinematic = 0;
}















































































































































































































































































void IAlex::PreCacheSecondaryModel(const char* modelName) // FUNCTION: SHH 0x10cce7b0
{


	ASSERTMSG(IStandard->base.pIF->pRes->QueryResourceExists(modelName, RESOURCETYPE_SKELETON_MODEL), TErrorString(""));
	IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(modelName), RESOURCETYPE_MODEL, 0);
	IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(modelName), RESOURCETYPE_SKELETON_MODEL, 0);
}

void IAlex::LoadSecondaryModel(const char* modelName) // STUB: SHH 0x10cce960 // Retail stores the GetResource wrapper's result before its TIDString temporary dies, in a frame 20 bytes larger.
{


	ASSERTMSG(!m_pSecondaryModel.IsPtrValid(), TErrorString("Tertiary model already set cannot use two Tertiary models"));

	TFileName resName(modelName);
	TResource<TRndModel> pTemplate;
	pTemplate.m_pResBase = IStandard->base.pIF->Res()->GetResource(resName, RESOURCETYPE_MODEL);
	IStandard->base.pIF->Res()->Lock(pTemplate.m_pResBase, 0);
	ASSERTMSG(pTemplate.IsPtrValid(), TErrorString("Invalid Resource when loading Tertiary model"));

	m_pSecondaryModel.Allocate(RESOURCETYPE_MODEL);
	m_pSecondaryModel->CreateFromTemplate(pTemplate, 0);



	ASSERTMSG(m_pSecondaryModel.IsPtrValid(), TErrorString("Invalid Resource when loading Tertiary model"));
}





































void IAlex::PreCacheTertiaryModel(const char* modelName) // FUNCTION: SHH 0x10ccef30
{


	ASSERTMSG(IStandard->base.pIF->pRes->QueryResourceExists(modelName, RESOURCETYPE_SKELETON_MODEL), TErrorString(""));
	IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(modelName), RESOURCETYPE_MODEL, 0);
	IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(modelName), RESOURCETYPE_SKELETON_MODEL, 0);
}

void IAlex::LoadTertiaryModel(const char* modelName) // STUB: SHH 0x10ccf0e0 // Retail stores the GetResource wrapper's result before its TIDString temporary dies, in a frame 20 bytes larger.
{


	ASSERTMSG(!m_pTertiaryModel.IsPtrValid(), TErrorString("Tertiary model already set cannot use two Tertiary models"));
	TFileName resName(modelName);
	TResource<TRndModel> pTemplate;
	pTemplate.m_pResBase = IStandard->base.pIF->Res()->GetResource(resName, RESOURCETYPE_MODEL);
	IStandard->base.pIF->Res()->Lock(pTemplate.m_pResBase, 0);
	ASSERTMSG(pTemplate.IsPtrValid(), TErrorString("Invalid Resource when loading Tertiary model"));

	m_pTertiaryModel.Allocate(RESOURCETYPE_MODEL);
	m_pTertiaryModel->CreateFromTemplate(pTemplate, 0);



	ASSERTMSG(m_pTertiaryModel.IsPtrValid(), TErrorString("Invalid Resource when loading Tertiary model"));
}





































bool IAlex::AddLightExclusion(TRndLight* pLight) // FUNCTION: SHH 0x10ccf6b0
{
	if (!ICharacter::AddLightExclusion(pLight))
	{
		return false;
	}

	if (m_pTertiaryModel.IsPtrValid())
	{
		if (pLight)
		{
			m_pTertiaryModel->m_dExclusionLights.AddUnique(pLight);
		}
	}

	if (m_pSecondaryModel.IsPtrValid())
	{
		if (pLight)
		{
			m_pSecondaryModel->m_dExclusionLights.AddUnique(pLight);
		}
	}

	return true;
}

bool IAlex::RemoveLightExclusion(TRndLight* pLight) // FUNCTION: SHH 0x10ccf7e0
{
	if (!ICharacter::RemoveLightExclusion(pLight))
	{
		return false;
	}

	if (m_pSecondaryModel.IsPtrValid())
	{
		for (TRndLight** it = m_pSecondaryModel->m_dExclusionLights.Begin(); it != m_pSecondaryModel->m_dExclusionLights.End(); it++)
		{
			if (*it == pLight)
			{
				m_pSecondaryModel->m_dExclusionLights.Erase(it);
				break;
			}
		}
	}

	if (m_pTertiaryModel.IsPtrValid())
	{
		for (TRndLight** it = m_pTertiaryModel->m_dExclusionLights.Begin(); it != m_pTertiaryModel->m_dExclusionLights.End(); it++)
		{
			if (*it == pLight)
			{
				m_pTertiaryModel->m_dExclusionLights.Erase(it);
				break;
			}
		}
	}

	return true;
}
bool IAlex::RemoveAllExclusions() // FUNCTION: SHH 0x10ccf9b0
{
	if (!IObject::RemoveAllExclusions())
	{
		return false;
	}

	if (m_pSecondaryModel.IsPtrValid())
	{
		m_pSecondaryModel->m_dExclusionLights.Clear();
	}

	if (m_pTertiaryModel.IsPtrValid())
	{
		m_pTertiaryModel->m_dExclusionLights.Clear();
	}

	return true;
}
bool IAlex::ReplicateObjectExclusions(IObject* pObj) // FUNCTION: SHH 0x10ccfa80
{
	if (!IObject::ReplicateObjectExclusions(pObj))
	{
		return false;
	}

	TGMMesh* pMesh = pObj->Mesh();

	if (pMesh && pMesh->m_pModel.IsPtrValid())
	{
		for (int i = 0; i < pMesh->m_pModel->m_dExclusionLights.Length(); i++)
			AddLightExclusion(pMesh->m_pModel->m_dExclusionLights[i]);
	}

	return true;
}






// FUNCTION: SHH 0x10cd1620 ?CreateBoneInfo@ICharacterSilentHill@@MAEPAUTCharacterBoneInfo@@XZ
// FUNCTION: SHH 0x10cd16c0 ?XML_Serialize@TAlexFlashlight@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x10cd16e0 ?GetTypeInfo@IAlex@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10cd1710 ?IsTypeOf@IAlex@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10cd17b0 ?IsTypeOf@ICharacterSilentHill@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10cd1850 ?GetParentTypeInfo@IAlex@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10cd1880 ?GetTypeName@IAlex@@UAEPBDXZ
// FUNCTION: SHH 0x10cd18a0 ?IsEditorType@IAlex@@UBE_NXZ
// FUNCTION: SHH 0x10cd18c0 ??_GIAlex@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd1900 ??1TAlexFlashlight@@QAE@XZ
// FUNCTION: SHH 0x10cd1dd0 ??$XML_Element@UTAlexFlashlight@@@TXMLPropertyFormatter@@QAEXPBDAAUTAlexFlashlight@@00@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_Element<TAlexFlashlight>(char const*, TAlexFlashlight&, char const*, char const*);
// FUNCTION: SHH 0x10cd20c0 ??$XML_Element@UTAlexFlashlight@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAlexFlashlight@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TAlexFlashlight>(TXMLPropertyFormatter&, char const*, TAlexFlashlight&, char const*, char const*);
