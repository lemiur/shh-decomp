// include: c:\slayer\PC
#include "Slayer\standard\TXMLPropertyFormatter.h"
#include "RenderAPI.h"
#include "XMLHeader.h"
#include "XMLSpecialFXObjects.h"

#include <RndCamera.hpp>
#include "XMLSpecialFXManager.h"
#include <XMLSpecialFXStateManager.hpp>
#include "InstanceManager.h"
#include "XMLDataLoader.hpp"





INSTANCE_IMPLEMENT(TXMLSpecialFXManager, IObject) // FUNCTION: SHH 0x10818060 // FUNCTION: SHH 0x10818070 // FUNCTION: SHH 0x10818080 // FUNCTION: SHH 0x10818090 // FUNCTION: SHH 0x108180a0
// include: c:\slayer\pc\slayer\engine\egraphics\scene
XMLSpecialFXType GetEffectEnumeration(const char* pEffectTypeName) // FUNCTION: SHH 0x108180e0
{

	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		if (StrICmp(pEffectTypeName, XMLSpecialFXStrings[i]) == 0)
			return static_cast<XMLSpecialFXType>(i);

	return XML_SFX_NONE;
}
// include: c:\slayer\PC
int GetEffectsGroup(const char* pLabel, const TXMLEffectsGroupManager& groupManger) // FUNCTION: SHH 0x10818130
{

	int numEffectsGroups = groupManger.m_effectsGroup.Length();
	int groupIdx = -1;

	for (int i = 0; i < numEffectsGroups; ++i)
	{
		if (StrICmp(groupManger.m_effectsGroup[i]->m_name.GetBufPtr(), pLabel) == 0)
		{
			groupIdx = i;
			break;
		}
	}
	return groupIdx;
}
TXMLSpecialFXManager::TXMLSpecialFXManager() // FUNCTION: SHH 0x108181a0
{	TPersistentData<TXMLStateManager>::Init_(__FILE__, __LINE__);
	managerFlags |= MANAGERFLAG_SINGLETON | 0x400 | MANAGERFLAG_UNK8;
	m_timerGroup = 1;
}

// Releases the state manager, which holds the effects that are shown now.
TXMLSpecialFXManager::~TXMLSpecialFXManager() // FUNCTION: SHH 0x10818260
{	TPersistentData<TXMLStateManager>::Deinit_(__FILE__, __LINE__);
}










// Prepares for loading effects: empties the list without deleting the old effects. EndSerialization() must
// follow.
void TXMLSpecialFXManager::BeginSerialization() // FUNCTION: SHH 0x10818300
{

	m_effectsGroupMgr.m_effectsGroup.Reset();

	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);

}






// Merges the effects of one group, "Global" or "Triggerable", into the target. Effects of the same type (and
// for triggerable ones, the same name) are overwritten; others are added as copies. Returns false if one of the
// lists has no such group.
bool TXMLSpecialFXManager::MergeEffectSubGroups(const char* pGroupName, TXMLEffectsGroupManager& targetGroup, const TXMLEffectsGroupManager& sourceGroup) // FUNCTION: SHH 0x10818330
{

	int idx = GetEffectsGroup(pGroupName, sourceGroup);
	if (idx == -1)
	{
		Warning(WARNING_FXArt, TString("Attempting to insert an effect from a non existant sub group.", pGroupName));
		return false;
	}
	TXMLEffectsGroup* sourceSubGroup = sourceGroup.m_effectsGroup[idx];


	idx = GetEffectsGroup(pGroupName, targetGroup);
	if (idx == -1)
	{
		Warning(WARNING_FXArt, TString("Attempting to insert an effect into a non existant group.", pGroupName));
		return false;
	}
	TXMLEffectsGroup* targetSubGroup = targetGroup.m_effectsGroup[idx];


	bool isGlobal = targetSubGroup->IsGlobal();



	int newEntryCount = sourceSubGroup->m_effects.Length();
	for (int newEntry = 0; newEntry < newEntryCount; ++newEntry)
	{
		int currentEntryCount = targetSubGroup->m_effects.Length();
		bool matched = false;
		for (int currentEntry = 0; currentEntry < currentEntryCount; ++currentEntry)
		{
			TXMLSpecialFX* oldEffect = targetSubGroup->m_effects.At(currentEntry);
			TXMLSpecialFX* newEffect = sourceSubGroup->m_effects.At(newEntry);
			bool match = false;
			match = (oldEffect->GetType() == newEffect->GetType());
			if (!isGlobal)
			{
				match = match && (newEffect->m_name == oldEffect->m_name);
			}
			if (match)
			{
				*oldEffect = *newEffect;
				matched = true;
				break;
			}
		}










		if (!matched)
		{

			TXMLSpecialFX* effectCopy = sourceSubGroup->m_effects[newEntry]->CreateCopy();
			targetSubGroup->m_effects.Add(effectCopy);
		}
	}

	return true;
}

// Loads an XML file of effects. The first file fills the list and later ones are merged into it. With reload
// set, always merges, which adds nothing to an empty list. Returns false if the file can't be read.
bool TXMLSpecialFXManager::SerializeDataFromXML(const char* pFilename, bool reload) // FUNCTION: SHH 0x108186c0
{
	TFileName path(pFilename, LOWERCASE);

	if (reload)
	{
		TXMLEffectsGroupManager xmlEffects;
		bool bDebugLocked = StdGetInterface()->base.pIF->pRes->IsDebugLockEnabled();
		if (!bDebugLocked)
			StdGetInterface()->base.pIF->pRes->BeginDebugLock();

		bool success = TXMLDataLoader::XML_Deserialize("SpecialFX", xmlEffects, path, true);

		if (!bDebugLocked)
			StdGetInterface()->base.pIF->pRes->EndDebugLock();

		if (success && xmlEffects.m_effectsGroup.Length() > 0)
		{
			MergeEffectSubGroups("Global", m_effectsGroupMgr, xmlEffects);
			MergeEffectSubGroups("Triggerable", m_effectsGroupMgr, xmlEffects);
		}
		return success;
	}






	if (m_effectsGroupMgr.m_effectsGroup.Length() <= 0)
		return TXMLDataLoader::XML_Deserialize("SpecialFX", m_effectsGroupMgr, path, true);

	TXMLEffectsGroupManager xmlEffects;
	if (!TXMLDataLoader::XML_Deserialize("SpecialFX", xmlEffects, path, true))
		return false;

	MergeEffectSubGroups("Global", m_effectsGroupMgr, xmlEffects);
	MergeEffectSubGroups("Triggerable", m_effectsGroupMgr, xmlEffects);

	return true;
}

// Finishes loading: loads the resources of all effects and starts the global ones.
void TXMLSpecialFXManager::EndSerialization() // FUNCTION: SHH 0x10818920
{

	int count = m_effectsGroupMgr.m_effectsGroup.Length();

	for (int i = 0; i < count; ++i)
	{
		TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup.At(i);
		for (int j = 0; j < pGroup->m_effects.Length(); ++j)
		{
			pGroup->m_effects[j]->LockResources();
		}
	}




	ReInitEffects();


	Mem_PopCategory("XML SFXManager Data");
}
// Switches off all effects and deletes them when the manager is cleaned up.
void TXMLSpecialFXManager::CleanupSingleton() // FUNCTION: SHH 0x108189e0
{	TXMLStateManager& stateMgr = TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__);

	stateMgr.Reset();
	stateMgr.ReleaseAll();
	stateMgr.HandleMapUnload();

	int count = m_effectsGroupMgr.m_effectsGroup.Length();
	for (int i = 0; i < count; ++i)
	{
		TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup.At(i);
		for (unsigned int j = 0; j < (unsigned int)pGroup->m_effects.Length(); ++j)
		{
			delete pGroup->m_effects.At(j);
		}
		pGroup->m_effects.Reset();
		delete pGroup;
	}
	m_effectsGroupMgr.m_effectsGroup.Reset();
}








// Does nothing; loading ahead of time needs no preparation.
void TXMLSpecialFXManager::BeginPreCache() // FUNCTION: SHH 0x10818b50
{
}

// Loads an effects file and the resources of its effects ahead of time. Warns if it can't be read.
void TXMLSpecialFXManager::PreCacheDataFromXML(const char* pFilename) // FUNCTION: SHH 0x10818b60
{
	TFileName xmlFile(pFilename, LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
	TXMLEffectsGroupManager xmlEffects;

	if (!TXMLDataLoader::XML_Deserialize("SpecialFX", xmlEffects, xmlFile, true))
	{
		Warning(WARNING_FXArt, TString("Failed to precache Special Effect file %s.", pFilename));
		return;
	}



	int count = xmlEffects.m_effectsGroup.Length();
	for (int i = 0; i < count; ++i)
	{
		TXMLEffectsGroup* pGroup = xmlEffects.m_effectsGroup.At(i);
		for (int j = 0; j < pGroup->m_effects.Length(); ++j)
		{
			pGroup->m_effects[j]->PreCacheResources();
			TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).PreCache(pGroup->m_effects[j]);
		}
	}
}
// Does nothing; there is nothing to finish after loading ahead of time.
void TXMLSpecialFXManager::EndPreCache() // FUNCTION: SHH 0x10818e20
{
}











// Starts a triggerable effect on a channel. If several channels are in use, the highest one is shown.
bool TXMLSpecialFXManager::SetTriggerableEffect(const char* effectTypeName, const char* effectName, int channel) // FUNCTION: SHH 0x10818e30
{
	return SetEffect(TTriggerableEffectsList::XML_GetName(), effectTypeName, effectName, channel);
}

// Starts the effects with this type and name from the given group on a channel. Returns false with a warning if
// there are none.
bool TXMLSpecialFXManager::SetEffect(const char* groupName, const char* effectTypeName, const char* effectName, int channel) // FUNCTION: SHH 0x10818e60
{
	int subGroupID = GetEffectsGroup(groupName, m_effectsGroupMgr);
	if (subGroupID == -1)
	{
		Warning(WARNING_FXArt, TString("Attempting to set an effect from a non existant group.", groupName));
		return false;
	}
	TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup[subGroupID];


	TArray<int> indices;
	GetEffectInGroup(pGroup, effectTypeName, effectName, indices);
	for (int i = 0; i < indices.Length(); ++i)
	{
		TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).Push(pGroup->m_effects[indices[i]], channel);
	}


	if (indices.Length() == 0)
	{
		Warning(WARNING_FXArt, TString("Failed to find any effects to set by the name %s, of type %s, from group %s.", effectName, effectTypeName, groupName));
		return false;
	}

	return true;
}


// Clears all channels except 0 for one type of effect, so that its global settings show again. With firstTime
// set, sets up the effect with those settings first. Returns false if there is no list of global effects.
bool TXMLSpecialFXManager::ResetTriggerableEffect(const char* effectTypeName, bool firstTime) // FUNCTION: SHH 0x10819100
{

	XMLSpecialFXType type = GetEffectEnumeration(effectTypeName);


	int groupIdx = GetEffectsGroup("Global", m_effectsGroupMgr);
	if (groupIdx == -1)
	{

		return false;
	}

	TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup[groupIdx];


	TArray<int> indices;
	GetEffectInGroup(pGroup, effectTypeName, 0, indices);
	ASSERTMSG(indices.Length()<=1, TString("Have more than one global default setting specified for %s!", effectTypeName));

	if (firstTime && pGroup && indices.Length() > 0)
	{
		TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).Init(pGroup->m_effects[indices[0]]);
	}

	TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).ClearEffectToGlobal(type);

	return true;
}

// Has nothing to set up, and returns true.
bool TXMLSpecialFXManager::Init() // FUNCTION: SHH 0x10819320
{
	return true;
}



// Starts all global effects again on channel 0, which every other channel overrides.
void TXMLSpecialFXManager::ReInitEffects() // FUNCTION: SHH 0x10819330
{
	TXMLStateManager& stateMgr = TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__);
	int count = m_effectsGroupMgr.m_effectsGroup.Length();
	for (int i = 0; i < count; ++i)
	{
		TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup.At(i);
		if (pGroup->IsGlobal())
		{
			for (int j = 0; j < pGroup->m_effects.Length(); ++j)
			{
				TXMLSpecialFX* pEffect = pGroup->m_effects.At(j);
				stateMgr.Push(pEffect, 0);
			}
		}
	}
}



// Blends the effects towards their current settings.
void TXMLSpecialFXManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10819410
{	TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).Tick(params.elapsed);
}

// Stops all effects on the channel. Ignored for channel 0, which holds the global effects.
void TXMLSpecialFXManager::ClearEffectChannel(int channel) // FUNCTION: SHH 0x10819450
{	TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).ClearChannel(channel);
}

// Collects the indices of the effects of a type such as "SFX_Fog", with the given name unless it is null.
void TXMLSpecialFXManager::GetEffectInGroup(TXMLEffectsGroup* pGroup, const char* groupName, const char* effectName, TArray<int>& indices) // FUNCTION: SHH 0x10819490
{

	XMLSpecialFXType effectType = GetEffectEnumeration(groupName);
	if (effectType == XML_SFX_NONE)
		return;

	int count = pGroup->m_effects.Length();

	for (int i = 0; i < count; ++i)
	{



		bool match = pGroup->m_effects[i]->GetType() == effectType;


		if (effectName)
			match = match && StrICmp(*pGroup->m_effects[i]->m_name, effectName) == 0;

		if (match)
			indices.Add(i);
	}
}


// TXMLSpecialFXManager::SerializeConsoleDbgInfo
void TXMLSpecialFXManager::SerializeConsoleDbgInfo(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10819590
{
	f.SerializeFXGroup(&m_effectsGroupMgr);
}
// Shows an effect on the editor's channel, which overrides the others. False only if there is no such group.
bool TXMLSpecialFXManager::SetEditorEffect(bool triggerable, const char* groupName, const char* effectName) // FUNCTION: SHH 0x108195b0
{
	int subGroupID;
	if (triggerable)
		subGroupID = GetEffectsGroup(TTriggerableEffectsList::XML_GetName(), m_effectsGroupMgr);
	else
		subGroupID = GetEffectsGroup(TGlobalEffectsList::XML_GetName(), m_effectsGroupMgr);




	if (subGroupID == -1)
	{
		return false;
	}

	TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup.At(subGroupID);


	TArray<int> indices;
	GetEffectInGroup(pGroup, groupName, effectName, indices);
	for (int i = 0; i < indices.Length(); ++i)
	{
		TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).Push(pGroup->m_effects[indices[0]], XMLSpecialFXConstants::EDITOR_CHANNEL); // Original bug: uses indices[0] instead of indices[i].
	}

	return true;
}

// Adds an effect with default settings to the list. Always fails (null) for motion blur and heat haze.
TXMLSpecialFX* TXMLSpecialFXManager::CreateNewFX(bool triggerable, const char* groupName, const char* effectName) // FUNCTION: SHH 0x10819700
{
	int groupIdx;
	if (triggerable)
		groupIdx = GetEffectsGroup(TTriggerableEffectsList::XML_GetName(), m_effectsGroupMgr);
	else
		groupIdx = GetEffectsGroup(TGlobalEffectsList::XML_GetName(), m_effectsGroupMgr);



	if (groupIdx == -1)
	{
		return 0;
	}


	XMLSpecialFXType effectType = GetEffectEnumeration(groupName);

	if (effectType == XML_SFX_NONE)
	{
		return 0;
	}


	TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup[groupIdx];
	TXMLSpecialFX* newFX;
	switch (effectType)
	{
		case XML_SFX_DEPTH_OF_FIELD:
			newFX = new TDepthOfFieldFX();
			break;
		case XML_SFX_FOG:
			newFX = new TFogFX();
			break;
		case XML_SFX_CINEMAFILTERTINT:
			newFX = new TCinemaFilterTintFX();
			break;
		case XML_SFX_CINEMAFILTERBRIGHTNESS:
			newFX = new TCinemaFilterBrightnessFX();
			break;
		case XML_SFX_CINEMAFILTERTONEMAP:
			newFX = new TCinemaFilterToneMapFX();
			break;
		case XML_SFX_CINEMAFILTERBLOOM:
			newFX = new TCinemaFilterBloomFX();
			break;
		case XML_SFX_CINEMAFILTERDEPTHOFFIELD:
			newFX = new TCinemaFilterDepthOfFieldFX();
			break;
		case XML_SFX_CINEMAFILTERGRAIN:
			newFX = new TCinemaFilterGrainFX();
			break;
		case XML_SFX_WEATHER_TEXTURES:
			newFX = new TWeatherFXTextures();
			break;
		case XML_SFX_WEATHER_FOG:
			newFX = new TWeatherFogFX();
			break;
		case XML_SFX_WEATHER_PARTICLEFOG:
			newFX = new TWeatherParticleFogFX();
			break;
		case XML_SFX_WEATHER_RAIN:
			newFX = new TWeatherRainFX();
			break;
		case XML_SFX_WEATHER_SNOW:
			newFX = new TWeatherSnowFX();
			break;
		case XML_SFX_MOTION_BLUR:
			newFX = new TMotionBlurFX(); // Original bug: missing break falls through to XML_SFX_HEAT_HAZE.
		case XML_SFX_HEAT_HAZE:
			newFX = new THeatHazeFX(); // Original bug: missing break falls through to default.
		default:
			return 0;
	}

	newFX->m_name.Set(effectName);
	pGroup->m_effects.Add(newFX);
	return newFX;
}



// Always returns false, because no type of effect implements the test for its current settings.
bool TXMLSpecialFXManager::IsActiveFX(TXMLSpecialFX* fx) // FUNCTION: SHH 0x10819df0
{	TXMLStateManager& stateMgr = TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__); return stateMgr.IsCurrentTarget(fx);
}


// Returns the name of an effect type, such as "SFX_Fog", or null for an unknown type.
const char* TXMLSpecialFXManager::GetEffectGroupNameByType(int type) // FUNCTION: SHH 0x10819e40
{
	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		if (i == type)
			return XMLSpecialFXStrings[i];
	return 0;
}







// Sets the depth of field directly, without an effect from XML. Negative values keep the last setting. With
// bEnabled off, stops all effects on the channel instead.
void TXMLSpecialFXManager::SHVDOFHackFunction(float Near, float FocusPoint, float Far, float Power, bool bEnabled, float rampTime, int channel) // FUNCTION: SHH 0x10819e80
{
	if (bEnabled)
	{
		if (Near >= 0.0)
		{
			m_SHVHack.m_Near = Near;
		}
		if (FocusPoint >= 0.0)
		{
			m_SHVHack.m_FocusPoint = FocusPoint;
		}
		if (Far >= 0.0)
		{
			m_SHVHack.m_Far = Far;
		}
		if (Power >= 0.0)
		{
			m_SHVHack.m_Power = Power;
		}
		if (rampTime >= 0.0)
		{
			m_SHVHack.SetRampTime(rampTime);
		}
		m_SHVHack.m_enable = true;
		TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).Push(&m_SHVHack, channel);
	}
	else
	{
		TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).ClearChannel(channel);
	}
}

struct TXMLSpecialFX;
struct TXMLEffectsGroup;

// FUNCTION: SHH 0x10825180 ?Reset@?$TArray@PAUTXMLSpecialFX@@@@QAEXXZ
// FUNCTION: SHH 0x10826700 ?At@?$TArray@PAUTXMLEffectsGroup@@@@QBEABQAUTXMLEffectsGroup@@H@Z




// FUNCTION: SHH 0x108267f0 ?CreateInstance@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10826970 ?GetTypeInfo@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x108269a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10826b40
// FUNCTION: SHH 0x10819fb0 static ValidateName
// FUNCTION: SHH 0x1081ab40 ??1TDepthOfFieldFX@@UAE@XZ
// FUNCTION: SHH 0x1081ac80 ??_GTXMLSpecialFXManager@@UAEPAXI@Z
// FUNCTION: SHH 0x1081ad20 ?Init@?$TPersistentData@UTXMLStateManager@@@@SA_NXZ
// FUNCTION: SHH 0x1081b250 ??1TRndVFXFog@@UAE@XZ
// FUNCTION: SHH 0x1081b2b0 ??_GTRndVFXFog@@UAEPAXI@Z
// FUNCTION: SHH 0x1081b300 ??1TRndVFXCinemaFilters@@UAE@XZ
// FUNCTION: SHH 0x1081b330 ??_ETRndVFXCinemaFilters@@UAEPAXI@Z
// FUNCTION: SHH 0x1081b380 ??1TRndVFXDepthOfField@@UAE@XZ
// FUNCTION: SHH 0x1081b3b0 ??_GTRndVFXDepthOfField@@UAEPAXI@Z
// FUNCTION: SHH 0x1081b4c0 ??1?$DisplayObjectBase@UTWeatherFXTextures@@@@QAE@XZ
// FUNCTION: SHH 0x1081b5b0 ??1?$DisplayObjectBase@UTWeatherFogFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081b6a0 ??1TWeatherFogFX@@UAE@XZ
// FUNCTION: SHH 0x1081b720 ??1?$DisplayObjectBase@UTWeatherParticleFogFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081b820 ??1?$DisplayObjectBase@UTWeatherRainFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081b950 ??1TWeatherRainFX@@UAE@XZ
// FUNCTION: SHH 0x1081ba10 ??1?$DisplayObjectBase@UTWeatherSnowFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081baf0 ??1TWeatherSnowFX@@UAE@XZ
// FUNCTION: SHH 0x1081bb50 ??0?$DisplayObjectBase@UTWeatherFXTextures@@@@QAE@XZ
// FUNCTION: SHH 0x1081bc70 ?ClearChannel@?$DisplayObjectBase@UTWeatherFXTextures@@@@UAEXH@Z
// FUNCTION: SHH 0x1081bd20 ?PushNewState@?$DisplayObjectBase@UTWeatherFXTextures@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x1081bed0 ?Tick@?$DisplayObjectBase@UTWeatherFXTextures@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081c020 ?Reset@?$DisplayObjectBase@UTWeatherFXTextures@@@@UAEXXZ
// FUNCTION: SHH 0x1081c0f0 ?OnMapUnload@?$DisplayObjectBase@UTWeatherFXTextures@@@@UAEXXZ
// FUNCTION: SHH 0x1081c170 ??0?$DisplayObjectBase@UTWeatherFogFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081c2a0 ?ClearChannel@?$DisplayObjectBase@UTWeatherFogFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081c350 ?PushNewState@?$DisplayObjectBase@UTWeatherFogFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x1081c510 ?Tick@?$DisplayObjectBase@UTWeatherFogFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081c680 ?Reset@?$DisplayObjectBase@UTWeatherFogFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081c750 ?OnMapUnload@?$DisplayObjectBase@UTWeatherFogFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081c7d0 ??0?$DisplayObjectBase@UTWeatherParticleFogFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081c900 ?ClearChannel@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081c9b0 ?Tick@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081cb20 ?Reset@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081cbf0 ?OnMapUnload@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081cc70 ??0?$DisplayObjectBase@UTWeatherRainFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081cd90 ?ClearChannel@?$DisplayObjectBase@UTWeatherRainFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081ce40 ?Tick@?$DisplayObjectBase@UTWeatherRainFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081cf90 ?Reset@?$DisplayObjectBase@UTWeatherRainFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081d060 ?OnMapUnload@?$DisplayObjectBase@UTWeatherRainFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081d0e0 ??0?$DisplayObjectBase@UTWeatherSnowFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081d200 ?ClearChannel@?$DisplayObjectBase@UTWeatherSnowFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081d2b0 ?Tick@?$DisplayObjectBase@UTWeatherSnowFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081d400 ?Reset@?$DisplayObjectBase@UTWeatherSnowFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081d4d0 ?OnMapUnload@?$DisplayObjectBase@UTWeatherSnowFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081d550 ??0?$DisplayObjectBase@UTMotionBlurFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081d670 ??1TMotionBlurFX@@UAE@XZ
// FUNCTION: SHH 0x1081d6a0 ?ClearChannel@?$DisplayObjectBase@UTMotionBlurFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081d750 ?PushNewState@?$DisplayObjectBase@UTMotionBlurFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x1081d8f0 ?Reset@?$DisplayObjectBase@UTMotionBlurFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081d9b0 ?OnMapUnload@?$DisplayObjectBase@UTMotionBlurFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081da30 ??0?$DisplayObjectBase@UTHeatHazeFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081db50 ??1THeatHazeFX@@UAE@XZ
// FUNCTION: SHH 0x1081db80 ?ClearChannel@?$DisplayObjectBase@UTHeatHazeFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081dc30 ?PushNewState@?$DisplayObjectBase@UTHeatHazeFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x1081ddd0 ?Reset@?$DisplayObjectBase@UTHeatHazeFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081de90 ?OnMapUnload@?$DisplayObjectBase@UTHeatHazeFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081df10 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@QAE@XZ
// FUNCTION: SHH 0x1081df40 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x1081df60 ?ClearChannel@?$DisplayObjectBase@UTDepthOfFieldFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081e010 ?PushNewState@?$DisplayObjectBase@UTDepthOfFieldFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x1081e1b0 ?Tick@?$DisplayObjectBase@UTDepthOfFieldFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081e300 ?Reset@?$DisplayObjectBase@UTDepthOfFieldFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081e3c0 ?OnMapUnload@?$DisplayObjectBase@UTDepthOfFieldFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081e440 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@QAE@XZ
// FUNCTION: SHH 0x1081e470 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@UAE_NPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x1081e490 ?ClearChannel@?$DisplayObjectBase@UTFogFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081e540 ?PushNewState@?$DisplayObjectBase@UTFogFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x1081e6e0 ?Tick@?$DisplayObjectBase@UTFogFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081e830 ?Reset@?$DisplayObjectBase@UTFogFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081e8f0 ?OnMapUnload@?$DisplayObjectBase@UTFogFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081e970 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@QAE@XZ
// FUNCTION: SHH 0x1081e9a0 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x1081e9c0 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081ea70 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x1081ec10 ?Tick@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081ed60 ?Reset@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081ee20 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081eea0 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@QAE@XZ
// FUNCTION: SHH 0x1081eed0 ??1?$DisplayObjectBase@UTHeatHazeFX@@@@QAE@XZ
// FUNCTION: SHH 0x1081efb0 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x1081efd0 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@QAE@XZ
// FUNCTION: SHH 0x1081f000 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x1081f020 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081f0d0 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x1081f270 ?Tick@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081f3c0 ?Reset@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081f480 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081f500 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@QAE@XZ
// FUNCTION: SHH 0x1081f530 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x1081f550 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081f600 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x1081f7a0 ?Tick@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081f8f0 ?Reset@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081f9b0 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081fa30 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@QAE@XZ
// FUNCTION: SHH 0x1081fa60 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x1081fa80 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@UAEXH@Z
// FUNCTION: SHH 0x1081fb30 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x1081fcd0 ?Tick@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x1081fe20 ?Reset@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081fee0 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@UAEXXZ
// FUNCTION: SHH 0x1081ff60 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@QAE@XZ
// FUNCTION: SHH 0x1081ff90 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x1081ffb0 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@UAEXH@Z
// FUNCTION: SHH 0x10820060 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x10820200 ?Tick@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x10820350 ?Reset@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@UAEXXZ
// FUNCTION: SHH 0x10820410 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@UAEXXZ
// FUNCTION: SHH 0x10820490 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@QAE@XZ
// FUNCTION: SHH 0x108204c0 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x108204e0 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@UAEXH@Z
// FUNCTION: SHH 0x10820590 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x10820730 ?Tick@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@UAE_NM@Z
// FUNCTION: SHH 0x10820880 ?Reset@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@UAEXXZ
// FUNCTION: SHH 0x10820940 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@UAEXXZ
// FUNCTION: SHH 0x108209c0 ??1?$DisplayObjectBase@UTDepthOfFieldFX@@@@QAE@XZ
// FUNCTION: SHH 0x10820aa0 ??1?$DisplayObjectBase@UTFogFX@@@@QAE@XZ
// FUNCTION: SHH 0x10820b80 ??1TFogFX@@UAE@XZ
// FUNCTION: SHH 0x10820bb0 ??1?$DisplayObjectBase@UTCinemaFilterTintFX@@@@QAE@XZ
// FUNCTION: SHH 0x10820c90 ??1TCinemaFilterTintFX@@UAE@XZ
// FUNCTION: SHH 0x10820cc0 ??1?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@QAE@XZ
// FUNCTION: SHH 0x10820da0 ??1TCinemaFilterBrightnessFX@@UAE@XZ
// FUNCTION: SHH 0x10820dd0 ??1?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@QAE@XZ
// FUNCTION: SHH 0x10820eb0 ??1TCinemaFilterToneMapFX@@UAE@XZ
// FUNCTION: SHH 0x10820ee0 ??1?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@QAE@XZ
// FUNCTION: SHH 0x10820fc0 ??1TCinemaFilterBloomFX@@UAE@XZ
// FUNCTION: SHH 0x10820ff0 ??1?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@QAE@XZ
// FUNCTION: SHH 0x108210d0 ??1TCinemaFilterDepthOfFieldFX@@UAE@XZ
// FUNCTION: SHH 0x10821100 ??1?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@QAE@XZ
// FUNCTION: SHH 0x108211a0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTWeatherFXTextures@@@@IAEHXZ
// FUNCTION: SHH 0x10821250 ?EnableChannel@?$DisplayObjectBase@UTWeatherFXTextures@@@@IAEXH@Z
// FUNCTION: SHH 0x108212e0 ?DisableChannel@?$DisplayObjectBase@UTWeatherFXTextures@@@@IAEXH@Z
// FUNCTION: SHH 0x10821370 ?SetupTransitionToChannel@?$DisplayObjectBase@UTWeatherFXTextures@@@@IAEXH@Z
// FUNCTION: SHH 0x10821470 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTWeatherFXTextures@@@@IAEMXZ
// FUNCTION: SHH 0x108215a0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTWeatherFogFX@@@@IAEHXZ
// FUNCTION: SHH 0x10821650 ?EnableChannel@?$DisplayObjectBase@UTWeatherFogFX@@@@IAEXH@Z
// FUNCTION: SHH 0x108216e0 ?DisableChannel@?$DisplayObjectBase@UTWeatherFogFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10821770 ?SetupTransitionToChannel@?$DisplayObjectBase@UTWeatherFogFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10821880 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTWeatherFogFX@@@@IAEMXZ
// FUNCTION: SHH 0x108219b0 ?DisableChannel@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10821a40 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@IAEMXZ
// FUNCTION: SHH 0x10821b70 ?DisableChannel@?$DisplayObjectBase@UTWeatherRainFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10821c00 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTWeatherRainFX@@@@IAEMXZ
// FUNCTION: SHH 0x10821d30 ?DisableChannel@?$DisplayObjectBase@UTWeatherSnowFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10821dc0 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTWeatherSnowFX@@@@IAEMXZ
// FUNCTION: SHH 0x10821ef0 ?EnableChannel@?$DisplayObjectBase@UTMotionBlurFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10821f80 ?DisableChannel@?$DisplayObjectBase@UTMotionBlurFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822010 ?SetupTransitionToChannel@?$DisplayObjectBase@UTMotionBlurFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822110 ?EnableChannel@?$DisplayObjectBase@UTHeatHazeFX@@@@IAEXH@Z
// FUNCTION: SHH 0x108221a0 ?DisableChannel@?$DisplayObjectBase@UTHeatHazeFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822230 ?SetupTransitionToChannel@?$DisplayObjectBase@UTHeatHazeFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822330 ??0?$DisplayObjectBase@UTDepthOfFieldFX@@@@QAE@XZ
// FUNCTION: SHH 0x10822450 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTDepthOfFieldFX@@@@IAEHXZ
// FUNCTION: SHH 0x10822500 ?EnableChannel@?$DisplayObjectBase@UTDepthOfFieldFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822590 ?DisableChannel@?$DisplayObjectBase@UTDepthOfFieldFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822620 ?SetupTransitionToChannel@?$DisplayObjectBase@UTDepthOfFieldFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822720 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTDepthOfFieldFX@@@@IAEMXZ
// FUNCTION: SHH 0x10822850 ??0?$DisplayObjectBase@UTFogFX@@@@QAE@XZ
// FUNCTION: SHH 0x10822970 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTFogFX@@@@IAEHXZ
// FUNCTION: SHH 0x10822a20 ?EnableChannel@?$DisplayObjectBase@UTFogFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822ab0 ?DisableChannel@?$DisplayObjectBase@UTFogFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822b40 ?SetupTransitionToChannel@?$DisplayObjectBase@UTFogFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822c40 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTFogFX@@@@IAEMXZ
// FUNCTION: SHH 0x10822d70 ??0?$DisplayObjectBase@UTCinemaFilterTintFX@@@@QAE@XZ
// FUNCTION: SHH 0x10822e90 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@IAEHXZ
// FUNCTION: SHH 0x10822f40 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10822fd0 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10823060 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10823160 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@IAEMXZ
// FUNCTION: SHH 0x10823290 ??0?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@QAE@XZ
// FUNCTION: SHH 0x108233b0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@IAEHXZ
// FUNCTION: SHH 0x10823460 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@IAEXH@Z
// FUNCTION: SHH 0x108234f0 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10823580 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10823680 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@IAEMXZ
// FUNCTION: SHH 0x108237b0 ??0?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@QAE@XZ
// FUNCTION: SHH 0x108238d0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@IAEHXZ
// FUNCTION: SHH 0x10823980 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10823a10 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10823aa0 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10823ba0 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@IAEMXZ
// FUNCTION: SHH 0x10823cd0 ??0?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@QAE@XZ
// FUNCTION: SHH 0x10823df0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@IAEHXZ
// FUNCTION: SHH 0x10823ea0 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10823f30 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10823fc0 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@IAEXH@Z
// FUNCTION: SHH 0x108240c0 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@IAEMXZ
// FUNCTION: SHH 0x108241f0 ??0?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@QAE@XZ
// FUNCTION: SHH 0x10824310 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@IAEHXZ
// FUNCTION: SHH 0x108243c0 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10824450 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@IAEXH@Z
// FUNCTION: SHH 0x108244e0 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@IAEXH@Z
// FUNCTION: SHH 0x108245e0 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@IAEMXZ
// FUNCTION: SHH 0x10824710 ??0?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@QAE@XZ
// FUNCTION: SHH 0x10824830 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@IAEHXZ
// FUNCTION: SHH 0x108248e0 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10824970 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10824a00 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@IAEXH@Z
// FUNCTION: SHH 0x10824b00 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@IAEMXZ
// FUNCTION: SHH 0x10824c30 ?Deinit@?$TPersistentData@UTXMLStateManager@@@@SA_NXZ
// FUNCTION: SHH 0x10824cd0 ??1TXMLStateManager@@QAE@XZ
// FUNCTION: SHH 0x108250a0 ??1?$DisplayObjectBase@UTMotionBlurFX@@@@QAE@XZ
// FUNCTION: SHH 0x10825230 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x108252b0 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@UAEXXZ
// FUNCTION: SHH 0x10825340 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@EAEXXZ
// FUNCTION: SHH 0x10825480 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@UAEXPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x10825500 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@UAEXXZ
// FUNCTION: SHH 0x10825590 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@EAEXXZ
// FUNCTION: SHH 0x108256d0 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x10825750 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@UAEXXZ
// FUNCTION: SHH 0x108257e0 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@EAEXXZ
// FUNCTION: SHH 0x10825920 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x108259a0 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@UAEXXZ
// FUNCTION: SHH 0x10825a30 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@EAEXXZ
// FUNCTION: SHH 0x10825b70 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x10825bf0 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@UAEXXZ
// FUNCTION: SHH 0x10825c80 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@EAEXXZ
// FUNCTION: SHH 0x10825dc0 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x10825e40 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@UAEXXZ
// FUNCTION: SHH 0x10825ed0 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@EAEXXZ
// FUNCTION: SHH 0x10826010 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x10826090 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@UAEXXZ
// FUNCTION: SHH 0x10826120 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@EAEXXZ
// FUNCTION: SHH 0x10826260 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x108262e0 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@UAEXXZ
// FUNCTION: SHH 0x10826370 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@EAEXXZ
// FUNCTION: SHH 0x108264b0 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x10826530 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@UAEXXZ
// FUNCTION: SHH 0x108265c0 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@EAEXXZ
