// include: c:\slayer\pc\slayer\stdglobal
#include "RenderAPI.h"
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
#include "Material/RndMaterial.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
const float EFFECT_ACTIVE_CHECK_DELAY = 0.5f;


// Lets the editor choose the effect by its key from the effect string table.
void TFXKeyTrait::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1073d110
{
	const TFXIDStringTable* pTable = IFXHandleManager::GetStringTable();
	pScriptDef->Prop_AddDrpIDStr("Key", m_data, 0, pTable->GetIDList())->SetHelpText("This refers to a group with the IDS_FX key in the fx_strings file.")->nSlayEdPropType = 3;
}


// Lets the editor choose the effect by its particle group file.
void TFXFileTrait::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1073d160
{
	pScriptDef->Prop_AddRes("Filename", "Effects", "Effects", ".pgp", m_data, 0)->SetHelpText("The actual particle group filename")->nSlayEdPropType = 3;
}


// Starts with an effect key, not a file name, as the way to choose the effect.
TFXDataController::TFXDataController() // FUNCTION: SHH 0x1073d1b0
{
	SetTrait(FX_Key);
}


// Frees the stored key or file name.
TFXDataController::~TFXDataController() // FUNCTION: SHH 0x1073d210
{
	SetTrait(-1);
}


// Copies the other controller's kind of reference and its key or file name.
TFXDataController::TFXDataController(const TFXDataController& copy) // FUNCTION: SHH 0x1073d260
{
	*this = copy;
}


// Takes over the other controller's kind of reference and a copy of its key or file name.
TFXDataController& TFXDataController::operator=(const TFXDataController& copy) // FUNCTION: SHH 0x1073d2c0
{
	CopyTrait(copy.GetTrait(), copy.GetData());
	return *this;
}

// Lets the editor pick the effect either by key or by particle group file.
void TFXDataController::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1073d300
{
	pScriptDef->Prop_Controller_Begin_("Particle Effect Data", *GetController(), 0, __FILE__, __LINE__)->SetHelpText("Reference to the particle synth effect");

	TFXKeyTrait tFXKeyTrait;
	TFXFileTrait tFXFileTrait;
	pScriptDef->Prop_Controller_Add_("FX Key", tFXKeyTrait, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("ParticleGroup Filename", tFXFileTrait, __FILE__, __LINE__);

	pScriptDef->Prop_Controller_End();
}

// Switches between a key and a file name as the reference. The old value is freed and the new one starts out
// empty; any other trait value, such as -1, leaves no reference at all.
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


// Switches to the given kind of reference and copies its key or file name from pTrait.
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
// Starts untriggered with no parent. It hides itself when inactive and keeps its placed offset.
IParticleSynthEffect::IParticleSynthEffect() // FUNCTION: SHH 0x1073d640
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
	  m_effectActiveCheckDelay(EFFECT_ACTIVE_CHECK_DELAY)
{
	managerFlags |= 0x80088;
	m_localParentOffset.Identity();
	m_timerGroup = 13;
}


// Stops the effect and frees its handle at once.
IParticleSynthEffect::~IParticleSynthEffect() // FUNCTION: SHH 0x1073d7a0
{
	IFXHandleManager::ReleaseHandle(m_pFX, true);
	m_pFX = 0;
}

// Exposes the effect to play, the parent it follows and its offset, the ambient and local lighting, the sorting
// order and the sound.
void IParticleSynthEffect::Prop_Serialize() // FUNCTION: SHH 0x1073d850
{
	IFXGroup::Prop_Serialize();
	m_fxDataController.Prop_Serialize(GetClassScriptDef());
	GetClassScriptDef()->Prop_AddBool("Ghost When Inactive?", m_ghostWhenInactive, 0)->SetHelpText("Object will ghost when particles are not rendering (optimization).");
	TProperty* pProp = GetClassScriptDef()->Prop_AddInstPtr("Link to Parent Object", m_pChildOf, 0);
	pProp->SetHelpText("Links to parent position");
	pProp->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Use Glow Effect?", m_glowEffect, 0)->SetHelpText("Renders behind the parent");
	GetClassScriptDef()->Prop_AddBool("Use Relative Position", m_usePlacedWorldToCreateLocalOffset, 0)->SetHelpText("If this is true, the local position and orientation in relation to the parent will bet set at startup.");
	GetClassScriptDef()->Prop_AddFlt("Parent Local Offset X", m_localParentOffset.rl.x, 0, -10000.0f, 10000.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Parent Local Offset Y", m_localParentOffset.rl.y, 0, -10000.0f, 10000.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Parent Local Offset Z", m_localParentOffset.rl.z, 0, -10000.0f, 10000.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddIDStr("Parent Attachment Name", m_parentAttachmentName, 0);
	GetClassScriptDef()->Prop_AddClr("Sky ambient color", m_instanceAttributes.m_skyAmbientColor, 0)->SetHelpText("This applies ambient lighting from above");
	GetClassScriptDef()->Prop_AddClr("Floor ambient color", m_instanceAttributes.m_floorAmbientColor, 0)->SetHelpText("This applies ambient lighting from below");
	GetClassScriptDef()->Prop_AddClr("Overall ambient color", m_instanceAttributes.m_overallAmbientColor, 0)->SetHelpText("This applies ambient lighting overall");
	GetClassScriptDef()->Prop_AddBool("Override sunlight with local?", m_instanceAttributes.m_bOverrideLocalSunlight, 0)->SetHelpText("Object will take the local light in place of sunlight");
	GetClassScriptDef()->Prop_AddClr("Local Light Color", m_instanceAttributes.m_localLightColor, 0)->SetHelpText("Local light color");

	GetClassScriptDef()->Prop_AddGrpBegin_(this, "Local Light Direction", 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddFlt("Local Direction X", m_instanceAttributes.m_localLightDirection.x, 0, -1.0f, 1.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Local Direction Y", m_instanceAttributes.m_localLightDirection.y, 0, -1.0f, 1.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Local Direction Z", m_instanceAttributes.m_localLightDirection.z, 0, -1.0f, 1.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpEnd();

	GetClassScriptDef()->Prop_AddGrpBegin_(this, "Sorting", 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddDrp("Sorting Group", m_instanceAttributes.m_sortingGroup, 0, TRndMaterial::GetSortingGroupTypeStrings())->SetHelpText("Use this to specify the sort group for this particle system, to solve rendering bugs caused by incorrect sorting.  Rarely needed.");
	GetClassScriptDef()->Prop_AddFlt("Sort Bias", m_instanceAttributes.m_sortBias, 0, -1.0f, 1.0f)->SetHelpText("Use this to specify sorting order for this particle system within its sort group.  Rarely needed.");
	GetClassScriptDef()->Prop_AddGrpEnd();


	GetClassScriptDef()->Prop_AddGrp_("Sound", mSound, 0, __FILE__, __LINE__);
}
// Looks up the particle group, spawns the effect and works out its offset from the parent.
bool IParticleSynthEffect::Init() // FUNCTION: SHH 0x1073dd80
{
	if (m_fxDataController.GetTrait() == TFXDataController::FX_Key)
	{
		TFXKeyTrait* pKeyTrait = static_cast<TFXKeyTrait*>(m_fxDataController.GetData());
		m_GroupInstance.SetGroupID(TIDString(pKeyTrait->GetFXData()));
		IFXHandleManager::GetSingleton();
		m_GroupInstance.SetGroupName(IFXHandleManager::GetStringTable()->GetGroupFilePath(m_GroupInstance.GetGroupID()));
	}
	else
	{
		TFXFileTrait* pFileTrait = static_cast<TFXFileTrait*>(m_fxDataController.GetData());
		m_GroupInstance.SetGroupName(pFileTrait->GetFXData());
		m_GroupInstance.SetGroupID(TIDString(m_GroupInstance.GetGroupName()));
	}

	if (m_GroupInstance.GetGroupName().IsEmpty())
		return false;

	if (!IFXGroup::Init())
		return false;

	if (!m_pFX)
		m_pFX = IFXHandleManager::SpawnHandle(this, 0);

	if (!m_pFX)
		return false;

	m_triggerOnlyEffect = true;
	TResource<TFXGroupTemplate> pTemplate = GetGroupTemplate();
	for (int i = 0, count = pTemplate->GetEventMapperCount(); i < count; ++i)
	{
		TFXEventMapper* pMapper = pTemplate->GetEventMapper(i);
		if (pMapper->m_Start.m_nMsg != PEM_TRIGGER)
		{
			m_triggerOnlyEffect = false;
			break;
		}
	}

	if (m_usePlacedWorldToCreateLocalOffset && m_pChildOf)
	{
		if (m_localParentOffset.rl.IsNonZero())
		{
			Warning(WARNING_LevelDesign, "IParticleSynthEffect already has a local offset and 'Use World To Create Offset' is set to true");
		}
		TMatrix4 parentMatrix(m_pChildOf->Mtx_GetWorld());
		TMatrix4 parentMatrixInverse;
		Matrix4Inverse(&parentMatrixInverse, &parentMatrix);
		m_localParentOffset = Mtx_GetWorld() * parentMatrixInverse;
	}

	if (m_localParentOffset != TMatrix4::IDENTITY)
		m_hasLocalParentOffset = true;

	Mtx_SetWorld(Mtx_GetWorld(), true);
	mSound.Init();
	mSound.LinkToObject(GetID());
	return true;
}
// Finds the parent's attachment point, if one is named, and puts the effect in its place.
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
// Adds a trigger label to the debug text, but the labels are swapped and only the editor sets the state.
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
// Follows the parent, and hides an effect that only plays on triggers once it has died out.
void IParticleSynthEffect::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x1073e7a0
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
			m_effectActiveCheckDelay = EFFECT_ACTIVE_CHECK_DELAY;
		}
	}

	IFXGroup::RenderSetup(params);
	TParticleSynthSlayerInterface::SetInstanceAttributes(0);
}
// Moves the effect to its parent, or the parent's attachment point, plus the local offset if any.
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
// Shows the effect, sends it the trigger event and plays its sound.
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


// Shows the effect, sends it the untrigger event and stops its sound.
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
// Loads the chosen particle group and sound in the editor and starts the effect if there is one.
void IParticleSynthEffect::SlayEd_Init() // FUNCTION: SHH 0x1073eaa0
{
	m_GroupInstance.Clear();
	m_loaded = false;
	if (m_fxDataController.GetTrait() == TFXDataController::FX_File)
	{
		TFXFileTrait* pFileTrait = static_cast<TFXFileTrait*>(m_fxDataController.GetData());
		m_GroupInstance.SetGroupName(pFileTrait->GetFXData());
	}
	else
	{
		TFXKeyTrait* pKeyTrait = static_cast<TFXKeyTrait*>(m_fxDataController.GetData());
		TIDString key = pKeyTrait->GetFXData();
		IFXHandleManager::GetSingleton();
		m_GroupInstance.SetGroupName(TString("Effects\\%s", IFXHandleManager::GetStringTable()->GetGroupFilePath(key)));
	}

	if (!m_GroupInstance.GetGroupName().IsEmpty())
	{
		IFXGroup::SlayEd_Init();
		SendEvent(TFXEvent(PEM_CREATION));
		m_loaded = true;
	}

	mSound.Init();
	mSound.LinkToObject(GetID());
}
// Runs the effect in the editor. Returns 2 if it has asked for a redraw since the last tick, else 0.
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
// Notes whether the effect is selected in the editor, and restarts it when it is.
void IParticleSynthEffect::SlayEd_Select(bool selected) // FUNCTION: SHH 0x1073ed40
{
	m_updateDraw = true;
	m_selected = selected;
	if (m_loaded && selected)
	{
		SendEvent(TFXEvent(PEM_CREATION));
	}
}
// Switches the effect in the editor between triggered and untriggered.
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
// Draws the effect's icon, axes and sound in the editor; when selected, also particles and parent link.
void IParticleSynthEffect::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1073ee30
{
	TParticleSynthSlayerInterface::SetInstanceAttributes(&m_instanceAttributes);
	dList.Add(new TInstRenderDataSprite("Particle", 32.0f));
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_all));
	if (m_loaded && m_selected)
	{
		TInstRenderDataLink* pLink = new TInstRenderDataLink(this, m_pChildOf, TRGB(0.5f, 0.8f, 0.2f), true, 1.0f, false);
		pLink->offsetTo = m_localParentOffset.rl;
		dList.Add(pLink);
		IFXGroup::SlayEd_QueryDrawInfo(dList);
	}
	mSound.SlayEd_QueryDrawInfo(dList);
}
// Moves the effect. The first placement is not counted as movement.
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


