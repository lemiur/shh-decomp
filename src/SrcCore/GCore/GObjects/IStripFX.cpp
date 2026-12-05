#include <StdGlobalResource.h>
#include "IStripFX.h"
#include "InstanceManager.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripInstance.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripTemplate.h"
#include "GO.h"
#include "TFXStripTracer.h"
// include: c:\slayer\pc\slayer\stdglobal









INSTANCE_IMPLEMENT(IStripFX, IEntity) // FUNCTION: SHH 0x1073b240 // FUNCTION: SHH 0x1073b250 // FUNCTION: SHH 0x1073b260 // FUNCTION: SHH 0x1073b270 // FUNCTION: SHH 0x1073b280


IStripFX::IStripFX() // FUNCTION: SHH 0x1073b2c0
{

	m_pInstance = 0;
	managerFlags |= MANAGERFLAG_UNK8;
	m_timerGroup = 0x0e;
	Sleep_Allow(false);




}



IStripFX::~IStripFX() // FUNCTION: SHH 0x1073b360
{
	IStripFX::DumpData();
}



void IStripFX::Event_Delete() // FUNCTION: SHH 0x1073b3c0
{
	Parent::Event_Delete();
	DumpData();
}



void IStripFX::Object_Remove() // FUNCTION: SHH 0x1073b3f0
{
	Parent::Object_Remove();
	DumpData();
}



void IStripFX::DumpData() // FUNCTION: SHH 0x1073b420
{
	if (m_pTemplate.IsPtrValid())
		m_pTemplate.Free(false);
	delete m_pInstance;
	m_pInstance = 0;
}



bool IStripFX::Init() // FUNCTION: SHH 0x1073b4c0
{
	if (!Parent::Init())
		return false;

	ASSERTMSG(m_pTemplate.IsPtrValid(), TString("Template was not set before calling IStripFX::Init"));
	ASSERTMSG(m_pInstance, TString("Template was not set before calling IStripFX::Init"));

	return m_pInstance->Init(reinterpret_cast<TResource<TFXTemplate>&>(m_pTemplate));
}



void IStripFX::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1073b6a0
{
	Parent::Tick(params);

	m_pInstance->Tick(params.elapsed, Mtx_GetWorld());
}



void IStripFX::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x1073b6f0
{
	if (m_pInstance)
		m_pInstance->Render(m4Identity, m4Identity, 0.0f);
}




void IStripFX::Trigger() // FUNCTION: SHH 0x1073b740
{
	m_pInstance->Trigger();
}




void IStripFX::UnTrigger() // FUNCTION: SHH 0x1073b770
{
	m_pInstance->UnTrigger();
}




bool IStripFX::PreCache(const char* texturePath, int frames) // FUNCTION: SHH 0x1073b7a0
{
	return true;


























}



IStripFX* IStripFX::SpawnBegin(TResource<TFXStripTemplate>& pTemplate) // FUNCTION: SHH 0x1073b7b0
{
	IStripFX* pStrip = static_cast<IStripFX*>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pStrip->m_pTemplate = pTemplate;
	pStrip->m_pInstance = pTemplate->CreateInstance(pTemplate);
	return pStrip;
}



IStripFX* IStripFX::Spawn(TResource<TFXStripTemplate>& pTemplate) // FUNCTION: SHH 0x1073b810
{
	IStripFX* pStrip = static_cast<IStripFX*>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pStrip->m_pTemplate = pTemplate;
	pStrip->m_pInstance = pTemplate->CreateInstance(pTemplate);
	if (TGO::Object_SpawnEnd(pStrip, 0, m4Identity, true))
		return pStrip;
	return 0;
}



IStripFX* IStripFX::SpawnCustom(TResource<TFXStripTemplate>& pTemplate, TFXStripInstance* pInstance) // FUNCTION: SHH 0x1073b890
{
	IStripFX* pStrip = static_cast<IStripFX*>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pStrip->m_pTemplate = pTemplate;
	pStrip->m_pInstance = pInstance;
	if (TGO::Object_SpawnEnd(pStrip, 0, m4Identity, true))
		return pStrip;
	return 0;
}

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
template TFXStripTemplate* TResource<TFXStripTemplate>::operator->();

// FUNCTION: SHH 0x1073be80 ?Free@?$TResource@UTFXStripTemplate@@@@QAE_N_N@Z
template bool TResource<TFXStripTemplate>::Free(bool);
// FUNCTION: SHH 0x1073c120 ??$rtti_cast@UTFXStripTracer@@@@YAPAUTFXStripTracer@@PAUTRTTI@@@Z
