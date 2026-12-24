#include "RenderAPI.h"
#include "IParticleSynthTemplate.h"
#include "InstanceManager.h"
#include "GOTypes.h"
#include "../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "../Slayer/StdGlobal/StdGlobalParams.h"
INSTANCE_IMPLEMENT(IParticleSynthTemplate, IGroupEntity) // FUNCTION: SHH 0x10740ef0 // FUNCTION: SHH 0x10740f00 // FUNCTION: SHH 0x10740f10 // FUNCTION: SHH 0x10740f20 // FUNCTION: SHH 0x10740f30
// Exposes no settings of its own, only those of the group entity.
void IParticleSynthTemplate::Prop_Serialize() // FUNCTION: SHH 0x10740f70
{
	IGroupEntity::Prop_Serialize();
}
// Starts disabled, and wraps the built-in particle template in a resource that the effect can use.
IParticleSynthTemplate::IParticleSynthTemplate() // FUNCTION: SHH 0x10740f90
{
	managerFlags |= MANAGERFLAG_UNK8 | 0x80000;
	managerSortOrder = 5;
	m_renderClassify = 12;
	m_timerGroup = 13;
	m_bEnabled = false;

	m_templateResource.Allocate(&m_template, RESOURCETYPE_PARTICLE_TEMPLATE);
}
// Detaches the effect from its emitter, then frees the template resource.
IParticleSynthTemplate::~IParticleSynthTemplate() // FUNCTION: SHH 0x10741070
{
	m_instance.UpdateEmitter(TResource<TFXParticleTemplate>::Null);
	m_templateResource.Free(true);
}
// Connects the effect to its template. Returns false if the base initialization fails.
bool IParticleSynthTemplate::Init() // FUNCTION: SHH 0x10741110 // The original-unit byte and referent check is pending.
{
	if (IGroupEntity::Init())
	{
		m_instance.Init(reinterpret_cast<TResource<TFXTemplate>&>(m_templateResource));
		return true;
	}
	return false;
}
// Advances the particles each frame. Does nothing while the particleSynth render option is off.
void IParticleSynthTemplate::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10741160 // The original-unit byte and referent check is pending.
{
	if (!IStandard->base.pIF->pDynamicParams->conRenderOptions.particleSynth)
	{
		return;
	}
	IGroupEntity::Tick(params);
	DoTick(params.elapsed);
}
// Meant to submit the particles to the render list, but Render() for particle pages is empty: nothing is drawn.
void IParticleSynthTemplate::RenderSetup(const TGTickParams&, unsigned short renderList) // FUNCTION: SHH 0x107411b0
{
	TFXParticleInstance* pInstance = GetParticleInstance();
	TParticleSynthInterface::GetInterface()->Render(pInstance->GetParticleList(),
		*pInstance->GetRenderAttribs(EPL_Main), 0, TMatrix4(true), Mtx_GetWorld(), renderList, false);
}


// Prepares the effect for display in the editor. Does nothing if there is no particle system interface.
void IParticleSynthTemplate::SlayEd_Init() // FUNCTION: SHH 0x10741250 // The original-unit byte and referent check is pending.
{
	if (TParticleSynthInterface::GetInterface())
	{
		m_template.PreCache();
		m_instance.Init(reinterpret_cast<TResource<TFXTemplate>&>(m_templateResource));
	}
}
// Advances the particles in the editor, but only while the preview is enabled. Always returns 2.
int IParticleSynthTemplate::SlayEd_Tick(float elapsed) // FUNCTION: SHH 0x107412b0 // The original-unit byte and referent check is pending.
{
	IGroupEntity::SlayEd_Tick(elapsed);
	if (m_bEnabled)
	{
		DoTick(elapsed);
	}
	return 2;
}
// Adds the particle effect to the editor's draw list while the preview is enabled.
void IParticleSynthTemplate::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x107412f0 // Verify the render-data constructor, allocation unwind, and vtable.
{
	if (m_bEnabled)
	{
		dList.Add(new TInstRenderDataParticleSynth(&m_instance));
	}
	IGroupEntity::SlayEd_QueryDrawInfo(dList);
}
// Does nothing. RenderSetup() does not get the particles drawn either.
void IParticleSynthTemplate::Render() // FUNCTION: SHH 0x107413d0
{
}
// Advances the effect at the entity's position, but passes its last movement reversed. Always returns 0.
int IParticleSynthTemplate::DoTick(float elapsed) // FUNCTION: SHH 0x107413e0
{
	int result = 0;
	// The PC build constructs a world-matrix copy before the pre-process hook.
	TMatrix4 tmWorld(Mtx_GetWorld());
	Tick_PreProcess();
	m_instance.Tick(elapsed, Mtx_GetWorld(), Mtx_GetLastWorld().rl - Mtx_GetWorld().rl,
		GetMovementNorm(), IsPositionDirty());
	Tick_PostProcess();
	return result;
}
// Turns the editor preview on or off. In the game, Tick and RenderSetup do not check this.
void IParticleSynthTemplate::SetEnabled(bool enabled) // FUNCTION: SHH 0x107414b0
{
	m_bEnabled = enabled;
}

INSTANCE_IMPLEMENT(IParticleSynthSystemParams, IInstance) // FUNCTION: SHH 0x107414d0 // FUNCTION: SHH 0x107414e0 // FUNCTION: SHH 0x107414f0 // FUNCTION: SHH 0x10741500 // FUNCTION: SHH 0x10741510
// Marks its definition as persistent.
IParticleSynthSystemParams::IParticleSynthSystemParams() // FUNCTION: SHH 0x10741550
{
	GetScriptDef()->SetPersistent(true);
}
// Nothing to release beyond the members.
IParticleSynthSystemParams::~IParticleSynthSystemParams() // FUNCTION: SHH 0x107415d0
{
	// Original debug-breakpoint quirk retained in retail PC build.
	int debugBreak = 0;
	debugBreak++;
}
// Exposes no settings of its own, only those of the base instance.
void IParticleSynthSystemParams::Prop_Serialize() // FUNCTION: SHH 0x10741640
{
	IInstance::Prop_Serialize();
}

// FUNCTION: SHH 0x10741d00 (no PDB evidence: ?Allocate@?$TResource@UTFXParticleTemplate@@@@QAE_NPAUTFXParticleTemplate@@W4RESOURCETYPE@@@Z)
// FUNCTION: SHH 0x10741e40 (no PDB evidence: ?Free@?$TResource@UTFXParticleTemplate@@@@QAE_N_N@Z)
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
