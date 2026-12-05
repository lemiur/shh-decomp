// include: c:\slayer\pc\slayer\stdglobal
#include "StdGlobalResource.h"
#include "IGroundFogControl.h"
#include "InstanceManager.h"
#include "GO.h"
#include "IMesh.h"
INSTANCE_IMPLEMENT(IGroundFogControl, IEntity) // FUNCTION: SHH 0x1029c4d0 // FUNCTION: SHH 0x1029c4e0 // FUNCTION: SHH 0x1029c4f0 // FUNCTION: SHH 0x1029c500 // FUNCTION: SHH 0x1029c510































IGroundFogControl::IGroundFogControl() // FUNCTION: SHH 0x1029c550
	: m_pRndMeshStatic(0), m_pFogObject(0), m_pObjectToCenterOn(0),
	  m_FogHoleDelayTime(1.0f), m_FogHoleDelayTimer(0.0f), m_ForwardTime(15.0f), m_ReverseTime(15.0f),
	  m_Timer(0.0f), m_StartHeight(50.0f), m_EndHeight(0.0f), m_StartSize(1000.0f), m_EndSize(0.0f),
	  m_FadeTimer(0.0f), m_FadeInTime(0.5f), m_StartAlpha(0.0f), m_EndAlpha(1.0f),
	  m_IsReversed(false), m_IsFading(false), m_StartOff(false), m_EndOff(false)
{}

IGroundFogControl::~IGroundFogControl() // FUNCTION: SHH 0x1029c730
{
}





// void IGroundFogControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x1029c790 // Needs the editor render-data construction.
// {




// }





// void IGroundFogControl::Prop_Serialize() // STUB: SHH 0x1029c910 // Needs the fog property schema and template calls.
// {































// }





bool IGroundFogControl::Init() // FUNCTION: SHH 0x1029cdf0
{
	if (!IEntity::Init())
		return false;

	if (!m_pObjectToCenterOn)
		m_pObjectToCenterOn = TGO::GetPlayer();

	return true;
}





// void IGroundFogControl::InitInLevel() // STUB: SHH 0x1029ce80 // Needs the fog model resource setup.
// {





















































// }





// void IGroundFogControl::Tick(const TGTickParams& params) // STUB: SHH 0x1029d290 // Needs the fog transform, timing and renderer helpers.
// {

































































































// }





// void IGroundFogControl::Trigger() // STUB: SHH 0x1029dac0 // Needs fog trigger setup and render hint emission.
// {





















// }





void IGroundFogControl::UnTrigger() // FUNCTION: SHH 0x1029dc60
{
	IEntity::UnTrigger();

	m_FogHoleDelayTimer = m_FogHoleDelayTime + m_ReverseTime;
	m_FadeTimer = 0.0f;
	m_Timer = 0.0f;

	m_IsReversed = true;
	m_IsFading = false;


	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1029e410 ??_EIGroundFogControl@@UAEPAXI@Z
// STUB: SHH 0x1029e930 ??_GTRndVisualHint_GroundFogHole@@UAEPAXI@Z
// FUNCTION: SHH 0x1029eed0 ??_E?$TScriptDefTemplate@UIGroundFogControl@@@@UAEPAXI@Z

// STUB: SHH 0x1029e450 ?GetMesh@TRndModel@@QBEPAUTRndMeshStatic@@G@Z // Needs the model getter emitter.
// STUB: SHH 0x1029e660 ?VisualHint_GroundFogHole@TRndRenderable@@QAEXMMMMMABU?$TResource@UTRndMaterial@@@@@Z // Needs the renderer helper and visual hint type.
// STUB: SHH 0x1029e770 ?Duplicate@TRndVisualHint_GroundFogHole@@MAEPAUTRndVisualHint@@XZ // Needs TRndVisualHint_GroundFogHole.
// STUB: SHH 0x1029e810 ??0TRndVisualHint_GroundFogHole@@QAE@PAU0@@Z // Needs TRndVisualHint_GroundFogHole.
// STUB: SHH 0x1029e920 ??3TRndVisualHint_GroundFogHole@@SAXPAX@Z // Needs TRndVisualHint_GroundFogHole.
// FUNCTION: SHH 0x1029e960 ??D?$TResource@UTRndModel@@@@QAEAAUTRndModel@@XZ
template TRndModel& TResource<TRndModel>::operator*();
// FUNCTION: SHH 0x1029ea10 ??D?$TResource@UTRndWorld@@@@QAEAAUTRndWorld@@XZ
struct TRndWorld;
template TRndWorld& TResource<TRndWorld>::operator*();
// FUNCTION: SHH 0x1029eac0 ??$Prop_AddInstPtr@UIMesh@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIMesh@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IMesh>(const char*, IInstancePtr<IMesh>&, unsigned short);
// FUNCTION: SHH 0x1029eb80 ?CreateInstance@?$TScriptDefTemplate@UIGroundFogControl@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IGroundFogControl>::CreateInstance();
// FUNCTION: SHH 0x1029ed00 ?GetTypeInfo@?$TScriptDefTemplate@UIGroundFogControl@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IGroundFogControl>::GetTypeInfo();
// FUNCTION: SHH 0x1029ed30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIGroundFogControl@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IGroundFogControl>::CreateDefaultInstance();
