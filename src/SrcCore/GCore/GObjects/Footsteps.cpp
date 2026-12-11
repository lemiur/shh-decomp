// include: c:\slayer\PC
#include <Slayer\standard\StdHash.h>
#include "StdGlobalResource.h"
#include "Footsteps.h"
#include "StdDynArray.hpp"
#include "IFXHandleManager.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "IObject.h"
#include "ICharacter.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "StdFileName.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "XMLDataLoader.hpp"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
// The PC platform name is recorded in the data. The pointer's original name is unknown.
static const char* s_pPlatformName = "PC"; // GLOBAL: SHH 0x118e56bc
static const char* COMMON_FOOTSTEP_RULE_FILE = "meshes\\chars\\common\\common.fts"; // GLOBAL: SHH 0x118e56c0







// include: c:\slayer\pc\slayer\stdglobal
void TFootstepManager::TFootstepRules::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10593c10 // The formatter branch and default-rule lookup reserve different temporaries.
{

	f.XML_ElementList("RuleSet", m_ruleSets, INT_MAX);
	if (f.XML_IsReading())
	{
		for (int i = 0; i < m_ruleSets.Length(); ++i)
		{
			if (m_ruleSets[i].ContainsMaterial(TIDString("Default")))
			{
				m_pDefaultRuleSet = &m_ruleSets.At(i);
				break;
			}
		}
	}
}



void TFootstepManager::TFootstepRules::Init(TFootstepManager* pManager) // FUNCTION: SHH 0x10593d50
{
	if (m_initialized)
		return;

	m_initialized = true;
	for (int i = 0; i < m_ruleSets.Length(); ++i)
		m_ruleSets.At(i).Init(pManager);

}


void TFootstepManager::TFootstepRules::TRuleSet::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10593db0
{



	f.XML_ElementList("Rule", m_rules, INT_MAX);
	f.XML_ElementList("Material", m_materials, INT_MAX);

	if (f.XML_IsReading())
	{
		for (int i = m_rules.Length() - 1; i >= 0; --i)
		{
			TRule& rule = m_rules[i];

			if (!rule.m_platform.IsEmpty() && StrICmp(s_pPlatformName, *rule.m_platform))
				m_rules.Remove(i);
		}
	}
}








void TFootstepManager::TFootstepRules::TRuleSet::Init(TFootstepManager* pManager) // FUNCTION: SHH 0x10593ec0
{
	for (int i = 0; i < m_rules.Length(); ++i)
		m_rules.At(i).Init(pManager);
}



TFootstepManager::TFootstepRules::TRuleSet::TRule* TFootstepManager::TFootstepRules::TRuleSet::FindMatch(const char* footstepType, const char* option) // FUNCTION: SHH 0x10593f10
{
	for (int i = 0; i < m_rules.Length(); ++i)
	{
		TRule& rule = m_rules[i];

		if ((!footstepType && !rule.m_type.IsEmpty()) ||
			(!rule.m_type.IsEmpty() && footstepType && StrICmp(footstepType, *rule.m_type)))
			continue;

		if ((!option && !rule.m_option.IsEmpty()) ||
			(!rule.m_option.IsEmpty() && option && StrICmp(*rule.m_option, option)))
			continue;

		return &rule;
	}
	return 0;
}
void TFootstepManager::TFootstepRules::TRuleSet::TRule::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x105940b0 // The attribute calls agree and the XML helper frame differs.
{
	f.XML_Attr("Sound", m_soundCueName);
	f.XML_Attr("FX", m_fxId);
	f.XML_Attr("Type", m_type);
	f.XML_Attr("Option", m_option);
	f.XML_Attr("Platform", m_platform);
}






void TFootstepManager::TFootstepRules::TRuleSet::TRule::Init(TFootstepManager* pManager) // FUNCTION: SHH 0x10594120
{
	if (!m_fxId.IsEmpty())
	{
		m_pFX = pManager->CacheFX(this, m_fxId);
		m_fxId = TIDString();
	}
}



void TFootstepManager::TFootstepRules::TRuleSet::TMaterial::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x105941d0 // The XML attribute call is missing retail's formatter temporary.
{
	f.XML_Attr("Name", mName);
}





void TFootstepManager::PreCache() // FUNCTION: SHH 0x10594200
{
	TFileName footstepFile(COMMON_FOOTSTEP_RULE_FILE, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
		IStandard->base.pIF->pRes->PreCache(footstepFile, RESOURCETYPE_BINARY_FOOTSTEP_RULES, 0);
	else
		IStandard->base.pIF->pRes->PreCache(footstepFile, RESOURCETYPE_FOOTSTEP_RULES, 0);
}

TFootstepManager::TFootstepManager(IObject* pParent, const TString& customRuleSetFile) // STUB: SHH 0x105942a0
	: m_pParent(pParent)
	, m_pRules(NULL)
	, m_pCustomRules(NULL)
	, m_fxHash(37)
	, m_bEnabledHACK(true)
{
	TFileName footstepXMLFile(COMMON_FOOTSTEP_RULE_FILE, LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(footstepXMLFile, RESOURCETYPE_BINARY_FOOTSTEP_RULES))
	{
		m_pRules.m_pResBase = IEngine()->Res()->GetResource(TIDString(footstepXMLFile.GetFile(REMOVE_EXT)), RESOURCETYPE_BINARY_FOOTSTEP_RULES);
		IEngine()->Res()->Lock(m_pRules.m_pResBase, NULL);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(footstepXMLFile, RESOURCETYPE_FOOTSTEP_RULES))
	{
		m_pRules.m_pResBase = IEngine()->Res()->GetResource(TIDString(footstepXMLFile.GetFile(REMOVE_EXT)), RESOURCETYPE_FOOTSTEP_RULES);
		IEngine()->Res()->Lock(m_pRules.m_pResBase, NULL);
	}

	if (!customRuleSetFile.IsEmpty())
	{
		TFileName customFootstepXMLFile(*customRuleSetFile, LOWERCASE);

		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(customFootstepXMLFile, RESOURCETYPE_BINARY_FOOTSTEP_RULES))
		{
			m_pCustomRules.m_pResBase = IEngine()->Res()->GetResource(TIDString(customFootstepXMLFile.GetFile(REMOVE_EXT)), RESOURCETYPE_BINARY_FOOTSTEP_RULES);
			IEngine()->Res()->Lock(m_pCustomRules.m_pResBase, NULL);
		}
		else if (IStandard->base.pIF->pRes->QueryResourceExists(footstepXMLFile, RESOURCETYPE_FOOTSTEP_RULES)) // NOTE: original checks footstepXMLFile instead of customFootstepXMLFile
		{
			m_pCustomRules.m_pResBase = IEngine()->Res()->GetResource(TIDString(customFootstepXMLFile.GetFile(REMOVE_EXT)), RESOURCETYPE_FOOTSTEP_RULES);
			IEngine()->Res()->Lock(m_pCustomRules.m_pResBase, NULL);
		}
	}

	if (m_pCustomRules.IsPtrValid())
		m_pCustomRules->Init(this);

	if (m_pRules.IsPtrValid())
		m_pRules->Init(this);
}

TFootstepManager::~TFootstepManager() // FUNCTION: SHH 0x10594880
{
	for (int i = 0; i < m_fxList.Length(); ++i)
		IFXHandleManager::ReleaseHandle(m_fxList.At(i), true);
	m_fxList.Clear();
	m_fxHash.Clear();

	if (m_pRules.IsPtrValid())
		IEngine()->Res()->Unlock(m_pRules.m_pResBase, false, false);

	if (m_pCustomRules.IsPtrValid())
		IEngine()->Res()->Unlock(m_pCustomRules.m_pResBase, false, false);
}

void TFootstepManager::PlayEffect(TFXHandle* pHandle, const TIDString& boneName) // FUNCTION: SHH 0x10594a20
{
	if (m_bEnabledHACK)
	{
		if (!pHandle)
			return;

		if (!boneName.IsEmpty())
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(m_pParent);
			if (pCharacter)
			{
				short boneIndex = TAnimationAPI::Skel_GetBoneIndex(pCharacter->m_pMesh->GetSkelInst(), boneName);
				if (boneIndex > 0)
				{
					TMatrix4 boneWorld;
					TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pCharacter->m_pMesh->GetSkelInst(), boneIndex, boneWorld);
					pHandle->SetPosition(boneWorld.rl);
					pHandle->ProcEvent(TFXEvent(PEM_TRIGGER));
					return;
				}
			}
		}

		pHandle->SetPosition(m_pParent->Mtx_GetWorld());
		pHandle->ProcEvent(TFXEvent(PEM_TRIGGER));
	}
}




























































































TFXHandle* TFootstepManager::CacheFX(TFootstepManager::TFootstepRules::TRuleSet::TRule* pRule, const TIDString& id) // FUNCTION: SHH 0x10594b90
{
	unsigned int key = static_cast<unsigned int>(id.ToUlong());
	{
		TFXHandle* pHandle = 0;
		if (m_fxHash.Find(pHandle, key))
			return pHandle;
	}
	if (TFXHandle* pHandle = IFXHandleManager::SpawnHandle(id, 0))
	{
		m_fxHash.Insert(key, pHandle);
		m_fxList.Add(pHandle);
		return pHandle;
	}
	return 0;
}


void TFootstepManager::Play(const TIDString& materialName, const char* footstepType, const char* option, const TIDString& boneName, float volume, float range, const float pitch) // FUNCTION: SHH 0x10594c30 // The resource accessors reserve a different frame for the two lookups.
{
	if (m_bEnabledHACK)
	{
		TFootstepEffect effect;

		if (!(m_pCustomRules.IsPtrValid() && m_pCustomRules->FindMatch(effect, materialName, footstepType, option)))
		{
			if (!(m_pRules.IsPtrValid() && m_pRules->FindMatch(effect, materialName, footstepType, option)))
				return;
		}

		if (!effect.mszCueName.IsEmpty())
		{
			TString bank_name;
			TSoundAPI::GetSingleton()->PlayAndForget(bank_name, effect.mszCueName, 0, &m_pParent->Mtx_GetWorld(), 0);
		}
		PlayEffect(effect.m_pFX, boneName);
	}
}



void TFootstepManager::PlayLooping(const char* id, const TIDString& materialName, const char* footstepType, const char* option, const TIDString& boneName, float volume, float range) // FUNCTION: SHH 0x10594de0 // The resource accessors reserve a different frame for the two lookups.
{

	if (m_bEnabledHACK)
	{
		TFootstepEffect effect;

		if (!(m_pCustomRules.IsPtrValid() && m_pCustomRules->FindMatch(effect, materialName, footstepType, option)))
		{
			if (!(m_pRules.IsPtrValid() && m_pRules->FindMatch(effect, materialName, footstepType, option)))
				return;
		}













		PlayEffect(effect.m_pFX, boneName);
	}
}

void TFootstepManager::StopLooping(const char* id) // FUNCTION: SHH 0x10594f20
{
}








bool TFootstepManager::TFootstepRules::FindMatch(TFootstepEffect& effect, const TIDString& materialName, const char* footstepType, const char* option) // FUNCTION: SHH 0x10594f30
{
	for (int i = 0; i < m_ruleSets.Length(); ++i)
	{
		TRuleSet& ruleSet = m_ruleSets[i];
		if (ruleSet.ContainsMaterial(materialName))
		{
			TRuleSet::TRule* pRule = ruleSet.FindMatch(footstepType, option);
			if (pRule)
			{
				effect.mszCueName = pRule->m_soundCueName;
				effect.m_pFX = pRule->m_pFX;
				return true;
			}
		}
	}

	return false;
}










































void* TFootstepManager::ResourceSerialize(TArchive& archive, int archiveLength, const TFileName& filename, void* pAppData) // FUNCTION: SHH 0x10594fc0
{
	TFootstepRules* pData = new TFootstepRules();

	if (IStandard->base.pIF->pRes->QueryResourceExists(filename, RESOURCETYPE_FOOTSTEP_RULES))
	{
		if (!TXMLDataLoader::XML_DeserializeFromResource("FootstepRules", *pData, archive, archiveLength, filename, RESOURCETYPE_FOOTSTEP_RULES, true))
		{
			Warning(WARNING_Programming, TString("Failed to deserialize footstep rule file '%s'", filename.GetFilePath(KEEP_EXT)));
			delete pData;
			return NULL;
		}
	}

	return pData;
}

void* TFootstepManager::ResourceBinarySerialize(TArchive& archive, int archiveLength, const TFileName& filename, void* pAppData) // FUNCTION: SHH 0x10595180
{
	TFootstepRules* pData = new TFootstepRules();

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(filename, RESOURCETYPE_BINARY_FOOTSTEP_RULES))
	{
		if (!TXMLDataLoader::XML_DeserializeFromResource("FootstepRules", *pData, archive, archiveLength, filename, RESOURCETYPE_BINARY_FOOTSTEP_RULES, true))
		{
			Warning(WARNING_Programming, TString("Failed to deserialize footstep rule file '%s'", filename.GetFilePath(KEEP_EXT)));
			delete pData;
			return NULL;
		}
	}

	return pData;
}

void TFootstepManager::ResourceFree(void* pData) // FUNCTION: SHH 0x10595370
{
	delete static_cast<TFootstepRules*>(pData);

}



struct TFXHandle;

// FUNCTION: SHH 0x105962b0 ?Clear@?$TArray@PAUTFXHandle@@@@QAEXXZ
// FUNCTION: SHH 0x10597220 ??Eiterator@?$THash@PAUTFXHandle@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10597290 ??Eiterator@?$THash@PAUTFXHandle@@@@QAEAAU01@XZ

template void TArray<TFXHandle*>::Clear();
template THash<TFXHandle*>::iterator THash<TFXHandle*>::iterator::operator++(int);
template THash<TFXHandle*>::iterator& THash<TFXHandle*>::iterator::operator++();
// FUNCTION: SHH 0x105960a0 ??1?$THash@PAUTFXHandle@@@@QAE@XZ
template THash<TFXHandle*>::~THash();
// FUNCTION: SHH 0x10596210 ?Clear@?$THash@PAUTFXHandle@@@@QAEXXZ
template void THash<TFXHandle*>::Clear();
// FUNCTION: SHH 0x105971d0 ??0iterator@?$THash@PAUTFXHandle@@@@QAE@PBU1@@Z
template THash<TFXHandle*>::iterator::iterator(THash<TFXHandle*> const*);
// FUNCTION: SHH 0x10598040 ?FreeNode@?$THash@PAUTFXHandle@@@@IAEXPAUTHashNode@1@@Z
template void THash<TFXHandle*>::FreeNode(THash<TFXHandle*>::THashNode*);

// FUNCTION: SHH 0x10596020 ??0?$THash@PAUTFXHandle@@@@QAE@I@Z
template THash<TFXHandle*>::THash(unsigned int);

struct TFXHandle;
// FUNCTION: SHH 0x105960f0 ?Insert@?$THash@PAUTFXHandle@@@@QAE_NIPAUTFXHandle@@@Z
template bool THash<TFXHandle*>::Insert(unsigned int, TFXHandle*);
// FUNCTION: SHH 0x10597d20 ?SetDivisor@?$THash@PAUTFXHandle@@@@QAEXI@Z
template void THash<TFXHandle*>::SetDivisor(unsigned int);


// FUNCTION: SHH 0x10595d20 ?Remove@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAE_NH@Z
template bool TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Remove(int);
// FUNCTION: SHH 0x10595d90 ??0?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet>::TArray();
// FUNCTION: SHH 0x10595e10 ??1?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@UAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet>::~TArray();
// FUNCTION: SHH 0x10595f10 ?OnHeapSwitch@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::OnHeapSwitch();
// FUNCTION: SHH 0x10595f50 ?OnHeapReset@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::OnHeapReset();
// FUNCTION: SHH 0x10597360 ?At@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEAAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet::TRule& TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::At(int);
// FUNCTION: SHH 0x10597450 ?Erase@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXPAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Erase(TFootstepManager::TFootstepRules::TRuleSet::TRule*, TFootstepManager::TFootstepRules::TRuleSet::TRule*);
// FUNCTION: SHH 0x10597530 ??$Destroy@PAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@@opt@@YAXPAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void opt::Destroy<TFootstepManager::TFootstepRules::TRuleSet::TRule*>(TFootstepManager::TFootstepRules::TRuleSet::TRule*, TFootstepManager::TFootstepRules::TRuleSet::TRule*);
// FUNCTION: SHH 0x10597590 ?At@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QBEABUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet::TMaterial const& TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::At(int)const ;
// FUNCTION: SHH 0x10597680 ?At@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAEAAUTRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet& TArray<TFootstepManager::TFootstepRules::TRuleSet>::At(int);
// FUNCTION: SHH 0x10597770 ??$Destroy@PAUTRuleSet@TFootstepRules@TFootstepManager@@@opt@@YAXPAUTRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void opt::Destroy<TFootstepManager::TFootstepRules::TRuleSet*>(TFootstepManager::TFootstepRules::TRuleSet*, TFootstepManager::TFootstepRules::TRuleSet*);
// FUNCTION: SHH 0x10597820 ??1?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@UAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::~TArray();
// FUNCTION: SHH 0x10597920 ?OnHeapSwitch@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::OnHeapSwitch();
// FUNCTION: SHH 0x10597960 ?OnHeapReset@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::OnHeapReset();
// FUNCTION: SHH 0x10597a30 ??1?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@UAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::~TArray();
// FUNCTION: SHH 0x10597b30 ?OnHeapSwitch@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::OnHeapSwitch();
// FUNCTION: SHH 0x10597b70 ?OnHeapReset@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::OnHeapReset();
// FUNCTION: SHH 0x10597cc0 ??$Destroy@PAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@opt@@YAXPAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void opt::Destroy<TFootstepManager::TFootstepRules::TRuleSet::TMaterial*>(TFootstepManager::TFootstepRules::TRuleSet::TMaterial*, TFootstepManager::TFootstepRules::TRuleSet::TMaterial*);
// FUNCTION: SHH 0x105980d0 ??$XML_ElementList@UTRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet>&, int);
// FUNCTION: SHH 0x105982a0 ??$XML_ElementList@UTRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet>&, int);
// FUNCTION: SHH 0x10598410 ??$XML_ElementList@UTRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet>&, int);
// FUNCTION: SHH 0x105985e0 ??$XML_ElementList@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TRule>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>&, int);
// FUNCTION: SHH 0x10598820 ??$XML_ElementList@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TRule>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>&, int);
// FUNCTION: SHH 0x10598940 ??$XML_ElementList@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TRule>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>&, int);
// FUNCTION: SHH 0x10598b10 ??$XML_ElementList@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>&, int);
// FUNCTION: SHH 0x10598ca0 ??$XML_ElementList@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>&, int);
// FUNCTION: SHH 0x10598dc0 ??$XML_ElementList@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>&, int);
// FUNCTION: SHH 0x10599830 ??0?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::TArray();
// FUNCTION: SHH 0x105998b0 ?SetLength@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXHABUTRule@TRuleSet@TFootstepRules@TFootstepManager@@@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::SetLength(int, TFootstepManager::TFootstepRules::TRuleSet::TRule const&);
// FUNCTION: SHH 0x105999f0 ??0?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::TArray();
// FUNCTION: SHH 0x10599a70 ?SetLength@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXHABUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::SetLength(int, TFootstepManager::TFootstepRules::TRuleSet::TMaterial const&);
// FUNCTION: SHH 0x10599b80 ?SetLength@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAEXHABUTRuleSet@TFootstepRules@TFootstepManager@@@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::SetLength(int, TFootstepManager::TFootstepRules::TRuleSet const&);
// FUNCTION: SHH 0x1059a0d0 ??0?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAE@ABU0@@Z
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::TArray(TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule> const&);
// FUNCTION: SHH 0x1059a1a0 ?Add@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEHABUTRule@TRuleSet@TFootstepRules@TFootstepManager@@@Z
template int TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Add(TFootstepManager::TFootstepRules::TRuleSet::TRule const&);
// FUNCTION: SHH 0x1059a360 ?SetAllocLength@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::SetAllocLength(int);
// FUNCTION: SHH 0x1059a4d0 ?Expand@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@AAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Expand(int);
// FUNCTION: SHH 0x1059a570 ??0?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAE@ABU0@@Z
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::TArray(TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial> const&);
// FUNCTION: SHH 0x1059a640 ?At@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEAAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet::TMaterial& TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::At(int);
// FUNCTION: SHH 0x1059a730 ?Add@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEHABUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@Z
template int TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Add(TFootstepManager::TFootstepRules::TRuleSet::TMaterial const&);
// FUNCTION: SHH 0x1059a8e0 ?Erase@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXPAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Erase(TFootstepManager::TFootstepRules::TRuleSet::TMaterial*, TFootstepManager::TFootstepRules::TRuleSet::TMaterial*);
// FUNCTION: SHH 0x1059a9d0 ?SetAllocLength@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::SetAllocLength(int);
// FUNCTION: SHH 0x1059aba0 ?Expand@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@AAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Expand(int);
// FUNCTION: SHH 0x1059ac40 ?Add@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAEHABUTRuleSet@TFootstepRules@TFootstepManager@@@Z
template int TArray<TFootstepManager::TFootstepRules::TRuleSet>::Add(TFootstepManager::TFootstepRules::TRuleSet const&);
// FUNCTION: SHH 0x1059aee0 ?Erase@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAEXPAUTRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::Erase(TFootstepManager::TFootstepRules::TRuleSet*, TFootstepManager::TFootstepRules::TRuleSet*);
// FUNCTION: SHH 0x1059afe0 ?SetAllocLength@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::SetAllocLength(int);
// FUNCTION: SHH 0x1059b190 ?Expand@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@AAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::Expand(int);
// FUNCTION: SHH 0x1059b570 ??4?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEAAU0@ABU0@@Z
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>& TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::operator=(TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule> const&);
// FUNCTION: SHH 0x1059b650 ?Add@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXABU1@@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Add(TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule> const&);
// FUNCTION: SHH 0x1059b6e0 ?Allocate@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@CAPAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet::TRule* TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Allocate(int);
// FUNCTION: SHH 0x1059b730 ?MoveToNewBuffer@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@AAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::MoveToNewBuffer();
// FUNCTION: SHH 0x1059b870 ??4?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEAAU0@ABU0@@Z
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>& TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::operator=(TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial> const&);
// FUNCTION: SHH 0x1059b950 ?Add@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXABU1@@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Add(TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial> const&);
// FUNCTION: SHH 0x1059b9e0 ?Allocate@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@CAPAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet::TMaterial* TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Allocate(int);
// FUNCTION: SHH 0x1059ba30 ?MoveToNewBuffer@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@AAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::MoveToNewBuffer();
// FUNCTION: SHH 0x1059bbc0 ?Allocate@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@CAPAUTRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet* TArray<TFootstepManager::TFootstepRules::TRuleSet>::Allocate(int);
// FUNCTION: SHH 0x1059bc10 ?MoveToNewBuffer@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@AAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::MoveToNewBuffer();
// FUNCTION: SHH 0x1059bd70 ?Reset@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Reset();
// FUNCTION: SHH 0x1059be30 ??$Add@PBUTRule@TRuleSet@TFootstepRules@TFootstepManager@@@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXPBUTRule@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Add<TFootstepManager::TFootstepRules::TRuleSet::TRule const*>(TFootstepManager::TFootstepRules::TRuleSet::TRule const*, TFootstepManager::TFootstepRules::TRuleSet::TRule const*);
// FUNCTION: SHH 0x1059bf30 ?Reset@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Reset();
// FUNCTION: SHH 0x1059bff0 ??$Add@PBUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXPBUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Add<TFootstepManager::TFootstepRules::TRuleSet::TMaterial const*>(TFootstepManager::TFootstepRules::TRuleSet::TMaterial const*, TFootstepManager::TFootstepRules::TRuleSet::TMaterial const*);
// FUNCTION: SHH 0x10597190 ??_G?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10597c40 ??_G?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10597c80 ??_E?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEPAXI@Z

// Compiler-generated record operations.
// FUNCTION: SHH 0x10595ba0 ??1TFootstepEffect@TFootstepManager@@QAE@XZ
// FUNCTION: SHH 0x10599680 ??4TRule@TRuleSet@TFootstepRules@TFootstepManager@@QAEAAU0123@ABU0123@@Z
// FUNCTION: SHH 0x10599710 ??1TRuleSet@TFootstepRules@TFootstepManager@@QAE@XZ
// FUNCTION: SHH 0x10599770 ??1TRule@TRuleSet@TFootstepRules@TFootstepManager@@QAE@XZ
// FUNCTION: SHH 0x10599810 ??1TMaterial@TRuleSet@TFootstepRules@TFootstepManager@@QAE@XZ
// FUNCTION: SHH 0x10599ff0 ??0TRule@TRuleSet@TFootstepRules@TFootstepManager@@QAE@ABU0123@@Z

// FUNCTION: SHH 0x10596180 ?Find@?$THash@PAUTFXHandle@@@@QAE_NAAPAUTFXHandle@@I@Z
// FUNCTION: SHH 0x10596330 ??$XML_ElementList@UTRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
// FUNCTION: SHH 0x10597f00 ?FindItem@?$THash@PAUTFXHandle@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x10597fc0 ?AllocNode@?$THash@PAUTFXHandle@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1059b7b0 ??$UninitializedCopy@PAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@PAU1234@@opt@@YAXPAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@00@Z
// FUNCTION: SHH 0x1059bb10 ??$Move@PAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@PAU1234@@opt@@YAXPAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@00@Z
// FUNCTION: SHH 0x1059bc90 ??$UninitializedCopy@PAUTRuleSet@TFootstepRules@TFootstepManager@@PAU123@@opt@@YAXPAUTRuleSet@TFootstepRules@TFootstepManager@@00@Z
// FUNCTION: SHH 0x1059be70 ??$MoveOpt@PAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@PAU1234@@detail@opt@@YAXPAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1059c030 ??$MoveOpt@PAUTRuleSet@TFootstepRules@TFootstepManager@@PAU123@@detail@opt@@YAXPAUTRuleSet@TFootstepRules@TFootstepManager@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x10595bc0 ??C?$TResource@UTFootstepRules@TFootstepManager@@@@QAEPAUTFootstepRules@TFootstepManager@@XZ
template TFootstepManager::TFootstepRules* TResource<TFootstepManager::TFootstepRules>::operator->();
// FUNCTION: SHH 0x1059b230 ??$Serialize@UTFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTFootstepRules@TFootstepManager@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TFootstepManager::TFootstepRules>(TXMLPropertyFormatter&, char const*, TFootstepManager::TFootstepRules&, TArchive&);

// FUNCTION: SHH 0x10596530 ??$XML_ElementList@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
// FUNCTION: SHH 0x10596730 ??$XML_ElementList@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
// FUNCTION: SHH 0x10596930 ??$XML_DeserializeFromResource@UTFootstepRules@TFootstepManager@@@TXMLDataLoader@@SA_NPBDAAUTFootstepRules@TFootstepManager@@AAUTArchive@@HABUTFileName@@I_N@Z
// FUNCTION: SHH 0x10598f90 ??$XML_DeserializeBinary@UTFootstepRules@TFootstepManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTFootstepRules@TFootstepManager@@AAUTArchive@@@Z
#include "XMLDataLoader.hpp"
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TFootstepManager::TFootstepRules>(TFootstepManager::TFootstepRules&, TArchive&);
// FUNCTION: SHH 0x105991e0 ??$XML_DeserializeText@UTFootstepRules@TFootstepManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTFootstepRules@TFootstepManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TFootstepManager::TFootstepRules>(char const*, TFootstepManager::TFootstepRules&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10599cf0 ??$Serialize@UTFootstepRules@TFootstepManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTFootstepRules@TFootstepManager@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TFootstepManager::TFootstepRules>(char const*, TFootstepManager::TFootstepRules&, TArchive&);
// FUNCTION: SHH 0x10599e00 ??$XML_DeserializeText@UTFootstepRules@TFootstepManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTFootstepRules@TFootstepManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TFootstepManager::TFootstepRules>(char const*, TFootstepManager::TFootstepRules&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10599ef0 ??$XML_SerializeBinary@UTFootstepRules@TFootstepManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTFootstepRules@TFootstepManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TFootstepManager::TFootstepRules>(TFootstepManager::TFootstepRules&, TArchive&);
// FUNCTION: SHH 0x1059b390 ??$Deserialize@UTFootstepRules@TFootstepManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTFootstepRules@TFootstepManager@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TFootstepManager::TFootstepRules>(char const*, TFootstepManager::TFootstepRules&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10599310 ??$XML_SerializeBinaryOnlyIfNeeded@UTFootstepRules@TFootstepManager@@@TXMLDataLoader@@SAXAAUTFootstepRules@TFootstepManager@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TFootstepManager::TFootstepRules>(TFootstepManager::TFootstepRules&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x105953c0 static ValidateName
