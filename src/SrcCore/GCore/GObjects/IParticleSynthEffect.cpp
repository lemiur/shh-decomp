// include: c:\slayer\pc\slayer\stdglobal
#include <StdGlobalResource.h>
#include "IParticleSynthEffect.h"
#include "IFXHandleManager.h"
#include "InstanceManager.h"
#include "GO.h"
#include "GOTypes.h"
#include "../../GMesh/GMAttachment.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXGroupTemplate.h"
#include "../../../Slayer/Engine/eGraphics/particles/rndParticleSynthImplement.h"
#include "GWatchState.h"








void TFXKeyTrait::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1073d110
{
	const TFXIDStringTable* pTable = IFXHandleManager::GetStringTable();
	pScriptDef->Prop_AddDrpIDStr("Key", m_data, 0, pTable->GetIDList())->SetHelpText("This refers to a group with the IDS_FX key in the fx_strings file.")->nSlayEdPropType = 3;
}



void TFXFileTrait::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1073d160
{
	pScriptDef->Prop_AddRes("Filename", "Effects", "Effects", ".pgp", m_data, 0)->SetHelpText("The actual particle group filename")->nSlayEdPropType = 3;
}



TFXDataController::TFXDataController() // FUNCTION: SHH 0x1073d1b0
{
	SetTrait(FX_Key);
}



TFXDataController::~TFXDataController() // FUNCTION: SHH 0x1073d210
{
	SetTrait(-1);
}



TFXDataController::TFXDataController(const TFXDataController& copy) // FUNCTION: SHH 0x1073d260
{
	*this = copy;
}



TFXDataController& TFXDataController::operator=(const TFXDataController& copy) // FUNCTION: SHH 0x1073d2c0
{
	CopyTrait(copy.GetTrait(), copy.GetData());
	return *this;
}


void TFXDataController::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1073d300
{
	pScriptDef->Prop_Controller_Begin_("Particle Effect Data", *GetController(), 0, __FILE__, __LINE__)->SetHelpText("Reference to the particle synth effect");

	TFXKeyTrait tFXKeyTrait;
	TFXFileTrait tFXFileTrait;
	pScriptDef->Prop_Controller_Add_("FX Key", tFXKeyTrait, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("ParticleGroup Filename", tFXFileTrait, __FILE__, __LINE__);

	pScriptDef->Prop_Controller_End();
}



void TFXDataController::SetTrait(unsigned int trait) // FUNCTION: SHH 0x1073d440
{
	switch (m_nTrait)
	{
	case FX_Key: TControllerItemInterface<TFXKeyTrait>::Destructor(m_pData); m_pData = 0; break;
	case FX_File: TControllerItemInterface<TFXFileTrait>::Destructor(m_pData); m_pData = 0; break;
	default: m_pData = 0; break;
	}
	m_nTrait = trait;
	switch (m_nTrait)
	{
	case FX_Key: m_pData = TControllerItemInterface<TFXKeyTrait>::Constructor(); break;
	case FX_File: m_pData = TControllerItemInterface<TFXFileTrait>::Constructor(); break;
	default: m_pData = 0; break;
	}
}



void TFXDataController::CopyTrait(unsigned int trait, TFXDataTrait* pTrait) // FUNCTION: SHH 0x1073d540
{
	TFXDataTrait* pSrc = pTrait;
	SetTrait(trait);
	switch (GetTrait())
	{
	case FX_Key: *static_cast<TFXKeyTrait*>(m_pData) = *static_cast<TFXKeyTrait*>(pSrc); break;
	case FX_File: *static_cast<TFXFileTrait*>(m_pData) = *static_cast<TFXFileTrait*>(pSrc); break;
	}
}


INSTANCE_IMPLEMENT(IParticleSynthEffect, IFXGroup) // FUNCTION: SHH 0x1073d5c0 // FUNCTION: SHH 0x1073d5d0 // FUNCTION: SHH 0x1073d5e0 // FUNCTION: SHH 0x1073d5f0 // FUNCTION: SHH 0x1073d600

IParticleSynthEffect::IParticleSynthEffect() // STUB: SHH 0x1073d640 // The 0.5f constant has a separate, unmapped retail address.
	: m_ghostWhenInactive(true),
	  m_glowEffect(false),
	  m_usePlacedWorldToCreateLocalOffset(true),
	  m_pChildOf(0),
	  m_triggered(false),
	  m_pFX(0),
	  m_pAttachment(0),
	  m_selected(false),
	  m_loaded(false),
	  m_triggerOnlyEffect(false),
	  m_hasLocalParentOffset(false),
	  m_effectActiveCheckDelay(0.5f)
{
	managerFlags |= 0x80088;
	m_localParentOffset.Identity();
	m_timerGroup = 13;
}



IParticleSynthEffect::~IParticleSynthEffect() // FUNCTION: SHH 0x1073d7a0
{
	IFXHandleManager::ReleaseHandle(m_pFX, true);
	m_pFX = 0;
}



void IParticleSynthEffect::Prop_Serialize() // STUB: SHH 0x1073d850 // The particle property list and controller settings are incomplete.
{
	// TODO: reconstruct body
}

bool IParticleSynthEffect::Init() // STUB: SHH 0x1073dd80 // Effect loading, handle ownership and startup events are incomplete.
{
	// TODO: reconstruct body
	return false;
}

void IParticleSynthEffect::InitInLevel() // FUNCTION: SHH 0x1073e4a0 // The parent attachment lookup and warning temporaries await byte verification.
{
	if (m_pChildOf && !m_parentAttachmentName.IsEmpty() && m_pChildOf->Mesh())
	{
		m_pAttachment = m_pChildOf->Attachment_Get(m_parentAttachmentName, false);
		if (!m_pAttachment)
		{
			Warning(WARNING_FXArt, TString("[IParticleSynthEffect::Init] Attachment point specified ('%s') but not found on parent object ('%s')", m_parentAttachmentName.ToCharPtr(), m_pChildOf->GetScriptName()));
		}
	}

	if (m_pChildOf)
		CalcPosition();
	else
		m_pFX->SetPosition(Mtx_GetWorld());

	IObject::InitInLevel();
}

bool IParticleSynthEffect::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1073e6a0 // Watch labels and their temporary lifetimes await byte verification.
{
	IFXGroup::GetDebugWatchInfo(dList, mode, worldOrigin);

	TWatchText text;
	text.color = TColor(255, 255, 255, 0);
	// NOTE: The original watch labels are reversed.
	if (m_triggered)
	{
		text.string = TString("Not triggered");
	}
	else
	{
		text.string = TString("Triggered");
	}
	dList.Add(text);
	return true;
}

void IParticleSynthEffect::RenderSetup(const TGTickParams& params) // STUB: SHH 0x1073e7a0 // The 0.5f constant has a separate, unmapped retail address.
{
	if (TGO::GetTotalElapsedGameTime() <= 0.0f)
	{
		return;
	}

	TParticleSynthSlayerInterface::SetInstanceAttributes(&m_instanceAttributes);
	if (m_pChildOf)
	{
		CalcPosition();
	}

	if (m_ghostWhenInactive)
	{
		m_effectActiveCheckDelay -= params.elapsed;
		if (m_effectActiveCheckDelay <= 0.0f)
		{
			if (!m_pFX->IsEffectActive() && m_triggerOnlyEffect)
			{
				Ghost();
			}
			m_effectActiveCheckDelay = 0.5f;
		}
	}

	IFXGroup::RenderSetup(params);
	TParticleSynthSlayerInterface::SetInstanceAttributes(0);
}

void IParticleSynthEffect::CalcPosition() // FUNCTION: SHH 0x1073e8a0
{
	TMatrix4 parentWorld;
	if (m_pAttachment)
	{
		parentWorld = m_pAttachment->GetWorld();
	}
	else
	{
		parentWorld = m_pChildOf->Mtx_GetWorld();
	}

	TMatrix4 renderWorld;
	if (m_hasLocalParentOffset)
	{
		renderWorld = m_localParentOffset * parentWorld;
	}
	else
	{
		renderWorld = parentWorld;
	}

	m_pFX->SetPosition(renderWorld);
}

void IParticleSynthEffect::Trigger() // FUNCTION: SHH 0x1073e9c0
{
	IObject::Trigger();
	UnGhost();
	m_pFX->ProcEvent(TFXEvent(PEM_TRIGGER));

	if (mSound.IsValid())
	{
		mSound.Play();
	}
}



void IParticleSynthEffect::UnTrigger() // FUNCTION: SHH 0x1073ea30
{
	IObject::UnTrigger();
	UnGhost();
	m_pFX->ProcEvent(TFXEvent(PEM_UNTRIGGER));

	if (mSound.IsValid())
	{
		mSound.Stop();
	}
}

void IParticleSynthEffect::SlayEd_Init() // STUB: SHH 0x1073eaa0 // Editor resource loading and sound linking are incomplete.
{
	// TODO: reconstruct body
}

int IParticleSynthEffect::SlayEd_Tick(float elapsed) // FUNCTION: SHH 0x1073ece0
{
	if (m_loaded)
	{
		SetAbsPosition(Mtx_GetWorld());
		IFXGroup::SlayEd_Tick(elapsed);
	}

	if (m_updateDraw)
	{
		m_updateDraw = false;
		return 2;
	}
	return 0;
}

void IParticleSynthEffect::SlayEd_Select(bool selected) // FUNCTION: SHH 0x1073ed40
{
	m_updateDraw = true;
	m_selected = selected;
	if (m_loaded && selected)
	{
		SendEvent(TFXEvent(PEM_CREATION));
	}
}

void IParticleSynthEffect::SlayEd_Trigger() // FUNCTION: SHH 0x1073eda0
{
	if (m_loaded)
	{
		if (m_triggered)
		{
			SendEvent(TFXEvent(PEM_UNTRIGGER));
			m_triggered = false;
		}
		else
		{
			m_updateDraw = true;
			SendEvent(TFXEvent(PEM_TRIGGER));
			m_triggered = true;
		}
	}
}

void IParticleSynthEffect::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // STUB: SHH 0x1073ee30 // Editor geometry and link markers are incomplete.
{
	// TODO: reconstruct body
}

void IParticleSynthEffect::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1073f2a0
{
	IFXGroup::Mtx_SetWorld(input, bUpdateRigidBodies);
	m_bPositionDirty = true;
	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}
}

// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x1073fe90 ??1TFXKeyTrait@@UAE@XZ
// FUNCTION: SHH 0x1073fef0 ??1TFXFileTrait@@UAE@XZ
// FUNCTION: SHH 0x1073ff50 ??_ETFXKeyTrait@@UAEPAXI@Z
// FUNCTION: SHH 0x1073ffd0 ??1TFXDataTrait@@UAE@XZ
// FUNCTION: SHH 0x1073fff0 ??_GTFXFileTrait@@UAEPAXI@Z
// FUNCTION: SHH 0x10740070 ??_GTFXDataTrait@@UAEPAXI@Z
// FUNCTION: SHH 0x10740400 ?IsTypeOf@IGroupEntity@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x107404f0 ??_GIParticleSynthEffect@@UAEPAXI@Z
// FUNCTION: SHH 0x10740580 ??C?$TResource@UTFXGroupTemplate@@@@QAEPAUTFXGroupTemplate@@XZ
// FUNCTION: SHH 0x107406e0 ?Constructor@?$TControllerItemInterface@UTFXKeyTrait@@@@SAPAUTFXKeyTrait@@XZ
// FUNCTION: SHH 0x107407a0 ?Destructor@?$TControllerItemInterface@UTFXKeyTrait@@@@SAXPAX@Z
// FUNCTION: SHH 0x107407f0 ?Constructor@?$TControllerItemInterface@UTFXFileTrait@@@@SAPAUTFXFileTrait@@XZ
// FUNCTION: SHH 0x107408b0 ?Destructor@?$TControllerItemInterface@UTFXFileTrait@@@@SAXPAX@Z
// FUNCTION: SHH 0x10740900 ??1?$TControllerInterface@IUTFXDataTrait@@@@QAE@XZ
// FUNCTION: SHH 0x10740910 ?PropConstructor@?$TControllerItemInterface@UTFXKeyTrait@@@@SAPAXXZ
// FUNCTION: SHH 0x10740930 ?PropConstructor@?$TControllerItemInterface@UTFXFileTrait@@@@SAPAXXZ
// FUNCTION: SHH 0x10740950 ??$Prop_Controller_Add__@UTFXKeyTrait@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTFXKeyTrait@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10740a50 ??$Prop_Controller_Add__@UTFXFileTrait@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTFXFileTrait@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10740b50 ?CreateInstance@?$TScriptDefTemplate@UIParticleSynthEffect@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10740cd0 ?GetTypeInfo@?$TScriptDefTemplate@UIParticleSynthEffect@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10740d00 ?CreateDefaultInstance@?$TScriptDefTemplate@UIParticleSynthEffect@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10740ea0 ??_G?$TScriptDefTemplate@UIParticleSynthEffect@@@@UAEPAXI@Z

template TFXGroupTemplate* TResource<TFXGroupTemplate>::operator->();
