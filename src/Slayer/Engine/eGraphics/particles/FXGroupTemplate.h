#ifndef FXGROUPTEMPLATE_H
#define FXGROUPTEMPLATE_H

#include "FXTemplate.h"
#include "StdDynArray.h"

enum EParticleFadeDistance
{
	EPF_None = 1,
	EPF_Near = 2,
	EPF_Med = 3,
	EPF_Far = 4
};

enum EParticleGroupRenderMode
{
	EPR_Auto = 1,
	EPR_Add = 2,
	EPR_Mix = 3
};

struct TFXEventMapper;
struct TArchive;
struct TFileName;
struct TArchiveReadFile;
struct TFileDependency;
struct TFXGroupTemplate
{
private:
	TString m_strName;
	TArray<TFXEventMapper *> m_dEventArray;
	int m_nRenderMode;
	EParticleFadeDistance m_nFadeDistance;
	float m_fBoundingRadius;
	bool m_bTickOffScreen;
	bool m_bUseUIList;
	float m_fCamPullPercentage;
	int m_flgFlags;
	int m_flgOptions;
	static TArray<TString> m_strFadeDistance;
public:
	TFXGroupTemplate();
	~TFXGroupTemplate();
	void SetName(const char* strName);
	const char* GetName();
	void Clear();
	TFXEventMapper* GetEventMapper(int nIndex);
	int GetEventMapperCount();
	TFXEventMapper* AppendEventMapper();
	bool DeleteEventMapper(int nIndex);
	bool DeleteEventMapperObject(TFXEventMapper* pEventMapper);
	void DeleteEventMappersWithParent(TFXEventMapper* pEventMapper);
	int FindEventMapperObject(TFXEventMapper* pEventMapper);
	int FindEventMapperNamed(const TString& strName, TFXType aType);
	void BindMappersToParents();
	void SetRenderMode(EParticleGroupRenderMode nRenderMode);
	EParticleGroupRenderMode GetRenderMode();
	void SetBoundingRadius(float fRadius);
	float GetBoundingRadius();
	float& GetBoundingRadiusRef();
	void SetFadeDistance(int nFade);
	int GetFadeDistance();
	void SetPullDistance(float fDistance);
	float GetPullDistance();
	bool CanTickOffscreen() { return m_bTickOffScreen; }
	void SetTickOffscreen(bool);
	bool UseUIList();
	void SetUseUIList(bool);
	void EnableFlags(int nRemove, int nAdd);
	bool IsFlagged(int nFlag);
	int GetFlags();
	bool Swap(int nIdx1, int nIdx2);
	bool Swap(TFXEventMapper* pMap1, TFXEventMapper* pMap2);
	bool ContainsTemplate(const char* pszTemplateName);
	bool Serialize(TArchive& aArchive, TString& strError);
	static void* ResourceSerialize(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData);
	static void ResourceFree(void* pData);
	static void Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies);
	static void Setup();
	TString toString();
	float GetCameraPullPct();
	void GetOptionsList(TOptionsList&);
};

inline bool TFXGroupTemplate::UseUIList()
{
	return m_bUseUIList;
}

#endif
