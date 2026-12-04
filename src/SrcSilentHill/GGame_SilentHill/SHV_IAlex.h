#ifndef SHV_IALEX_H
#define SHV_IALEX_H

#include "SHV_ICharacterSilentHill.h"
#include "SHV_TAlexFlashlight.h"
#include "../../SrcCore/GCore/TUtilityMatrix.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"

struct TRndModel;
struct IInvestigation;
struct TTrivialMemoryPool;
struct TRndLight;
struct IObject;
struct TGTickParams;
struct TTriggerMessage;
namespace InstanceTemplates { struct TXMLPropertyTemplate; }
struct IStreamedCinematicManager;
struct TEventParams_Bump;
struct TAttackCollision;
namespace scripting { struct TSequence; }
struct TString;

struct IAlex : public ICharacterSilentHill
{
	INSTANCE_DECLARE(IAlex, ICharacterSilentHill, true)
	virtual void DefineControllers();
	static int m_sCostumeIndex;

private:
	TResource<TRndModel> m_pSecondaryModel;
	TResource<TRndModel> m_pTertiaryModel;
	TResource<TRndModel> m_pCostumeModel;
	TResource<TRndModel> m_pOriginalModel;
	bool m_bSecondaryModelSet;
	bool m_bTertiaryModelSet;
	IInvestigation* m_pInvestigationBound;
	TTrivialMemoryPool* m_pModelMemoryPool;
	bool InitFlashlight();
	void AddLightEffectToFlashlight();

public:
	IAlex();
	virtual ~IAlex();
	virtual bool AddLightExclusion(TRndLight* pLight);
	virtual bool RemoveLightExclusion(TRndLight* pLight);
	virtual bool RemoveAllExclusions();
	virtual bool ReplicateObjectExclusions(IObject* pObj);
	virtual bool Init();
	virtual void InitInLevel();
	virtual void PreCache();
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags);
	virtual void RenderReticle();
	virtual void RenderSetup(const TGTickParams& params);
	virtual void Tick(const TGTickParams& params);
	virtual void ReceiveMessage(TTriggerMessage* pMessage);
	void SetInvestigationBound(IInvestigation* pInvestigationBound) { m_pInvestigationBound = pInvestigationBound; }
	IInvestigation* GetInvestigationBound() { return m_pInvestigationBound; }
	void LoadPickupsFromRelaunch();
	void UpgradePickupsFromRelaunch();
	bool PrecachePickupsFromRelaunch();
	virtual void XML_ConstructDefaults();
	virtual void XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t);
	virtual void Event_CineStart(IStreamedCinematicManager* pCine);
	virtual void Event_CineEnd();
	virtual bool Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence);
	void RestoreInventroy();
	void RestoreInventoryItem(const TString& sWeaponName);
	void LoadCostume();
	void ReplaceModelWithCostume();
	void PreCacheSecondaryModel(const char* modelName);
	void LoadSecondaryModel(const char* modelName);
	void SwapForSecondaryModel();
	bool IsUsingSecondaryModel() { return m_bSecondaryModelSet; }
	void PreCacheTertiaryModel(const char* modelName);
	void LoadTertiaryModel(const char* modelName);
	void SwapForTertiaryModel();
	bool IsUsingTertiaryModel() { return m_bTertiaryModelSet; }
	virtual bool Load_Mesh();
	void Replace_Mesh(int meshIndex);

	TAlexFlashlight m_LightFlashlight;
	bool m_bArtistFlashlightMode;
	TUtilityMatrix m_saveSource;
	TUtilityMatrix m_saveTarget;
	float m_additionalHeadPitchDeg;
	float m_additionalHeadPitchDegOrig;
	float m_additionalHeadYawDeg;
	float m_additionalHeadYawDegOrig;
	float m_additionalHeadCountdown;
	float m_additionalHeadCountdownOrig;
	bool unk2378; // PC only, cleared by the constructor
	bool unk2379; // PC only, read by char_script_Alex::IsRadioVisible and IsFlashLightVisible
	bool unk237A; // PC only, read by char_script_Alex::IsRadioVisible
	bool unk237B; // PC only, read by char_script_Alex::IsFlashLightVisible
	bool unk237C; // PC only, set by char_script_Alex::SetPlayerDied
};

#endif
