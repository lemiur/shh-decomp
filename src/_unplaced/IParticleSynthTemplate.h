#ifndef IPARTICLESYNTHTEMPLATE_H
#define IPARTICLESYNTHTEMPLATE_H

#include "IGroupEntity.h"
#include "TInstRenderDataPrim.h"
#include "../Slayer/Engine/eGraphics/particles/FXParticleInstance.h"
// Editor draw entry for one particle effect. It only points to the effect and does not own it.
struct TInstRenderDataParticleSynth : public TInstRenderData
{
	RTTI_DECLARE(TInstRenderDataParticleSynth, TInstRenderData) // FUNCTION: SHH 0x10741a20 // FUNCTION: SHH 0x10741a50 // FUNCTION: SHH 0x10741ad0 // FUNCTION: SHH 0x10741b00 // The original-unit byte and referent check is pending.

	TInstRenderDataParticleSynth(TFXParticleInstance* pParticleInstance) : TInstRenderData(RENDER_DEFAULT)
	{
		m_pParticleInstance = pParticleInstance;
	}
	TInstRenderDataParticleSynth(TFXParticleInstance* pParticleInstance, TString& strLoad);
	virtual ~TInstRenderDataParticleSynth() {}

	TFXParticleInstance* m_pParticleInstance;
	TString m_strLoad;
};
// Entity with its own particle effect. The game ticks it but draws nothing; the editor can draw it if enabled.
struct IParticleSynthTemplate : public IGroupEntity
{
	INSTANCE_DECLARE(IParticleSynthTemplate, IGroupEntity, false) // FUNCTION: SHH 0x10741830 // FUNCTION: SHH 0x10741860 // FUNCTION: SHH 0x10741900 // FUNCTION: SHH 0x10741930 // FUNCTION: SHH 0x10741950

	IParticleSynthTemplate();
	virtual ~IParticleSynthTemplate();
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void SlayEd_Init();
	virtual int SlayEd_Tick(float elapsed);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	// Returns the entity's own template, the one its effect is made from.
	virtual TFXParticleTemplate* GetTemplate() { return &m_template; } // FUNCTION: SHH 0x10741960
	virtual TFXParticleInstance* GetParticleInstance() { return &m_instance; } // FUNCTION: SHH 0x10741980
	virtual void RenderSetup(const TGTickParams& params, unsigned short renderList);
	virtual void Render();
	virtual void Enable(bool enabled) { m_bEnabled = enabled; } // FUNCTION: SHH 0x107419a0
	virtual bool IsEnabled() { return m_bEnabled; } // FUNCTION: SHH 0x107419c0
	virtual void SetEnabled(bool enabled);

protected:
	int DoTick(float elapsed);

private:
	TFXParticleTemplate m_template;
	TResource<TFXParticleTemplate> m_templateResource;
	TFXParticleInstance m_instance;
	bool m_bEnabled;
};
// Instance with a definition that is kept persistent. It holds a particle template but does not use it.
struct IParticleSynthSystemParams : public IInstance
{
	INSTANCE_DECLARE(IParticleSynthSystemParams, IInstance, true) // FUNCTION: SHH 0x10741bb0 // FUNCTION: SHH 0x10741be0 // FUNCTION: SHH 0x10741c60 // FUNCTION: SHH 0x10741c90 // FUNCTION: SHH 0x10741cb0

	IParticleSynthSystemParams();
	virtual ~IParticleSynthSystemParams();
	virtual void Prop_Serialize();

private:
	TFXParticleTemplate m_template;
};

#endif
