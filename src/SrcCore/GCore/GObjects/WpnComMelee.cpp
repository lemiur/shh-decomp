#include "StdDynArray.hpp"
#include "WpnComMelee.h"
struct TAttackTable;

// FUNCTION: SHH 0x10465700 ?At@?$TArray@PAUTAttackTable@@@@QBEABQAUTAttackTable@@H@Z

template TAttackTable* const& TArray<TAttackTable*>::At(int)const ;

#include "../../GHavokPhysics/HavokRigidBody.h"
#include "StdRTTI.h"

// FUNCTION: SHH 0x10465410 ??$rtti_cast@UTRigidBody@physics@@@@YAPAUTRigidBody@physics@@PAUTRTTI@@@Z
template physics::TRigidBody* rtti_cast<physics::TRigidBody>(TRTTI*);
#include "XMLDataLoader.hpp"
#include "ICharacter.h"
#include "ICharacterCapsules.h"
#undef GetObject
#include "GO.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.h"

// GLOBAL: SHH 0x118e4794
const char* damageTypeStrings[] = { "None" };
static const float DEFAULT_CAPSULE_RADIUS_RATIO = 0.33f;









































TWeaponComponentMelee::TWeaponComponentMelee() // FUNCTION: SHH 0x10460800
: m_DmgType(MELEE_DMG_TYPE_NONE), m_AttackTrample(0.0f), m_WeaponBlockThreshold(0.0f), m_WpnAtkHitSelfDamage(0.0f), m_WpnAtkMissSelfDamage(0.0f), m_WpnClassAtkPower(0), m_WpnClassBlkPower(0), m_MeleeHandedness(0), m_MeleeWpnRating(0), m_PowerLevel(0.0f), m_HitSomething(false), m_lastPosition(0.0f, 0.0f, 0.0f), m_bOnMoreTick(false), dmgType(0)
{
}

TWeaponComponentMelee::~TWeaponComponentMelee() // FUNCTION: SHH 0x10460950
{
}




bool TWeaponComponentMelee::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x104609b0
{
	if (actionToFulfill == WEAPON_ACTION_MELEE)
	{
		if (GetOwner()->m_currentState != WEAPONSTATE_READY)
		{
			Log(TString("Weapon wasn't ready"));
			return false;
		}
		m_lastPosition = GetOwner()->Mtx_GetWorld().rl;
		m_HitObjectIDs.Clear();
		SetInUse(true);
		GetOwner()->ChangeState(WEAPONSTATE_USE);
		return true;
	}
	return true;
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


bool TWeaponComponentMelee::Ignores(const IObject* pObj) // FUNCTION: SHH 0x10461d40
{
	for (int i = 0; i < m_HitObjectIDs.Length(); ++i)
	{
		IObject* obj = TGO::GetObject(m_HitObjectIDs[i], false);
		if (!obj)
			continue;
		if (pObj == obj)
			return true;
		if (ICharacter* pChar = rtti_cast<ICharacter>(obj))
			if (pChar->pCapsules == pObj)
				return true;
	}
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



void TWeaponComponentMelee::WeaponStateExiting() // FUNCTION: SHH 0x104637b0
{
	if (m_bOnMoreTick || (GetInUse() == true && GetOwner()->m_currentState == WEAPONSTATE_USE))
	{
		if (!m_HitSomething)
		{
			TGDamage damage;
			damage.damage = m_WpnAtkMissSelfDamage;
			damage.pObject = GetOwner();
			damage.pObjectAttacker = GetOwner();
			TGO::Object_Damage(GetOwner(), damage);
		}
		SetInUse(false);
	}
}





void TWeaponComponentMelee::ScaleAttackRadius(float fScaleRadius, float fScaleLength) // FUNCTION: SHH 0x10463870
{
	m_AttackCapsule.m_scaleRadiusOverride = fScaleRadius;
	m_AttackCapsule.m_scaleLengthOverride = fScaleLength;
}





void TWeaponComponentMelee::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104638a0
{
	f.XML_EnumAttr("DamageType", dmgType, damageTypeStrings);
	if (f.XML_IsReading())
		m_DmgType = (eMeleeDamageType)dmgType;
	f.XML_Attr("TramplePercent", m_AttackTrample);
	f.XML_Attr("BlockThreshold", m_WeaponBlockThreshold);
	f.XML_Attr("HitSelfDamage", m_WpnAtkHitSelfDamage);
	f.XML_Attr("MissSelfDamage", m_WpnAtkMissSelfDamage);
	f.XML_Attr("AttackPower", m_WpnClassAtkPower);
	f.XML_Attr("BlockPower", m_WpnClassBlkPower);
	f.XML_Attr("MeleeHandedness", m_MeleeHandedness);
	f.XML_Attr("MeleeRating", m_MeleeWpnRating);
	f.XML_Attr("PowerLevel", m_PowerLevel);
	f.XML_Element("AttackCapsule", m_AttackCapsule);
}





TWeaponAttackCapsule::TWeaponAttackCapsule() // FUNCTION: SHH 0x104639d0
: m_originOffset(0.0f, 0.0f, 0.0f), m_endPoint(0.0f, 0.0f, 0.0f), m_radius(0.0f), m_autoGen(true), m_scaleRadiusOverride(0.0f), m_scaleLengthOverride(0.0f)
{
}









void TWeaponAttackCapsule::Init(IWeapon* weapon) // FUNCTION: SHH 0x10463a80
{
	if (m_autoGen) {
		TGMMesh* mesh = weapon->Mesh();
		ASSERTMSG(mesh, TErrorString("Weapon '%s_%d' does not have a mesh, cannot create attack capsule.", weapon->GetName(), weapon->GetID()));
		const TBoundSphere* boundSphere = mesh->m_pModel->GetBoundingSphere();
		const TBoundBox* boundBox = mesh->m_pModel->GetBoundingBox();
		ASSERT(boundSphere && boundBox);
		TVector boxCenter = boundBox->GetCenter();
		m_originOffset = m_endPoint = boundBox->m_vMin;
		TVector dims = boundBox->m_vMax - boundBox->m_vMin;
		float radius = 0.0f;
		if (dims.y > dims.z && dims.y > dims.x)
		{
			m_endPoint.y += dims.y;
		}
		else if (dims.z > dims.y && dims.z > dims.x)
		{
			m_endPoint.z += dims.z;
		}
		else
		{
			m_endPoint.x += dims.x;
		}
		if (m_radius == 0.0)
		{
			float len = (m_originOffset - m_endPoint).Length();
			m_radius = len * DEFAULT_CAPSULE_RADIUS_RATIO;
		}
	}
}






void TWeaponAttackCapsule::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10463fa0
{
	f.XML_Attr("OriginOffsetX", m_originOffset.x);
	f.XML_Attr("OriginOffsetY", m_originOffset.y);
	f.XML_Attr("OriginOffsetZ", m_originOffset.z);
	f.XML_Attr("EndPointX", m_endPoint.x);
	f.XML_Attr("EndPointY", m_endPoint.y);
	f.XML_Attr("EndPointZ", m_endPoint.z);
	f.XML_Attr("Radius", m_radius);
	f.XML_Attr("AutoGen", m_autoGen);
	f.XML_Attr("ScaleLengthOverride", m_scaleLengthOverride);
	f.XML_Attr("ScaleRadiusOverride", m_scaleRadiusOverride);
}

// FUNCTION: SHH 0x10465480 ??$XML_EnumAttr@H@TXMLPropertyFormatter@@QAE_NPBDAAHPBQBD@Z
template bool TXMLPropertyFormatter::XML_EnumAttr<int>(char const*, int&, char const* const*);
// FUNCTION: SHH 0x104655c0 ??$XML_Element@UTWeaponAttackCapsule@@@TXMLPropertyFormatter@@QAEXPBDAAUTWeaponAttackCapsule@@00@Z
template void TXMLPropertyFormatter::XML_Element<TWeaponAttackCapsule>(char const*, TWeaponAttackCapsule&, char const*, char const*);
// FUNCTION: SHH 0x104657f0 ??$XML_EnumAttr@H@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAHPBQBD@Z
template bool TXMLPropertyTextStreamReader::XML_EnumAttr<int>(TXMLPropertyFormatter&, char const*, int&, char const* const*);
// FUNCTION: SHH 0x10465980 ??$XML_EnumAttr@H@TXMLPropertyTextStreamWriter@@QAE_NAAUTXMLPropertyFormatter@@PBDAAHPBQBD@Z
template bool TXMLPropertyTextStreamWriter::XML_EnumAttr<int>(TXMLPropertyFormatter&, char const*, int&, char const* const*);
// FUNCTION: SHH 0x10465ae0 ??$XML_Element@UTWeaponAttackCapsule@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTWeaponAttackCapsule@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TWeaponAttackCapsule>(TXMLPropertyFormatter&, char const*, TWeaponAttackCapsule&, char const*, char const*);
