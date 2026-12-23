// FXEventMapper.cpp -- particle effect event mapping
#include "RenderAPI.h"
#include "FXEventMapper.h"
#include "StdSimple.h"
#include "StdArchive.h"
#include "StdMathQuat.h"
#include "../../../StdGlobal/EGInterface.h"
// Returns the engine interface.
static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}


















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
void TFXEventMapper::Clear() // FUNCTION: SHH 0x1101f350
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
// Rebuilds the offset matrix from the rotation in degrees. Returns false if offset and rotation are zero.
bool TFXEventMapper::UpdateOffset() // FUNCTION: SHH 0x1101f410
{
	m_bHasOffset = true;
	if (m_tmOffset.rl.x == 0.0 && m_tmOffset.rl.y == 0.0 && m_tmOffset.rl.z == 0.0 && m_vRotation == m_tmOffset.rl)
	{
		m_bHasOffset = false;
	}
	TVector vHoldOffset(m_tmOffset.rl);
	TQuat spinx(TAxisAngle(m4Identity.rx, m_vRotation.x * static_cast<float>(3.14159265358979323846 / 180.0)));
	TQuat spiny(TAxisAngle(m4Identity.ry, m_vRotation.y * static_cast<float>(3.14159265358979323846 / 180.0)));
	TQuat spinz(TAxisAngle(m4Identity.rz, m_vRotation.z * static_cast<float>(3.14159265358979323846 / 180.0)));
	spinx = spinx * spiny * spinz;
	spinx.MakeMatrix(m_tmOffset);
	m_tmOffset.rl = vHoldOffset;
	return m_bHasOffset;
}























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
// Reads or writes the mapping. A file without a version tag aborts the program. Always returns true.
bool TFXEventMapper::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1101f800
{
	bool bResult = false;
	int nVer = 0;
	TString strMsg;
	if (aArchive.IsReading())
	{
		if (aArchive.Tag("EventMapVer"))
		{
			aArchive << nVer;
		}
		else
		{
			TString msg("Loading particle group '%s', the version is obsolete - please close and reopen in the editor... (PACK MODE WILL NOT WORK)", aArchive.GetName());
			Abort(msg);
		}
		if (nVer >= 1)
		{
			aArchive << m_strTemplateName;
			if (IEngine() && IEngine()->pStaticParams)
			{
				m_strTemplateName.Path_GetName();
			}
			aArchive << strMsg;
			m_Start.m_nMsg = TFXEventMap::GetEventMsgID(strMsg);
			aArchive << m_Start.m_nSubMsg;
			aArchive << m_Start.m_fTime;
			aArchive << strMsg;
			m_Stop.m_nMsg = TFXEventMap::GetEventMsgID(strMsg);
			aArchive << m_Stop.m_nSubMsg;
			aArchive << m_Stop.m_fTime;
			aArchive << strMsg;
			m_Drop.m_nMsg = TFXEventMap::GetEventMsgID(strMsg);
			aArchive << m_Drop.m_nSubMsg;
			aArchive << m_Drop.m_fTime;
			if (nVer == 1)
			{
				TMatrix3 mtxOffset;
				aArchive << mtxOffset;
			}
			if (nVer >= 2)
			{
				aArchive << m_tmOffset.rl;
			}
			aArchive << m_fScale;
			if (nVer >= 3)
			{
				unsigned int nTemplateType;
				aArchive << nTemplateType;
				m_aTemplateType = static_cast<TFXType>(nTemplateType);
				aArchive << m_strParentMesh;
			}
			else
			{
				m_aTemplateType = FXPARTICLE;
				m_strParentMesh.Empty();
			}
			if (nVer >= 4)
			{
				aArchive << m_vRotation;
			}
			if (nVer == 5)
			{
				int nDeprecated;
				aArchive << nDeprecated;
				aArchive << nDeprecated;
			}
			if (nVer >= 6)
			{
				TString strLayerName;
				aArchive << strLayerName;
				SetEventLayerName(*strLayerName);
			}
		}
		UpdateOffset();
	}
	else
	{
		aArchive.Tag("EventMapVer");
		int nVersion = 6;
		aArchive << nVersion;
		aArchive << m_strTemplateName;
		TFXEventMap::GetEventMsgName(static_cast<EParticleEventMsg>(m_Start.m_nMsg), strMsg);
		aArchive << strMsg;
		aArchive << m_Start.m_nSubMsg;
		aArchive << m_Start.m_fTime;
		TFXEventMap::GetEventMsgName(static_cast<EParticleEventMsg>(m_Stop.m_nMsg), strMsg);
		aArchive << strMsg;
		aArchive << m_Stop.m_nSubMsg;
		aArchive << m_Stop.m_fTime;
		TFXEventMap::GetEventMsgName(static_cast<EParticleEventMsg>(m_Drop.m_nMsg), strMsg);
		aArchive << strMsg;
		aArchive << m_Drop.m_nSubMsg;
		aArchive << m_Drop.m_fTime;
		aArchive << m_tmOffset.rl;
		aArchive << m_fScale;
		unsigned int nTemplateType = m_aTemplateType;
		aArchive << nTemplateType;
		aArchive << m_strParentMesh;
		aArchive << m_vRotation;
		TString strLayerName(GetEventLayerName());
		aArchive << strLayerName;
	}
	bResult = true;
	return bResult;
}














































































































































// Compiler-generated in this object:
// FUNCTION: SHH 0x110201b0 ??_ETFXEventMapper@@UAEPAXI@Z

