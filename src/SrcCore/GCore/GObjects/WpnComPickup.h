#ifndef WPNCOMPICKUP_H
#define WPNCOMPICKUP_H

#include "IWeapon.h"
#include "StdMathVector.h"

enum ePickupAction {
	PICKUP_ACTION_EQUIP = 0,
	PICKUP_ACTION_PACK = 1,
	PICKUP_ACTION_EQUIP_AND_PACK = 2,
	PICKUP_ACTION_COUNT = 3,
};

struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TArchive;
struct TXMLPropertyFormatter;

struct TWeaponComponentPickup : public TWeaponComponentBase {
	static const char* XML_GetName() { return "Pickup"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10441b60
	RTTI_DECLARE(TWeaponComponentPickup, TWeaponComponentBase) // FUNCTION: SHH 0x10441b80 // FUNCTION: SHH 0x10441bb0 // FUNCTION: SHH 0x10441c30 // FUNCTION: SHH 0x10441c60
private:
	int m_WeaponPickupPowerLevel; /* +0x010 */
	ePickupAction m_ePickupAction; /* +0x014 */
	float m_WeaponPickupDistance; /* +0x018 */
	TVector m_WeaponPickupTargetOffset; /* +0x020 */
	int pickupAction; /* +0x030 */
public:
	TWeaponComponentPickup();
	virtual ~TWeaponComponentPickup();
	virtual bool BeginAction(const int actionToFulfill, void* actionData);
	virtual bool EndAction(const int actionToFinish);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual bool HasActionAvailable(const int actionToFulfill, void* actionData);
	virtual bool Init(IWeapon* owner);
	virtual void InitInLevel();
	virtual bool Question(eWeaponQuestions questionAsked, void* questionData);
	virtual bool ReInitialize();
	virtual bool SerializeSaveGame(TArchive& archive);
	virtual void WeaponStateEntering(const eWeaponStates);
	virtual void WeaponStateExiting();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
}; // sizeof 0x40

#endif
