#include "XMLHeader.h"
#include "WpnComShootBurst.h"
#include "TXMLPropertyFormatter.hpp"






























TWeaponComponentShootBurst::TWeaponComponentShootBurst() : m_BurstFireRate(0.0f), m_ElapsedSinceLastBurst(0.0f), m_BurstRounds(0), m_AmmoInQueue(0), m_immediateBurst(false), m_BurstAccuracy(1.0f), m_RapidShotPenalty(0.0f), m_RapidShotRate(0.0f), BurstsPerSec(1) // FUNCTION: SHH 0x1046abf0
{
}

TWeaponComponentShootBurst::~TWeaponComponentShootBurst() // FUNCTION: SHH 0x1046aca0
{
}




bool TWeaponComponentShootBurst::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1046acc0
{
	int fireGroup;
	switch (actionToFulfill)
	{
	case WEAPON_ACTION_SHOOT_BURST:
		{
			if (GetOwner()->m_currentState != WEAPONSTATE_READY)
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
			if (!GetOwner()->Weapon_FireReady(GetFireGroup(), 2))
				return false;

			float currentBurstAccruacy = m_BurstAccuracy;
			if (m_immediateBurst)
			{
				for (int i = 0; i < m_BurstRounds; ++i)
				{
					GetOwner()->BeginAction(WEAPON_ACTION_SHOOT, &currentBurstAccruacy);
				}
				EndAction(WEAPON_ACTION_SHOOT_BURST);
			}
			else
			{
				GetOwner()->BeginAction(WEAPON_ACTION_SHOOT, 0);
				m_AmmoInQueue = m_BurstRounds - 1;
			}

			m_ElapsedSinceLastBurst = 0.0f;
			return true;
		}
	default:
		return TWeaponComponentShoot::BeginAction(actionToFulfill, actionData);
	}
}






















bool TWeaponComponentShootBurst::EndAction(const int actionFinished) // FUNCTION: SHH 0x1046af10
{
	switch (actionFinished)
	{
	case WEAPON_ACTION_SHOOT_BURST:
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


void TWeaponComponentShootBurst::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1046af80
{
}


bool TWeaponComponentShootBurst::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1046af90
{
	if (actionToFulfill == WEAPON_ACTION_SHOOT_BURST)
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



bool TWeaponComponentShootBurst::Init(IWeapon* owner) // FUNCTION: SHH 0x1046aff0
{
	TWeaponComponentShoot::Init(owner);
	return true;




}

void TWeaponComponentShootBurst::InitInLevel() // FUNCTION: SHH 0x1046b010
{
	TWeaponComponentShoot::InitInLevel();
}

bool TWeaponComponentShootBurst::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x1046b030
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_ACCURACY:
		if (questionData)
		{
			TWeaponAccuracyQuestionInfo* pInfo = static_cast<TWeaponAccuracyQuestionInfo*>(questionData);
			if (pInfo->group == GetFireGroup() && pInfo->mode == 2)
			{
				pInfo->accuracy *= m_BurstAccuracy;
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
			if (pInfo->fireMode && pInfo->fireMode != 2)
				return false;
		}
		if (!GetOwner()->Weapon_HasAmmo())
			return false;
		if (m_ElapsedSinceLastBurst > m_BurstFireRate)
			return true;
		else
			return false;
	case WEAPON_QUESTION_RANGED:
		return true;
	}
	return TWeaponComponentShoot::Question(questionAsked, questionData);
}

























bool TWeaponComponentShootBurst::ReInitialize() // FUNCTION: SHH 0x1046b170
{
	return true;
}

bool TWeaponComponentShootBurst::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1046b180
{
	return true;

}

void TWeaponComponentShootBurst::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1046b190
{
	TWeaponComponentShoot::Tick(params);
	m_ElapsedSinceLastBurst += params.elapsed;

	if (m_AmmoInQueue > 0)
	{
		int ammoTofire = 1;
		if (GetFiringRate() != 0.0)
			ammoTofire = static_cast<int>(GetElapsedSinceLastFire() / GetFiringRate());
		else
			Warning(WARNING_Programming, TString("Weapon %s has a Zero Firing Rate", *GetOwner()->m_name));

		while (ammoTofire && m_AmmoInQueue)
		{
			if (GetOwner()->Weapon_HasAmmo())
			{
				TWeaponComponentShoot::BeginAction(WEAPON_ACTION_SHOOT, 0);
				m_AmmoInQueue--;
				ammoTofire--;
			}
			else
			{
				m_AmmoInQueue = 0;
				ammoTofire = 0;
			}
		}

		if (!m_AmmoInQueue)
			GetOwner()->EndAction(WEAPON_ACTION_SHOOT_BURST);
	}
}














void TWeaponComponentShootBurst::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x1046b3b0
{
}


void TWeaponComponentShootBurst::WeaponStateExiting() // FUNCTION: SHH 0x1046b3c0
{
}


void TWeaponComponentShootBurst::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1046b3d0
{
	f.XML_Attr("BurstFireRate", BurstsPerSec);
	if (f.XML_IsReading())
	{
		m_BurstFireRate = 1.0f / static_cast<float>(BurstsPerSec);
	}
	f.XML_Attr("RoundsToBurst", m_BurstRounds);
	f.XML_Attr("RapidShotPenalty", m_RapidShotPenalty);
	f.XML_Attr("RapidShotRate", m_RapidShotRate);
	f.XML_Attr("AccuracyOfBurst", m_BurstAccuracy);
	f.XML_Attr("ImmediateBurst", m_immediateBurst);
	TWeaponComponentShoot::XML_Serialize(f);



}
