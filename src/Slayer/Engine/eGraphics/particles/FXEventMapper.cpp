// FXEventMapper.cpp -- particle effect event mapping

#include "FXEventMapper.h"
#include "StdSimple.h"
#include "StdArchive.h"


















// TFXEventMap::Clear
void TFXEventMap::Clear() // FUNCTION: SHH 0x1101ef60
{
	m_nMsg = PEM_NONE;
	m_nSubMsg = 0;
	m_fTime = 0.0f;
}
// TFXEventMap::GetEventMsgName
void TFXEventMap::GetEventMsgName(EParticleEventMsg aMsg, TString& strMsgName) // FUNCTION: SHH 0x1101ef90
{ switch (aMsg) { 	case PEM_NONE: 		strMsgName.Set("None"); 		break; 	case PEM_CREATION: 		strMsgName.Set("Creation"); 		break; 	case PEM_IDLE: 		strMsgName.Set("Idle"); 		break; 	case PEM_TRIGGER: 		strMsgName.Set("Trigger"); 		break; 	case PEM_UNTRIGGER: 		strMsgName.Set("Untrigger"); 		break; 	case PEM_DESTRUCTION: 		strMsgName.Set("Destruction"); 		break; 	case PEM_PICKUP: 		strMsgName.Set("Pickup"); 		break; 	case PEM_THROW: 		strMsgName.Set("Throw"); 		break; 	case PEM_DROP: 		strMsgName.Set("Drop"); 		break; 	case PEM_COLLISIONBOUNCE: 		strMsgName.Set("Collision Bounce"); 		break; 	case PEM_COLLISIONSTICK: 		strMsgName.Set("Collsion Stick"); 		break; 	case PEM_IMPACT: 		strMsgName.Set("Impact"); 		break; 	case PEM_DAMAGE: 		strMsgName.Set("Damage"); 		break; 	case PEM_TIME: 		strMsgName.Set("Time"); 		break; 	case PEM_DETONATE: 		strMsgName.Set("Detonate"); 		break; 	case PEM_FINISH: 		strMsgName.Set("Finish"); 		break; } }






















































// TFXEventMap::GetEventMsgID
EParticleEventMsg TFXEventMap::GetEventMsgID(const TString& strName) // FUNCTION: SHH 0x1101f150
{
	EParticleEventMsg aResult = PEM_NONE;
	TString strMsgName;
	for (int i = PEM_NONE; i < PEM_LASTUSERMSG; ++i)
	{
		GetEventMsgName(static_cast<EParticleEventMsg>(i), strMsgName);
		if (strName == strMsgName)
		{
			aResult = static_cast<EParticleEventMsg>(i);
			break;
		}
	}
	return aResult;
}











// TFXEventMapper::TFXEventMapper
TFXEventMapper::TFXEventMapper() // FUNCTION: SHH 0x1101f220
{ m_nParentIndex = 0; Clear(); }


// TFXEventMapper::~TFXEventMapper
TFXEventMapper::~TFXEventMapper() // FUNCTION: SHH 0x1101f2f0
{
}
// TFXEventMapper::Clear
void TFXEventMapper::Clear() // STUB: SHH 0x1101f350 // The vector reset uses a different compiler frame.
{
	m_strTemplateName.Empty();
	m_Start.Clear();
	m_Stop.Clear();
	m_Drop.Clear();
	m_tmOffset.Identity();
	m_vRotation.Set(0.0f, 0.0f, 0.0f);
	m_fScale = 1.0f;
	m_aTemplateType = FXNONE;
	m_strParentMesh.Empty();
	m_pszEventLayerName[0] = 0;
}

// STUB: SHH 0x1101f410 // bool TFXEventMapper::UpdateOffset() // The quaternion and rotation helpers still need typed definitions.























// TFXEventMapper::SetEventLayerName
void TFXEventMapper::SetEventLayerName(const char* pszName) // FUNCTION: SHH 0x1101f780
{
	StrNCpy(m_pszEventLayerName, pszName, sizeof(m_pszEventLayerName));
	m_pszEventLayerName[sizeof(m_pszEventLayerName) - 1] = 0;
}
// TFXEventMapper::GetEventLayerName
const char* TFXEventMapper::GetEventLayerName() // FUNCTION: SHH 0x1101f7b0
{
	return m_pszEventLayerName;
}
// TFXEventMapper::IsEventLayerNamed
bool TFXEventMapper::IsEventLayerNamed(const char* pszName) // FUNCTION: SHH 0x1101f7d0
{
	return static_cast<bool>(StrICmp(m_pszEventLayerName, pszName) == 0);
}

// STUB: SHH 0x1101f800 // bool TFXEventMapper::Serialize(TArchive& aArchive) // The event-map version branches and archive field conversions are unresolved.














































































































































// Compiler-generated in this object:
// FUNCTION: SHH 0x110201b0 ??_ETFXEventMapper@@UAEPAXI@Z

