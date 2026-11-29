#ifndef FXEVENTMAPPER_H
#define FXEVENTMAPPER_H

#include "FXTemplate.h"
#include "StdMathMatrix.h"
#include "../../../StdGlobal/StdGlobalResource.h"

enum EParticleEventMsg
{
	PEM_NONE = 1,
	PEM_CREATION = 2,
	PEM_IDLE = 3,
	PEM_TRIGGER = 4,
	PEM_UNTRIGGER = 5,
	PEM_DESTRUCTION = 6,
	PEM_PICKUP = 7,
	PEM_THROW = 8,
	PEM_DROP = 9,
	PEM_COLLISIONBOUNCE = 10,
	PEM_COLLISIONSTICK = 11,
	PEM_IMPACT = 12,
	PEM_DAMAGE = 13,
	PEM_TIME = 14,
	PEM_DETONATE = 15,
	PEM_FINISH = 16,
	PEM_LASTUSERMSG = 17,
	PEM_FORCERESET = 18,
	PEM_RESET = 19,
	PEM_LAST = 20,
	PEM_FORCE_DWORD = 0x7FFFFFFF
};

struct TFXEventMap
{
	int m_nMsg;
	unsigned int m_nSubMsg;
	float m_fTime;
	TFXEventMap() { Clear(); }
	void Clear();
	static void GetEventMsgName(EParticleEventMsg aMsg, TString& strMsgName);
	static EParticleEventMsg GetEventMsgID(const TString& strName);
};

struct TFXEventMapper
{

private:
	char m_pszEventLayerName[16];
public:
	TMatrix4 m_tmOffset;
	TVector m_vRotation;
	float m_fScale;
	TString m_strTemplateName;
	TFXType m_aTemplateType;
	TFXEventMap m_Start;
	TFXEventMap m_Stop;
	TFXEventMap m_Drop;
	TResource<TFXTemplate> m_pTemplate;
	TString m_strParentMesh;
	int m_nParentIndex;
	bool m_bHasOffset;
	TFXEventMapper();

	virtual ~TFXEventMapper();
	TString& GetTemplateName();
	TString& GetParentMeshName();
	void SetEventLayerName(const char* pszName);
	const char* GetEventLayerName();
	bool IsEventLayerNamed(const char* pszName);
	void Clear();
	TFXType GetTemplateType();
	bool UpdateOffset();
	TMatrix4* GetOffset();
	bool Serialize(TArchive& aArchive);



};

inline TFXType TFXEventMapper::GetTemplateType()
{
	return m_aTemplateType;
}

inline TString& TFXEventMapper::GetTemplateName()
{
	return m_strTemplateName;
}

inline TString& TFXEventMapper::GetParentMeshName()
{
	return m_strParentMesh;
}

#endif
