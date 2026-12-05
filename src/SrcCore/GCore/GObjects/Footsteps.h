#ifndef FOOTSTEPS_H
#define FOOTSTEPS_H

#include "StdString.h"
#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct IObject;
struct TArchive;
struct TFileName;
struct TFXHandle;
struct TXMLPropertyFormatter;

struct TFootstepManager
{
	TFootstepManager(IObject* pParent, const TString& customRuleSetFile);
	~TFootstepManager();
	void Play(const TIDString& materialName, const char* footstepType, const char* option, const TIDString& boneName, float volume, float range, const float pitch);
	void PlayLooping(const char* id, const TIDString& materialName, const char* footstepType, const char* option, const TIDString& boneName, float volume, float range);
	void StopLooping(const char* id);
	bool IsPlaying(const char*);
	static void* ResourceSerialize(TArchive& archive, int archiveLength, const TFileName& filename, void* pAppData);
	static void* ResourceBinarySerialize(TArchive& archive, int archiveLength, const TFileName& filename, void* pAppData);
	static void ResourceFree(void* pData);
	static void PreCache();
	void EnableHACK() { m_bEnabledHACK = true; }
	void DisableHACK() { m_bEnabledHACK = false; }
	struct TFootstepEffect
	{
		TFootstepEffect() : m_pFX(0) {}
		TString mszCueName;
		TFXHandle* m_pFX;
	};
	struct TFootstepRules
	{
		struct TRuleSet
		{
			struct TRule
			{
				TRule() : m_pFX(0) {} // FUNCTION: SHH 0x10598770 // The constructor and its callers need byte verification.
				void Init(TFootstepManager* pManager);
				void XML_Serialize(TXMLPropertyFormatter& f);
				TString m_soundCueName;
				TIDString m_fxId;
				TString m_type;
				TString m_option;
				TString m_platform;
				TFXHandle* m_pFX;
			};
			struct TMaterial
			{
				TMaterial() {}
				void XML_Serialize(TXMLPropertyFormatter& f);
				TIDString mName;
			};
			void Init(TFootstepManager* pManager);
			bool ContainsMaterial(const TIDString& materialName) const // FUNCTION: SHH 0x10595b20
			{
				for (int i = 0; i < m_materials.Length(); ++i)
				{
					if (m_materials[i].mName == materialName)
						return true;
				}
				return false;
			}
			TFootstepManager::TFootstepRules::TRuleSet::TRule* FindMatch(const char* footstepType, const char* option);
			void XML_Serialize(TXMLPropertyFormatter& f);
			TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule> m_rules;
			TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial> m_materials;
		};
		TFootstepRules() : m_initialized(false), m_pDefaultRuleSet(0) {}
		void Init(TFootstepManager* pManager);
		void XML_Serialize(TXMLPropertyFormatter& f);
		bool FindMatch(TFootstepManager::TFootstepEffect& effect, const TIDString& materialName, const char* footstepType, const char* option);
		bool m_initialized;
		TFootstepManager::TFootstepRules::TRuleSet* m_pDefaultRuleSet;
		TArray<TFootstepManager::TFootstepRules::TRuleSet> m_ruleSets;
	};
	TFXHandle* CacheFX(TFootstepManager::TFootstepRules::TRuleSet::TRule* pRule, const TIDString& id);
	void PlayEffect(TFXHandle* pHandle, const TIDString& boneName);
	typedef THash<TFXHandle *> TFXHash;
private:
	IObject* m_pParent;
	TResource<TFootstepManager::TFootstepRules> m_pRules;
	TResource<TFootstepManager::TFootstepRules> m_pCustomRules;
	THash<TFXHandle *> m_fxHash;
	TArray<TFXHandle *> m_fxList;
	bool m_bEnabledHACK;
};

#endif
