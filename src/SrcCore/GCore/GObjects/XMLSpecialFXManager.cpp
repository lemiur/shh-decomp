#include "XMLSpecialFXManager.h"
#include "InstanceManager.h"
#include "XMLDataLoader.h"
#include "StdMemory.h"
#include "StdFileName.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

static const char* s_effectNames[XML_SFX_COUNT] =
{
	"SFX_DepthOfField", "SFX_Fog", "SFX_WeatherTextures", "SFX_WeatherRain", "SFX_WeatherSnow",
	"SFX_WeatherFog", "SFX_WeatherParticleFog", "SFX_CinemaFilterTint", "SFX_CinemaFilterBrightness", "SFX_CinemaFilterToneMap",
	"SFX_CinemaFilterBloom", "SFX_CinemaFilterGrain", "SFX_CinemaFilterDepthOfField", "SFX_MotionBlur", "SFX_HeatHaze"
};
INSTANCE_IMPLEMENT(TXMLSpecialFXManager, IObject) // FUNCTION: SHH 0x10818060 // FUNCTION: SHH 0x10818070 // FUNCTION: SHH 0x10818080 // FUNCTION: SHH 0x10818090 // FUNCTION: SHH 0x108180a0



XMLSpecialFXType GetEffectEnumeration(const char* pEffectTypeName) // FUNCTION: SHH 0x108180e0
{

	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		if (StrICmp(pEffectTypeName, s_effectNames[i]) == 0)
			return static_cast<XMLSpecialFXType>(i);

	return XML_SFX_NONE;
}

int GetEffectsGroup(const char* pLabel, const TXMLEffectsGroupManager& groupManger) // STUB: SHH 0x10818130
{

	int count = groupManger.m_effectsGroup.Length();
	int index = -1;

	for (int i = 0; i < count; ++i)
	{
		if (StrICmp(*groupManger.m_effectsGroup.At(i)->m_name, pLabel) == 0)
		{
			index = i;
			break;
		}
	}
	return index;
}






















void TXMLSpecialFXManager::BeginSerialization() // FUNCTION: SHH 0x10818300
{

	m_effectsGroupMgr.m_effectsGroup.Reset();

	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);

}















































































bool TXMLSpecialFXManager::SerializeDataFromXML(const char* pFilename, bool reload) // STUB: SHH 0x108186c0
{
	TFileName path(pFilename, LOWERCASE);

	if (reload)
	{
		TXMLEffectsGroupManager xmlEffects;
		bool bDebugLocked = StdGetInterface()->base.pIF->pRes->IsDebugLockEnabled();
		if (!bDebugLocked)
			StdGetInterface()->base.pIF->pRes->BeginDebugLock();

		bool bResult = TXMLDataLoader::XML_Deserialize("SpecialFX", xmlEffects, path, true);

		if (!bDebugLocked)
			StdGetInterface()->base.pIF->pRes->EndDebugLock();

		if (bResult && xmlEffects.m_effectsGroup.Length() > 0)
		{
			MergeEffectSubGroups(TGlobalEffectsList::XML_GetName(), m_effectsGroupMgr, xmlEffects);
			MergeEffectSubGroups(TTriggerableEffectsList::XML_GetName(), m_effectsGroupMgr, xmlEffects);
		}
		return bResult;
	}






	if (m_effectsGroupMgr.m_effectsGroup.Length() <= 0)
		return TXMLDataLoader::XML_Deserialize("SpecialFX", m_effectsGroupMgr, path, true);

	TXMLEffectsGroupManager xmlEffects;
	if (!TXMLDataLoader::XML_Deserialize("SpecialFX", xmlEffects, path, true))
		return false;

	MergeEffectSubGroups(TGlobalEffectsList::XML_GetName(), m_effectsGroupMgr, xmlEffects);
	MergeEffectSubGroups(TTriggerableEffectsList::XML_GetName(), m_effectsGroupMgr, xmlEffects);

	return true;
}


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






























void TXMLSpecialFXManager::BeginPreCache() // FUNCTION: SHH 0x10818b50
{
}
































void TXMLSpecialFXManager::EndPreCache() // FUNCTION: SHH 0x10818e20
{
}












bool TXMLSpecialFXManager::SetTriggerableEffect(const char* effectTypeName, const char* effectName, int channel) // FUNCTION: SHH 0x10818e30
{
	return SetEffect(TTriggerableEffectsList::XML_GetName(), effectTypeName, effectName, channel);
}

































































bool TXMLSpecialFXManager::Init() // FUNCTION: SHH 0x10819320
{
	return true;
}


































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


const char* TXMLSpecialFXManager::GetEffectGroupNameByType(int type) // FUNCTION: SHH 0x10819e40
{
	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		if (i == type)
			return s_effectNames[i];
	return 0;
}

struct TXMLSpecialFX;
struct TXMLEffectsGroup;

// FUNCTION: SHH 0x10825180 ?Reset@?$TArray@PAUTXMLSpecialFX@@@@QAEXXZ
// FUNCTION: SHH 0x10826700 ?At@?$TArray@PAUTXMLEffectsGroup@@@@QBEABQAUTXMLEffectsGroup@@H@Z

template void TArray<TXMLSpecialFX*>::Reset();
template TXMLEffectsGroup* const& TArray<TXMLEffectsGroup*>::At(int)const ;

// FUNCTION: SHH 0x108267f0 ?CreateInstance@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<TXMLSpecialFXManager>::CreateInstance();
// FUNCTION: SHH 0x10826970 ?GetTypeInfo@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<TXMLSpecialFXManager>::GetTypeInfo();
// FUNCTION: SHH 0x108269a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<TXMLSpecialFXManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10826b40
