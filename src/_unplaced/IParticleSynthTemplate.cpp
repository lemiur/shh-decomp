#include "IParticleSynthTemplate.h"
#include "InstanceManager.h"
#include "GOTypes.h"
#include "../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "../Slayer/StdGlobal/StdGlobalParams.h"

INSTANCE_IMPLEMENT(IParticleSynthTemplate, IGroupEntity) // FUNCTION: SHH 0x10740ef0 // FUNCTION: SHH 0x10740f00 // FUNCTION: SHH 0x10740f10 // FUNCTION: SHH 0x10740f20 // FUNCTION: SHH 0x10740f30

void IParticleSynthTemplate::Prop_Serialize() // FUNCTION: SHH 0x10740f70
{
	IGroupEntity::Prop_Serialize();
}

IParticleSynthTemplate::IParticleSynthTemplate() // STUB: SHH 0x10740f90 // The member constructor exception unwind funclet uses a different stack slot.
{
	managerFlags |= MANAGERFLAG_UNK8 | 0x80000;
	managerSortOrder = 5;
	m_renderClassify = 12;
	m_timerGroup = 13;
	m_bEnabled = false;

	m_templateResource.Allocate(&m_template, RESOURCETYPE_PARTICLE_TEMPLATE);
}

IParticleSynthTemplate::~IParticleSynthTemplate() // STUB: SHH 0x10741070 // The emitter update and member exception cleanup still generate different code.
{
	m_instance.UpdateEmitter(TResource<TFXParticleTemplate>::Null);
	m_templateResource.Free(true);
}

bool IParticleSynthTemplate::Init() // FUNCTION: SHH 0x10741110 // The original-unit byte and referent check is pending.
{
	if (IGroupEntity::Init())
	{
		m_instance.Init(reinterpret_cast<TResource<TFXTemplate>&>(m_templateResource));
		return true;
	}
	return false;
}

void IParticleSynthTemplate::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10741160 // The original-unit byte and referent check is pending.
{
	if (!IStandard->base.pIF->pDynamicParams->conRenderOptions.particleSynth)
	{
		return;
	}
	IGroupEntity::Tick(params);
	DoTick(params.elapsed);
}

void IParticleSynthTemplate::RenderSetup(const TGTickParams&, unsigned short renderList) // STUB: SHH 0x107411b0 // Recover the renderer and page-list temporaries around the particle interface call.
{
	TFXParticleInstance* pInstance = GetParticleInstance();
	TParticleSynthInterface* pRenderer = TParticleSynthInterface::GetInterface();
	TMatrix4 tmCamera(true);
	TParticlePage* pPage = pInstance->GetParticleList();
	pRenderer->Render(pPage, *pInstance->GetRenderAttribs(EPL_Main), 0, tmCamera, Mtx_GetWorld(), renderList, false);
}

void IParticleSynthTemplate::SlayEd_Init() // FUNCTION: SHH 0x10741250 // The original-unit byte and referent check is pending.
{
	if (TParticleSynthInterface::GetInterface())
	{
		m_template.PreCache();
		m_instance.Init(reinterpret_cast<TResource<TFXTemplate>&>(m_templateResource));
	}
}

int IParticleSynthTemplate::SlayEd_Tick(float elapsed) // FUNCTION: SHH 0x107412b0 // The original-unit byte and referent check is pending.
{
	IGroupEntity::SlayEd_Tick(elapsed);
	if (m_bEnabled)
	{
		DoTick(elapsed);
	}
	return 2;
}

void IParticleSynthTemplate::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x107412f0 // Verify the render-data constructor, allocation unwind, and vtable.
{
	if (m_bEnabled)
	{
		dList.Add(new TInstRenderDataParticleSynth(&m_instance));
	}
	IGroupEntity::SlayEd_QueryDrawInfo(dList);
}

void IParticleSynthTemplate::Render() // FUNCTION: SHH 0x107413d0
{
}

int IParticleSynthTemplate::DoTick(float elapsed) // STUB: SHH 0x107413e0 // Recover the out-of-line vector subtraction and the world-matrix temporary.
{
	int result = 0;
	// The PC build constructs a world-matrix copy before the pre-process hook.
	TMatrix4 tmWorld(Mtx_GetWorld());
	Tick_PreProcess();
	m_instance.Tick(elapsed, Mtx_GetWorld(), Mtx_GetLastWorld().GetTranslation() - Mtx_GetWorld().GetTranslation(),
		GetMovementNorm(), IsPositionDirty());
	Tick_PostProcess();
	return result;
}

void IParticleSynthTemplate::SetEnabled(bool enabled) // FUNCTION: SHH 0x107414b0
{
	m_bEnabled = enabled;
}

INSTANCE_IMPLEMENT(IParticleSynthSystemParams, IInstance) // FUNCTION: SHH 0x107414d0 // FUNCTION: SHH 0x107414e0 // FUNCTION: SHH 0x107414f0 // FUNCTION: SHH 0x10741500 // FUNCTION: SHH 0x10741510

IParticleSynthSystemParams::IParticleSynthSystemParams() // FUNCTION: SHH 0x10741550
{
	GetScriptDef()->SetPersistent(true);
}

IParticleSynthSystemParams::~IParticleSynthSystemParams() // STUB: SHH 0x107415d0 // Retail retains initialization of a destructor local whose source is unresolved.
{
}

void IParticleSynthSystemParams::Prop_Serialize() // FUNCTION: SHH 0x10741640
{
	IInstance::Prop_Serialize();
}

// STUB: SHH 0x10741d00 (no PDB evidence: ?Allocate@?$TResource@UTFXParticleTemplate@@@@QAE_NPAUTFXParticleTemplate@@W4RESOURCETYPE@@@Z)
// STUB: SHH 0x10741e40 (no PDB evidence: ?Free@?$TResource@UTFXParticleTemplate@@@@QAE_N_N@Z)
// FUNCTION: SHH 0x107420e0 ?CreateInstance@?$TScriptDefTemplate@UIParticleSynthTemplate@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10742260 ?GetTypeInfo@?$TScriptDefTemplate@UIParticleSynthTemplate@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10742290 ?CreateDefaultInstance@?$TScriptDefTemplate@UIParticleSynthTemplate@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10742480 ?CreateInstance@?$TScriptDefTemplate@UIParticleSynthSystemParams@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10742600 ?GetTypeInfo@?$TScriptDefTemplate@UIParticleSynthSystemParams@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10742630 ?CreateDefaultInstance@?$TScriptDefTemplate@UIParticleSynthSystemParams@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x107419e0 ??_EIParticleSynthTemplate@@UAEPAXI@Z
// FUNCTION: SHH 0x10741b20 ??_ETInstRenderDataParticleSynth@@UAEPAXI@Z
// FUNCTION: SHH 0x10741cc0 ??_GIParticleSynthSystemParams@@UAEPAXI@Z
// FUNCTION: SHH 0x10742430 ??_G?$TScriptDefTemplate@UIParticleSynthTemplate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107427d0 ??_G?$TScriptDefTemplate@UIParticleSynthSystemParams@@@@UAEPAXI@Z
