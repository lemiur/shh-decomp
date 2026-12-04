#include "SHV_IWaterRippleTrigger.h"
#include "TProperty.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "StdRTTI.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/IFXHandleManager.h"
#include "StdMemory.h"
#include "../../Slayer/Engine/eGraphics/material/RndTextureProcedureList.h"
#include "../../Slayer/Engine/eGraphics/material/RndTextureProcedureManager.h"
#include "../../Slayer/Engine/eGraphics/material/RndTextureProcedure_DynamicWater.h"
#include <math.h>
#include "../../SrcCore/GHavokPhysics/HavokCollisionSystem.h"
struct TWaterRippleParticleData;
struct TRTTI;

INSTANCE_IMPLEMENT(IWaterRippleTrigger, ITrigger) // FUNCTION: SHH 0x10e3bbb0 // FUNCTION: SHH 0x10e3bbc0 // FUNCTION: SHH 0x10e3bbd0 // FUNCTION: SHH 0x10e3bbe0 // FUNCTION: SHH 0x10e3bbf0
INSTANCE_IMPLEMENT(IWaterRipplePoint, IPoint) // FUNCTION: SHH 0x10e3bc30 // FUNCTION: SHH 0x10e3bc40 // FUNCTION: SHH 0x10e3bc50 // FUNCTION: SHH 0x10e3bc60 // FUNCTION: SHH 0x10e3bc70

// FUNCTION: SHH 0x10e410b0 ??0?$TArray@UTWaterRippleCharacterData@@@@QAE@XZ
template TArray<TWaterRippleCharacterData>::TArray();
// FUNCTION: SHH 0x10e41130 ??1?$TArray@UTWaterRippleCharacterData@@@@UAE@XZ
template TArray<TWaterRippleCharacterData>::~TArray();
// FUNCTION: SHH 0x10e41260 ?OnHeapSwitch@?$TArray@UTWaterRippleCharacterData@@@@UAEXXZ
template void TArray<TWaterRippleCharacterData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e412a0 ?OnHeapReset@?$TArray@UTWaterRippleCharacterData@@@@UAEXXZ
template void TArray<TWaterRippleCharacterData>::OnHeapReset();
// FUNCTION: SHH 0x10e413a0 ?Add@?$TArray@UTWaterRippleCharacterData@@@@QAEHABUTWaterRippleCharacterData@@@Z
template int TArray<TWaterRippleCharacterData>::Add(TWaterRippleCharacterData const&);
// FUNCTION: SHH 0x10e41670 ?Remove@?$TArray@UTWaterRippleCharacterData@@@@QAE_NH@Z
template bool TArray<TWaterRippleCharacterData>::Remove(int);
// FUNCTION: SHH 0x10e416e0 ??$rtti_cast@UIWaterRipplePoint@@@@YAPAUIWaterRipplePoint@@PAUTRTTI@@@Z
template IWaterRipplePoint* rtti_cast<IWaterRipplePoint>(TRTTI*);
// FUNCTION: SHH 0x10e41a10 ?At@?$TArray@UTWaterRippleCharacterData@@@@QAEAAUTWaterRippleCharacterData@@H@Z
template TWaterRippleCharacterData& TArray<TWaterRippleCharacterData>::At(int);
// FUNCTION: SHH 0x10e41b00 ?At@?$TArray@UTWaterRippleCharacterData@@@@QBEABUTWaterRippleCharacterData@@H@Z
template TWaterRippleCharacterData const& TArray<TWaterRippleCharacterData>::At(int)const ;
// FUNCTION: SHH 0x10e41bf0 ?Erase@?$TArray@UTWaterRippleCharacterData@@@@QAEXPAUTWaterRippleCharacterData@@0@Z
template void TArray<TWaterRippleCharacterData>::Erase(TWaterRippleCharacterData*, TWaterRippleCharacterData*);
// FUNCTION: SHH 0x10e41d30 ?Expand@?$TArray@UTWaterRippleCharacterData@@@@AAEXH@Z
template void TArray<TWaterRippleCharacterData>::Expand(int);
// FUNCTION: SHH 0x10e41dd0 ?MoveToNewBuffer@?$TArray@UTWaterRippleCharacterData@@@@AAEXXZ
template void TArray<TWaterRippleCharacterData>::MoveToNewBuffer();
// STUB: SHH 0x10e43180 ?SetAllocLength@?$TArray@UTWaterRippleCharacterData@@@@QAEXH@Z
template void TArray<TWaterRippleCharacterData>::SetAllocLength(int);
// FUNCTION: SHH 0x10e432e0 ?Allocate@?$TArray@UTWaterRippleCharacterData@@@@CAPAUTWaterRippleCharacterData@@H@Z
template TWaterRippleCharacterData* TArray<TWaterRippleCharacterData>::Allocate(int);
// FUNCTION: SHH 0x10e43b30 ?CreateInstance@?$TScriptDefTemplate@UIWaterRippleTrigger@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IWaterRippleTrigger>::CreateInstance();
// FUNCTION: SHH 0x10e43cb0 ?GetTypeInfo@?$TScriptDefTemplate@UIWaterRippleTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IWaterRippleTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10e43ce0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIWaterRippleTrigger@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IWaterRippleTrigger>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e43ed0 ?CreateInstance@?$TScriptDefTemplate@UIWaterRipplePoint@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IWaterRipplePoint>::CreateInstance();
// FUNCTION: SHH 0x10e44050 ?GetTypeInfo@?$TScriptDefTemplate@UIWaterRipplePoint@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IWaterRipplePoint>::GetTypeInfo();
// FUNCTION: SHH 0x10e44080 ?CreateDefaultInstance@?$TScriptDefTemplate@UIWaterRipplePoint@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IWaterRipplePoint>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e41790 ??_E?$TArray@UTWaterRippleCharacterData@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10e40e20 ??0?$TArray@UTWaterRippleParticleData@@@@QAE@XZ
template TArray<TWaterRippleParticleData>::TArray();
// FUNCTION: SHH 0x10e40ea0 ??1?$TArray@UTWaterRippleParticleData@@@@UAE@XZ
template TArray<TWaterRippleParticleData>::~TArray();
// FUNCTION: SHH 0x10e40fa0 ?OnHeapSwitch@?$TArray@UTWaterRippleParticleData@@@@UAEXXZ
template void TArray<TWaterRippleParticleData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e40fe0 ?OnHeapReset@?$TArray@UTWaterRippleParticleData@@@@UAEXXZ
template void TArray<TWaterRippleParticleData>::OnHeapReset();
// FUNCTION: SHH 0x10e417d0 ?At@?$TArray@UTWaterRippleParticleData@@@@QAEAAUTWaterRippleParticleData@@H@Z
template TWaterRippleParticleData& TArray<TWaterRippleParticleData>::At(int);
// FUNCTION: SHH 0x10e418c0 ?At@?$TArray@UTWaterRippleParticleData@@@@QBEABUTWaterRippleParticleData@@H@Z
template TWaterRippleParticleData const& TArray<TWaterRippleParticleData>::At(int)const ;
// FUNCTION: SHH 0x10e419b0 ??$Destroy@PAUTWaterRippleParticleData@@@opt@@YAXPAUTWaterRippleParticleData@@0@Z
template void opt::Destroy<TWaterRippleParticleData*>(TWaterRippleParticleData*, TWaterRippleParticleData*);
// FUNCTION: SHH 0x10e421b0 ??1?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAE@XZ
// FUNCTION: SHH 0x10e421d0 ?GetTypeInfo@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e42200 ?IsTypeOf@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e42280 ?GetParentTypeInfo@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e422b0 ?GetTypeName@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAEPBDXZ
// FUNCTION: SHH 0x10e422d0 ?NewProperty@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10e423b0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBEPAXQAXF@Z
// FUNCTION: SHH 0x10e423e0 ?GetValue@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBEPAUTWaterRippleParticleData@@QAXF@Z
// FUNCTION: SHH 0x10e42480 ?SetValue@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAEXPAXABQAUTWaterRippleParticleData@@F@Z
// FUNCTION: SHH 0x10e42590 ?SerializeList@?$TProperty_GroupList@UTWaterRippleParticleData@@@@MAEXAAUTArchive@@PAX1@Z
// FUNCTION: SHH 0x10e426c0 ?SerializeItem@?$TProperty_GroupList@UTWaterRippleParticleData@@@@MAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x10e42720 ?ConstrainItem@?$TProperty_GroupList@UTWaterRippleParticleData@@@@MAEXPAXF@Z
// FUNCTION: SHH 0x10e42c80 ??_E?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAEPAXI@Z
template struct TProperty_GroupList<TWaterRippleParticleData>;
// FUNCTION: SHH 0x10e42760 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10e42810 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
// FUNCTION: SHH 0x10e428d0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
// FUNCTION: SHH 0x10e42910 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
// FUNCTION: SHH 0x10e42950 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
// FUNCTION: SHH 0x10e429b0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x10e42a30 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x10e42ae0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTWaterRippleParticleData@@@@QAX@Z
// FUNCTION: SHH 0x10e42b40 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTWaterRippleParticleData@@QAXF@Z
// FUNCTION: SHH 0x10e42c00 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x10e42cc0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
template struct TPropertyTemplateBase<TProperty_GroupList<TWaterRippleParticleData>, TWaterRippleParticleData, TProperty_GroupInterface, TWaterRippleParticleData*>;
// FUNCTION: SHH 0x10e433a0 ??$rtti_cast@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@@@YAPAU?$TProperty_GroupList@UTWaterRippleParticleData@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TWaterRippleParticleData>* rtti_cast<TProperty_GroupList<TWaterRippleParticleData> >(TRTTI*);
// FUNCTION: SHH 0x10e42d00 ?SetLength@?$TArray@UTWaterRippleParticleData@@@@QAEXHABUTWaterRippleParticleData@@@Z
template void TArray<TWaterRippleParticleData>::SetLength(int, TWaterRippleParticleData const&);
// FUNCTION: SHH 0x10e42e90 ?Add@?$TArray@UTWaterRippleParticleData@@@@QAEHABUTWaterRippleParticleData@@@Z
template int TArray<TWaterRippleParticleData>::Add(TWaterRippleParticleData const&);
// FUNCTION: SHH 0x10e43110 ?Remove@?$TArray@UTWaterRippleParticleData@@@@QAE_NH@Z
template bool TArray<TWaterRippleParticleData>::Remove(int);
// FUNCTION: SHH 0x10e43410 ?Erase@?$TArray@UTWaterRippleParticleData@@@@QAEXPAUTWaterRippleParticleData@@0@Z
template void TArray<TWaterRippleParticleData>::Erase(TWaterRippleParticleData*, TWaterRippleParticleData*);
// FUNCTION: SHH 0x10e43520 ?Expand@?$TArray@UTWaterRippleParticleData@@@@AAEXH@Z
template void TArray<TWaterRippleParticleData>::Expand(int);
// FUNCTION: SHH 0x10e435c0 ?MoveToNewBuffer@?$TArray@UTWaterRippleParticleData@@@@AAEXXZ
template void TArray<TWaterRippleParticleData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e436c0 ?SetAllocLength@?$TArray@UTWaterRippleParticleData@@@@QAEXH@Z
template void TArray<TWaterRippleParticleData>::SetAllocLength(int);
// FUNCTION: SHH 0x10e43830 ?Allocate@?$TArray@UTWaterRippleParticleData@@@@CAPAUTWaterRippleParticleData@@H@Z
template TWaterRippleParticleData* TArray<TWaterRippleParticleData>::Allocate(int);
// FUNCTION: SHH 0x10e41750 ??_E?$TArray@UTWaterRippleParticleData@@@@UAEPAXI@Z

IWaterRipplePoint::IWaterRipplePoint() // FUNCTION: SHH 0x10e3bcb0
{
	m_width = 10.0f;
	m_dropFrequency = 1.0f;
	m_magnitude = 1.0f;
	m_period = 0.0f;
	m_interval = 0.0f;
	m_rippleFrequency = 3.0f;
}

void IWaterRipplePoint::Trigger() // FUNCTION: SHH 0x10e3be80
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}

void IWaterRipplePoint::UnTrigger() // FUNCTION: SHH 0x10e3bea0
{
	m_period = -1.0f;
	m_interval = 0.0f;
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}

void IWaterRipplePoint::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10e3c020
{
}

float IWaterRipplePoint::GetPower() const // FUNCTION: SHH 0x10e3c030
{
	if (m_period < 0.0)
	{
		return 0.0f;
	}
	float fPeriod = m_period;
	float fSin = sin(fPeriod);
	return m_magnitude * fSin;
}

bool IWaterRipplePoint::IsDripping() const // FUNCTION: SHH 0x10e3c090
{
	return m_period != -1.0;
}

TWaterRippleParticleData::TWaterRippleParticleData() : m_pFXEvent(0) // FUNCTION: SHH 0x10e3c0d0
{
}

void IWaterRippleTrigger::ShutdownSimulation() // FUNCTION: SHH 0x10e3d5a0
{
	if (m_SimulationIsAllocated && m_pProcedureListRenderable)
	{
		TRndTextureProcedureManager::RemoveTextureProcedureList(m_pProcedureListRenderable, 0);
		m_pProcedureListRenderable = 0;
	}
	m_SimulationIsAllocated = false;
}

TRndTextureProcedure_DynamicWater* IWaterRippleTrigger::GetDynamicWaterProcedure() // FUNCTION: SHH 0x10e3e840
{
	TRndTextureProcedureList* pList = TRndTextureProcedureManager::GetTextureProcedureList(GetRenderable(), 0);
	if (pList)
	{
		return (TRndTextureProcedure_DynamicWater*)pList->FindProcedure(TRndTextureProcedure::TYPE_DYNAMICWATER);
	}
	return 0;
}

const char* IWaterRippleTrigger::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e3f9e0
{
	return "water_ripple";
}

void IWaterRippleTrigger::StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10e3f460
{
	IWaterRippleTrigger* pRipple = (IWaterRippleTrigger*)pThisInstance;
	Mem_PushCategory("Stream_RippleAct", MEMORYGROUP_PROGRAMMING);
	if (pRipple->m_bActiveWhenStreamedOut)
	{
		pRipple->Trigger();
	}
	Mem_PopCategory("Stream_RippleAct");
}

void IWaterRippleTrigger::StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10e3f4b0
{
	IWaterRippleTrigger* pRipple = (IWaterRippleTrigger*)pThisInstance;
	Mem_PushCategory("Stream_RippleDeact", MEMORYGROUP_PROGRAMMING);
	if (pRipple->m_SimulationIsAllocated)
	{
		pRipple->UnTrigger();
		pRipple->m_bActiveWhenStreamedOut = true;
	}
	Mem_PopCategory("Stream_RippleDeact");
}

float IWaterRippleTrigger::CalculatePower(float velocity, float width) // STUB: SHH 0x10e3da10
{
	float fPower = velocity * velocity * width / 500000.0;
	float fClamped;
	float fResult;
	if (fPower > -1.0)
	{
		fClamped = fPower;
	}
	else
	{
		fClamped = -1.0f;
	}
	if (1.0 > fClamped)
	{
		fResult = fClamped;
	}
	else
	{
		fResult = 1.0f;
	}
	return fResult;
}

TWaterRippleParticleData::~TWaterRippleParticleData() // FUNCTION: SHH 0x10e3c130
{
	if (m_pFXEvent)
	{
		IFXHandleManager::ReleaseHandle(m_pFXEvent, false);
		m_pFXEvent = 0;
	}
}

void TWaterRippleParticleData::PreCache() // FUNCTION: SHH 0x10e3c270
{
	if (!m_particleEffectName.IsEmpty())
	{
		IFXHandleManager::PreCacheEffect(m_particleEffectName);
	}
}

void TWaterRippleParticleData::Init() // FUNCTION: SHH 0x10e3c2c0
{
	if (!m_particleEffectName.IsEmpty())
	{
		m_pFXEvent = IFXHandleManager::SpawnHandle(m_particleEffectName, 0);
	}
}

IWaterRippleTrigger::IWaterRippleTrigger() : m_SceneMeshID(-1), m_dimensions(128.0f, 128.0f, 128.0f), m_pProjectileFXEvent(0), m_pCharacterFXEvent(0), m_widthModifier(1.0f), m_frequenceyModifier(10.0f), m_magnitudeModifier(2.0f), m_pProcedureListRenderable(0), m_SimulationIsAllocated(false), m_bActiveWhenStreamedOut(false), m_bRegisteredStreamingMesh(false) // FUNCTION: SHH 0x10e3c320
{
	managerFlags |= MANAGERFLAG_UNK40;
}

IWaterRippleTrigger::~IWaterRippleTrigger() // FUNCTION: SHH 0x10e3c4f0
{
	ShutdownSimulation();
}

void IWaterRipplePoint::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e3bef0
{
	m_interval += params.elapsed;
	float fDropInterval = 3.0f;
	if (m_dropFrequency > 0.0)
	{
		fDropInterval = 1.0 / m_dropFrequency;
	}
	if (m_interval > fDropInterval)
	{
		m_interval = 0.0f;
		m_period = 0.0f;
	}
	if (m_period >= 0.0)
	{
		m_period += params.elapsed * 3.14 * m_rippleFrequency;
		if (m_period > 3.14)
		{
			m_period = -1.0f;
		}
	}
}

void IWaterRipplePoint::Prop_Serialize() // STUB: SHH 0x10e3bd50
{
	IPoint::Prop_Serialize();
	TScriptDef* pScriptDef = GetClassScriptDef();
	TProperty* pProp = 0;
	pProp = pScriptDef->Prop_AddFlt("Ripple Width", m_width, 0, 1.0f, 200.0f);
	pProp->SetHelpText("The width of the ripples generated by this point.");
	pProp = pScriptDef->Prop_AddFlt("Drop Frequency", m_dropFrequency, 0, 0.01f, 20.0f);
	pProp->SetHelpText("How often, in drops per second, a wave will be created.");
	pProp = pScriptDef->Prop_AddFlt("Ripple Frequency", m_rippleFrequency, 0, 0.01f, 20.0f);
	pProp->SetHelpText("How quickly, in ripples per second, a droplet will ripple.");
	pProp = pScriptDef->Prop_AddFlt("Ripple Power", m_magnitude, 0, 0.1f, 2.0f);
	pProp->SetHelpText("The severity of ripples generated by this point.");
}

// FUNCTION: SHH 0x10e43330 ??$UninitializedCopy@PAUTWaterRippleCharacterData@@PAU1@@opt@@YAXPAUTWaterRippleCharacterData@@00@Z
template void opt::UninitializedCopy<TWaterRippleCharacterData*, TWaterRippleCharacterData*>(TWaterRippleCharacterData*, TWaterRippleCharacterData*, TWaterRippleCharacterData*);
// FUNCTION: SHH 0x10e43640 ??$Move@PAUTWaterRippleCharacterData@@PAU1@@opt@@YAXPAUTWaterRippleCharacterData@@00@Z
template void opt::Move<TWaterRippleCharacterData*, TWaterRippleCharacterData*>(TWaterRippleCharacterData*, TWaterRippleCharacterData*, TWaterRippleCharacterData*);
// FUNCTION: SHH 0x10e43990 ??$placement_new@UTWaterRippleCharacterData@@U1@@@YAPAUTWaterRippleCharacterData@@PAXABU0@@Z
template TWaterRippleCharacterData* placement_new<TWaterRippleCharacterData, TWaterRippleCharacterData>(void*, const TWaterRippleCharacterData&);

// FUNCTION: SHH 0x10e40ab0 ??_GIWaterRipplePoint@@UAEPAXI@Z
// FUNCTION: SHH 0x10e40c20 ??_GIWaterRippleTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10e40cd0 ??1TWaterRippleCharacterData@@QAE@XZ
// FUNCTION: SHH 0x10e43880 ??$UninitializedCopy@PAUTWaterRippleParticleData@@PAU1@@opt@@YAXPAUTWaterRippleParticleData@@00@Z
// FUNCTION: SHH 0x10e43a20 ??$MoveOpt@PAUTWaterRippleParticleData@@PAU1@@detail@opt@@YAXPAUTWaterRippleParticleData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10e43e80 ??_G?$TScriptDefTemplate@UIWaterRippleTrigger@@@@UAEPAXI@Z

















































void IWaterRippleTrigger::UnTrigger() // FUNCTION: SHH 0x10e3d560
{
	GetPhysics()->EnableAllCollision(false);
	ShutdownSimulation();
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10e44220 ??_G?$TScriptDefTemplate@UIWaterRipplePoint@@@@UAEPAXI@Z
