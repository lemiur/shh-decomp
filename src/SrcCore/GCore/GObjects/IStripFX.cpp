#include "RenderAPI.h"
#include <StdGlobalResource.h>
#include "IStripFX.h"
#include "InstanceManager.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripInstance.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripTemplate.h"
#include "GO.h"
#include "TFXStripTracer.h"
// include: c:\slayer\pc\slayer\stdglobal








INSTANCE_IMPLEMENT(IStripFX, IEntity) // FUNCTION: SHH 0x1073b240 // FUNCTION: SHH 0x1073b250 // FUNCTION: SHH 0x1073b260 // FUNCTION: SHH 0x1073b270 // FUNCTION: SHH 0x1073b280

// Starts without a strip; the template and instance must be set before Init. It never sleeps.
IStripFX::IStripFX() // FUNCTION: SHH 0x1073b2c0
{

	m_pInstance = 0;
	managerFlags |= MANAGERFLAG_UNK8;
	m_timerGroup = 0x0e;
	Sleep_Allow(false);




}


// Frees the strip and its template.
IStripFX::~IStripFX() // FUNCTION: SHH 0x1073b360
{
	IStripFX::DumpData();
}


// Frees the strip and its template when the object is deleted.
void IStripFX::Event_Delete() // FUNCTION: SHH 0x1073b3c0
{
	Parent::Event_Delete();
	DumpData();
}


// Frees the strip and its template when the object is taken out of the game.
void IStripFX::Object_Remove() // FUNCTION: SHH 0x1073b3f0
{
	Parent::Object_Remove();
	DumpData();
}


// Releases the template and deletes the strip instance. Safe to call more than once.
void IStripFX::DumpData() // FUNCTION: SHH 0x1073b420
{
	if (m_pTemplate.IsPtrValid())
		m_pTemplate.Free(false);
	delete m_pInstance;
	m_pInstance = 0;
}


// Prepares the strip instance from its template. Both must have been set beforehand.
bool IStripFX::Init() // FUNCTION: SHH 0x1073b4c0
{
	if (!Parent::Init())
		return false;

	ASSERTMSG(m_pTemplate.IsPtrValid(), TString("Template was not set before calling IStripFX::Init"));
	ASSERTMSG(m_pInstance, TString("Template was not set before calling IStripFX::Init"));

	return m_pInstance->Init(reinterpret_cast<TResource<TFXTemplate>&>(m_pTemplate));
}


// Advances the strip, using the object's current position.
void IStripFX::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1073b6a0
{
	Parent::Tick(params);

	m_pInstance->Tick(params.elapsed, Mtx_GetWorld());
}


// Draws the strip while it is active, without any extra transform.
void IStripFX::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x1073b6f0
{
	if (m_pInstance)
		m_pInstance->Render(m4Identity, m4Identity, 0.0f);
}



// Triggers the strip effect.
void IStripFX::Trigger() // FUNCTION: SHH 0x1073b740
{
	m_pInstance->Trigger();
}



// Untriggers the strip effect.
void IStripFX::UnTrigger() // FUNCTION: SHH 0x1073b770
{
	m_pInstance->UnTrigger();
}



// Does nothing and returns true; the texture is not loaded ahead of time.
bool IStripFX::PreCache(const char* texturePath, int frames) // FUNCTION: SHH 0x1073b7a0
{
	return true;


























}

// Creates a strip effect from a template but does not add it to the game yet, so that the caller can change it
// first.
IStripFX* IStripFX::SpawnBegin(TResource<TFXStripTemplate>& pTemplate) // FUNCTION: SHH 0x1073b7b0
{
	IStripFX* pStrip = static_cast<IStripFX*>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pStrip->m_pTemplate = pTemplate;
	pStrip->m_pInstance = pTemplate->CreateInstance(pTemplate);
	return pStrip;
}


// Creates a strip effect from a template and adds it to the game. Returns null if that fails.
IStripFX* IStripFX::Spawn(TResource<TFXStripTemplate>& pTemplate) // FUNCTION: SHH 0x1073b810
{
	IStripFX* pStrip = static_cast<IStripFX*>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pStrip->m_pTemplate = pTemplate;
	pStrip->m_pInstance = pTemplate->CreateInstance(pTemplate);
	if (TGO::Object_SpawnEnd(pStrip, 0, m4Identity, true))
		return pStrip;
	return 0;
}

// Creates a strip effect around an instance that the caller made, and adds it to the game. Returns null if that
// fails.
IStripFX* IStripFX::SpawnCustom(TResource<TFXStripTemplate>& pTemplate, TFXStripInstance* pInstance) // FUNCTION: SHH 0x1073b890
{
	IStripFX* pStrip = static_cast<IStripFX*>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pStrip->m_pTemplate = pTemplate;
	pStrip->m_pInstance = pInstance;
	if (TGO::Object_SpawnEnd(pStrip, 0, m4Identity, true))
		return pStrip;
	return 0;
}
// Moves a tracer strip to a new start and end point and restarts it. Asserts on other strips.
void IStripFX::MoveToNewPositions(const TVector& startPos, const TVector& endPos) // FUNCTION: SHH 0x1073b8f0
{
	TFXStripTracer* pTracer = rtti_cast<TFXStripTracer>(m_pInstance);
	ASSERT(pTracer); if (!pTracer) return;

	ASSERT(pTracer->m_tracerProps.IsPtrValid()); if (!pTracer->m_tracerProps.IsPtrValid()) return;

	pTracer->m_tracerProps->m_startPos = startPos;
	pTracer->m_tracerProps->m_endPos = endPos;
	pTracer->Reset();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1073bce0 ??_EIStripFX@@UAEPAXI@Z
// FUNCTION: SHH 0x1073c4e0 ??_G?$TScriptDefTemplate@UIStripFX@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1073c190 ?CreateInstance@?$TScriptDefTemplate@UIStripFX@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1073c310 ?GetTypeInfo@?$TScriptDefTemplate@UIStripFX@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1073c340 ?CreateDefaultInstance@?$TScriptDefTemplate@UIStripFX@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1073bd20 ??C?$TResource@UTFXStripTemplate@@@@QAEPAUTFXStripTemplate@@XZ


// FUNCTION: SHH 0x1073be80 ?Free@?$TResource@UTFXStripTemplate@@@@QAE_N_N@Z

// FUNCTION: SHH 0x1073c120 ??$rtti_cast@UTFXStripTracer@@@@YAPAUTFXStripTracer@@PAUTRTTI@@@Z
