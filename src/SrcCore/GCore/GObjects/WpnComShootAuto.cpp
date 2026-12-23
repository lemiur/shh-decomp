#include "XMLHeader.h"
#include "WpnComShootAuto.h"
#include "TXMLPropertyFormatter.hpp"





























TWeaponComponentShootAuto::TWeaponComponentShootAuto() // FUNCTION: SHH 0x10469f90
{ m_WindUpSpeed = 1.0f; m_WindUpPercent = 0.0f; m_AutomaticInaccuracy = 0.0f; m_AutomaticMaximumInaccuracy = 0.0f; m_AutomaticFireAccuracyDecrementRate = 1.0f; m_AutomaticFireAccuracyDecrementAmount = 0.0f; m_AutomaticFireAccuracyRegenRate = 1.0f; roundsPerSec = 1.0f; }
// }

TWeaponComponentShootAuto::~TWeaponComponentShootAuto() // FUNCTION: SHH 0x1046a0a0
{
}




bool TWeaponComponentShootAuto::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1046a110
{
	int fireGroup;
	switch (actionToFulfill)
	{
	case WEAPON_ACTION_SHOOT_AUTO:
		{
			if (GetOwner()->m_currentState != WEAPONSTATE_READY && !GetInUse())
			{
				Log(TString("Weapon wasn't ready"));
				return false;
			}

			fireGroup = 0;
			if (actionData)
				fireGroup = *static_cast<int*>(actionData);
			if (fireGroup && fireGroup != GetFireGroup())
				return false;

			SetInUse(true);
			GetOwner()->ChangeState(WEAPONSTATE_USE);
			if (!GetOwner()->Weapon_FireReady(GetFireGroup(), 3))
				return false;

			float accuracy = 1.0f;
			if (m_AutomaticFireLastShotElapsed < m_AutomaticFireAccuracyDecrementRate)
			{
				m_AutomaticInaccuracy += m_AutomaticFireAccuracyDecrementAmount;
				if (m_AutomaticInaccuracy > m_AutomaticMaximumInaccuracy)
					m_AutomaticInaccuracy = m_AutomaticMaximumInaccuracy;
				accuracy *= 1.0 - m_AutomaticInaccuracy;
			}

			m_AutomaticFireLastShotElapsed = 0.0f;

			GetOwner()->BeginAction(WEAPON_ACTION_SHOOT, &accuracy);
			GetOwner()->EndAction(WEAPON_ACTION_SHOOT);
			return true;
		}
	default:
		return TWeaponComponentShoot::BeginAction(actionToFulfill, actionData);
	}
}




















bool TWeaponComponentShootAuto::EndAction(const int actionFinished) // FUNCTION: SHH 0x1046a3b0
{
	switch (actionFinished)
	{
	case WEAPON_ACTION_SHOOT_AUTO:
		if (GetInUse())
		{
			SetInUse(false);
			GetOwner()->ChangeState(WEAPONSTATE_READY);
		}
		return true;
	default:
		return TWeaponComponentShoot::EndAction(actionFinished);
	}

}


void TWeaponComponentShootAuto::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1046a420
{
}


bool TWeaponComponentShootAuto::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1046a430
{
	if (actionToFulfill == WEAPON_ACTION_SHOOT_AUTO)
	{
		if (actionData)
		{
			const int fireGroup = *static_cast<const int*>(actionData);
			if (fireGroup == GetFireGroup())
				return true;
			else
				return false;
		}
		return true;
	}
	return TWeaponComponentShoot::HasActionAvailable(actionToFulfill, actionData);

}



bool TWeaponComponentShootAuto::Init(IWeapon* owner) // FUNCTION: SHH 0x1046a490
{
	TWeaponComponentShoot::Init(owner);
	return true;




}

void TWeaponComponentShootAuto::InitInLevel() // FUNCTION: SHH 0x1046a4b0
{
	TWeaponComponentShoot::InitInLevel();
}

bool TWeaponComponentShootAuto::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x1046a4d0
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_ACCURACY:
		if (questionData)
		{
			TWeaponAccuracyQuestionInfo* pInfo = static_cast<TWeaponAccuracyQuestionInfo*>(questionData);
			if (pInfo->group == GetFireGroup() && pInfo->mode == 3)
			{
				pInfo->accuracy *= 1.0 - m_AutomaticInaccuracy;
				return TWeaponComponentShoot::Question(questionAsked, questionData);
			}
		}
		break;
	case WEAPON_QUESTION_READYTOFIRE:
		if (questionData)
		{
			TWeaponFireQuestionInfo* pInfo = static_cast<TWeaponFireQuestionInfo*>(questionData);
			if (pInfo->fireGroup && pInfo->fireGroup != GetFireGroup())
				return false;
			if (pInfo->fireMode && pInfo->fireMode != 3)
				return false;
		}
		if (!GetOwner()->Weapon_HasAmmo())
			return false;
		if (GetElapsedSinceLastFire() > GetFiringRate())
			return true;
		else
			return false;
	case WEAPON_QUESTION_RANGED:
		return true;
	}
	return TWeaponComponentShoot::Question(questionAsked, questionData);
}



























bool TWeaponComponentShootAuto::ReInitialize() // FUNCTION: SHH 0x1046a630
{
	return true;
}

bool TWeaponComponentShootAuto::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1046a640
{
	return true;

}

void TWeaponComponentShootAuto::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1046a650
{

	if (m_AutomaticFireLastShotElapsed <= m_AutomaticFireAccuracyDecrementRate)
		m_AutomaticFireLastShotElapsed += params.elapsed;

	if (m_AutomaticFireLastShotElapsed > m_AutomaticFireAccuracyDecrementRate)
	{

		m_AutomaticInaccuracy -= m_AutomaticFireAccuracyRegenRate * params.elapsed;
		if (m_AutomaticInaccuracy < 0.0)
			m_AutomaticInaccuracy = 0.0f;
	}

	TWeaponComponentShoot::Tick(params);
}






void TWeaponComponentShootAuto::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x1046a730
{
}


void TWeaponComponentShootAuto::WeaponStateExiting() // FUNCTION: SHH 0x1046a740
{
}

void TWeaponComponentShootAuto::PreCache(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1046a750
{
	TWeaponComponentShoot::PreCache(f);
}



void TWeaponComponentShootAuto::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1046a770
{
	f.XML_Attr("WindUpSpeed", m_WindUpSpeed);
	f.XML_Attr("AccuracyDecrementRate", roundsPerSec);
	if (f.XML_IsReading())
	{
		m_AutomaticFireAccuracyDecrementRate = 1.0f / roundsPerSec;
	}
	f.XML_Attr("AccuracyRegenRate", m_AutomaticFireAccuracyRegenRate);
	f.XML_Attr("MaximumInaccuracy", m_AutomaticMaximumInaccuracy);
	f.XML_Attr("AccuracyDecrementAmount", m_AutomaticFireAccuracyDecrementAmount);
	TWeaponComponentShoot::XML_Serialize(f);




}
