#include "RenderAPI.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "SHV_Swarm.h"
#include "SHV_IAlex.h"
#include "CameraDebugModes.h"
#include "CharTickEventTypeNames.h"
#include "CharLoadEventTypeNames.h"
struct TRndLight;
struct IPointSpawnPlayer;
// include: c:\slayer\PC\Slayer\StdOS
















// Does nothing: the constructor has already set the defaults.
inline void IAlex::XML_ConstructDefaults() // FUNCTION: SHH 0x10cd18b0
{
}




























#include "SHV_IType.h"
#include "StdTrivialMemoryPool.h"
#include "../../SrcCore/GCore/GObjects/IStreamedCinematicManager.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "../../SrcCore/GCore/GObjects/IMessenger.h"
int IAlex::m_sCostumeIndex = 0; // GLOBAL: SHH 0x11de6480
#include "Geometry/rndModel.h"



























#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../SrcCore/GCore/GObjects/TWeaponManager.h"
#include "../../Slayer/StdGlobal/StdSlayEdStreamingCache.h"
#include "../../SrcCore/GCore/GObjects/GO.h"















// Starts with Alex's character data, high-resolution shadows and a manager for the points where swarm creatures
// can attach to him. No extra model is loaded, and no extra head turn is active.
IAlex::IAlex() // FUNCTION: SHH 0x10cc90d0
	: m_bSecondaryModelSet(false), m_bTertiaryModelSet(false), m_pInvestigationBound(0), m_pModelMemoryPool(0), m_bArtistFlashlightMode(false),
	  m_additionalHeadPitchDeg(0.0f), m_additionalHeadPitchDegOrig(0.0f), m_additionalHeadYawDeg(0.0f), m_additionalHeadYawDegOrig(0.0f),
	  m_additionalHeadCountdown(0.0f), m_additionalHeadCountdownOrig(0.0f), unk2378(false), unk2379(false), unk237A(false), unk237B(false), unk237C(false)
{
	pBaseInformation = &Info_Alex;
	m_UseHiResShadows = true;
	m_pSwarmAttachmentManager = new TSwarmAttachmentManager(GetID());
}
// Releases the secondary and tertiary models created for him. The pool of model memory is never created.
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

#include "../../SrcCore/GCore/GObjects/IWoundManager.h"
#include "../../SrcCore/GCore/GObjects/WpnComAmmo.h"
#include "SceneBoneAnimAPI.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "../../SrcCore/GCore/GObjects/InstanceProperties.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
#include "ScriptCharacter.h"



// Loads ahead of time the pickups of a saved game and Alex's fixed list of weapons and story items. In the
// editor, it also loads the pickups of the level, each group in its own part of the streaming cache.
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
// Sets up the flashlight settings and the IK for feet and held items, unless the level heap is in use.
bool IAlex::Init() // FUNCTION: SHH 0x10cc96d0
{
	if (!ICharacterSilentHill::Init())
		return false;

	if (!Mem_IsInLevelHeap())
	{
		{
			const InstanceTemplates::TXMLPropertyTemplate* t = FindPropertyTemplate(TIDString("AlexStatic"));
			if (t)
			{
				TFlashlightProperties* pProps = m_LightFlashlight.GetProperties();
				TFlashlightProperties* pTemplateProperties = ((IAlex*)t->GetInstance())->m_LightFlashlight.GetProperties();
				*pProps = *pTemplateProperties;
				TFlashlightOmniProperties* pOmniProps = m_LightFlashlight.GetOmniProperties();
				TFlashlightOmniProperties* pTemplateOmniProperties = ((IAlex*)t->GetInstance())->m_LightFlashlight.GetOmniProperties();
				pTemplateOmniProperties->m_bRenderingNow = false;
				*pOmniProps = *pTemplateOmniProperties;
			}
		} {
			void* SkelInst = m_pMesh->GetSkelInst();
			m_pFootIK = new TFootIK(SkelInst, this);
			m_pHeldItemIK = new THeldItemIK(SkelInst, this);
			TAnimationAPI::Skel_RegisterCallback(SkelInst, m_pFootIK);
			TAnimationAPI::Skel_RegisterCallback(SkelInst, m_pHeldItemIK);
			m_pMesh->m_updateIK = true;
			m_pMesh->ForceIKUpdate();
			if (TGO::GetPlayer() == this)
			{
				InitFlashlight();
				SetManagerFlags(managerFlags | 8);
			}
		}
	}

	return true;
}
// Shorthand for the engine interface.
static inline TEInterface* IEngine() { return IStandard->base.pIF; }































































































// Loads Alex's mesh, just as the base class does.
bool IAlex::Load_Mesh() // FUNCTION: SHH 0x10cc9920
{
	bool unk1 = ICharacter::Load_Mesh();
	return unk1;
}
// Does nothing: the mesh is never replaced this way.
void IAlex::Replace_Mesh(int meshIndex) // FUNCTION: SHH 0x10cc9940
{
}
// Loads the model of the chosen costume. Does nothing for costume 0, the normal clothes.
void IAlex::LoadCostume() // FUNCTION: SHH 0x10cc9950
{
	if (m_sCostumeIndex == 0)
	{
		if (IStandard->base.pIF->pStaticParams->costumeIndex == 0)
			return;
		m_sCostumeIndex = IStandard->base.pIF->pStaticParams->costumeIndex;
	}

	if (m_pCostumeModel.IsPtrValid())
		IStandard->base.pIF->Res()->Unlock(m_pCostumeModel.m_pResBase, true, false);

	TFileName resName(pBaseInformation->m_dMeshData[m_sCostumeIndex].m_pMeshNameHR, LOWERCASE);
	TResource<TRndModel> pTemplate;
	IStandard->base.pIF->Res()->GetResource(pTemplate, resName, RESOURCETYPE_MODEL);
	IStandard->base.pIF->Res()->Lock(pTemplate.m_pResBase, 0);
	m_pCostumeModel.Allocate(RESOURCETYPE_MODEL);
	m_pCostumeModel->CreateFromTemplate(pTemplate, 0);
}
// Puts the costume on Alex and sets up its variation and wounds. Does nothing for costume 0.
void IAlex::ReplaceModelWithCostume() // FUNCTION: SHH 0x10cc9b00
{
	if (m_sCostumeIndex == 0)
		return;
	if (m_pMesh->m_pModel == m_pCostumeModel)
		return;

	if (m_pMesh->m_pModel.IsPtrValid())
	{
		m_pMesh->m_pModel->RemoveFromAllRenderLists();
		m_pMesh->m_pModel->VisualHint_RemoveLights();
	}

	if (!m_pOriginalModel.IsPtrValid())
		m_pOriginalModel = m_pMesh->m_pModel;

	m_pMesh->m_pModel = m_pCostumeModel;
	m_pMesh->RemapSkeleton();
	m_pMesh->m_pModel->SetAsCharacter();
	m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
	m_pMesh->m_pModel->EnableMotionBlur();

	if (m_idsVariationName.IsEmpty())
		m_idsVariationName = TIDStringLiteral("Default");
	static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->InitCharacterVariation(this);
	static_cast<IWoundManager*>(IWoundManager::GetSingleton())->ResetCharacterWounds(this, false);
	static_cast<IWoundManager*>(IWoundManager::GetSingleton())->InitCharacterWounds(this);
}

#include "../../SrcCore/GCore/GObjects/IPoint.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "../../SrcCore/GCore/VariableDefinition.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
// Prepares Alex for a level: costume, saved pickups, the weapons due by this map, flashlight and health.
void IAlex::InitInLevel() // FUNCTION: SHH 0x10cc9da0
{
	if (m_dLightEffects.IsEmpty())
	{
		TArray<IPointSpawnPlayer*> dSpawnPoints;
		TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dSpawnPoints), TProximity(), IPointSpawnPlayer::GetClassScriptDef(), true, (unsigned int)-1, true);
		for (unsigned int i = 0, num = dSpawnPoints.Length(); i < num; ++i)
		{
			if (dSpawnPoints[i]->m_dLightEffects.Length())
			{
				m_dLightEffects = dSpawnPoints[i]->m_dLightEffects;
				i = num; // R36: ends the loop instead of a break
			}
		}
	}













	LoadCostume();

	ReplaceModelWithCostume();

	ICharacterSilentHill::InitInLevel();

	IObject* pPlayer = TGO::GetPlayer(); // R36: unused, a dead store retail keeps

	LoadPickupsFromRelaunch();
	UpgradePickupsFromRelaunch();

	TCharacterInventory* pInventory = Inventory();
	ASSERT(pInventory);

	TString mapName;
	TGO::Map_QueryName(mapName);
	int levelIndex = 15;
	if (!StrICmp(*mapName, "M01_Nightmare"))
		levelIndex = 1;
	else if (!StrICmp(*mapName, "M02_SGTown1"))
		levelIndex = 2;
	else if (!StrICmp(*mapName, "M03_Alex1"))
		levelIndex = 3;
	else if (!StrICmp(*mapName, "M04_SGTown2"))
	{
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->spawnIndex == 10540)
			levelIndex = 9;
		else
			levelIndex = 4;
	}
	else if (!StrICmp(*mapName, "M05_Hotel"))
		levelIndex = 5;
	else if (!StrICmp(*mapName, "M06_SGTown3"))
		levelIndex = 0;
	else if (!StrICmp(*mapName, "M06_SGTown3b"))
		levelIndex = 6;
	else if (!StrICmp(*mapName, "M07_Descent"))
		levelIndex = 7;
	else if (!StrICmp(*mapName, "M08_SGTown4"))
		levelIndex = 8;
	else if (!StrICmp(*mapName, "M08B_SGTown4"))
		levelIndex = 9;
	else if (!StrICmp(*mapName, "M09_Alex2"))
		levelIndex = 9;
	else if (!StrICmp(*mapName, "M09_050B_Lake"))
		levelIndex = 10;
	else if (!StrICmp(*mapName, "M10A_SHTown1"))
		levelIndex = 10;
	else if (!StrICmp(*mapName, "M10B_SHTown2"))
		levelIndex = 10;
	else if (!StrICmp(*mapName, "M11_Prison"))
		levelIndex = 11;
	else if (!StrICmp(*mapName, "M12_SHTown2"))
		levelIndex = 12;
	else if (!StrICmp(*mapName, "M13_Church"))
		levelIndex = 13;
	else if (!StrICmp(*mapName, "M14_Lair"))
		levelIndex = 0;
	else if (!StrICmp(*mapName, "shell"))
		levelIndex = 0;
	if (!StrICmp(*mapName, "ct_combattest") || !StrICmp(*mapName, "ct_navigationtest") || !StrICmp(*mapName, "keygrab"))
		levelIndex = 15;

	const bool bLargeKnife = levelIndex >= 2;
	const bool bPipe = levelIndex >= 4;
	const bool bAxe = levelIndex >= 6;
	const bool bCeremonialDagger = levelIndex >= 9;
	const bool bPistol = levelIndex >= 5;
	const bool bShotgun = levelIndex >= 6;
	const bool bRifle = levelIndex >= 15;
	const bool bLaser = levelIndex >= 15;
	const bool bSaw = levelIndex >= 15; // R36: unused, the saw below tests bLaser
	const bool bBunny = levelIndex == 1 || levelIndex == 15;
	const bool bLevel4 = levelIndex == 4; // R36: unused
	const bool bSpecialKey = levelIndex == 5;

	if (!pInventory->FindByName("barehands"))
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("barehands"), 0, false, true);
	if (bLargeKnife && !pInventory->FindByName("largeknife"))
	{
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("largeknife"), 0, false, true);
		if (bCeremonialDagger && !pInventory->FindByName("ceremonialdagger"))
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("ceremonialdagger"), 0, false, true);
		else
			LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("largeknife"), TWeaponManager::GetInstance()->GetWeaponID("ceremonialdagger"));
	}
	if (bPipe && !pInventory->FindByName("pipe"))
	{
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("pipe"), 0, false, true);
		LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("pipe"), TWeaponManager::GetInstance()->GetWeaponID("crowbar"));
	}
	if (bAxe && !pInventory->FindByName("axe"))
	{
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("axe"), 0, false, true);
		LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("axe"), TWeaponManager::GetInstance()->GetWeaponID("pulaskiaxe"));
	}
	if (bPistol && !pInventory->FindByName("pistol"))
	{
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("pistol"), 0, false, true);
		LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("pistol"), TWeaponManager::GetInstance()->GetWeaponID("pistol_upgrade"));
	}
	if (bShotgun && !pInventory->FindByName("shotgun"))
	{
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("shotgun"), 0, false, true);
		LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("shotgun"), TWeaponManager::GetInstance()->GetWeaponID("shotgun_upgrade"));
	}
	if (bRifle && !pInventory->FindByName("rifle"))
	{
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("rifle"), 0, false, true);
		LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("rifle"), TWeaponManager::GetInstance()->GetWeaponID("rifle_upgrade"));
	}
	if (bLaser && !pInventory->FindByName("laser"))
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("laser"), 0, false, true);
	if (bLaser && !pInventory->FindByName("saw"))
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("saw"), 0, false, true);
	if (bBunny && !pInventory->FindByName("M01_Bunny"))
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("M01_Bunny"), 0, false, true);
	if (bSpecialKey && !pInventory->FindByName("M05_SpecialKey"))
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("m05_SpecialKey"), 0, false, true);

	if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 4)
	{
		if (levelIndex == 7 && !pInventory->FindByName("firstaid"))
		{
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("firstaid"), 0, false, true);
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("firstaid"), 0, false, true);
		}
	}

	bool bEquipPickup = true;
	TVariableDefinition variableDef;
	bool bFound = TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("HideAllWeapons"), variableDef);
	if (bFound && variableDef.m_bValue)
		bEquipPickup = false;
	TString levelName;
	TGO::Map_QueryName(levelName);
	if (!StrICmp(*levelName, "m14_lair"))
		bEquipPickup = false;
	if (bEquipPickup && IStandard->base.pIF->pStaticParams->equippedPickup.Length() > 0)
	{
		int weaponId = TWeaponManager::GetInstance()->GetWeaponID(*IStandard->base.pIF->pStaticParams->equippedPickup);
		TSlongMessage equipMessage(0, weaponId);
		ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (pCharacter)
			pCharacter->ExecuteScript(TIDStringLiteral("GUI_EquipEvent"), 0.0f, &equipMessage);
	}

	m_headtrackmgr.GetTargetSelector().Reset();
	AddLightEffectToFlashlight();
	m_LightFlashlight.InitInLevel();
	if (StrIStr(*mapName, "M15"))
		static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->TurnPartOff(this, TIDStringLiteral("FlashLight:FlashLight"));
	else if (unk2379 || unk237B)
		static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->TurnPartOn(this, TIDStringLiteral("FlashLight:FlashLight"));
	if (unk2379 || unk237A)
		static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->TurnPartOn(this, TIDStringLiteral("WalkieTalkie_01:polySurface8"));

	if (m_pMesh && m_pMesh->m_pModel.IsPtrValid())
		m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);

	int savedPlayerHealth = (int)IEngine()->pStaticParams->playerHealth;
	if (savedPlayerHealth)
		m_health.current = (float)savedPlayerHealth;

	if (unk237C)
	{
		if (IStandard->base.pIF->pDynamicParams->nDifficultyLevel == 0 && m_health.current < 50.0)
			m_health.current = 50.0f;
		else if (IStandard->base.pIF->pDynamicParams->nDifficultyLevel == 1 && m_health.current < 25.0)
			m_health.current = 25.0f;
	}
	unk237C = false;

	IWoundManager* pWoundManager = static_cast<IWoundManager*>(IWoundManager::GetSingleton());
	pWoundManager->ResetCharacterWounds(this, false);
	unk2378 = true;
}












#include "../../SrcCore/GCore/GObjects/CharScriptImplement.h"
#include "../../SrcCore/GCore/GObjects/GCharGrappling.h"
#include "../../SrcCore/GCore/GObjects/TargetFinder.h"
#include "ScriptSequenceEditor.h"
#include "SHV_TSilentHillLoadSaveInterface.h"



























































































































































// When a map is unloaded, separates Alex from everything that goes away with it: lights, targets, grapples, his
// physics controller and items that only exist in the level. The costume and the other extra models are
// released, and his original model comes back.
void IAlex::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10ccb830
{
	if (eEvent == MAPEVENT_Unload)
	{
		TFlashlightOmniProperties* pOmni = m_LightFlashlight.GetOmniProperties();
		if (pOmni)
			pOmni->RemoveFromRenderLists();
		m_LightFlashlight.OnMapUnload();
		m_LightFlashlight.HandleModelDestruction(m_pMesh->m_pModel.GetPtr());

		Mtx_SetWorld(TMatrix4::IDENTITY, true);
		TGO::Hier_SetParent(0, this);
		m_script->m_scriptData->m_pTargetFinder->SetTarget(-1);
		static_cast<IWoundManager*>(IWoundManager::GetSingleton())->ResetCharacterWounds(this, true);
		m_headtrackmgr.GetTargetSelector().Reset();

		if (m_pInventory)
		{
			for (int i = m_pInventory->Items().Length() - 1; i >= 0; --i)
			{
				IPickup* pPickup = m_pInventory->Items()[i];
				if (!Mem_DataIsInGlobalHeap(pPickup))
				{
					pPickup->SetAttachment(0);
					pPickup->SetAttachment2(0);
					m_pInventory->Remove(pPickup);
				}
				else if (pPickup->Mesh())
				{
					pPickup->Mesh()->FreeLevelData();
				}
			}
		}

		if (m_pMesh)
			m_pMesh->FreeLevelData();

		if (pScriptData && pScriptData->m_grappleManager)
			pScriptData->m_grappleManager->Reset();

		if (!Mem_DataIsInGlobalHeap(m_lastReaction))
		{
			delete m_lastReaction;
			m_lastReaction = 0;
		}
		if (!Mem_DataIsInGlobalHeap(DLG.m_charTable))
		{
			delete DLG.m_charTable;
			DLG.m_charTable = 0;
		}

		m_health.isDead = false;
		m_isDeathInitiated = false;

		if (Inventory())
			Inventory()->SetLastHeld(0);

		m_script->OnMapUnload();
		TInGameSequenceEditor::Cleanup();
		TGMMesh::OnMapUnload();
		m_pInteractiveMesh = 0;

		if (m_pMesh && m_pMesh->m_pModel.IsPtrValid())
		{
			TRndModel* pModel = m_pMesh->m_pModel.GetPtr();
			pModel->RemoveVisualHintFromMaterial(TResource<TRndMaterial>::Null, RND_VISUALHINT_ADDLIGHT);
			pModel->RemoveVisualHintFromMaterial(TResource<TRndMaterial>::Null, RND_VISUALHINT_LIGHTBATCH);
		}

		m_notifiedKillerOfDeath = false;
		m_timeSinceDeathInitiated = 0.0f;

		if (m_pCostumeModel.IsPtrValid() && (m_pCostumeModel.GetResourceBase()->m_flags & RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD))
		{
			m_LightFlashlight.HandleModelDestruction(m_pCostumeModel.GetPtr());
			m_pCostumeModel->VisualHint_RemoveLights();
			m_pCostumeModel->RemoveFromAllRenderLists();
			m_pCostumeModel.Free(false);
			m_pCostumeModel = 0;
		}

		if (m_pSecondaryModel.IsPtrValid() && (m_pSecondaryModel.GetResourceBase()->m_flags & RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD) && !Mem_DataIsInGlobalHeap(m_pSecondaryModel.GetPtr()))
		{
			m_LightFlashlight.HandleModelDestruction(m_pSecondaryModel.GetPtr());
			m_pSecondaryModel->VisualHint_RemoveLights();
			m_pSecondaryModel->RemoveFromAllRenderLists();
			m_pSecondaryModel.Free(false);
			m_pSecondaryModel = 0;
		}

		if (m_pTertiaryModel.IsPtrValid() && (m_pTertiaryModel.GetResourceBase()->m_flags & RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD) && !Mem_DataIsInGlobalHeap(m_pTertiaryModel.GetPtr()))
		{
			m_LightFlashlight.HandleModelDestruction(m_pTertiaryModel.GetPtr());
			m_pTertiaryModel->VisualHint_RemoveLights();
			m_pTertiaryModel->RemoveFromAllRenderLists();
			m_pTertiaryModel.Free(false);
			m_pTertiaryModel = 0;
		}

		if (m_pOriginalModel.IsPtrValid())
		{
			m_pMesh->m_pModel = m_pOriginalModel;
			m_pMesh->RemapSkeleton();
			m_pMesh->m_pModel->SetAsCharacter();
			m_LightFlashlight.HandleModelDestruction(m_pMesh->m_pModel.GetPtr());
			m_pOriginalModel = 0;
		}

		if (m_pMesh && m_pMesh->m_pModel.IsPtrValid())
		{
			TRndModel* pModel = m_pMesh->m_pModel.GetPtr();
			pModel->SetAsCharacter();
			pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
			TFlashlightOmniProperties* pOmni = m_LightFlashlight.GetOmniProperties();
			if (pOmni)
				pOmni->RemoveFromRenderLists();
			m_LightFlashlight.OnMapUnload();
			m_LightFlashlight.HandleModelDestruction(m_pMesh->m_pModel.GetPtr());
		}

		m_script->m_scriptData->m_grappleManager->Release();
		Sessions::TSilentHillLoadSaveInterface::OnMapUnload();
		m_AllowPhysicsControllerToDelete = true;
		if (m_pPhysicsControl)
			Phys_RemoveController();
		TSwarmAttachmentManager::OnMapUnload();
		m_LightFlashlight.HandleModelDestruction(m_pMesh->m_pModel.GetPtr());
	}

	ICharacterSilentHill::Singleton_OnMapEvent(szMapName, eEvent, flags);
}

#include "input.h"
#include <dinput.h>
#include "../../SrcCore/GCore/GameExec.h"


// Creates the flashlight's lights. Always returns true.
bool IAlex::InitFlashlight() // FUNCTION: SHH 0x10ccc700
{
	m_LightFlashlight.Init();
	return true;
}
// Gives the flashlight the light effects set for Alex, but no more than three.
void IAlex::AddLightEffectToFlashlight() // FUNCTION: SHH 0x10ccc720
{
	m_LightFlashlight.ClearSourceLightEffect();

	for (int i = 0; i < m_dLightEffects.Length() && i < 3; i++)
		m_LightFlashlight.AddSourceLightEffect(&m_dLightEffects.At(i));
}
// Does the base class's render setup. The reticle call after it draws nothing.
void IAlex::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10ccc790
{
	ICharacter::RenderSetup(params);
	RenderReticle();
}
// Fades an extra head turn that nothing applies. Ctrl+Shift+Alt+/ ties the flashlight to the camera and back.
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

static IStreamedCinematicManager* s_pCinematic = 0;





































// Draws nothing: Alex has no reticle of his own here.
void IAlex::RenderReticle() // FUNCTION: SHH 0x10ccca90
{
}
// Puts the pickups of a saved game back into the inventory, with loaded and spare ammunition for guns.
void IAlex::LoadPickupsFromRelaunch() // FUNCTION: SHH 0x10cccaa0
{
	TString& savedPickups = IEngine()->pStaticParams->savedPickups;
	if (savedPickups.IsEmpty())
		return;

	TArray<TString> dPickupList;
	savedPickups.GetDelimited(dPickupList, ',', false);
	Inventory()->IsLoading(true);

	for (int i = 0, num = dPickupList.Length(); i < num; ++i)
	{
		TArray<TString> dPickupInfo;
		dPickupList[i].GetDelimited(dPickupInfo, ':', false);
		if (dPickupInfo.Length() < 4)
			continue;

		TIDString name(*dPickupInfo[0]);
		int iWeaponId = TWeaponManager::GetInstance()->GetWeaponID(name);
		IPickup* pPickup = LoadInventoryItem(iWeaponId, 0, false, true);
		IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup);
		if (pWeapon && pWeapon->Weapon_HasRangedComponent())
		{
			int ammoInClip = AToI(*dPickupInfo[1]);
			int unloadedAmmo = AToI(*dPickupInfo[2]);
			int maxClipAmmo = AToI(*dPickupInfo[3]);
			TArray<TWeaponComponentBase*> dComponentList;
			pWeapon->GetComponents("Ammo", dComponentList);
			if (dComponentList.Length() > 0)
			{
				TWeaponComponentAmmo* pAmmo = (TWeaponComponentAmmo*)dComponentList[0];
				pAmmo->SetCurrentAmmoInClip(ammoInClip);
				pAmmo->SetUnloadedAmmo(unloadedAmmo);
				pAmmo->SetAmmoPerClip(maxClipAmmo);
				pAmmo->SetAmmoToReload(maxClipAmmo);
				pAmmo->SetMaxUnloadedAmmo(maxClipAmmo * 2);
			}
		}
	}

	Inventory()->IsLoading(false);
}
// Marks each weapon as upgraded if the inventory holds its upgrade, such as the crowbar for the pipe.
void IAlex::UpgradePickupsFromRelaunch() // FUNCTION: SHH 0x10ccce70
{
	if (Inventory()->FindByName("ceremonialdagger"))
		m_script->Weapon_Upgrade("largeknife", "ceremonialdagger");
	if (Inventory()->FindByName("crowbar"))
		m_script->Weapon_Upgrade("pipe", "crowbar");
	if (Inventory()->FindByName("pulaskiaxe"))
		m_script->Weapon_Upgrade("axe", "pulaskiaxe");
	if (Inventory()->FindByName("upgrade_pistol"))
		m_script->Weapon_Upgrade("pistol", "upgrade_pistol");
	if (Inventory()->FindByName("upgrade_shotgun"))
		m_script->Weapon_Upgrade("shotgun", "upgrade_shotgun");
	if (Inventory()->FindByName("upgrade_rifle"))
		m_script->Weapon_Upgrade("rifle", "upgrade_rifle");
}
// Loads the pickups of a saved game ahead of time. Returns false if there are none.
bool IAlex::PrecachePickupsFromRelaunch() // FUNCTION: SHH 0x10ccd0e0
{
	if (!IEngine()->pStaticParams)
		return false;
	TString& savedPickups = IEngine()->pStaticParams->savedPickups;
	if (savedPickups.IsEmpty())
		return false;

	TArray<TString> dPickupList;
	savedPickups.GetDelimited(dPickupList, ',', false);
	for (int i = 0, num = dPickupList.Length(); i < num; ++i)
	{
		TArray<TString> dPickupInfo;
		dPickupList[i].GetDelimited(dPickupInfo, ':', false);
		if (dPickupInfo.Length() < 3)
			continue;
		TWeaponManager::GetInstance()->PreCache(*dPickupInfo[0]);
	}
	return true;
}
// Draws the flashlight at the end of the frame when the message asks for it. Ignores all other messages.
void IAlex::ReceiveMessage(TTriggerMessage* pMessage) // FUNCTION: SHH 0x10ccd270
{
	static TIDString tidRenderFlashlight = TIDStringLiteral("RENDER_FLASHLIGHT");
	if (tidRenderFlashlight == pMessage->m_tag)
	{
		m_LightFlashlight.RenderAtEndOfFrame();
	}

}
// Reads or writes Alex's flashlight settings, after the properties that every object has.
void IAlex::XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t) // FUNCTION: SHH 0x10ccd380
{
	IObject::XML_Serialize(t);
	t.GetFormattter().XML_Element("Flashlight", m_LightFlashlight, 0, "id");
}
// Switches Alex's IK off for the length of a cinematic and remembers which one it is.
void IAlex::Event_CineStart(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10ccd3d0
{
	ICharacterSilentHill::Event_CineStart(pCine);
	m_pMesh->m_updateIK = false;
	s_pCinematic = pCine;
}
// Switches the IK back on. After the cinematic "m14_030_010", Alex also goes back to idle.
void IAlex::Event_CineEnd() // FUNCTION: SHH 0x10ccd410
{
	ICharacterSilentHill::Event_CineEnd();
	m_pMesh->m_updateIK = true;
	if (s_pCinematic && s_pCinematic->m_strCinematicStream == "m14_030_010")
		ExecuteScript(TIDStringLiteral("SwitchToIdle"), 0.0f, 0);
	s_pCinematic = 0;
}
// Gives Alex the weapons he lacks at this point of the story, but only in M06_SGTown3 and M14_Lair.
void IAlex::RestoreInventroy() // FUNCTION: SHH 0x10ccd4d0
{
	TString mapName;
	TGO::Map_QueryName(mapName);

	if (StrICmp(*mapName, "M06_SGTown3") == 0)
	{
		TCharacterInventory* pInventory = Inventory();
		ASSERT(pInventory);
		if (pInventory->FindByName("largeknife") == 0)
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("largeknife"), 0, false, true);

		if (pInventory->FindByName("pipe") == 0)
		{
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("pipe"), 0, false, true);
			LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("pipe"), TWeaponManager::GetInstance()->GetWeaponID("crowbar"));
		}

		if (pInventory->FindByName("axe") == 0)
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("axe"), 0, false, true);

		if (pInventory->FindByName("pistol") == 0)
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("pistol"), 0, false, true);
	}



	else if (StrICmp(*mapName, "M14_Lair") == 0)
	{
		TCharacterInventory* pInventory = Inventory();
		ASSERT(pInventory);
		if (pInventory->FindByName("largeknife") == 0)
		{
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("largeknife"), 0, false, true);
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("ceremonialdagger"), 0, false, true);
		}
		if (pInventory->FindByName("pipe") == 0)
		{
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("pipe"), 0, false, true);
			LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("pipe"), TWeaponManager::GetInstance()->GetWeaponID("crowbar"));
		}
		if (pInventory->FindByName("axe") == 0)
		{
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("axe"), 0, false, true);
			LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("axe"), TWeaponManager::GetInstance()->GetWeaponID("pulaskiaxe"));
		}
		if (pInventory->FindByName("pistol") == 0)
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("pistol"), 0, false, true);
		if (pInventory->FindByName("shotgun") == 0)
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("shotgun"), 0, false, true);
	}
}








// Gives Alex one of the story weapons if he doesn't have it. The large knife comes with the ceremonial dagger.
// The pipe and axe are linked to their upgrades, but only if he already carries those. Any other name is
// ignored.
void IAlex::RestoreInventoryItem(const TString& sWeaponName) // FUNCTION: SHH 0x10ccda30
{
	TCharacterInventory* pInventory = Inventory();
	ASSERT(pInventory);
	if (TIDString(sWeaponName) == TIDString("largeknife"))
	{
		if (pInventory->FindByName("largeknife") == 0)
		{
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("largeknife"), 0, false, true);
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("ceremonialdagger"), 0, false, true);
		}
	}
	else if (TIDString(sWeaponName) == TIDString("pipe"))
	{
		if (pInventory->FindByName("pipe") == 0)
		{
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("pipe"), 0, false, true);
			LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("pipe"), TWeaponManager::GetInstance()->GetWeaponID("crowbar"));
		}
	}
	else if (TIDString(sWeaponName) == TIDString("axe"))
	{
		if (pInventory->FindByName("axe") == 0)
		{
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("axe"), 0, false, true);
			LinkWeaponUpgrade(TWeaponManager::GetInstance()->GetWeaponID("axe"), TWeaponManager::GetInstance()->GetWeaponID("pulaskiaxe"));
		}
	}
	else if (TIDString(sWeaponName) == TIDString("pistol"))
	{
		if (pInventory->FindByName("pistol") == 0)
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("pistol"), 0, false, true);
	}
	else if (TIDString(sWeaponName) == TIDString("shotgun"))
	{
		if (pInventory->FindByName("shotgun") == 0)
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("shotgun"), 0, false, true);
	}
	else if (TIDString(sWeaponName) == TIDString("rifle"))
	{
		if (pInventory->FindByName("rifle") == 0)
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("rifle"), 0, false, true);
	}
	else if (TIDString(sWeaponName) == TIDString("laser"))
	{
		if (pInventory->FindByName("laser") == 0)
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("laser"), 0, false, true);
	}
	else if (TIDString(sWeaponName) == TIDString("saw"))
	{
		if (pInventory->FindByName("saw") == 0)
			LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("saw"), 0, false, true);
	}
}
// Chooses the reaction to a hit, just as the base class does.
bool IAlex::Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence) // FUNCTION: SHH 0x10cce780
{
	bool unk1 = ICharacterSilentHill::Reaction_Call(params, data, ppSequence);
	return unk1;
}
















// Loads the model and skeleton for the secondary model ahead of time.
void IAlex::PreCacheSecondaryModel(const char* modelName) // FUNCTION: SHH 0x10cce7b0
{


	ASSERTMSG(IStandard->base.pIF->pRes->QueryResourceExists(modelName, RESOURCETYPE_SKELETON_MODEL), TErrorString(""));
	IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(modelName), RESOURCETYPE_MODEL, 0);
	IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(modelName), RESOURCETYPE_SKELETON_MODEL, 0);
}
// Creates the secondary model from the named file. Alex must not have one yet.
void IAlex::LoadSecondaryModel(const char* modelName) // FUNCTION: SHH 0x10cce960
{


	ASSERTMSG(!m_pSecondaryModel.IsPtrValid(), TErrorString("Tertiary model already set cannot use two Tertiary models"));

	TFileName resName(modelName);
	TResource<TRndModel> pTemplate;
	IStandard->base.pIF->Res()->GetResource(pTemplate, resName, RESOURCETYPE_MODEL);
	IStandard->base.pIF->Res()->Lock(pTemplate.m_pResBase, 0);
	ASSERTMSG(pTemplate.IsPtrValid(), TErrorString("Invalid Resource when loading Tertiary model"));

	m_pSecondaryModel.Allocate(RESOURCETYPE_MODEL);
	m_pSecondaryModel->CreateFromTemplate(pTemplate, 0);



	ASSERTMSG(m_pSecondaryModel.IsPtrValid(), TErrorString("Invalid Resource when loading Tertiary model"));
}
// Meant to show Alex with the secondary model, but by mistake puts the tertiary model on him.
void IAlex::SwapForSecondaryModel() // FUNCTION: SHH 0x10ccec60
{


	ASSERTMSG(m_pSecondaryModel.IsPtrValid(), TErrorString("Invalid Resource when loading secondary model"));
	if (IsUsingTertiaryModel())
		SwapForTertiaryModel();
	if (!m_pOriginalModel.IsPtrValid())
		m_pOriginalModel = m_pMesh->m_pModel;
	m_pMesh->m_pModel->VisualHint_RemoveLights();
	m_pMesh->m_pModel->RemoveFromAllRenderLists();
	// Original bug: assigns m_pTertiaryModel instead of m_pSecondaryModel.
	m_pMesh->m_pModel = m_pTertiaryModel;
	m_pMesh->RemapSkeleton();
	m_pMesh->m_pModel->SetAsCharacter();
	m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
	if (m_idsVariationName.IsEmpty())
		m_idsVariationName = TIDStringLiteral("Default");
	static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->InitCharacterVariation(this);
	static_cast<IWoundManager*>(IWoundManager::GetSingleton())->ResetCharacterWounds(this, false);
	static_cast<IWoundManager*>(IWoundManager::GetSingleton())->InitCharacterWounds(this);
}













// Loads the model and skeleton for the tertiary model ahead of time.
void IAlex::PreCacheTertiaryModel(const char* modelName) // FUNCTION: SHH 0x10ccef30
{


	ASSERTMSG(IStandard->base.pIF->pRes->QueryResourceExists(modelName, RESOURCETYPE_SKELETON_MODEL), TErrorString(""));
	IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(modelName), RESOURCETYPE_MODEL, 0);
	IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(modelName), RESOURCETYPE_SKELETON_MODEL, 0);
}
// Creates the tertiary model from the named file. Alex must not have one yet.
void IAlex::LoadTertiaryModel(const char* modelName) // FUNCTION: SHH 0x10ccf0e0
{


	ASSERTMSG(!m_pTertiaryModel.IsPtrValid(), TErrorString("Tertiary model already set cannot use two Tertiary models"));
	TFileName resName(modelName);
	TResource<TRndModel> pTemplate;
	IStandard->base.pIF->Res()->GetResource(pTemplate, resName, RESOURCETYPE_MODEL);
	IStandard->base.pIF->Res()->Lock(pTemplate.m_pResBase, 0);
	ASSERTMSG(pTemplate.IsPtrValid(), TErrorString("Invalid Resource when loading Tertiary model"));

	m_pTertiaryModel.Allocate(RESOURCETYPE_MODEL);
	m_pTertiaryModel->CreateFromTemplate(pTemplate, 0);



	ASSERTMSG(m_pTertiaryModel.IsPtrValid(), TErrorString("Invalid Resource when loading Tertiary model"));
}
// Shows Alex with the tertiary model and sets up its variation and wounds. Keeps the original model.
void IAlex::SwapForTertiaryModel() // FUNCTION: SHH 0x10ccf3e0
{


	ASSERTMSG(m_pTertiaryModel.IsPtrValid(), TErrorString("Invalid Resource when loading Tertiary model"));
	if (IsUsingSecondaryModel())
		SwapForSecondaryModel();
	if (!m_pOriginalModel.IsPtrValid())
		m_pOriginalModel = m_pMesh->m_pModel;
	m_pMesh->m_pModel->VisualHint_RemoveLights();
	m_pMesh->m_pModel->RemoveFromAllRenderLists();
	m_pMesh->m_pModel = m_pTertiaryModel;
	m_pMesh->RemapSkeleton();
	m_pMesh->m_pModel->SetAsCharacter();
	m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
	if (m_idsVariationName.IsEmpty())
		m_idsVariationName = TIDStringLiteral("Default");
	static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->InitCharacterVariation(this);
	static_cast<IWoundManager*>(IWoundManager::GetSingleton())->ResetCharacterWounds(this, false);
	static_cast<IWoundManager*>(IWoundManager::GetSingleton())->InitCharacterWounds(this);
}











// Stops a light from shining on Alex, on the item he holds and on his secondary and tertiary models. Returns
// false if the light was already excluded or he has no model.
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
// Lets an excluded light shine on Alex and his extra models again. Returns false if it was not excluded.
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
// FUNCTION: SHH 0x10cd1a70 ?Contains@?$TArray@PAUTRndLight@@@@QBE_NABQAUTRndLight@@@Z
// FUNCTION: SHH 0x10cd1ad0 ?Clear@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAEXXZ
// FUNCTION: SHH 0x10cd1b60 ??0?$TArray@PAUIPointSpawnPlayer@@@@QAE@XZ
// FUNCTION: SHH 0x10cd1be0 ??1?$TArray@PAUIPointSpawnPlayer@@@@UAE@XZ
// FUNCTION: SHH 0x10cd1cd0 ?OnHeapSwitch@?$TArray@PAUIPointSpawnPlayer@@@@UAEXXZ
// FUNCTION: SHH 0x10cd1d10 ?OnHeapReset@?$TArray@PAUIPointSpawnPlayer@@@@UAEXXZ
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
// FUNCTION: SHH 0x10cd1920 ??4TFlashlightProperties@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10cd1dd0 ??$XML_Element@UTAlexFlashlight@@@TXMLPropertyFormatter@@QAEXPBDAAUTAlexFlashlight@@00@Z
#include "XMLDataLoader.hpp"
// FUNCTION: SHH 0x10cd1f20 ??_G?$TArray@PAUIPointSpawnPlayer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd20c0 ??$XML_Element@UTAlexFlashlight@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAlexFlashlight@@11@Z
// FUNCTION: SHH 0x10cd1f60 ??$Destroy@PAUTSwarmBone@TSwarmAttachmentManager@@@opt@@YAXPAUTSwarmBone@TSwarmAttachmentManager@@0@Z
// FUNCTION: SHH 0x10cd1fd0 ?At@?$TArray@PAUIPointSpawnPlayer@@@@QAEAAPAUIPointSpawnPlayer@@H@Z