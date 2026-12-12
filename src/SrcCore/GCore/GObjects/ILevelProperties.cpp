#include "StdString.h"
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "IStreamGroup.h"
#include "ILevelProperties.h"
#include "StdMemory.h"
#include "InstanceManager.h"
#include "StdMem_Track.h"
struct TString;
struct TXMLSpecialFX;
struct TXMLEffectsGroup;
#include "StdArchive.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "XMLSpecialFXManager.h"
#include "TXMLPropertyFormatter.hpp"
#include "TXMLPropertyTextStream.hpp"
#include "TXMLPropertyBinaryStream.hpp"
#include "XMLDataLoader.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "GO.h"
#include "ReactionSystem.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "../../../Slayer/Tools/TXMLUtils/TXactInfoReader.h"
#include "../GameInfoManager.h"
#include "CommandManager.h"
#include "StdTimer.h"
#include <limits.h>
#include "ICameraControl.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
#include "XMLDataLoader.hpp"


static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}














static bool ScriptDefCallback(TScriptDef* pDef, int depth, void* pData) // FUNCTION: SHH 0x1035de80 static ScriptDefCallback
{
	TArray<TString>* pArray = (TArray<TString>*)pData;
	ASSERT(pArray);
	TString object_type_name(pDef->GetScriptName());
	if (!object_type_name.IsEmpty() && !pArray->Contains(object_type_name))
		pArray->Add(object_type_name);
	return true;
}

// GLOBAL: SHH 0x11a95610
ILevelProperties* ILevelProperties::s_globalInstance;



inline TLevelPropertiesPersistent::TLevelPropertiesPersistent()
{

}

inline TLevelPropertiesPersistent::~TLevelPropertiesPersistent()
{
}

// GLOBAL: SHH 0x11a95614
TSystemsManagerItem<TLevelPropertiesData, TLevelPropertiesData> TLevelPropertiesData::sm_aSystemsManagerItem(esmtGame);

inline TSystemsManagerItemBase* TLevelPropertiesData::GetSystemsManagerItemBase() { return &sm_aSystemsManagerItem; }





INSTANCE_IMPLEMENT(ILevelProperties, IInstance) // FUNCTION: SHH 0x1035c2b0 // FUNCTION: SHH 0x1035c2c0 // FUNCTION: SHH 0x1035c2d0 // FUNCTION: SHH 0x1035c2e0 // FUNCTION: SHH 0x1035c2f0




ILevelProperties::ILevelProperties() : clipDepth(16000.0f), m_defaultSpawnPointID(-1), m_sequentialExportID(0) // FUNCTION: SHH 0x1035c330
{
	m_pXactInfoReader = 0;
	managerFlags |= MANAGERFLAG_UNK8 | 0x800;

	m_postCinematic_Audio = 0;
	m_postCinematic_DelayTime = 0.0f;
	m_blendScreen.Set(0.0f, 1.0f, 1.0f, 1.0f);

	m_allowCharFade = true;
	m_noActionLevel = false;

	m_pReactionTable = 0;
	m_pProjectileTable = 0;
	m_pWeaponTable = 0;


	m_sceneAmbientColor.Set(0.0f, 0.0f, 0.0f);

	m_staticMeshAmbientColor.Set(0.0f, 0.0f, 0.0f);
	m_playerAmbientColor.Set(0.0f, 0.0f, 0.0f);
	m_dynamicMeshAmbientColor.Set(0.0f, 0.0f, 0.0f);
	m_characterAmbientColor.Set(0.1f, 0.1f, 0.1f);

	m_iSegmentPlayer = 0;
	m_segmentToLoad = 3;
	m_pForcedStreamGroup = (IStreamGroup*)0;
	m_EnableBloom = false;
	m_EnableWeather = false;
	m_HavokBroadPhaseSize = 118000.0f;
}

ILevelProperties::~ILevelProperties() // FUNCTION: SHH 0x1035c7d0
{
	TReactionTable::Uncache(m_pReactionTable, true);
	TReactionTable::Uncache(m_pProjectileTable, true);
	TReactionTable::Uncache(m_pWeaponTable, true);
	TSoundAPI::GetSingleton()->UnloadConfigurations();
}



void ILevelProperties::PreCache() // FUNCTION: SHH 0x1035c900
{
	IEngine()->pRes->PreCache(static_cast<const TFileName&>("r_environment"), RESOURCETYPE_CSVFILE, 0);
	IEngine()->pRes->PreCache(static_cast<const TFileName&>("R_Projectile"), RESOURCETYPE_CSVFILE, 0);
	IEngine()->pRes->PreCache(static_cast<const TFileName&>("R_Weapon"), RESOURCETYPE_CSVFILE, 0);
}


void ILevelProperties::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x1035ca10
{

	if (!aArchive.IsReading())
	{
		++m_sequentialExportID;
	}
	IInstance::SerializeProperties(aArchive);
}
bool ILevelProperties::Init() // FUNCTION: SHH 0x1035ca60
{
	Mem_PushCategory("Global reaction tables", MEMORYGROUP_PROGRAMMING);
	TTimerManager::PushTimer(__FILE__, __LINE__, "LoadLevelReactionTables");

	m_pReactionTable = TReactionTable::Cache("r_environment", 2);
	m_pProjectileTable = TReactionTable::Cache("R_Projectile", 0);
	m_pWeaponTable = TReactionTable::Cache("R_Weapon", 0);

	if (m_pWeaponTable)

		m_pWeaponTable->InitAfterLoad();
	if (m_pProjectileTable)
		m_pProjectileTable->InitAfterLoad();
	if (m_pReactionTable)
		m_pReactionTable->InitAfterLoad();
	TTimerManager::PopTimer(__FILE__, __LINE__);
	Mem_PopCategory("Global reaction tables");

	TGO::RecomputeSceneAmbient();

	ICameraControlManager* pCamera = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	if (pCamera)
	{
		TRndCamera* pRndCamera = pCamera->GetRenderCamera();
		if (pRndCamera)
			pRndCamera->SetFarClip(clipDepth);
	}

	return true;
}





































void ParseXMLFile(TString filename, TArray<TString>& effects);

void ILevelProperties::SlayEd_Init() // FUNCTION: SHH 0x1035cf90
{
	s_globalInstance = this;
	TPersistentData<TLevelPropertiesPersistent>::Get_(__FILE__, __LINE__).m_xmlEffectsList.Clear();
	ParseXMLFile("Levels\\SFX\\Global_sfx.xml", TPersistentData<TLevelPropertiesPersistent>::Get_(__FILE__, __LINE__).m_xmlEffectsList);
	ParseXMLFile(m_xmlSpecialFXFile, TPersistentData<TLevelPropertiesPersistent>::Get_(__FILE__, __LINE__).m_xmlEffectsList);
	TString& globalHierarchyXML = TGameInfoManager::GetSingleton()->Audio.GlobalHierarchyXML;
	if (!globalHierarchyXML.IsEmpty())
		TSoundAPI::GetSingleton()->LoadGlobalHierarchy(globalHierarchyXML);
	TSoundAPI::GetSingleton()->UnloadConfigurations();
	TSoundAPI::GetSingleton()->LoadConfiguration(TGameInfoManager::GetSingleton()->Audio.GlobalConfigSAC);
	TString soundLevelConfig(m_soundLevelConfigFile);
	soundLevelConfig.Path_GetName();
	if (!soundLevelConfig.IsEmpty())
		TSoundAPI::GetSingleton()->LoadConfiguration(soundLevelConfig);
}








void ILevelProperties::GetSoundCategory(TString& soundBank, TString& cue, TString& category) // FUNCTION: SHH 0x1035d150
{
	if (!soundBank.IsEmpty() && !cue.IsEmpty())
	{
		TString cat;
		TXactInfoReader* pReader = 0;
		if (!pReader && m_pXactInfoReader)
		{
			TArray<TString> banks;
			m_pXactInfoReader->GetSoundBanks(banks);
			if (banks.Contains(soundBank))
				pReader = m_pXactInfoReader;
		}
		if (pReader)
		{
			pReader->GetCategory(soundBank, cue, cat);
			TString musicCategory("Music");
			TString strSfxCategory("SFX");
			TString strDefaultCategory("Default");
			TString strAmbient("Ambient");
			while (cat != musicCategory && cat != strSfxCategory && cat != strDefaultCategory && cat != strAmbient)
			{
				pReader->GetParentCategory(cat);
			}
			if (cat == musicCategory)
			{
				category.Set("music");
				return;
			}
			else if (cat == strAmbient)
			{
				category.Set("musicambient");
				return;
			}
		}
	}
	category.Set("audio");
}




























void ILevelProperties::SetActionLevel(bool bOn) // FUNCTION: SHH 0x1035d610
{
	m_noActionLevel = bOn;
	((TCommandManager*)TCommandManager::GetSingleton())->LockCommand(0, 4, bOn);
	((TCommandManager*)TCommandManager::GetSingleton())->LockCommand(0, 5, bOn);
}

void ILevelProperties::InitLevelLoaded() // FUNCTION: SHH 0x1035d660
{
	SetActionLevel(m_noActionLevel);
	if (IStandard->base.pIF->pStaticParams->enableStreaming)
	{
		UpdatePlayerSegment();
		if (m_iSegmentPlayer)
		{
			if (m_dStreamGroup.Length())
			{
				m_segmentToLoad = 1 << m_iSegmentPlayer;
				if (m_iSegmentPlayer < m_dStreamGroup.Length() - 1)
					m_segmentToLoad |= 1 << (m_iSegmentPlayer + 1);
			}
		}
	}
}




void ILevelProperties::Prop_Serialize() // FUNCTION: SHH 0x1035d720
{
	IInstance::Prop_Serialize();
	GetClassScriptDef()->Prop_AddRes("Scene file", "Levels\\", "Levels\\", ".mys", m_strMYSFile, 0)->SetHelpText("The level's MYS scene file for automatically loading sector meshes");
	GetClassScriptDef()->Prop_AddClr("Scene ambient color", m_sceneAmbientColor, 0)->SetHelpText("This color will be applied to all lightmaps and all vertex-lit _scenery_.");
	GetClassScriptDef()->Prop_AddClr("Character ambient color", m_characterAmbientColor, 0)->SetHelpText("This applies ambient lighting to all NPC characters in the scene (it doesn't include the player).  NOTE: All of these ambient values are mutually exclusive, each object will be affected by exactly _one_ of them");
	GetClassScriptDef()->Prop_AddClr("Player-only additional ambient", m_playerAmbientColor, 0)->SetHelpText("This applies ambient lighting to the player character only.  NOTE: All of these ambient values are mutually exclusive, each object will be affected by exactly _one_ of them");
	GetClassScriptDef()->Prop_AddClr("Static-mesh ambient color", m_staticMeshAmbientColor, 0)->SetHelpText("This applies ambient lighting to any instanced meshes (generally IStatic) that are pre-lit by SlayEd.  NOTE: All of these ambient values are mutually exclusive, each object will be affected by exactly _one_ of them");
	GetClassScriptDef()->Prop_AddClr("Dynamic-mesh ambient color", m_dynamicMeshAmbientColor, 0)->SetHelpText("This applies ambient lighting to any mesh that is dynamically-lit at run-time (generally moving objects, or dynamic-loaded cinematic objects).  NOTE: All of these ambient values are mutually exclusive, each object will be affected by exactly _one_ of them");
	GetClassScriptDef()->Prop_AddFlt("Far Clip", clipDepth, 0, 1.0f, 65536.0f);
	GetClassScriptDef()->Prop_AddClr("Blend screen color", *(TRGB*)&m_blendScreen.r, 0)->SetHelpText("The full screen will be blended to this color, applying a 'filter', with the alpha in the following propery");
	GetClassScriptDef()->Prop_AddFlt("Blend screen alpha", m_blendScreen.a, 0, 0.0f, 1.0f)->SetHelpText("The full screen will be blended to this color, applying a 'filter', with the alpha in the following propery");
	GetClassScriptDef()->Prop_AddStr("XML SpecialFX File", m_xmlSpecialFXFile, 0)->SetHelpText("Specifies the XML special effects file corresponding to this level")->nSlayEdPropType = 1;
	TProperty* pProp = GetClassScriptDef()->Prop_AddRes("Sound Level configuration File", "Audio\\SAC\\", "Audio\\SAC\\", ".sac", m_soundLevelConfigFile, 0)->SetHelpText("Specifies the level-specific sound cues for this level");
	pProp->nSlayEdPropType |= 1;
	GetClassScriptDef()->Prop_AddStr("Dialogue Database", dialogueFile, 0)->SetHelpText("An optional filename indicating a dialogue database to load");
	GetClassScriptDef()->Prop_AddBool("No action level?", m_noActionLevel, 0)->SetHelpText("If TRUE, then the level is considered to contain no normal action gameplay, like the Hub levels in Buffy");
	GetClassScriptDef()->Prop_AddBool("Allow char fade?", m_allowCharFade, 0)->SetHelpText("If FALSE, then the camera-near-characters will not cause character render translucency");
	GetClassScriptDef()->Prop_AddBool("Enable Bloom?", m_EnableBloom, 0);
	GetClassScriptDef()->Prop_AddBool("Enable Weather?", m_EnableWeather, 0);
	GetClassScriptDef()->Prop_AddBool("Apply fullscreen bloom?", m_EnableBloom, 2);
	GetClassScriptDef()->Prop_AddBool("Apply depth blur?", m_depthOfField, 0);
	GetClassScriptDef()->Prop_AddFlt("Havok BroadPhase size", m_HavokBroadPhaseSize, 0, 1.0f, 1e38f)->SetHelpText("This sets the size of the AABB Havok uses to optimize physics calculations. It needs to be large enough to encompass any area in the level where physics stuff happens, but should be as small as possible for the best performance. This box will be seen if Render Bounds is enabled.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInt("Default Spawn Point ID", m_defaultSpawnPointID, 0, INT_MIN, INT_MAX)->SetHelpText("The Entity ID of the default spawn point for the map.");
	GetClassScriptDef()->Prop_AddInt("Sequential Export Number", m_sequentialExportID, 1, INT_MIN, INT_MAX)->SetHelpText("This number is automatically incremented every time the map is built.");
}






void ILevelProperties::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1035db90
{














































































































































	if (m_blendScreen.a != 0.0)
		TRnd2DPrim::FullScreenRectangle(TColor(m_blendScreen), true, 0.0f, false, TRndScene::GetDefaultUI2DListID());
}
void ILevelProperties::UpdatePlayerSegment() // FUNCTION: SHH 0x1035dbf0
{
	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer)
	{
		// The PC build retains the segment lookup with the sector unavailable.
		int iSector = -1;
		if (iSector >= 0 && iSector < m_dSectorToStreamGroupList.Length())
		{
			int iSegment = m_dSectorToStreamGroupList[iSector];
			if (iSegment != -1)
				m_iSegmentPlayer = iSegment;
		}
	}
}
void ILevelProperties::Segment_SkipDebugDelay() // FUNCTION: SHH 0x1035dc60
{












}
void ILevelProperties::QueryStreamInfo(TArray<TString>& dString, TArray<bool>& dActive) // FUNCTION: SHH 0x1035dc70
{
}









































TRGBA ILevelProperties::QueryBufferClearColor(const TRGB* fogColor) // FUNCTION: SHH 0x1035dc80
{
	if (!fogColor)
		return TRGBA(1.0f, 0.0f, 0.0f, 0.0f);

	return TRGBA(1.0f, (float)((double)fogColor->r * fogColor->r), (float)((double)fogColor->g * fogColor->g), (float)((double)fogColor->b * fogColor->b));
}


TArray<TString>& ILevelProperties::GetXMLEffectsList() // FUNCTION: SHH 0x1035dd70
{
	return TPersistentData<TLevelPropertiesPersistent>::Get_(__FILE__, __LINE__).m_xmlEffectsList;
}

void ParseXMLFile(TString filename, TArray<TString>& effects) // FUNCTION: SHH 0x1035cb90
{
	TFileName file(filename, LOWERCASE);
	TFileName path;
	if (!(IStandard->base.pIF->pStaticParams &&
		IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IEngine()->Res()->QueryPath(file.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_XML, path)) &&
		!IEngine()->Res()->QueryPath(file.GetFile(REMOVE_EXT), RESOURCETYPE_XML, path))
		return;

	TXMLEffectsGroupManager groups;
	TXMLDataLoader::XML_Deserialize("SpecialFX", groups, path, true);
	for (int i = groups.m_effectsGroup.Length() - 1; i >= 0; --i)
	{
		if (groups.m_effectsGroup[i]->m_name == TString(TTriggerableEffectsList::XML_GetName()))
		{
			for (int j = groups.m_effectsGroup[i]->m_effects.Length() - 1; j >= 0; --j)
			{
				const char* pTypeName = TXMLSpecialFXManager::GetEffectGroupNameByType(groups.m_effectsGroup[i]->m_effects[j]->GetType());
				if (pTypeName)
				{
					TString effectName("%s:%s", pTypeName, *groups.m_effectsGroup[i]->m_effects[j]->m_name);
					effects.AddUnique(effectName);
				}
			}
		}
	}
}

// FUNCTION: SHH 0x1035eb60 ?Contains@?$TArray@UTString@@@@QBE_NABUTString@@@Z
// FUNCTION: SHH 0x1035ec00 ??0?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@QAE@XZ
// FUNCTION: SHH 0x1035ec80 ??1?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAE@XZ
// FUNCTION: SHH 0x1035edb0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAEXXZ
// FUNCTION: SHH 0x1035edf0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAEXXZ
// FUNCTION: SHH 0x1035eef0 ??0?$TArray@F@@QAE@XZ
// FUNCTION: SHH 0x1035ef70 ??1?$TArray@F@@UAE@XZ
// FUNCTION: SHH 0x1035f060 ?OnHeapSwitch@?$TArray@F@@UAEXXZ
// FUNCTION: SHH 0x1035f0a0 ?OnHeapReset@?$TArray@F@@UAEXXZ
// FUNCTION: SHH 0x1035f160 ??1?$TArray@PAUTXMLSpecialFX@@@@UAE@XZ
// FUNCTION: SHH 0x1035f250 ?Clear@?$TArray@PAUTXMLSpecialFX@@@@QAEXXZ
// FUNCTION: SHH 0x1035f2d0 ?OnHeapSwitch@?$TArray@PAUTXMLSpecialFX@@@@UAEXXZ
// FUNCTION: SHH 0x1035f310 ?OnHeapReset@?$TArray@PAUTXMLSpecialFX@@@@UAEXXZ
// FUNCTION: SHH 0x1035f3d0 ??0?$TArray@PAUTXMLEffectsGroup@@@@QAE@XZ
// FUNCTION: SHH 0x1035f450 ??1?$TArray@PAUTXMLEffectsGroup@@@@UAE@XZ
// FUNCTION: SHH 0x1035f540 ?Clear@?$TArray@PAUTXMLEffectsGroup@@@@QAEXXZ
// FUNCTION: SHH 0x1035f5c0 ?OnHeapSwitch@?$TArray@PAUTXMLEffectsGroup@@@@UAEXXZ
// FUNCTION: SHH 0x1035f600 ?OnHeapReset@?$TArray@PAUTXMLEffectsGroup@@@@UAEXXZ
// FUNCTION: SHH 0x10360480 ??_E?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103604c0 ??_G?$TArray@F@@UAEPAXI@Z
// FUNCTION: SHH 0x10360500 ??_E?$TArray@PAUTXMLSpecialFX@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10360540 ??_G?$TArray@PAUTXMLEffectsGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10360580 ?At@?$TArray@PAUTXMLSpecialFX@@@@QAEAAPAUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x10360670 ?At@?$TArray@PAUTXMLEffectsGroup@@@@QAEAAPAUTXMLEffectsGroup@@H@Z
// FUNCTION: SHH 0x10361280 ?Add@?$TArray@PAUTXMLEffectsGroup@@@@QAEHABQAUTXMLEffectsGroup@@@Z
// FUNCTION: SHH 0x10361870 ?Reset@?$TArray@PAUTXMLEffectsGroup@@@@QAEXXZ
// FUNCTION: SHH 0x103619b0 ?Erase@?$TArray@PAUTXMLEffectsGroup@@@@QAEXPAPAUTXMLEffectsGroup@@0@Z
// FUNCTION: SHH 0x10361a90 ?Expand@?$TArray@PAUTXMLEffectsGroup@@@@AAEXH@Z
// FUNCTION: SHH 0x10361b30 ?MoveToNewBuffer@?$TArray@PAUTXMLEffectsGroup@@@@AAEXXZ
// FUNCTION: SHH 0x10362280 ??0?$TArray@PAUTXMLSpecialFX@@@@QAE@XZ
// FUNCTION: SHH 0x10371200 ?Add@?$TArray@PAUTXMLSpecialFX@@@@QAEHABQAUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x10371360 ?Expand@?$TArray@PAUTXMLSpecialFX@@@@AAEXH@Z
// FUNCTION: SHH 0x10371400 ?MoveToNewBuffer@?$TArray@PAUTXMLSpecialFX@@@@AAEXXZ
// FUNCTION: SHH 0x103715a0 ?SetAllocLength@?$TArray@PAUTXMLSpecialFX@@@@QAEXH@Z
// FUNCTION: SHH 0x10371750 ?Allocate@?$TArray@PAUTXMLSpecialFX@@@@CAPAPAUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x103717a0 ?SetAllocLength@?$TArray@PAUTXMLEffectsGroup@@@@QAEXH@Z
// FUNCTION: SHH 0x10371950 ?Allocate@?$TArray@PAUTXMLEffectsGroup@@@@CAPAPAUTXMLEffectsGroup@@H@Z
// FUNCTION: SHH 0x103719a0 ??$Add@PBQAUTXMLEffectsGroup@@@?$TArray@PAUTXMLEffectsGroup@@@@QAEXPBQAUTXMLEffectsGroup@@0@Z
// FUNCTION: SHH 0x10371d50 ?Erase@?$TArray@PAUTXMLSpecialFX@@@@QAEXPAPAUTXMLSpecialFX@@0@Z

template bool TArray<TString>::Contains(TString const&)const ;
template TArray<IInstancePtr<IStreamGroup> >::TArray();
template TArray<IInstancePtr<IStreamGroup> >::~TArray();
template void TArray<IInstancePtr<IStreamGroup> >::OnHeapSwitch();
template void TArray<IInstancePtr<IStreamGroup> >::OnHeapReset();
template TArray<short>::TArray();
template TArray<short>::~TArray();
template void TArray<short>::OnHeapSwitch();
template void TArray<short>::OnHeapReset();
template TArray<TXMLSpecialFX*>::~TArray();
template void TArray<TXMLSpecialFX*>::Clear();
template void TArray<TXMLSpecialFX*>::OnHeapSwitch();
template void TArray<TXMLSpecialFX*>::OnHeapReset();
template TArray<TXMLEffectsGroup*>::TArray();
template TArray<TXMLEffectsGroup*>::~TArray();
template void TArray<TXMLEffectsGroup*>::Clear();
template void TArray<TXMLEffectsGroup*>::OnHeapSwitch();
template void TArray<TXMLEffectsGroup*>::OnHeapReset();
template TXMLSpecialFX*& TArray<TXMLSpecialFX*>::At(int);
template TXMLEffectsGroup*& TArray<TXMLEffectsGroup*>::At(int);
template int TArray<TXMLEffectsGroup*>::Add(TXMLEffectsGroup* const&);
template void TArray<TXMLEffectsGroup*>::Reset();
template void TArray<TXMLEffectsGroup*>::Erase(TXMLEffectsGroup**, TXMLEffectsGroup**);
template void TArray<TXMLEffectsGroup*>::Expand(int);
template void TArray<TXMLEffectsGroup*>::MoveToNewBuffer();
template TArray<TXMLSpecialFX*>::TArray();
template int TArray<TXMLSpecialFX*>::Add(TXMLSpecialFX* const&);
template void TArray<TXMLSpecialFX*>::Expand(int);
template void TArray<TXMLSpecialFX*>::MoveToNewBuffer();
template void TArray<TXMLSpecialFX*>::SetAllocLength(int);
template TXMLSpecialFX** TArray<TXMLSpecialFX*>::Allocate(int);
template void TArray<TXMLEffectsGroup*>::SetAllocLength(int);
template TXMLEffectsGroup** TArray<TXMLEffectsGroup*>::Allocate(int);
template void TArray<TXMLEffectsGroup*>::Add<TXMLEffectsGroup* const*>(TXMLEffectsGroup* const*, TXMLEffectsGroup* const*);
template void TArray<TXMLSpecialFX*>::Erase(TXMLSpecialFX**, TXMLSpecialFX**);
// FUNCTION: SHH 0x10361920 ?Add@?$TArray@PAUTXMLEffectsGroup@@@@QAEXABU1@@Z
template void TArray<TXMLEffectsGroup*>::Add(TArray<TXMLEffectsGroup*> const&);
// FUNCTION: SHH 0x103611a0 ??4?$TArray@PAUTXMLEffectsGroup@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLEffectsGroup*>& TArray<TXMLEffectsGroup*>::operator=(TArray<TXMLEffectsGroup*> const&);

// FUNCTION: SHH 0x10371e30 ?SystemInit@?$TSystemsManagerItem@UTLevelPropertiesData@@U1@@@UAEXXZ
// FUNCTION: SHH 0x10371e50 ?SystemDeinit@?$TSystemsManagerItem@UTLevelPropertiesData@@U1@@@UAEXXZ
// FUNCTION: SHH 0x10371e70 ?GetInitAfter@?$TSystemsManagerItem@UTLevelPropertiesData@@U1@@@MAEPAUTSystemsManagerItemBase@@XZ
// FUNCTION: SHH 0x10371e90 ??_E?$TSystemsManagerItem@UTLevelPropertiesData@@U1@@@UAEPAXI@Z
// FUNCTION: SHH 0x10371ed0 ?Init@?$TPersistentData@UTLevelPropertiesPersistent@@@@SA_NXZ
template bool TPersistentData<TLevelPropertiesPersistent>::Init();
// FUNCTION: SHH 0x10371fb0 ?Deinit@?$TPersistentData@UTLevelPropertiesPersistent@@@@SA_NXZ
template bool TPersistentData<TLevelPropertiesPersistent>::Deinit();
// FUNCTION: SHH 0x10372040 ?CreateInstance@?$TScriptDefTemplate@UILevelProperties@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILevelProperties>::CreateInstance();
// FUNCTION: SHH 0x103721c0 ?GetTypeInfo@?$TScriptDefTemplate@UILevelProperties@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ILevelProperties>::GetTypeInfo();
// FUNCTION: SHH 0x103721f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UILevelProperties@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILevelProperties>::CreateDefaultInstance();
// FUNCTION: SHH 0x10372390
// FUNCTION: SHH 0x1035e910

// FUNCTION: SHH 0x10361d40
template void TXMLPropertyFormatter::XML_ElementInstanceList(const TXMLEffectsGroupList&, TArray<TXMLEffectsGroup*>&, int);
// FUNCTION: SHH 0x10361ea0
template void TXMLPropertyTextStreamReader::XML_ElementInstanceList(TXMLPropertyFormatter&, const TXMLEffectsGroupList&, TArray<TXMLEffectsGroup*>&, int);
// FUNCTION: SHH 0x10362300
template void TXMLPropertyFormatter::XML_ElementInstanceList(const TXMLSpecialFXGroupList&, TArray<TXMLSpecialFX*>&, int);
// FUNCTION: SHH 0x10362460
template void TXMLPropertyTextStreamReader::XML_ElementInstanceList(TXMLPropertyFormatter&, const TXMLSpecialFXGroupList&, TArray<TXMLSpecialFX*>&, int);

void ILevelProperties::GetScriptDefNames(TArray<TString>& nameArray, TScriptDef* pScriptDef) // FUNCTION: SHH 0x1035dda0
{
	if (pScriptDef)
	{
		while (pScriptDef)
		{
			const char* pName = pScriptDef->GetScriptName();
			if (*pName)
				nameArray.AddUnique(TString(pName));
			pScriptDef = pScriptDef->m_pScriptDefParent;
		}
	}
	else
	{
		TScriptDef::ForEachScriptDef(ScriptDefCallback, &nameArray, 0, 0);
	}
}

// FUNCTION: SHH 0x103719e0 ??$Serialize@UTXMLEffectsGroupManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TXMLEffectsGroupManager>(TXMLPropertyFormatter&, char const*, TXMLEffectsGroupManager&, TArchive&);

// FUNCTION: SHH 0x10363200 ??_ETXMLSpecialFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10363c50 ??_ETCinemaFilterBloomFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10363d50 ??0TCinemaFilterBloomFX@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10363dd0 ??0TXMLSpecialFX@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10364320 ??_GTCinemaFilterBrightnessFX@@UAEPAXI@Z
// FUNCTION: SHH 0x103648f0 ??_GTCinemaFilterDepthOfFieldFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10365c10 ??_ETCinemaFilterTintFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10366370 ??_ETCinemaFilterToneMapFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10366ae0 ??_GTDepthOfFieldFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10366b30 ??4TDepthOfFieldFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10366bd0 ??0TDepthOfFieldFX@@QAE@ABU0@@Z
// FUNCTION: SHH 0x103673a0 ??_GTFogFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10368310 ??_GTWeatherFogFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10368c60 ??_ETWeatherFXTextures@@UAEPAXI@Z
// FUNCTION: SHH 0x10369cb0 ??_ETWeatherParticleFogFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10369d90 ??0TParams@TRndWeatherParticleFog@@QAE@ABU01@@Z
// FUNCTION: SHH 0x1036ad20 ??_GTWeatherRainFX@@UAEPAXI@Z
// FUNCTION: SHH 0x1036ba60 ??_GTWeatherSnowFX@@UAEPAXI@Z
// FUNCTION: SHH 0x1036c0a0 ??_GTMotionBlurFX@@UAEPAXI@Z
// FUNCTION: SHH 0x1036c0f0 ??4TMotionBlurFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1036c830 ??_GTHeatHazeFX@@UAEPAXI@Z
// FUNCTION: SHH 0x1036c940 ??0THeatHazeFX@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1036c9d0 ??$XML_Serialize_Common@UTXMLPropertyFormatter@@@TXMLSpecialFX@@AAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1036d840 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TDepthOfFieldFX@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x10364370 ??4TCinemaFilterBrightnessFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10365360 ??_GTCinemaFilterGrainFX@@UAEPAXI@Z
// FUNCTION: SHH 0x1036ca60 ??$XML_Serialize_Common@UTDbgXmlPropertyReader@@@TXMLSpecialFX@@AAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036cb10 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TCinemaFilterBrightnessFX@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1036cc20 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TCinemaFilterBrightnessFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036d8c0 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TDepthOfFieldFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036cd50 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TCinemaFilterDepthOfFieldFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036cdd0 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TCinemaFilterGrainFX@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1036ce60 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TCinemaFilterGrainFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036cf60 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TCinemaFilterTintFX@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1036d130 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TCinemaFilterTintFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036d300 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TCinemaFilterToneMapFX@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1036d560 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TCinemaFilterToneMapFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036d9a0 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TFogFX@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1036da40 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TFogFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036db00 ??$Serialize@UTXMLPropertyFormatter@@@TWeatherFogFX@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1036df20 ??$Serialize@UTDbgXmlPropertyReader@@@TWeatherFogFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// STUB: SHH 0x1036e710 ??$CommonSerialize@UTXMLPropertyFormatter@@@TWeatherFXTextures@@QAEXAAUTXMLPropertyFormatter@@@Z // Retail calls the TString attribute serializer without reserving its inline frame. // in this unit retail's XML_Attr<float>-first serializers reserve 0x30 (0x1036fd10, 0x1036f570) while these five XML_Attr<TString> sites reserve nothing: the TString stream targets need less nested reservation (the XML_Attr reader/writer pair, Standard headers)
// FUNCTION: SHH 0x1036e7f0 ??$CommonSerialize@UTDbgXmlPropertyReader@@@TWeatherFXTextures@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036e8d0 ??$CommonSerialize@UTXMLPropertyFormatter@@@TWeatherParticleFogFX@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1036ed40 ??$CommonSerialize@UTDbgXmlPropertyReader@@@TWeatherParticleFogFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036f570 ??$SerializeCommon@UTXMLPropertyFormatter@@@TWeatherRainFX@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1036f880 ??$SerializeCommon@UTDbgXmlPropertyReader@@@TWeatherRainFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x1036fd10 ??$CommonSerialize@UTXMLPropertyFormatter@@@TWeatherSnowFX@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x10370020 ??$CommonSerialize@UTDbgXmlPropertyReader@@@TWeatherSnowFX@@QAEXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH 0x103704d0 ??$XML_Element@UTRGB@@@TXMLPropertyFormatter@@QAEXPBDAAUTRGB@@00@Z
// FUNCTION: SHH 0x10370f60 ??$XML_Element@UTRGB@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRGB@@11@Z
// FUNCTION: SHH 0x103707a0 ??$XML_ElementInstanceList@UTXMLSpecialFX@@UTXMLSpecialFXGroupList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTXMLSpecialFXGroupList@@AAU?$TArray@PAUTXMLSpecialFX@@@@H@Z
// FUNCTION: SHH 0x103709a0 ??$XML_ElementInstanceList@UTXMLSpecialFX@@UTXMLSpecialFXGroupList@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTXMLSpecialFXGroupList@@AAU?$TArray@PAUTXMLSpecialFX@@@@H@Z
// FUNCTION: SHH 0x10370ad0 ??$XML_ElementInstanceList@UTXMLEffectsGroup@@UTXMLEffectsGroupList@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTXMLEffectsGroupList@@AAU?$TArray@PAUTXMLEffectsGroup@@@@H@Z
// FUNCTION: SHH 0x10370bf0 ??$XML_ElementInstanceList@UTXMLEffectsGroup@@UTXMLEffectsGroupList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTXMLEffectsGroupList@@AAU?$TArray@PAUTXMLEffectsGroup@@@@H@Z
// FUNCTION: SHH 0x10370e10 ??$XML_ElementInstanceList@UTXMLEffectsGroup@@UTXMLEffectsGroupList@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTXMLEffectsGroupList@@AAU?$TArray@PAUTXMLEffectsGroup@@@@H@Z
// FUNCTION: SHH 0x10370680 ??$XML_ElementInstanceList@UTXMLSpecialFX@@UTXMLSpecialFXGroupList@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTXMLSpecialFXGroupList@@AAU?$TArray@PAUTXMLSpecialFX@@@@H@Z

// FUNCTION: SHH 0x10363ca0 ??4TCinemaFilterBloomFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10364940 ??4TCinemaFilterDepthOfFieldFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10365430 ??4TCinemaFilterGrainFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10365c60 ??4TCinemaFilterTintFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103663c0 ??4TCinemaFilterToneMapFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103673f0 ??4TFogFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10368360 ??4TWeatherFogFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10368d80 ??4TWeatherFXTextures@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1036a140 ??4TWeatherParticleFogFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1036adb0 ??4TWeatherRainFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1036bab0 ??4TWeatherSnowFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1036c880 ??4THeatHazeFX@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10360760 ??$Res_DeserializeBinary@UTXMLEffectsGroupManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TXMLEffectsGroupManager>(TArchive&, int, const TFileName&, void*);
// FUNCTION: SHH 0x103613e0 ??$XML_DeserializeBinary@UTXMLEffectsGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TXMLEffectsGroupManager>(TXMLEffectsGroupManager&, TArchive&);
// FUNCTION: SHH 0x10361770 ??$XML_SerializeBinary@UTXMLEffectsGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TXMLEffectsGroupManager>(TXMLEffectsGroupManager&, TArchive&);
// FUNCTION: SHH 0x10361be0 ??$Serialize@UTXMLEffectsGroupManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z // The formatter emits the same dispatch with twelve extra stack bytes.
template void TXMLPropertyFormatter::Serialize<TXMLEffectsGroupManager>(const char*, TXMLEffectsGroupManager&, TArchive&);
// FUNCTION: SHH 0x103714b0 ??$XML_DeserializeText@UTXMLEffectsGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLEffectsGroupManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLEffectsGroupManager>(const char*, TXMLEffectsGroupManager&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10371b70 ??$Deserialize@UTXMLEffectsGroupManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLEffectsGroupManager@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TXMLEffectsGroupManager>(const char*, TXMLEffectsGroupManager&, const TXMLPropNodeLink*);
// FUNCTION: SHH 0x10360c80 ??$Res_DeserializeText@UTXMLEffectsGroupManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TXMLEffectsGroupManager>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10361640 ??$XML_DeserializeText@UTXMLEffectsGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLEffectsGroupManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLEffectsGroupManager>(char const*, TXMLEffectsGroupManager&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x1035f6c0 ??$XML_Deserialize@UTXMLEffectsGroupManager@@@TXMLDataLoader@@SA_NPBDAAUTXMLEffectsGroupManager@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TXMLEffectsGroupManager>(const char*, TXMLEffectsGroupManager&, const TFileName&, bool);
// FUNCTION: SHH 0x10360900 ??$XML_DeserializeDelegate@UTXMLEffectsGroupManager@@@TXMLDataLoader@@SA_NPBDAAUTXMLEffectsGroupManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TXMLEffectsGroupManager>(const char*, TXMLEffectsGroupManager&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10360e40 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLEffectsGroupManager@@@TXMLDataLoader@@SAXAAUTXMLEffectsGroupManager@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TXMLEffectsGroupManager>(TXMLEffectsGroupManager&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x1035df60 static ValidateName
