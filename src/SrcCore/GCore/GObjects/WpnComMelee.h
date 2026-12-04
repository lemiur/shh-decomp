#ifndef WPNCOMMELEE_H
#define WPNCOMMELEE_H

#include "IWeapon.h"
#include "StdDynArray.hpp"
#include "StdMathVector.h"

enum eMeleeDamageType {
	MELEE_DMG_TYPE_NONE = 0,
	MELEE_DMG_TYPE_COUNT = 1,
};

struct TXMLPropertyFormatter;

struct TWeaponAttackCapsule {
	TWeaponAttackCapsule();
	void Init(IWeapon* weapon);
	void XML_Serialize(TXMLPropertyFormatter& f);
	TVector m_originOffset; /* +0x000 */
	TVector m_endPoint; /* +0x010 */
	float m_radius; /* +0x020 */
	bool m_autoGen; /* +0x024 */
	float m_scaleRadiusOverride; /* +0x028 */
	float m_scaleLengthOverride; /* +0x02C */
}; // sizeof 0x30

struct TEventParams_Bump;
struct TEventOutput_Bump;
struct IObject;
struct TArchive;
struct TGTickParams;

struct TWeaponComponentMelee : public TWeaponComponentBase {
	static const char* XML_GetName() { return "Melee"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10441790
	RTTI_DECLARE(TWeaponComponentMelee, TWeaponComponentBase) // FUNCTION: SHH 0x104417b0 // FUNCTION: SHH 0x104417e0 // FUNCTION: SHH 0x10441860 // FUNCTION: SHH 0x10441890
private:
	TArray<unsigned int> m_HitObjectIDs; /* +0x010 */
	eMeleeDamageType m_DmgType; /* +0x030 */
	float m_AttackTrample; /* +0x034 */
	float m_WeaponBlockThreshold; /* +0x038 */
	float m_WpnAtkHitSelfDamage; /* +0x03C */
	float m_WpnAtkMissSelfDamage; /* +0x040 */
	int m_WpnClassAtkPower; /* +0x044 */
	int m_WpnClassBlkPower; /* +0x048 */
	int m_MeleeHandedness; /* +0x04C */
	int m_MeleeWpnRating; /* +0x050 */
	float m_PowerLevel; /* +0x054 */
	bool m_HitSomething; /* +0x058 */
	TWeaponAttackCapsule m_AttackCapsule; /* +0x060 */
	TVector m_lastPosition; /* +0x090 */
	TVector m_lastUsedPosition; /* +0x0A0 */
	bool m_bOnMoreTick; /* +0x0B0 */
	int dmgType; /* +0x0B4 */
public:
	static bool s_bUseOldCollisionMethod;
	TWeaponComponentMelee();
	virtual ~TWeaponComponentMelee();
	virtual bool BeginAction(const int actionToFulfill, void* actionData);
	virtual bool EndAction(const int actionToFinish);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual bool HasActionAvailable(const int actionToFulfill, void* actionData);
	bool Ignores(const IObject* pObj);
	virtual bool Init(IWeapon* owner);
	virtual void InitInLevel();
	virtual bool Question(eWeaponQuestions questionAsked, void* questionData);
	virtual bool ReInitialize();
	virtual bool SerializeSaveGame(TArchive& archive);
	virtual void Tick(const TGTickParams& params);
	virtual void WeaponStateEntering(const eWeaponStates);
	virtual void WeaponStateExiting();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	void ScaleAttackRadius(float fScaleRadius, float fScaleLength);
}; // sizeof 0xC0

#endif
