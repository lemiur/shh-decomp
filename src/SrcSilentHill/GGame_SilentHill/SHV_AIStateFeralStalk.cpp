#include "SHV_AIStateFeralStalk.h"
#include "AI.h"
#include "GO.h"
#include "ICharacter.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "../../SrcCore/GCore/AIDatabase.h"
#include "StdMem_Track.h"






























TAIStateFeralStalk::TAIStateFeralStalk() // FUNCTION: SHH 0x10df7540
	: m_state(STALKSTATE_Advancing), m_fMoveOuterRadius(0.0f), m_fMoveInnerRadius(0.0f), m_fMinStalkRadius(130.0f) {
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}

TAIStateFeralStalk::~TAIStateFeralStalk() // FUNCTION: SHH 0x10df75e0
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}









bool TAIStateFeralStalk::Initialize(TAI* pAI) // FUNCTION: SHH 0x10df7640
{
	if (!Parent::Initialize(pAI))
	{
		return false;
	}

	RefreshCustomData();

	return true;
}











void TAIStateFeralStalk::RefreshCustomData() // STUB: SHH 0x10df7670 // Needs TXMLCustomField::GetAsFloat (ASSERT on AIXML.h line 56) and TXMLCustomFieldContainer::GetCustomField inline (TMap Contains, GetAsRef).
{
	if (!m_pAI)
		return;



	m_bRetreatEnabled = true;




	TAIDB_AttributeSetRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(m_pAI->GetAttributes()->Get_AttributeSetID());

	if (!pRecord)
		return;
	const TXMLCustomField* pInnerStalkRadius = pRecord->GetCustomField(TIDStringLiteral("InnerStalkRadius"));
	if (pInnerStalkRadius)
	{
		m_fMinStalkRadius = pInnerStalkRadius->GetAsFloat();
	}

}









void TAIStateFeralStalk::Uninitialize() // FUNCTION: SHH 0x10df7780
{
	Parent::Uninitialize();
}










void TAIStateFeralStalk::Update() // FUNCTION: SHH 0x10df77a0
{
	ASSERT(m_fInnerRadius < m_fOuterRadius);

	if (m_eStateStatus != STATESTATUS_Complete)
	{
		DetermineStalkState();
		StalkEnemy();
	}
}

void TAIStateFeralStalk::DetermineStalkState() // FUNCTION: SHH 0x10df7800
{


	float fDistanceToEnemy = m_pAI->GetBrain()->Get_DistanceToEnemy();

	switch (m_state)
	{
	case STALKSTATE_Stalking:
		m_fMoveOuterRadius = m_fOuterRadius;
		m_fMoveInnerRadius = m_fMinStalkRadius;
		if (fDistanceToEnemy > m_fMoveOuterRadius)
			m_state = STALKSTATE_Advancing;
		else if (IsRetreatEnabled() && fDistanceToEnemy < m_fMoveInnerRadius)
			m_state = STALKSTATE_Retreating;
		break;








	case STALKSTATE_Advancing:
		m_fMoveInnerRadius = m_fInnerRadius;
		m_fMoveOuterRadius = m_fOuterRadius - (m_fOuterRadius - m_fMoveInnerRadius) * 0.5f;
		if (fDistanceToEnemy < m_fMoveInnerRadius)
		{
			if (IsRetreatEnabled())
				m_state = STALKSTATE_Retreating;
			else
				m_state = STALKSTATE_Stalking;
		}
		else if (fDistanceToEnemy < m_fMoveOuterRadius)
			m_state = STALKSTATE_Stalking;
		break;









	case STALKSTATE_Retreating:
		m_fMoveOuterRadius = m_fOuterRadius;
		m_fMoveInnerRadius = m_fInnerRadius;
		if (!IsRetreatEnabled() || fDistanceToEnemy > m_fMoveInnerRadius)
			m_state = STALKSTATE_Stalking;
		else if (fDistanceToEnemy > m_fMoveOuterRadius)
			m_state = STALKSTATE_Advancing;
		break;


	default:

		ASSERTMSG(0, "State out of range!");
	}
}

void TAIStateFeralStalk::UpdateMotionChangeTime() // FUNCTION: SHH 0x10df7a50
{
	float fMinTime = m_pAI->GetAttributes()->Get_StalkMotionChangeTimeMin();
	float fMaxTime = m_pAI->GetAttributes()->Get_StalkMotionChangeTimeMax();

	m_fNextMotionChangeTime = TAITools::GetElapsedTime() + TGO::RandInRange(fMinTime, fMaxTime);
}

// STUB: SHH 0x10df7ac0 void TAIStateFeralStalk::StalkEnemy(). Body reconstruction is open.



























































































































































bool TAIStateFeralStalk::IsStalkDirectionValid(const TVector& origin, const TVector& dir, float height, float length) // FUNCTION: SHH 0x10df8160
{
	if (!Parent::IsStalkDirectionValid(origin, dir, height, length))
	{
		return false;
	}



	const TArray<unsigned int>& dFriendlies = m_pAI->GetWorkingMemory()->GetCachedFriendlies(m_pAI);
	for (unsigned int i = 0; i < dFriendlies.Length(); ++i)
	{
		unsigned int hFriendly = dFriendlies.At(i);
		ICharacter* pFriendly = TAITools::FastCharacterCast(hFriendly);
		if (pFriendly)
		{
			TVector vToFriendly = pFriendly->Mtx_GetPosition() - m_pAI->GetPosition();
			TVector vToFriendlyDir = vToFriendly.Normal();
			if ((vToFriendlyDir ^ dir) > 0.8f)
			{
				float fMinDistance = m_pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f + length;
				fMinDistance *= fMinDistance;
				if (vToFriendly.LengthSquared() < fMinDistance)
				{
					return false;
				}
			}
		}
	}


	return true;
}









TAIStateBase* TAIStateFeralStalk::Clone() // FUNCTION: SHH 0x10df82e0
{
	TAIStateFeralStalk* pState = new TAIStateFeralStalk;


	return pState;
}








// STUB: SHH 0x10df8360 void TAIStateFeralStalk::DebugText(TArray<TString>& debugText, TAI* pAI) const. Body reconstruction is open.









































// FUNCTION: SHH 0x10df8ca0 ??_GTAIStateFeralStalk@@UAEPAXI@Z
// STUB: SHH 0x10df8ce0 ?GetCustomField@TXMLCustomFieldContainer@@QAEPBUTXMLCustomField@@ABUTIDString@@@Z // Needs the inline body in AIXML.h, and TMap Contains and GetAsRef in StdMap.h.
// STUB: SHH 0x10df8da0 ?GetAsRef@?$TMap@IUTXMLCustomField@@@@QAEAAUTXMLCustomField@@ABI@Z // Needs TMap::GetAsRef in StdMap.h, its ASSERT on line 54.
// STUB: SHH 0x115d65a0 ??__Fs_default@?1??GetAsRef@?$TMap@IUTXMLCustomField@@@@QAEAAUTXMLCustomField@@ABI@Z@YAXXZ // Comes with TMap::GetAsRef.
