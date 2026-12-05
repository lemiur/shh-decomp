#include "StdDynArray.hpp"
#include "WpnComMelee.h"
struct TAttackTable;

// FUNCTION: SHH 0x10465700 ?At@?$TArray@PAUTAttackTable@@@@QBEABQAUTAttackTable@@H@Z

template TAttackTable* const& TArray<TAttackTable*>::At(int)const ;

#include "../../GHavokPhysics/HavokRigidBody.h"
#include "StdRTTI.h"

// FUNCTION: SHH 0x10465410 ??$rtti_cast@UTRigidBody@physics@@@@YAPAUTRigidBody@physics@@PAUTRTTI@@@Z
template physics::TRigidBody* rtti_cast<physics::TRigidBody>(TRTTI*);
























































TWeaponComponentMelee::~TWeaponComponentMelee() // FUNCTION: SHH 0x10460950
{
}












































bool TWeaponComponentMelee::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10460af0
{
	if (actionToFinish == WEAPON_ACTION_MELEE)
	{
		if (GetInUse())
			m_bOnMoreTick = true;
		SetInUse(false);
		GetOwner()->ChangeState(WEAPONSTATE_READY);
		return true;
	}
	return true;
}

































































































































































































































































bool TWeaponComponentMelee::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10461d20
{
	if (actionToFulfill == WEAPON_ACTION_MELEE)
		return true;

	return false;
}
























bool TWeaponComponentMelee::Init(IWeapon* owner) // FUNCTION: SHH 0x10461de0
{
	TWeaponComponentBase::Init(owner);

	m_AttackCapsule.Init(GetOwner());




	return true;
}


void TWeaponComponentMelee::InitInLevel() // FUNCTION: SHH 0x10461e20
{
}


bool TWeaponComponentMelee::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x10461e30
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_MODIFYDAMAGE:
		if (questionData)
		{
			float* pDamage = static_cast<float*>(questionData);
			if (pDamage)
				*pDamage -= m_WeaponBlockThreshold;
			return true;
		}
		break;
	case WEAPON_QUESTION_RANK_MELEE:
		if (questionData)
		{
			int* pRank = static_cast<int*>(questionData);
			if (pRank)
				*pRank = m_MeleeWpnRating;
			return true;
		}
	case WEAPON_QUESTION_MELEE:
		return true;
	}
	return false;
}












bool TWeaponComponentMelee::ReInitialize() // FUNCTION: SHH 0x10461ec0
{
	return true;
}

bool TWeaponComponentMelee::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10461ed0
{
	return true;
}



















































































































































void TWeaponComponentMelee::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x104637a0
{
}






















void TWeaponComponentMelee::ScaleAttackRadius(float fScaleRadius, float fScaleLength) // FUNCTION: SHH 0x10463870
{
	m_AttackCapsule.m_scaleRadiusOverride = fScaleRadius;
	m_AttackCapsule.m_scaleLengthOverride = fScaleLength;
}
// FUNCTION: SHH 0x10465480 ??$XML_EnumAttr@H@TXMLPropertyFormatter@@QAE_NPBDAAHPBQBD@Z
#include "XMLDataLoader.hpp"
template bool TXMLPropertyFormatter::XML_EnumAttr<int>(char const*, int&, char const* const*);
// FUNCTION: SHH 0x104655c0 ??$XML_Element@UTWeaponAttackCapsule@@@TXMLPropertyFormatter@@QAEXPBDAAUTWeaponAttackCapsule@@00@Z
template void TXMLPropertyFormatter::XML_Element<TWeaponAttackCapsule>(char const*, TWeaponAttackCapsule&, char const*, char const*);
// FUNCTION: SHH 0x104657f0 ??$XML_EnumAttr@H@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAHPBQBD@Z
template bool TXMLPropertyTextStreamReader::XML_EnumAttr<int>(TXMLPropertyFormatter&, char const*, int&, char const* const*);
// FUNCTION: SHH 0x10465980 ??$XML_EnumAttr@H@TXMLPropertyTextStreamWriter@@QAE_NAAUTXMLPropertyFormatter@@PBDAAHPBQBD@Z
template bool TXMLPropertyTextStreamWriter::XML_EnumAttr<int>(TXMLPropertyFormatter&, char const*, int&, char const* const*);
// FUNCTION: SHH 0x10465ae0 ??$XML_Element@UTWeaponAttackCapsule@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTWeaponAttackCapsule@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TWeaponAttackCapsule>(TXMLPropertyFormatter&, char const*, TWeaponAttackCapsule&, char const*, char const*);
