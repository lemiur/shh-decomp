#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "ILightEffectsManagerEntity.h"
#include "InstanceManager.h"
#include "StdSequenceOptimizers.hpp"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"
#include "../../GMesh/GMMesh.h"
const unsigned int INVALID_LIGHT_EFFECT_ID = 999999;
enum ELightEffectState
{
	LIGHT_EFFECT_ON, LIGHT_EFFECT_FADE_OUT, LIGHT_EFFECT_OFF, LIGHT_EFFECT_FADE_IN,
	LIGHT_EFFECT_PULSE_UP, LIGHT_EFFECT_PULSE_DOWN, LIGHT_EFFECT_FADE_OUT_PULSE_UP, LIGHT_EFFECT_FADE_OUT_PULSE_DOWN
};
TLightEffectTemplate::TLightEffectTemplate() // FUNCTION: SHH 0x107ba420
	: m_fBoundingSphere(25.0f)
{
}
bool TLightEffectTemplate::Init() // FUNCTION: SHH 0x107ba4a0
{
	m_aLightEffect.Init();
	return true;
}
// include: c:\slayer\PC
void TLightEffectTemplate::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x107ba4c0
{
	pDef->Prop_AddStr("Name", m_strTemplateName, 0)->SetHelpText("Name of this light effect template.");
	TProperty* pProperty = pDef->Prop_AddFlt("Bounding Sphere", m_fBoundingSphere, 0, 0.0f, 1e38f);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("Determines render visibility.  If any part of the bounding sphere is on-screen, it will render.");
	pDef->Prop_AddGrp_("Light Effect", m_aLightEffect, 0, __FILE__, __LINE__)->SetHelpText("Light effect properties.");
	pDef->Prop_AddMesh("MeshName", m_meshSpec.m_pOverridePath ? m_meshSpec.m_pOverridePath : m_meshSpec.m_file.GetPath(), m_meshSpec, 0)->nSlayEdPropType = 2;
}

TLightFanFlare* TLightEffectTemplate::GetLightEffect() // FUNCTION: SHH 0x107ba610
{
	return &m_aLightEffect;
}
void TLightEffectTemplate::PreCache() // FUNCTION: SHH 0x107ba630
{
	m_aLightEffect.PreCache();
	bool bExists = IStandard->base.pIF->pRes->QueryResourceExists(static_cast<const TFileName&>(m_meshSpec.m_file.GetFile(REMOVE_EXT)), RESOURCETYPE_MODEL);
	if (bExists)
		IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(m_meshSpec.m_file.GetFile(REMOVE_EXT)), RESOURCETYPE_MODEL, 0);
}

#include "TInstRenderData.h"
#include "../../GMesh/GMAttachment.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "StdTimer.h"
#include "GO.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"













TLightEffectInstance::TLightEffectInstance() // FUNCTION: SHH 0x107ba710
	: m_instanceID(INVALID_LIGHT_EFFECT_ID), m_pLightManager(0), m_pObject(0), m_pTemplate(0),
	  m_pAttachment(0), m_boneIndex(-1), m_bUseOffset(false), m_matOffset(true), m_bEnabled(true),
	  m_bGhosted(false), m_state(LIGHT_EFFECT_ON), m_pProjectorLight(0), m_timer(0.0f), m_time(0.0f),
	  m_minAlpha(0.0f), m_maxAlpha(1.0f), m_cycleTimer(0.0f), m_halfCycleTime(0.5f), m_pMesh(0), m_pLensFlare(0)
{
}


TLightEffectInstance::~TLightEffectInstance() // FUNCTION: SHH 0x107ba930
{
	delete m_pLensFlare;
	m_pLensFlare = 0;
	delete m_pMesh;
	m_pMesh = 0;
	if (m_pProjectorLight)
	{
		m_pProjectorLight->MarkForDeletion();
		m_pProjectorLight = 0;
	}
}



void TLightEffectInstance::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x107baa60
{
	pDef->Prop_AddInstPtr("Parent Object", m_pObject, 0)->SetHelpText("Object to attach a light effect to.");
	pDef->Prop_AddInstPtr("Light Manager", m_pLightManager, 0)->SetHelpText("Set this if you want this light effect to use a specific manager, otherwise it will search the lightmanager in the level for the template with the same name");
	pDef->Prop_AddStr("Light Effect Template Name", m_templateName, 0)->SetHelpText("Name of the light effect template to use.");
	pDef->Prop_AddIDStr("Attachment Point Name", m_attachmentName, 0)->SetHelpText("Attachment on the parent object to affix the light effect to.");
	pDef->Prop_AddIDStr("Bone Name", m_boneName, 0)->SetHelpText("on the parent object to affix the light effect to.");
	pDef->Prop_AddBool("Enabled", m_bEnabled, 0)->SetHelpText("Should this effect be enabled on init.");
}


void TLightEffectInstance::Enable(const bool& enable) // FUNCTION: SHH 0x107bab80
{
	m_bEnabled = enable;
	if (m_bEnabled)
		m_state = LIGHT_EFFECT_ON;
	else
		m_state = LIGHT_EFFECT_OFF;
}
void TLightEffectInstance::Ghost() // FUNCTION: SHH 0x107babd0
{
	m_bGhosted = true;
	if (m_pProjectorLight)
		m_pProjectorLight->SetActive(false);
}


void TLightEffectInstance::UnGhost() // FUNCTION: SHH 0x107bac10
{
	m_bGhosted = false;
}

bool TLightEffectInstance::Init() // FUNCTION: SHH 0x107bac30
{
	if (m_templateName.IsEmpty())
		return false;

	if (!m_pLightManager)
	{
		TArray<ILightEffectsManager*> dLightManagerList;
		TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dLightManagerList), TProximity(), ILightEffectsManager::GetClassScriptDef(), true, -1, false);
		for (unsigned int i = 0, num = dLightManagerList.Length(); i < num; ++i)
		{
			TLightEffectTemplate* pTemplate = 0;
			pTemplate = dLightManagerList[i]->GetTemplate(*m_templateName);
			if (pTemplate)
			{
				m_pLightManager = dLightManagerList[i];
				i = num;
			}
		}
		if (!m_pLightManager)
			return false;
	}

	ChangeTemplate(m_templateName);
	m_instanceID = 888888;

	bool bExists = IStandard->base.pIF->pRes->QueryResourceExists(static_cast<const TFileName&>(m_pTemplate->m_meshSpec.m_file.GetFile(REMOVE_EXT)), RESOURCETYPE_MODEL);
	if (bExists)
	{
		m_pMesh = new TGMMesh;
		m_pMesh->Load(m_pTemplate->m_meshSpec);
	}
	return true;
}










void TLightEffectInstance::Event_Delete() // FUNCTION: SHH 0x107bafc0
{
	if (m_pProjectorLight)
	{
		m_pProjectorLight->SetActive(false);
		m_pProjectorLight->MarkForDeletion();
		m_pProjectorLight = 0;
	}
}


bool TLightEffectInstance::ChangeTemplate(const TLightEffectInstance& inst) // FUNCTION: SHH 0x107bb020
{
	return ChangeTemplate(inst.m_templateName);
}

bool TLightEffectInstance::ChangeTemplate(const TString& TemplateName) // FUNCTION: SHH 0x107bb040
{
	if (!m_pLightManager)
		return false;

	TLightEffectTemplate* pTemplate = m_pLightManager->GetTemplate(*TemplateName);
	if (pTemplate)
	{
		m_pTemplate = pTemplate;
		m_templateName = TemplateName;
		m_color = pTemplate->m_aLightEffect.m_aFan.m_rgbColor;
		m_currentColor = m_color;
		TLightFan& fan = pTemplate->m_aLightEffect.m_aFan;
		if (fan.m_bEnableProjector)
		{
			if (!m_pProjectorLight && !fan.m_aProjector.m_strSpotLightTexture.IsEmpty() && TGO::RunningEngine() && fan.m_hndTexture.IsPtrValid())
			{
				m_pProjectorLight = new TRndProjectorLight(RND_LIGHT_SPOT, fan.m_aProjector.m_attenuationType, fan.m_aProjector.m_bCastShadows, false, true);
			}
			if (m_pProjectorLight)
			{
				m_pProjectorLight->SetFOV(fan.m_aProjector.m_fFOV * (float)(3.14159265358979323846 / 180.0));
				m_pProjectorLight->SetColor(m_color);
				m_pProjectorLight->SetNearClip(fan.m_aProjector.m_fNearClip);
				m_pProjectorLight->SetFarClip(fan.m_aProjector.m_fFarClip);
				m_pProjectorLight->SetTexture(fan.m_aProjector.m_hndTexture);
			}
		}
		else
		{
			Event_Delete();
		}

		if (m_pMesh)
		{
			delete m_pMesh;
		}
		bool bExists = IStandard->base.pIF->pRes->QueryResourceExists(static_cast<const TFileName&>(m_pTemplate->m_meshSpec.m_file.GetFile(REMOVE_EXT)), RESOURCETYPE_MODEL);
		if (bExists)
		{
			m_pMesh = new TGMMesh;
			m_pMesh->Load(m_pTemplate->m_meshSpec);
		}

		if (m_pLensFlare)
		{
			if (pTemplate->m_aLightEffect.GetLensFlare())
			{
				*m_pLensFlare = *pTemplate->m_aLightEffect.GetLensFlare();
				m_pLensFlare->Init();
			}
			else
			{
				delete m_pLensFlare;
				m_pLensFlare = 0;
			}
		}
		else if (pTemplate->m_aLightEffect.GetLensFlare())
		{
			m_pLensFlare = new TLensFlare(*pTemplate->m_aLightEffect.GetLensFlare());
			m_pLensFlare->Init();
		}

		return true;
	}
	return false;
}















void TLightEffectInstance::EnableOffset(const bool& enable) // FUNCTION: SHH 0x107bb7c0
{
	m_bUseOffset = enable;
}

void TLightEffectInstance::GetOffset(TMatrix4& mat) // FUNCTION: SHH 0x107bb7e0
{
	mat = m_matOffset;
}

void TLightEffectInstance::SetOffset(const TMatrix4& mat) // FUNCTION: SHH 0x107bb810
{
	m_matOffset = mat;
	EnableOffset(true);
}

void TLightEffectInstance::GetColor(TRGB& color) // FUNCTION: SHH 0x107bb850
{
	color = m_color;
}

void TLightEffectInstance::SetColor(const TRGB& color) // FUNCTION: SHH 0x107bb880
{
	m_color = color;
	m_currentColor = color;
}

void TLightEffectInstance::FadeIn(const float& fadeInTime) // FUNCTION: SHH 0x107bb8d0
{
	if (m_state == LIGHT_EFFECT_FADE_IN || m_state == LIGHT_EFFECT_ON)
		return;

	if (m_state != LIGHT_EFFECT_FADE_OUT)
	{
		m_timer = 0.0f;
		m_time = fadeInTime;
	}
	m_state = LIGHT_EFFECT_FADE_IN;
	m_bEnabled = true;
}


void TLightEffectInstance::FadeOut(const float& fadeOutTime) // FUNCTION: SHH 0x107bb940
{
	m_timer = fadeOutTime;
	m_time = fadeOutTime;

	if (m_state == LIGHT_EFFECT_FADE_OUT || m_state == LIGHT_EFFECT_OFF ||
	    m_state == LIGHT_EFFECT_FADE_OUT_PULSE_DOWN || m_state == LIGHT_EFFECT_FADE_OUT_PULSE_UP)
		return;

	if (m_state == LIGHT_EFFECT_PULSE_DOWN)
		m_state = LIGHT_EFFECT_FADE_OUT_PULSE_DOWN;
	else if (m_state == LIGHT_EFFECT_PULSE_UP)
		m_state = LIGHT_EFFECT_FADE_OUT_PULSE_UP;
	else
		m_state = LIGHT_EFFECT_FADE_OUT;
}






void TLightEffectInstance::Pulse(const float& cycleTime, const float& minAlpha, const float& maxAlpha) // FUNCTION: SHH 0x107bb9e0
{
	// BUG: original restarts the pulse even when a pulse is already active.
	if (m_state != LIGHT_EFFECT_PULSE_UP || m_state != LIGHT_EFFECT_PULSE_DOWN)
	{
		m_state = LIGHT_EFFECT_PULSE_UP;
		m_cycleTimer = 0.0f;
	}

	m_minAlpha = minAlpha;
	m_maxAlpha = maxAlpha;
	m_halfCycleTime = cycleTime * 0.5;
	m_bEnabled = true;
}










TLightEffectInfo::TLightEffectInfo() // FUNCTION: SHH 0x107bba70
	: m_pLightManager(0), m_instanceID(INVALID_LIGHT_EFFECT_ID), m_pObject(0), m_offset(0.0f, 0.0f, 0.0f),
	  m_offsetRot(0.0f, 0.0f, 0.0f), m_bUseOffset(false)
{
}
void TLightEffectInfo::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x107bbb80
{
	pDef->Prop_AddStr("Light Effect Template Name", m_templateName, 0)->SetHelpText("Name of the light effect template to use.");
	pDef->Prop_AddIDStr("Attachment Point Name", m_attachmentName, 0)->SetHelpText("Attachment on the parent object to affix the light effect to.");
	pDef->Prop_AddIDStr("Bone Name", m_boneName, 0)->SetHelpText("Bone on the parent object to affix the light effect to.");
	pDef->Prop_AddInstPtr("Light Manager", m_pLightManager, 0)->SetHelpText("Set this if you want this light effect to use a specific manager, otherwise it will search the lightmanager in the level for the template with the same name");
	pDef->Prop_AddBool("Use Offset", m_bUseOffset, 0)->SetHelpText("Should this Light Effect use the offset field");
	pDef->Prop_AddFlt("X-Axis Offset", m_offset.x, 0, -1e38f, 1e38f)->SetHelpText("X-Axis Offset for this Light Effect to use if Use Offset is true");
	pDef->Prop_AddFlt("Y-Axis Offset", m_offset.y, 0, -1e38f, 1e38f)->SetHelpText("Y-Axis Offset for this Light Effect to use if Use Offset is true");
	pDef->Prop_AddFlt("Z-Axis Offset", m_offset.z, 0, -1e38f, 1e38f)->SetHelpText("Z-Axis Offset for this Light Effect to use if Use Offset is true");
	pDef->Prop_AddFlt("X-Axis Rotation Offset", m_offsetRot.x, 0, -1e38f, 1e38f)->SetHelpText("X-Axis Rotation Offset for this Light Effect to use if Use Offset is true");
	pDef->Prop_AddFlt("Y-Axis Rotation Offset", m_offsetRot.y, 0, -1e38f, 1e38f)->SetHelpText("Y-Axis Rotation Offset for this Light Effect to use if Use Offset is true");
	pDef->Prop_AddFlt("Z-Axis Rotation Offset", m_offsetRot.z, 0, -1e38f, 1e38f)->SetHelpText("Z-Axis Rotation Offset for this Light Effect to use if Use Offset is true");
}
void TLightEffectInfo::Enable(const bool& enable) // FUNCTION: SHH 0x107bbdc0
{
	if (!m_pLightManager || m_instanceID == INVALID_LIGHT_EFFECT_ID)
		return;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->Enable(enable);
}



bool TLightEffectInfo::IsEnabled() // FUNCTION: SHH 0x107bbe40
{
	if (!m_pLightManager || m_instanceID == INVALID_LIGHT_EFFECT_ID)
		return false;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return false;

	return pInstance->m_bEnabled;
}



void TLightEffectInfo::Ghost() // FUNCTION: SHH 0x107bbec0
{
	if (!m_pLightManager || m_instanceID == INVALID_LIGHT_EFFECT_ID)
		return;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->Ghost();
}



void TLightEffectInfo::UnGhost() // FUNCTION: SHH 0x107bbf40
{
	if (!m_pLightManager || m_instanceID == INVALID_LIGHT_EFFECT_ID)
		return;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->UnGhost();
}

bool TLightEffectInfo::Init() // FUNCTION: SHH 0x107bbfc0
{
	if (m_templateName.IsEmpty())
		return false;

	if (!m_pLightManager)
	{
		TArray<ILightEffectsManager*> dLightManagerList;
		TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dLightManagerList), TProximity(), ILightEffectsManager::GetClassScriptDef(), true, -1, true);
		for (unsigned int i = 0, num = dLightManagerList.Length(); i < num; ++i)
		{
			TLightEffectTemplate* pTemplate = 0;
			pTemplate = dLightManagerList[i]->GetTemplate(*m_templateName);
			if (pTemplate)
			{
				m_pLightManager = dLightManagerList[i];
				i = num;
			}
		}
		if (!m_pLightManager)
			return false;
	}

	bool bSuccess = false;
	if (!m_boneName.IsEmpty())
		bSuccess = m_pLightManager->AddInstanceToBone(m_pObject, m_boneName, m_templateName, m_instanceID);
	else if (!m_attachmentName.IsEmpty())
		bSuccess = m_pLightManager->AddInstanceToAttachment(m_pObject, m_attachmentName, m_templateName, m_instanceID);
	else
		bSuccess = m_pLightManager->AddInstance(m_pObject, m_templateName, m_instanceID);

	if (!bSuccess || m_instanceID == INVALID_LIGHT_EFFECT_ID)
		return false;

	if (m_bUseOffset)
	{
		EnableOffset(true);
		TMatrix4 mat(true);
		Matrix4Construct(mat, m_offsetRot.x, m_offsetRot.y, m_offsetRot.z, m_offset);
		SetOffset(mat);
	}

	return true;
}


















void TLightEffectInfo::EnableOffset(const bool& enable) // FUNCTION: SHH 0x107bc4e0
{
	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->EnableOffset(enable);
}
void TLightEffectInfo::Event_Delete() // FUNCTION: SHH 0x107bc530
{
	if (m_pLightManager)
	{
		m_pLightManager->DeleteInstance(m_instanceID);
		m_pLightManager = static_cast<ILightEffectsManager*>(0);
	}
}



bool TLightEffectInfo::ChangeTemplate(const TLightEffectInstance& inst) // FUNCTION: SHH 0x107bc5c0
{
	return ChangeTemplate(inst.m_templateName);
}

bool TLightEffectInfo::ChangeTemplate(const TString& TemplateName) // FUNCTION: SHH 0x107bc5e0
{
	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return false;

	return pInstance->ChangeTemplate(TemplateName);
}
void TLightEffectInfo::GetInstanceWorld(TMatrix4& mat) // FUNCTION: SHH 0x107bc640
{
	GetParentWorld(mat);

	TLightEffectInstance* pManagerInstance = m_pLightManager->GetInstance(m_instanceID);
	if (pManagerInstance && pManagerInstance->m_bUseOffset)
		Matrix4Mul(&mat, &pManagerInstance->m_matOffset, &mat);
}

void TLightEffectInfo::GetParentWorld(TMatrix4& mat) // FUNCTION: SHH 0x107bc6b0
{
	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);

	if (!pInstance)
	{
		mat.Identity();
	}
	else if (pInstance->m_pAttachment)
	{
		mat = pInstance->m_pAttachment->GetWorld();
	}
	else if (pInstance->m_boneIndex != -1)
	{
		TGMMesh* pMesh = pInstance->m_pObject->Mesh();
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pMesh->GetSkelInst(), pInstance->m_boneIndex, mat);
	}
	else if (pInstance->m_pObject)
	{
		mat = pInstance->m_pObject->Mtx_GetWorld();
	}
}


void TLightEffectInfo::SetInstanceWorld(TMatrix4& mat) // FUNCTION: SHH 0x107bc7e0 // Verify the inverse and multiplication result lifetimes.
{
	TMatrix4 ParentMtx;




	GetParentWorld(ParentMtx);





	TMatrix4 ParentMtxInv;
	Matrix4Inverse(&ParentMtxInv, &ParentMtx);

	TMatrix4 localMat;
	Matrix4Mul(&localMat, &mat, &ParentMtxInv);






	SetOffset(localMat);

	EnableOffset(true);
}


void TLightEffectInfo::GetOffset(TMatrix4& mat) // FUNCTION: SHH 0x107bc860
{
	if (!m_pLightManager)
		return;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->GetOffset(mat);
}


void TLightEffectInfo::SetOffset(const TMatrix4& mat) // FUNCTION: SHH 0x107bc8d0
{
	if (!m_pLightManager)
		return;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->SetOffset(mat);
}


void TLightEffectInfo::SetColor(const TRGB& color) // FUNCTION: SHH 0x107bc940
{
	if (!m_pLightManager)
		return;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->SetColor(color);
}


void TLightEffectInfo::GetColor(TRGB& color) // FUNCTION: SHH 0x107bc9b0
{
	if (!m_pLightManager)
		return;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->GetColor(color);
}


void TLightEffectInfo::FadeIn(const float& fadeInTime) // FUNCTION: SHH 0x107bca20
{
	if (!m_pLightManager)
		return;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->FadeIn(fadeInTime);
}


void TLightEffectInfo::FadeOut(const float& fadeOutTime) // FUNCTION: SHH 0x107bca90
{
	if (!m_pLightManager)
		return;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->FadeOut(fadeOutTime);
}


void TLightEffectInfo::Pulse(const float& cycleTime, const float& minAlpha, const float& maxAlpha) // FUNCTION: SHH 0x107bcb00
{
	if (!m_pLightManager)
		return;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pInstance)
		return;

	pInstance->Pulse(cycleTime, minAlpha, maxAlpha);
}
void TLightEffectInfo::GetTemplateColor(TRGB& color) // FUNCTION: SHH 0x107bcb80
{
	if (!m_pLightManager)
		return;


	TLightEffectInstance* pManagerInstance = m_pLightManager->GetInstance(m_instanceID);
	if (!pManagerInstance)
		return;

	TLightEffectTemplate* pTemplate = pManagerInstance->m_pTemplate;
	if (pTemplate)
		color = pTemplate->m_aLightEffect.m_aFan.m_rgbColor;
}



TLightEffectInstance* TLightEffectInfo::GetManagerInstance() // FUNCTION: SHH 0x107bcc10
{
	if (!m_pLightManager)
		return 0;

	return m_pLightManager->GetInstance(m_instanceID);
}

TLightEffectTemplate* TLightEffectInfo::GetManagerTemplate() // FUNCTION: SHH 0x107bcc70
{
	if (!m_pLightManager)
		return 0;

	TLightEffectInstance* pInstance = m_pLightManager->GetInstance(m_instanceID);
	if (pInstance) return pInstance->m_pTemplate;
	return 0;
}









INSTANCE_IMPLEMENT(ILightEffectsManager, IEntity) // FUNCTION: SHH 0x107bcce0 // FUNCTION: SHH 0x107bccf0 // FUNCTION: SHH 0x107bcd00 // FUNCTION: SHH 0x107bcd10 // FUNCTION: SHH 0x107bcd20



ILightEffectsManager::ILightEffectsManager() // FUNCTION: SHH 0x107bcd60
	: m_nRenderTemplateIndex(-1), m_nextInstanceID(0)
{
	managerFlags |= MANAGERFLAG_UNK8 | 0x2080000;
	Sleep_Allow(false);
}
void ILightEffectsManager::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x107bce20
{
	dList.Add(new TInstRenderDataSprite("Lensflare", 32.0f));

	if (m_nRenderTemplateIndex >= 0 && m_nRenderTemplateIndex < m_dLightEffectTemplates.Length())
	{
		TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_dLightEffectTemplates[m_nRenderTemplateIndex].m_fBoundingSphere);
		pSphere->m_nFilter = RENDER_BOUND;
		dList.Add(pSphere);

		TLensFlare* pLensFlare = m_dLightEffectTemplates[m_nRenderTemplateIndex].m_aLightEffect.GetLensFlare();
		if (pLensFlare)
			dList.Add(new TInstRenderDataLensFlare(pLensFlare));

		TLightFan* pLightFan = m_dLightEffectTemplates[m_nRenderTemplateIndex].m_aLightEffect.GetLightFan();
		if (pLightFan)
			dList.Add(new TInstRenderDataLightFan(pLightFan));
	}

	IEntity::SlayEd_QueryDrawInfo(dList);
}






void ILightEffectsManager::SlayEd_Init() // FUNCTION: SHH 0x107bd320
{
	for (TLightEffectTemplate* iter = m_dLightEffectTemplates.Begin(), *last = m_dLightEffectTemplates.End(); iter != last; iter++)
	{
		iter->Init();
	}

	for (TLightEffectInstance* iter = m_dLightEffectInstances.Begin(), *last = m_dLightEffectInstances.End(); iter != last; iter++)
	{
		iter->m_pTemplate = GetTemplate(*iter->m_templateName);
	}
}







int ILightEffectsManager::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x107bd3f0
{
	int result = IInstance::SlayEd_Tick(fElapsed);
	if (m_nRenderTemplateIndex >= 0 && m_nRenderTemplateIndex < m_dLightEffectTemplates.Length())
	{
		TLensFlare* pLensFlare = m_dLightEffectTemplates[m_nRenderTemplateIndex].m_aLightEffect.GetLensFlare();
		if (pLensFlare)
		{
			pLensFlare->SetFade(1.0f);
			pLensFlare->UpdatePosition(Mtx_GetWorld());
			pLensFlare->UpdateLens(fElapsed, *sm_pCameraTransform);
		}
	}
	return result;
}








bool ILightEffectsManager::Init() // FUNCTION: SHH 0x107bd4e0 // The original-unit byte and referent check is pending.
{
	for (TLightEffectTemplate* iter = m_dLightEffectTemplates.Begin(), *last = m_dLightEffectTemplates.End(); iter != last; iter++)
	{
		iter->Init();
	}

	return IEntity::Init();
}

void ILightEffectsManager::PreCache() // FUNCTION: SHH 0x107bd550
{


	for (int i = m_dLightEffectTemplates.Length() - 1; i >= 0; --i)
	{
		m_dLightEffectTemplates.At(i).PreCache();
	}

	for (TLightEffectTemplate* itor = m_dLightEffectTemplates.Begin(), *iEnd = m_dLightEffectTemplates.End(); itor != iEnd; ++itor)
	{
		itor->PreCache();
	}
}

// ILightEffectsManager::InitInLevel
void ILightEffectsManager::InitInLevel() // FUNCTION: SHH 0x107bd5f0
{
	IObject::InitInLevel();






	for (TLightEffectInstance* pInstance = m_dLightEffectInstances.Begin(), *pEnd = m_dLightEffectInstances.End(); pInstance != pEnd;)
	{
		if (pInstance->m_instanceID == INVALID_LIGHT_EFFECT_ID && !pInstance->Init())
		{
			m_dLightEffectInstances.Erase(pInstance, pInstance + 1);
			pEnd = m_dLightEffectInstances.End();
			if (pInstance == m_dLightEffectInstances.End())
				break;
		}
		else
		{
			++pInstance;
		}
	}



	for (int i = m_dLensFlares.Length() - 1; i >= 0; --i)
	{
		m_dLensFlares.At(i).m_flare.Init();
	}

}
void ILightEffectsManager::Prop_Serialize() // STUB: SHH 0x107bd730 // The group-list registrations reserve larger inline frames in the retail build.
{
	IObject::Prop_Serialize();


	GetScriptDef()->Prop_AddInt("Template to Render", m_nRenderTemplateIndex, 0, -1, 255)->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddGrpList_("LightFX Templates", m_dLightEffectTemplates, 250, 0, __FILE__, __LINE__)->nSlayEdPropType = 3;
	GetScriptDef()->Prop_AddGrpList_("LightFX Instances", m_dLightEffectInstances, 250, 0, __FILE__, __LINE__)->nSlayEdPropType = 3;
	GetScriptDef()->Prop_AddGrpList_("Stripped Lens Flares", m_dLensFlares, 250, 6, __FILE__, __LINE__);
}

















void ILightEffectsManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x107bd880
{
	TScopeTimer st_ILightEffectsManager(__FILE__, __LINE__, "ILightEffectsManager");

	IObject::Tick(params);

	for (TLightEffectInstance* itor = m_dLightEffectInstances.Begin(), *iEnd = m_dLightEffectInstances.End(); itor != iEnd;)
	{
		if (itor->m_instanceID == INVALID_LIGHT_EFFECT_ID)
		{
			itor->Event_Delete();
			m_dLightEffectInstances.Erase(itor, itor + 1);

			iEnd = m_dLightEffectInstances.End();
			itor = m_dLightEffectInstances.Begin();
		}
		else
			++itor;
	}

}

void ILightEffectsManager::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x107bd9b0
{
	TMatrix4 cam(*sm_pCameraTransform);

	for (TLightEffectInstance* itor = m_dLightEffectInstances.Begin(), *iEnd = m_dLightEffectInstances.End(); itor != iEnd; ++itor)
	{
		if (itor->m_bEnabled && !itor->m_bGhosted && itor->m_instanceID != INVALID_LIGHT_EFFECT_ID)
		{
			TMatrix4 tmAttachment(true);
			if (itor->m_pAttachment)
			{
				tmAttachment = itor->m_pAttachment->GetWorld();
			}
			else if (itor->m_boneIndex != -1)
			{
				TAnimationAPI::Skel_GetBoneTransformInWorldSpace(itor->m_pObject->Mesh()->GetSkelInst(), itor->m_boneIndex, tmAttachment);
			}
			else if (itor->m_pObject)
			{
				tmAttachment = itor->m_pObject->Mtx_GetWorld();
			}

			if (itor->m_bUseOffset)
			{
				TMatrix4 tmTemp;
				Matrix4Mul(&tmTemp, &itor->m_matOffset, &tmAttachment);
				tmAttachment = tmTemp;
			}

			TLightEffectTemplate* pTemplate = itor->m_pTemplate;
			if (TGO::InViewFrustum(tmAttachment.rl, pTemplate->m_fBoundingSphere))
			{
				if (itor->m_state == LIGHT_EFFECT_FADE_IN)
				{
					itor->m_timer += params.elapsed;
					if (itor->m_timer > itor->m_time)
					{
						itor->m_state = LIGHT_EFFECT_ON;
						itor->m_currentColor = itor->m_color;
						itor->m_timer = itor->m_time;
					}
					else
					{
						InterpColor(itor->m_currentColor, TRGB(0.0f, 0.0f, 0.0f), itor->m_color, itor->m_timer / itor->m_time);
					}
				}
				else if (itor->m_state == LIGHT_EFFECT_FADE_OUT)
				{
					itor->m_timer -= params.elapsed;
					if (itor->m_timer < 0.0f)
					{
						itor->m_bEnabled = false;
						itor->m_state = LIGHT_EFFECT_OFF;
						itor->m_currentColor = TRGB(0.0f, 0.0f, 0.0f);
						itor->m_timer = 0.0f;
					}
					else
					{
						InterpColor(itor->m_currentColor, TRGB(0.0f, 0.0f, 0.0f), itor->m_color, itor->m_timer / itor->m_time);
					}
				}
				else if (itor->m_state == LIGHT_EFFECT_PULSE_UP)
				{
					itor->m_cycleTimer += params.elapsed;
					if (itor->m_cycleTimer > itor->m_halfCycleTime)
					{
						itor->m_state = LIGHT_EFFECT_PULSE_DOWN;
						itor->m_cycleTimer = itor->m_halfCycleTime;
					}
					float range = itor->m_maxAlpha - itor->m_minAlpha;
					InterpColor(itor->m_currentColor, TRGB(0.0f, 0.0f, 0.0f), itor->m_color, itor->m_minAlpha + (itor->m_cycleTimer / itor->m_halfCycleTime) * range);
				}
				else if (itor->m_state == LIGHT_EFFECT_PULSE_DOWN)
				{
					itor->m_cycleTimer -= params.elapsed;
					if (itor->m_cycleTimer < 0.0f)
					{
						itor->m_state = LIGHT_EFFECT_PULSE_UP;
						itor->m_cycleTimer = 0.0f;
					}
					float range = itor->m_maxAlpha - itor->m_minAlpha;
					InterpColor(itor->m_currentColor, TRGB(0.0f, 0.0f, 0.0f), itor->m_color, itor->m_minAlpha + (itor->m_cycleTimer / itor->m_halfCycleTime) * range);
				}
				else if (itor->m_state == LIGHT_EFFECT_FADE_OUT_PULSE_UP)
				{
					itor->m_timer -= params.elapsed;
					itor->m_cycleTimer += params.elapsed;
					if (itor->m_cycleTimer > itor->m_halfCycleTime)
					{
						itor->m_state = LIGHT_EFFECT_FADE_OUT_PULSE_DOWN;
						itor->m_cycleTimer = itor->m_halfCycleTime;
					}
					itor->m_maxAlpha -= params.elapsed / itor->m_time;
					if (itor->m_maxAlpha < 0.0f)
					{
						itor->m_maxAlpha = 0.0f;
						itor->m_state = LIGHT_EFFECT_OFF;
					}
					itor->m_minAlpha -= params.elapsed / itor->m_time;
					if (itor->m_minAlpha < 0.0f)
					{
						itor->m_minAlpha = 0.0f;
					}
					float range = itor->m_maxAlpha - itor->m_minAlpha;
					InterpColor(itor->m_currentColor, TRGB(0.0f, 0.0f, 0.0f), itor->m_color, itor->m_minAlpha + (itor->m_cycleTimer / itor->m_halfCycleTime) * range);
				}
				else if (itor->m_state == LIGHT_EFFECT_FADE_OUT_PULSE_DOWN)
				{
					itor->m_timer -= params.elapsed;
					itor->m_cycleTimer -= params.elapsed;
					if (itor->m_cycleTimer < 0.0f)
					{
						itor->m_state = LIGHT_EFFECT_FADE_OUT_PULSE_UP;
						itor->m_cycleTimer = 0.0f;
					}
					itor->m_maxAlpha -= params.elapsed / itor->m_time;
					if (itor->m_maxAlpha < 0.0f)
					{
						itor->m_maxAlpha = 0.0f;
						itor->m_state = LIGHT_EFFECT_OFF;
					}
					itor->m_minAlpha -= params.elapsed / itor->m_time;
					if (itor->m_minAlpha < 0.0f)
					{
						itor->m_minAlpha = 0.0f;
					}
					float range = itor->m_maxAlpha - itor->m_minAlpha;
					InterpColor(itor->m_currentColor, TRGB(0.0f, 0.0f, 0.0f), itor->m_color, itor->m_minAlpha + (itor->m_cycleTimer / itor->m_halfCycleTime) * range);
				}

				if (itor->m_pLensFlare)
				{
					itor->m_pLensFlare->UpdatePosition(tmAttachment);
					itor->m_pLensFlare->Apply_ScreenEdgeFade();
					itor->m_pLensFlare->UpdateLens(params.elapsed, cam);
					itor->m_pLensFlare->Render(cam, TRGBA(itor->m_currentColor));
				}

				TLightFan* pLightFan = pTemplate->m_aLightEffect.GetLightFan();
				if (pLightFan)
				{
					if (!pLightFan->m_bDisableLightFan)
					{
						pLightFan->Render(tmAttachment);
					}

					TLightFanProjector* pProjector = &pLightFan->m_aProjector;
					if (itor->m_pProjectorLight)
					{
						TVector vSrcPos(tmAttachment.rl);
						TVector vEndPos = tmAttachment * TVector(0.0f, pProjector->m_fFarClip, 0.0f);
						itor->m_pProjectorLight->SetActive(true);
						itor->m_pProjectorLight->SetLookAtMatrix(vSrcPos, vEndPos);
						itor->m_pProjectorLight->SetColor(itor->m_currentColor);
						itor->m_pProjectorLight->SetNearClip(1.0f);
						itor->m_pProjectorLight->SetFarClip(pLightFan->m_fLength + 50.0);
						itor->m_pProjectorLight->TRndLight::AddToRenderList(TRndScene::GetDefaultWorldListID());
					}
				}
			}

			if (itor->m_pMesh)
			{
				itor->m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 1);
				itor->m_pMesh->Update_Base(tmAttachment, params.elapsed, 1.0f, TVector::ZERO);
			}
		}
		else
		{
			if (itor->m_pProjectorLight)
			{
				itor->m_pProjectorLight->SetActive(false);
			}
		}
	}

	for (int i = m_dLensFlares.Length() - 1; i >= 0; --i)
	{
		m_dLensFlares[i].m_flare.SetFade(1.0f);
		m_dLensFlares[i].m_flare.UpdateLens(params.elapsed, cam);
		m_dLensFlares[i].m_flare.Render(cam, m_dLensFlares[i].m_color);
	}
}




















TLightEffectTemplate* ILightEffectsManager::GetTemplate(const char* pszTemplateName) // FUNCTION: SHH 0x107bec20
{
	if (!pszTemplateName) return 0;

	unsigned int i = 0;
	unsigned int nTemplates = m_dLightEffectTemplates.Length();
	for (; i < nTemplates; i++)
	{
		if (!StrICmp(*m_dLightEffectTemplates[i].m_strTemplateName, pszTemplateName))
			return &m_dLightEffectTemplates.At(i);
	}
	return 0;
}
TLightEffectInstance* ILightEffectsManager::GetInstance(const unsigned int& instanceID) // FUNCTION: SHH 0x107becb0
{
	if (instanceID == INVALID_LIGHT_EFFECT_ID)
		return 0;

	if (instanceID < static_cast<unsigned int>(m_dLightEffectInstances.Length()) && m_dLightEffectInstances[instanceID].m_instanceID == instanceID)
		return &m_dLightEffectInstances[instanceID];

	for (unsigned int i = 0, num = m_dLightEffectInstances.Length(); i < num; i++)
	{
		if (m_dLightEffectInstances[i].m_instanceID == instanceID)
			return &m_dLightEffectInstances.At(i);
	}
	return 0;
}


void ILightEffectsManager::DeleteInstance(const unsigned int& instanceID) // FUNCTION: SHH 0x107beda0
{
	if (instanceID == INVALID_LIGHT_EFFECT_ID)
		return;

	for (unsigned int i = 0, num = m_dLightEffectInstances.Length(); i < num; i++)
	{
		if (m_dLightEffectInstances[i].m_instanceID == instanceID)
		{
			m_dLightEffectInstances.At(i).m_instanceID = INVALID_LIGHT_EFFECT_ID;
			m_dLightEffectInstances.At(i).m_bEnabled = false;
			break;
		}
	}
}















































































































bool ILightEffectsManager::AddInstanceToAttachment(IObject* pObject, const TIDString& AttachmentName, const TString& TemplateName, unsigned int& instanceID) // FUNCTION: SHH 0x107bee50
{
	if (!pObject || !pObject->Mesh() || AttachmentName.IsEmpty() || TemplateName.IsEmpty())
	{
		instanceID = INVALID_LIGHT_EFFECT_ID;
		return false;
	}
	TLightEffectTemplate* pTemplate = GetTemplate(*TemplateName);
	if (!pTemplate)
	{
		instanceID = INVALID_LIGHT_EFFECT_ID;
		return false;
	}
	TGMAttachment* pAttachment = pObject->Attachment_Get(AttachmentName, false);
	if (!pAttachment)
	{
		instanceID = INVALID_LIGHT_EFFECT_ID;
		return false;
	}
	TLightEffectInstance& inst = m_dLightEffectInstances.AddAndGet(TLightEffectInstance());
	inst.m_pObject = pObject;
	inst.m_pLightManager = this;
	inst.m_instanceID = m_nextInstanceID;
	instanceID = m_nextInstanceID;
	m_nextInstanceID++;
	inst.m_attachmentName = AttachmentName;
	inst.m_pAttachment = pAttachment;
	return inst.ChangeTemplate(TemplateName);
}

bool ILightEffectsManager::AddInstanceToBone(IObject* pObject, const TIDString& BoneName, const TString& TemplateName, unsigned int& instanceID) // FUNCTION: SHH 0x107bf130
{
	if (!pObject || !pObject->Mesh() || BoneName.IsEmpty() || TemplateName.IsEmpty())
	{
		instanceID = INVALID_LIGHT_EFFECT_ID;
		return false;
	}
	TLightEffectTemplate* pTemplate = GetTemplate(*TemplateName);
	if (!pTemplate)
	{
		instanceID = INVALID_LIGHT_EFFECT_ID;
		return false;
	}
	TGMMesh* pMesh = pObject->Mesh();
	short boneIndex = static_cast<short>(TAnimationAPI::Skel_GetBoneIndex(pMesh->GetSkelInst(), BoneName));
	if (boneIndex < 1)
		return false;
	TLightEffectInstance& inst = m_dLightEffectInstances.AddAndGet(TLightEffectInstance());
	inst.m_pObject = pObject;
	inst.m_pLightManager = this;
	inst.m_instanceID = m_nextInstanceID;
	instanceID = m_nextInstanceID;
	m_nextInstanceID++;
	inst.m_boneName = BoneName;
	inst.m_boneIndex = boneIndex;
	return inst.ChangeTemplate(TemplateName);
}

bool ILightEffectsManager::AddInstance(IObject* pObject, const TString& TemplateName, unsigned int& instanceID) // FUNCTION: SHH 0x107bf430
{
	if (TemplateName.IsEmpty())
	{
		instanceID = INVALID_LIGHT_EFFECT_ID;
		return false;
	}
	TLightEffectTemplate* pTemplate = GetTemplate(*TemplateName);
	if (!pTemplate)
	{
		instanceID = INVALID_LIGHT_EFFECT_ID;
		return false;
	}
	TLightEffectInstance& inst = m_dLightEffectInstances.AddAndGet(TLightEffectInstance());
	inst.m_pLightManager = this;
	inst.m_pObject = pObject;
	inst.m_instanceID = m_nextInstanceID;
	instanceID = m_nextInstanceID;
	m_nextInstanceID++;
	return inst.ChangeTemplate(TemplateName);
}

void ILightEffectsManager::Ghost() // FUNCTION: SHH 0x107bf660
{
	IObject::Ghost();

	unsigned int i = 0;
	unsigned int num = m_dLightEffectInstances.Length();
	for (; i < num; ++i)
	{
		if (m_dLightEffectInstances[i].m_pProjectorLight)
		{
			m_dLightEffectInstances[i].m_pProjectorLight->SetActive(false);
		}
	}

}








void ILightEffectsManager::FadeOut(const float& time) // FUNCTION: SHH 0x107bf6f0
{
	unsigned int num;
	unsigned int i = 0;
	num = m_dLightEffectInstances.Length();
	for (; i < num; i++)
		m_dLightEffectInstances.At(i).FadeOut(time);
}





bool ILightEffectsManager::SlayEd_BorrowData(IObject* pObject) // STUB: SHH 0x107bf750 // Retail calls TVector::operator- out of line (caller budget) and expands the TRGBA copy in GetWashoutColor; ours expands operator- and then calls the TRGBA copy.
{
	ILightEffect* pEffect = rtti_cast<ILightEffect>(pObject);
	if (pEffect)
	{
		if (pEffect->Hier_GetParent() || !pEffect->m_bSerializeOutLightFX)
			return false;

		for (int i = pEffect->m_dLightEffects.Length() - 1; i >= 0; i--)
		{
			bool bFound = false;
			for (int j = m_dLightEffectTemplates.Length() - 1; j >= 0; j--)
			{
				if (m_dLightEffectTemplates.At(j).m_strTemplateName == pEffect->m_dLightEffects.At(i).m_templateName)
				{
					bFound = true;
					break;
				}
			}

			if (!bFound)
				return false;

			pEffect->m_dLightEffects.At(i).m_offset = pEffect->m_dLightEffects.At(i).m_offset + (pEffect->Mtx_GetWorld().rl - Mtx_GetWorld().rl);
			pEffect->m_dLightEffects.At(i).m_bUseOffset = true;
			m_dLightEffects.Add(pEffect->m_dLightEffects.At(i));
		}
		return true;
	}

	ILensFlare* pLensFlare = rtti_cast<ILensFlare>(pObject);
	if (pLensFlare)
	{
		if (pLensFlare->Hier_GetParent() || !pLensFlare->m_bSerializeOut)
			return false;

		for (int i = pLensFlare->GetLensFlareCount() - 1; i >= 0; i--)
		{
			TLensFlareStripped newFlare;
			newFlare.m_color = pLensFlare->GetWashoutColor();
			newFlare.m_flare = *pLensFlare->GetLensFlare();
			TArray<TLensFlareStripped>& dFlares = m_dLensFlares;
			dFlares.Add(newFlare);
			TLensFlareStripped& flare = dFlares.At(dFlares.Length() - 1);
			flare.m_flare.UpdatePosition(pLensFlare->Mtx_GetWorld());
		}
		return true;
	}
	return false;
}





INSTANCE_IMPLEMENT(ILightEffect, IEntity) // FUNCTION: SHH 0x107bfcb0 // FUNCTION: SHH 0x107bfcc0 // FUNCTION: SHH 0x107bfcd0 // FUNCTION: SHH 0x107bfce0 // FUNCTION: SHH 0x107bfcf0

void ILightEffect::Prop_Serialize() // FUNCTION: SHH 0x107bfd30
{
	IEntity::Prop_Serialize();
	GetScriptDef()->Prop_AddBool("Remove This Instance", m_bSerializeOutLightFX, 0)->SetHelpText("Should this light fx be removed from the world because it doesn\'t move, if this instance is parented it will not be removed");
}


ILightEffect::ILightEffect() // FUNCTION: SHH 0x107bfd80
{
	m_bSerializeOutLightFX = true;
}

void TLensFlareStripped::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x107bfdb0
{
	pDef->Prop_AddFlt("R", m_color.r, 0, -1e38f, 1e38f);
	pDef->Prop_AddFlt("G", m_color.g, 0, -1e38f, 1e38f);
	pDef->Prop_AddFlt("B", m_color.b, 0, -1e38f, 1e38f);
	pDef->Prop_AddFlt("A", m_color.a, 0, -1e38f, 1e38f);
	m_flare.Prop_Serialize(pDef);
}



// FUNCTION: SHH 0x107c1530
// FUNCTION: SHH 0x107c1690
// FUNCTION: SHH 0x107c16d0
// FUNCTION: SHH 0x107c19b0
// FUNCTION: SHH 0x107c1af0
// FUNCTION: SHH 0x107c44b0
// FUNCTION: SHH 0x107c77f0

// FUNCTION: SHH 0x107c2410 ??0?$TArray@PAUILightEffectsManager@@@@QAE@XZ
// FUNCTION: SHH 0x107c2490 ??1?$TArray@PAUILightEffectsManager@@@@UAE@XZ
// FUNCTION: SHH 0x107c2580 ?OnHeapSwitch@?$TArray@PAUILightEffectsManager@@@@UAEXXZ
// FUNCTION: SHH 0x107c25c0 ?OnHeapReset@?$TArray@PAUILightEffectsManager@@@@UAEXXZ
// FUNCTION: SHH 0x107c2820 ??_G?$TArray@PAUILightEffectsManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107c3310 ?At@?$TArray@PAUILightEffectsManager@@@@QAEAAPAUILightEffectsManager@@H@Z

template TArray<ILightEffectsManager*>::TArray();
template TArray<ILightEffectsManager*>::~TArray();
template void TArray<ILightEffectsManager*>::OnHeapSwitch();
template void TArray<ILightEffectsManager*>::OnHeapReset();
template ILightEffectsManager*& TArray<ILightEffectsManager*>::At(int);
// FUNCTION: SHH 0x107c1b30 ??1?$IInstancePtr@UILightEffectsManager@@@@QAE@XZ
template IInstancePtr<ILightEffectsManager>::~IInstancePtr();
// FUNCTION: SHH 0x107c1dd0 ??0?$TArray@UTLightEffectInstance@@@@QAE@XZ
template TArray<TLightEffectInstance>::TArray();
// FUNCTION: SHH 0x107c1e50 ??1?$TArray@UTLightEffectInstance@@@@UAE@XZ
template TArray<TLightEffectInstance>::~TArray();
// FUNCTION: SHH 0x107c1f80 ?OnHeapSwitch@?$TArray@UTLightEffectInstance@@@@UAEXXZ
template void TArray<TLightEffectInstance>::OnHeapSwitch();
// FUNCTION: SHH 0x107c1fc0 ?OnHeapReset@?$TArray@UTLightEffectInstance@@@@UAEXXZ
template void TArray<TLightEffectInstance>::OnHeapReset();
// FUNCTION: SHH 0x107c29c0 ?At@?$TArray@UTLightEffectInstance@@@@QAEAAUTLightEffectInstance@@H@Z
template TLightEffectInstance& TArray<TLightEffectInstance>::At(int);
// FUNCTION: SHH 0x107c2ac0 ?Add@?$TArray@UTLightEffectInstance@@@@QAEHABUTLightEffectInstance@@@Z
template int TArray<TLightEffectInstance>::Add(TLightEffectInstance const&);
// FUNCTION: SHH 0x107c2d20 ?Erase@?$TArray@UTLightEffectInstance@@@@QAEXPAUTLightEffectInstance@@0@Z
template void TArray<TLightEffectInstance>::Erase(TLightEffectInstance*, TLightEffectInstance*);
// FUNCTION: SHH 0x107c71e0 ?Remove@?$TArray@UTLightEffectInstance@@@@QAE_NH@Z
template bool TArray<TLightEffectInstance>::Remove(int);
// FUNCTION: SHH 0x107c7250 ?Expand@?$TArray@UTLightEffectInstance@@@@AAEXH@Z
template void TArray<TLightEffectInstance>::Expand(int);
// FUNCTION: SHH 0x107c7f20 ?Allocate@?$TArray@UTLightEffectInstance@@@@CAPAUTLightEffectInstance@@H@Z
template TLightEffectInstance* TArray<TLightEffectInstance>::Allocate(int);
// FUNCTION: SHH 0x107c27a0 ??_E?$TArray@UTLightEffectInstance@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107c4540 ??1?$TProperty_GroupList@UTLightEffectInstance@@@@UAE@XZ
template TProperty_GroupList<TLightEffectInstance>::~TProperty_GroupList();
// FUNCTION: SHH 0x107c5100 ?GetTypeInfo@?$TProperty_GroupList@UTLightEffectInstance@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLightEffectInstance>::GetTypeInfo()const ;
// FUNCTION: SHH 0x107c5130 ?IsTypeOf@?$TProperty_GroupList@UTLightEffectInstance@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TLightEffectInstance>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x107c51b0 ?GetParentTypeInfo@?$TProperty_GroupList@UTLightEffectInstance@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLightEffectInstance>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x107c51e0 ?GetTypeName@?$TProperty_GroupList@UTLightEffectInstance@@@@UAEPBDXZ
template char const* TProperty_GroupList<TLightEffectInstance>::GetTypeName();
// FUNCTION: SHH 0x107c5200 ?NewProperty@?$TProperty_GroupList@UTLightEffectInstance@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TLightEffectInstance>::NewProperty()const ;
// FUNCTION: SHH 0x107c52e0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLightEffectInstance@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TLightEffectInstance>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x107c5310 ?GetValue@?$TProperty_GroupList@UTLightEffectInstance@@@@UBEPAUTLightEffectInstance@@QAXF@Z
template TLightEffectInstance* TProperty_GroupList<TLightEffectInstance>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x107c53b0 ?SetValue@?$TProperty_GroupList@UTLightEffectInstance@@@@UAEXPAXABQAUTLightEffectInstance@@F@Z
template void TProperty_GroupList<TLightEffectInstance>::SetValue(void*, TLightEffectInstance* const&, short);
// FUNCTION: SHH 0x107c54f0 ?SerializeList@?$TProperty_GroupList@UTLightEffectInstance@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TLightEffectInstance>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x107c5680 ?SerializeItem@?$TProperty_GroupList@UTLightEffectInstance@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TLightEffectInstance>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x107c56e0 ?ConstrainItem@?$TProperty_GroupList@UTLightEffectInstance@@@@MAEXPAXF@Z
template void TProperty_GroupList<TLightEffectInstance>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x107c5720 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::NewProperty()const ;
// FUNCTION: SHH 0x107c57d0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x107c58d0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x107c5910 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x107c5950 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x107c59b0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x107c5a30 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::Constrain(void*, short);
// FUNCTION: SHH 0x107c5ae0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTLightEffectInstance@@@@QAX@Z
template TArray<TLightEffectInstance>& TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::GetList(void* const)const ;
// FUNCTION: SHH 0x107c5b40 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTLightEffectInstance@@QAXF@Z
template TLightEffectInstance& TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x107c5c00 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x107c7710 ??$rtti_cast@U?$TProperty_GroupList@UTLightEffectInstance@@@@@@YAPAU?$TProperty_GroupList@UTLightEffectInstance@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TLightEffectInstance>* rtti_cast<TProperty_GroupList<TLightEffectInstance> >(TRTTI*);
// FUNCTION: SHH 0x107c68f0 ??_E?$TProperty_GroupList@UTLightEffectInstance@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107c1b40 ??0?$TArray@UTLightEffectTemplate@@@@QAE@XZ
template TArray<TLightEffectTemplate>::TArray();
// FUNCTION: SHH 0x107c1bc0 ??1?$TArray@UTLightEffectTemplate@@@@UAE@XZ
template TArray<TLightEffectTemplate>::~TArray();
// FUNCTION: SHH 0x107c1cc0 ?OnHeapSwitch@?$TArray@UTLightEffectTemplate@@@@UAEXXZ
template void TArray<TLightEffectTemplate>::OnHeapSwitch();
// FUNCTION: SHH 0x107c1d00 ?OnHeapReset@?$TArray@UTLightEffectTemplate@@@@UAEXXZ
template void TArray<TLightEffectTemplate>::OnHeapReset();
// FUNCTION: SHH 0x107c20c0 ??0?$TArray@UTLensFlareStripped@@@@QAE@XZ
template TArray<TLensFlareStripped>::TArray();
// FUNCTION: SHH 0x107c2140 ??1?$TArray@UTLensFlareStripped@@@@UAE@XZ
template TArray<TLensFlareStripped>::~TArray();
// FUNCTION: SHH 0x107c2240 ?OnHeapSwitch@?$TArray@UTLensFlareStripped@@@@UAEXXZ
template void TArray<TLensFlareStripped>::OnHeapSwitch();
// FUNCTION: SHH 0x107c2280 ?OnHeapReset@?$TArray@UTLensFlareStripped@@@@UAEXXZ
template void TArray<TLensFlareStripped>::OnHeapReset();
// FUNCTION: SHH 0x107c2680 ??$rtti_cast@UILightEffect@@@@YAPAUILightEffect@@PAUTRTTI@@@Z
template ILightEffect* rtti_cast<ILightEffect>(TRTTI*);
// FUNCTION: SHH 0x107c26f0 ??$rtti_cast@UILensFlare@@@@YAPAUILensFlare@@PAUTRTTI@@@Z
template ILensFlare* rtti_cast<ILensFlare>(TRTTI*);
// FUNCTION: SHH 0x107c2760 ??_G?$TArray@UTLightEffectTemplate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107c27e0 ??_G?$TArray@UTLensFlareStripped@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107c2860 ?At@?$TArray@UTLightEffectTemplate@@@@QAEAAUTLightEffectTemplate@@H@Z
template TLightEffectTemplate& TArray<TLightEffectTemplate>::At(int);
// FUNCTION: SHH 0x107c2960 ??$Destroy@PAUTLightEffectTemplate@@@opt@@YAXPAUTLightEffectTemplate@@0@Z
template void opt::Destroy<TLightEffectTemplate*>(TLightEffectTemplate*, TLightEffectTemplate*);
// FUNCTION: SHH 0x107c2e50 ?At@?$TArray@UTLensFlareStripped@@@@QAEAAUTLensFlareStripped@@H@Z
template TLensFlareStripped& TArray<TLensFlareStripped>::At(int);
// FUNCTION: SHH 0x107c2f50 ?Add@?$TArray@UTLensFlareStripped@@@@QAEHABUTLensFlareStripped@@@Z
template int TArray<TLensFlareStripped>::Add(TLensFlareStripped const&);
// FUNCTION: SHH 0x107c32a0 ??$Destroy@PAUTLensFlareStripped@@@opt@@YAXPAUTLensFlareStripped@@0@Z
template void opt::Destroy<TLensFlareStripped*>(TLensFlareStripped*, TLensFlareStripped*);
// FUNCTION: SHH 0x107c4490 ??1?$TProperty_GroupList@UTLightEffectTemplate@@@@UAE@XZ
template TProperty_GroupList<TLightEffectTemplate>::~TProperty_GroupList();
// FUNCTION: SHH 0x107c4560 ??1?$TProperty_GroupList@UTLensFlareStripped@@@@UAE@XZ
template TProperty_GroupList<TLensFlareStripped>::~TProperty_GroupList();
// FUNCTION: SHH 0x107c4580 ?GetTypeInfo@?$TProperty_GroupList@UTLightEffectTemplate@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLightEffectTemplate>::GetTypeInfo()const ;
// FUNCTION: SHH 0x107c45b0 ?IsTypeOf@?$TProperty_GroupList@UTLightEffectTemplate@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TLightEffectTemplate>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x107c4630 ?GetParentTypeInfo@?$TProperty_GroupList@UTLightEffectTemplate@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLightEffectTemplate>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x107c4660 ?GetTypeName@?$TProperty_GroupList@UTLightEffectTemplate@@@@UAEPBDXZ
template char const* TProperty_GroupList<TLightEffectTemplate>::GetTypeName();
// FUNCTION: SHH 0x107c4680 ?NewProperty@?$TProperty_GroupList@UTLightEffectTemplate@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TLightEffectTemplate>::NewProperty()const ;
// FUNCTION: SHH 0x107c4760 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLightEffectTemplate@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TLightEffectTemplate>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x107c4790 ?GetValue@?$TProperty_GroupList@UTLightEffectTemplate@@@@UBEPAUTLightEffectTemplate@@QAXF@Z
template TLightEffectTemplate* TProperty_GroupList<TLightEffectTemplate>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x107c4830 ?SetValue@?$TProperty_GroupList@UTLightEffectTemplate@@@@UAEXPAXABQAUTLightEffectTemplate@@F@Z
template void TProperty_GroupList<TLightEffectTemplate>::SetValue(void*, TLightEffectTemplate* const&, short);
// FUNCTION: SHH 0x107c4970 ?SerializeList@?$TProperty_GroupList@UTLightEffectTemplate@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TLightEffectTemplate>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x107c4b00 ?SerializeItem@?$TProperty_GroupList@UTLightEffectTemplate@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TLightEffectTemplate>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x107c4b60 ?ConstrainItem@?$TProperty_GroupList@UTLightEffectTemplate@@@@MAEXPAXF@Z
template void TProperty_GroupList<TLightEffectTemplate>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x107c4ba0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TLightEffectTemplate>, TLightEffectTemplate, TProperty_GroupInterface, TLightEffectTemplate*>::NewProperty()const ;
// FUNCTION: SHH 0x107c4c50 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLightEffectTemplate>, TLightEffectTemplate, TProperty_GroupInterface, TLightEffectTemplate*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x107c4d50 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectTemplate>, TLightEffectTemplate, TProperty_GroupInterface, TLightEffectTemplate*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x107c4d90 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLightEffectTemplate>, TLightEffectTemplate, TProperty_GroupInterface, TLightEffectTemplate*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x107c4dd0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectTemplate>, TLightEffectTemplate, TProperty_GroupInterface, TLightEffectTemplate*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x107c4e30 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectTemplate>, TLightEffectTemplate, TProperty_GroupInterface, TLightEffectTemplate*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x107c4eb0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectTemplate>, TLightEffectTemplate, TProperty_GroupInterface, TLightEffectTemplate*>::Constrain(void*, short);
// FUNCTION: SHH 0x107c4f60 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTLightEffectTemplate@@@@QAX@Z
template TArray<TLightEffectTemplate>& TPropertyTemplateBase<TProperty_GroupList<TLightEffectTemplate>, TLightEffectTemplate, TProperty_GroupInterface, TLightEffectTemplate*>::GetList(void* const)const ;
// FUNCTION: SHH 0x107c4fc0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTLightEffectTemplate@@QAXF@Z
template TLightEffectTemplate& TPropertyTemplateBase<TProperty_GroupList<TLightEffectTemplate>, TLightEffectTemplate, TProperty_GroupInterface, TLightEffectTemplate*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x107c5080 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TLightEffectTemplate>, TLightEffectTemplate, TProperty_GroupInterface, TLightEffectTemplate*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x107c5c80 ?GetTypeInfo@?$TProperty_GroupList@UTLensFlareStripped@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLensFlareStripped>::GetTypeInfo()const ;
// FUNCTION: SHH 0x107c5cb0 ?IsTypeOf@?$TProperty_GroupList@UTLensFlareStripped@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TLensFlareStripped>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x107c5d30 ?GetParentTypeInfo@?$TProperty_GroupList@UTLensFlareStripped@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLensFlareStripped>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x107c5d60 ?GetTypeName@?$TProperty_GroupList@UTLensFlareStripped@@@@UAEPBDXZ
template char const* TProperty_GroupList<TLensFlareStripped>::GetTypeName();
// FUNCTION: SHH 0x107c5d80 ?NewProperty@?$TProperty_GroupList@UTLensFlareStripped@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TLensFlareStripped>::NewProperty()const ;
// FUNCTION: SHH 0x107c5e60 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLensFlareStripped@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TLensFlareStripped>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x107c5e90 ?GetValue@?$TProperty_GroupList@UTLensFlareStripped@@@@UBEPAUTLensFlareStripped@@QAXF@Z
template TLensFlareStripped* TProperty_GroupList<TLensFlareStripped>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x107c5f30 ?SetValue@?$TProperty_GroupList@UTLensFlareStripped@@@@UAEXPAXABQAUTLensFlareStripped@@F@Z
template void TProperty_GroupList<TLensFlareStripped>::SetValue(void*, TLensFlareStripped* const&, short);
// FUNCTION: SHH 0x107c60a0 ?SerializeList@?$TProperty_GroupList@UTLensFlareStripped@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TLensFlareStripped>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x107c6230 ?SerializeItem@?$TProperty_GroupList@UTLensFlareStripped@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TLensFlareStripped>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x107c6290 ?ConstrainItem@?$TProperty_GroupList@UTLensFlareStripped@@@@MAEXPAXF@Z
template void TProperty_GroupList<TLensFlareStripped>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x107c62d0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TLensFlareStripped>, TLensFlareStripped, TProperty_GroupInterface, TLensFlareStripped*>::NewProperty()const ;
// FUNCTION: SHH 0x107c6380 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLensFlareStripped>, TLensFlareStripped, TProperty_GroupInterface, TLensFlareStripped*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x107c6470 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLensFlareStripped>, TLensFlareStripped, TProperty_GroupInterface, TLensFlareStripped*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x107c64b0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLensFlareStripped>, TLensFlareStripped, TProperty_GroupInterface, TLensFlareStripped*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x107c64f0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLensFlareStripped>, TLensFlareStripped, TProperty_GroupInterface, TLensFlareStripped*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x107c6550 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLensFlareStripped>, TLensFlareStripped, TProperty_GroupInterface, TLensFlareStripped*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x107c65d0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLensFlareStripped>, TLensFlareStripped, TProperty_GroupInterface, TLensFlareStripped*>::Constrain(void*, short);
// FUNCTION: SHH 0x107c6680 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTLensFlareStripped@@@@QAX@Z
template TArray<TLensFlareStripped>& TPropertyTemplateBase<TProperty_GroupList<TLensFlareStripped>, TLensFlareStripped, TProperty_GroupInterface, TLensFlareStripped*>::GetList(void* const)const ;
// FUNCTION: SHH 0x107c66e0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTLensFlareStripped@@QAXF@Z
template TLensFlareStripped& TPropertyTemplateBase<TProperty_GroupList<TLensFlareStripped>, TLensFlareStripped, TProperty_GroupInterface, TLensFlareStripped*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x107c67a0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TLensFlareStripped>, TLensFlareStripped, TProperty_GroupInterface, TLensFlareStripped*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x107c6820 ??_E?$TProperty_GroupList@UTLightEffectTemplate@@@@UAEPAXI@Z// STUB: SHH 0x107c6c70 ?SetLength@?$TArray@UTLightEffectTemplate@@@@QAEXHABUTLightEffectTemplate@@@Z // The array growth cleanup funclet uses a different stack slot.
template void TArray<TLightEffectTemplate>::SetLength(int, TLightEffectTemplate const&);
// FUNCTION: SHH 0x107c6dc0 ?Add@?$TArray@UTLightEffectTemplate@@@@QAEHABUTLightEffectTemplate@@@Z
template int TArray<TLightEffectTemplate>::Add(TLightEffectTemplate const&);
// FUNCTION: SHH 0x107c7020 ?Remove@?$TArray@UTLightEffectTemplate@@@@QAE_NH@Z
template bool TArray<TLightEffectTemplate>::Remove(int);
// FUNCTION: SHH 0x107c7090 ?SetLength@?$TArray@UTLightEffectInstance@@@@QAEXHABUTLightEffectInstance@@@Z
template void TArray<TLightEffectInstance>::SetLength(int, TLightEffectInstance const&);
// FUNCTION: SHH 0x107c72f0 ?MoveToNewBuffer@?$TArray@UTLightEffectInstance@@@@AAEXXZ // The existing reallocation template gives this instance a smaller stack frame.
template void TArray<TLightEffectInstance>::MoveToNewBuffer();
// FUNCTION: SHH 0x107c7370 ?SetLength@?$TArray@UTLensFlareStripped@@@@QAEXHABUTLensFlareStripped@@@Z
template void TArray<TLensFlareStripped>::SetLength(int, TLensFlareStripped const&);
// FUNCTION: SHH 0x107c7510 ?Remove@?$TArray@UTLensFlareStripped@@@@QAE_NH@Z
template bool TArray<TLensFlareStripped>::Remove(int);
// FUNCTION: SHH 0x107c7580 ?Expand@?$TArray@UTLensFlareStripped@@@@AAEXH@Z
template void TArray<TLensFlareStripped>::Expand(int);
// FUNCTION: SHH 0x107c7620 ?MoveToNewBuffer@?$TArray@UTLensFlareStripped@@@@AAEXXZ
template void TArray<TLensFlareStripped>::MoveToNewBuffer();
// FUNCTION: SHH 0x107c76a0 ??$rtti_cast@U?$TProperty_GroupList@UTLightEffectTemplate@@@@@@YAPAU?$TProperty_GroupList@UTLightEffectTemplate@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TLightEffectTemplate>* rtti_cast<TProperty_GroupList<TLightEffectTemplate> >(TRTTI*);
// FUNCTION: SHH 0x107c7780 ??$rtti_cast@U?$TProperty_GroupList@UTLensFlareStripped@@@@@@YAPAU?$TProperty_GroupList@UTLensFlareStripped@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TLensFlareStripped>* rtti_cast<TProperty_GroupList<TLensFlareStripped> >(TRTTI*);
// FUNCTION: SHH 0x107c7b90 ?Erase@?$TArray@UTLightEffectTemplate@@@@QAEXPAUTLightEffectTemplate@@0@Z
template void TArray<TLightEffectTemplate>::Erase(TLightEffectTemplate*, TLightEffectTemplate*);
// FUNCTION: SHH 0x107c7c90 ?Expand@?$TArray@UTLightEffectTemplate@@@@AAEXH@Z
template void TArray<TLightEffectTemplate>::Expand(int);
// STUB: SHH 0x107c7d30 ?MoveToNewBuffer@?$TArray@UTLightEffectTemplate@@@@AAEXXZ // The existing reallocation template gives this instance a smaller stack frame.
template void TArray<TLightEffectTemplate>::MoveToNewBuffer();
// FUNCTION: SHH 0x107c7db0 ?SetAllocLength@?$TArray@UTLightEffectInstance@@@@QAEXH@Z
template void TArray<TLightEffectInstance>::SetAllocLength(int);
// FUNCTION: SHH 0x107c8040 ?Erase@?$TArray@UTLensFlareStripped@@@@QAEXPAUTLensFlareStripped@@0@Z
template void TArray<TLensFlareStripped>::Erase(TLensFlareStripped*, TLensFlareStripped*);
// FUNCTION: SHH 0x107c8160 ?SetAllocLength@?$TArray@UTLensFlareStripped@@@@QAEXH@Z
template void TArray<TLensFlareStripped>::SetAllocLength(int);
// FUNCTION: SHH 0x107c82e0 ?Allocate@?$TArray@UTLensFlareStripped@@@@CAPAUTLensFlareStripped@@H@Z
template TLensFlareStripped* TArray<TLensFlareStripped>::Allocate(int);
// STUB: SHH 0x107c8440 ?SetAllocLength@?$TArray@UTLightEffectTemplate@@@@QAEXH@Z // The allocation and move temporaries use different stack slots.
template void TArray<TLightEffectTemplate>::SetAllocLength(int);
// FUNCTION: SHH 0x107c85c0 ?Allocate@?$TArray@UTLightEffectTemplate@@@@CAPAUTLightEffectTemplate@@H@Z
template TLightEffectTemplate* TArray<TLightEffectTemplate>::Allocate(int);
// FUNCTION: SHH 0x107c89b0 ?CreateInstance@?$TScriptDefTemplate@UILightEffectsManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILightEffectsManager>::CreateInstance();
// FUNCTION: SHH 0x107c8b30 ?GetTypeInfo@?$TScriptDefTemplate@UILightEffectsManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ILightEffectsManager>::GetTypeInfo();
// FUNCTION: SHH 0x107c8b60 ?CreateDefaultInstance@?$TScriptDefTemplate@UILightEffectsManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILightEffectsManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x107c8d50 ?CreateInstance@?$TScriptDefTemplate@UILightEffect@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILightEffect>::CreateInstance();
// FUNCTION: SHH 0x107c8ed0 ?GetTypeInfo@?$TScriptDefTemplate@UILightEffect@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ILightEffect>::GetTypeInfo();
// FUNCTION: SHH 0x107c8f00 ?CreateDefaultInstance@?$TScriptDefTemplate@UILightEffect@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILightEffect>::CreateDefaultInstance();

// Remaining functions owned by this object.









// FUNCTION: SHH 0x107c1870 ??_ETInstRenderDataLightFan@@UAEPAXI@Z

// FUNCTION: SHH 0x107c2350 ??$Prop_AddInstPtr@UILightEffectsManager@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UILightEffectsManager@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<ILightEffectsManager>(const char*, IInstancePtr<ILightEffectsManager>&, unsigned short);
// FUNCTION: SHH 0x107c3400 ??$Prop_AddGrpList__@UTLightEffectTemplate@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTLightEffectTemplate@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TLightEffectTemplate, TScriptDef>(const char*, TArray<TLightEffectTemplate>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x107c37c0 ??$Prop_AddGrpList__@UTLightEffectInstance@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTLightEffectInstance@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TLightEffectInstance, TScriptDef>(const char*, TArray<TLightEffectInstance>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x107c3b80 ??$Prop_AddGrpList__@UTLensFlareStripped@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTLensFlareStripped@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TLensFlareStripped, TScriptDef>(const char*, TArray<TLensFlareStripped>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x107c3f30 ??0TLightEffectInstance@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107c4230 ??4TLightEffectInstance@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x107c6860 ??4TLightEffectTemplate@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x107c6930 ??_G?$TProperty_GroupList@UTLensFlareStripped@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107c6970 ??4TLightFanFlare@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x107c69f0 ??4TLightFan@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x107c6af0 ??4TLightFanProjector@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x107c6bb0 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectTemplate@@@@UTLightEffectTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x107c6bf0 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x107c6c30 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLensFlareStripped@@@@UTLensFlareStripped@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x107c78a0 ??0TLightFanFlare@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107c7960 ??0TLightFan@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107c7ab0 ??0TLightFanProjector@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107c7f70 ??$UninitializedCopy@PAUTLightEffectInstance@@PAU1@@opt@@YAXPAUTLightEffectInstance@@00@Z // The existing sequence template allocates a different copy frame.
// FUNCTION: SHH 0x107c8330 ??$UninitializedCopy@PAUTLensFlareStripped@@PAU1@@opt@@YAXPAUTLensFlareStripped@@00@Z
// STUB: SHH 0x107c8610 ??$UninitializedCopy@PAUTLightEffectTemplate@@PAU1@@opt@@YAXPAUTLightEffectTemplate@@00@Z // The existing sequence template allocates a different copy frame.
// FUNCTION: SHH 0x107c86e0 ??$Move@PAUTLightEffectInstance@@PAU1@@opt@@YAXPAUTLightEffectInstance@@00@Z // The existing sequence template allocates a different move frame.
// FUNCTION: SHH 0x107c87c0 ??$MoveOpt@PAUTLensFlareStripped@@PAU1@@detail@opt@@YAXPAUTLensFlareStripped@@00U?$IsPODTag@$0A@@01@@Z
// STUB: SHH 0x107c88e0 ??$MoveOpt@PAUTLightEffectTemplate@@PAU1@@detail@opt@@YAXPAUTLightEffectTemplate@@00U?$IsPODTag@$0A@@01@@Z // The existing sequence template uses different move temporary slots.
// FUNCTION: SHH 0x107c8d00 ??_E?$TScriptDefTemplate@UILightEffectsManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107c90a0 ??_G?$TScriptDefTemplate@UILightEffect@@@@UAEPAXI@Z
