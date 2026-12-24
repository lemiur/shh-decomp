#include "SHV_AIStateFeralStalk.h"
#include "AI.h"
#include "GO.h"
#include "ICharacter.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "AIDatabase.h"
#include "StdMem_Track.h"
#include "StdColor.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "VariableOperationNames.h"

























// Starts in the advancing state with an inner distance of 130 units, and asks to be told when the AI database
// is reloaded.
TAIStateFeralStalk::TAIStateFeralStalk() // FUNCTION: SHH 0x10df7540
	: m_state(STALKSTATE_Advancing), m_fMoveOuterRadius(0.0f), m_fMoveInnerRadius(0.0f), m_fMinStalkRadius(130.0f) {
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}
// Stops listening for reloads of the AI database.
TAIStateFeralStalk::~TAIStateFeralStalk() // FUNCTION: SHH 0x10df75e0
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}








// Attaches the state to a Feral and reads its inner stalking distance.
bool TAIStateFeralStalk::Initialize(TAI* pAI) // FUNCTION: SHH 0x10df7640
{
	if (!Parent::Initialize(pAI))
	{
		return false;
	}

	RefreshCustomData();

	return true;
}









// Allows retreating and reads the inner stalking distance from the Feral's attributes in the AI database. A
// missing field keeps the present value. Does nothing before the state is attached to an AI.
void TAIStateFeralStalk::RefreshCustomData() // FUNCTION: SHH 0x10df7670
{
	if (!m_pAI)
		return;



	m_bRetreatEnabled = true;




	TAIDB_AttributeSetRecord* pFeralAttribDB = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(m_pAI->GetAttributes()->Get_AttributeSetID());

	if (pFeralAttribDB)
	{
		const TXMLCustomField* pFieldInnerRadius = pFeralAttribDB->GetCustomField(TIDStringLiteral("InnerStalkRadius"));
		if (pFieldInnerRadius)
		{
			m_fMinStalkRadius = pFieldInnerRadius->GetAsFloat();
		}
	}
}








// Adds nothing to the base class, which ends the stalking and gives up the attack zone.
void TAIStateFeralStalk::Uninitialize() // FUNCTION: SHH 0x10df7780
{
	Parent::Uninitialize();
}








// Decides whether to advance, circle or retreat, and then picks the matching move. Does nothing once the state
// is complete.
void TAIStateFeralStalk::Update() // FUNCTION: SHH 0x10df77a0
{
	ASSERT(m_fInnerRadius < m_fOuterRadius);

	if (m_eStateStatus != STATESTATUS_Complete)
	{
		DetermineStalkState();
		StalkEnemy();
	}
}
// Switches between advancing, circling and retreating by the distance to the enemy.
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
// Picks a random time for the next change of direction, within the range in the AI's attributes.
void TAIStateFeralStalk::UpdateMotionChangeTime() // FUNCTION: SHH 0x10df7a50
{
	float fMinTime = m_pAI->GetAttributes()->Get_StalkMotionChangeTimeMin();
	float fMaxTime = m_pAI->GetAttributes()->Get_StalkMotionChangeTimeMax();

	m_fNextMotionChangeTime = TAITools::GetElapsedTime() + TGO::RandInRange(fMinTime, fMaxTime);
}
// Picks a move: retreat if too close, approach if too far, otherwise circle and change sides from time to time.
void TAIStateFeralStalk::StalkEnemy() // FUNCTION: SHH 0x10df7ac0
{
	EAIStalkMode eStalkMode = m_pAI->GetBrain()->Get_StalkMode();

	if (m_pAI->GetBrain()->Get_DistanceToEnemy() < m_fMoveInnerRadius && IsRetreatEnabled())
	{
		if (eStalkMode != STALK_Retreat)
		{
			TVector vRetreatDir = GetStalkModeDirection(STALK_Retreat);
			static const float aAngles[4] = { 0.0f, -1.57079637f, -1.047f, -0.785398185f };
			for (unsigned int iAngle = 0; iAngle < 4; ++iAngle)
			{
				TVector vRetreatDirMod(vRetreatDir);
				vRetreatDirMod.RotateAroundVector(TVector::UNITY, aAngles[iAngle]);
				if (IsStalkDirectionValid(m_pAI->GetPosition(), vRetreatDirMod, 18.0f, 120.0f))
				{
					m_vRetreatDir = vRetreatDirMod;
					eStalkMode = STALK_Retreat;
					m_pAI->GetBrain()->Set_StalkMode(eStalkMode);
					return;
				}
			}

			vRetreatDir = GetStalkModeDirection(STALK_Approach);
			for (unsigned int iAngle = 1; iAngle < 4; ++iAngle)
			{
				TVector vRetreatDirMod(vRetreatDir);
				vRetreatDirMod.RotateAroundVector(TVector::UNITY, aAngles[iAngle]);
				if (IsStalkDirectionValid(m_pAI->GetPosition(), vRetreatDirMod, 18.0f, 240.0f))
				{
					m_vRetreatDir = vRetreatDirMod;
					eStalkMode = STALK_Retreat;
					m_pAI->GetBrain()->Set_StalkMode(eStalkMode);
					return;
				}
			}
		}
		else
		{
			bool bGoodAngle = true;
			const TVector& vTargetPos = m_pAI->GetBrain()->Get_TargetPosition();
			if (vTargetPos.IsNonZero())
			{
				if ((m_vRetreatDir ^ (vTargetPos - m_pAI->GetPosition()).Normal()) > 0.7f)
					bGoodAngle = false;
			}
			if (bGoodAngle && IsStalkDirectionValid(m_pAI->GetPosition(), m_vRetreatDir, 18.0f, 72.0f))
				return;
		}
	}

	if (m_pAI->GetBrain()->Get_DistanceToEnemy() > m_fMoveOuterRadius)
	{
		eStalkMode = STALK_Approach;
	}
	else if (eStalkMode != STALK_Retreat || m_pAI->GetBrain()->Get_DistanceToEnemy() > m_fMoveInnerRadius)
	{
		if (m_pAI->GetBrain()->Get_PreferredStalkDirection() != STALK_None)
		{
			eStalkMode = m_pAI->GetBrain()->Get_PreferredStalkDirection();
			m_pAI->GetBrain()->Set_PreferredStalkDirection(STALK_None);
			UpdateMotionChangeTime();
		}
		else if (eStalkMode != STALK_Right && eStalkMode != STALK_Left)
		{
			eStalkMode = TGO::RandInt(2) ? STALK_Right : STALK_Left;
			UpdateMotionChangeTime();
		}
		else if (TAITools::GetElapsedTime() >= m_fNextMotionChangeTime)
		{
			eStalkMode = (eStalkMode == STALK_Right) ? STALK_Left : STALK_Right;
			UpdateMotionChangeTime();
		}
	}

	if (eStalkMode != STALK_Retreat)
		StalkAttemptMove(eStalkMode, 40.0f, 18.0f);
	else
		m_pAI->GetBrain()->Set_StalkMode(STALK_Idle);

	if (m_pAI->GetBrain()->Get_StalkMode() != eStalkMode)
		UpdateMotionChangeTime();
}







































































// Returns false if the way is blocked, or if a friend stands roughly in that direction and close enough to be
// in the way.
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








// Creates a new Feral stalk state with default values; the settings of this one are not copied.
TAIStateBase* TAIStateFeralStalk::Clone() // FUNCTION: SHH 0x10df82e0
{
	TAIStateFeralStalk* pState = new TAIStateFeralStalk;


	return pState;
}







// Adds the state and the current stalk move to the debug text, and draws a red line in the retreat direction.
void TAIStateFeralStalk::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10df8360
{
	switch (m_state)
	{
	case STALKSTATE_Advancing:
		debugText.Add("State: Advancing");
		break;
	case STALKSTATE_Retreating:
		debugText.Add("State: Retreating");
		break;
	case STALKSTATE_Stalking:
		debugText.Add("State: Stalking");
		break;
	}

	EAIStalkMode eStalkMode = m_pAI->GetBrain()->Get_StalkMode();
	switch (eStalkMode)
	{
	case STALK_Left:
		debugText.Add("Stalk: Left");
		break;
	case STALK_Right:
		debugText.Add("Stalk: Right");
		break;
	case STALK_Approach:
		debugText.Add("Stalk: Approach");
		break;
	case STALK_Retreat:
		debugText.Add("Stalk: Retreat");
		break;
	case STALK_Idle:
		debugText.Add("Stalk: Idle");
		break;
	}

	TRnd3DPrim::Line(m_pAI->GetPosition(), m_pAI->GetPosition() + m_vRetreatDir * 72.0f, 1.0f, TRGB(1.0f, 0.0f, 0.0f), false, -1);
}




// FUNCTION: SHH 0x10df8ca0 ??_GTAIStateFeralStalk@@UAEPAXI@Z
// FUNCTION: SHH 0x10df8ce0 ?GetCustomField@TXMLCustomFieldContainer@@QAEPBUTXMLCustomField@@ABUTIDString@@@Z
// FUNCTION: SHH 0x10df8da0 ?GetAsRef@?$TMap@IUTXMLCustomField@@@@QAEAAUTXMLCustomField@@ABI@Z
// FUNCTION: SHH 0x115d65a0 ??__Fs_default@?1??GetAsRef@?$TMap@IUTXMLCustomField@@@@QAEAAUTXMLCustomField@@ABI@Z@YAXXZ
