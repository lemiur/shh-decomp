#ifndef WPNCOMPACK_H
#define WPNCOMPACK_H

#include "IWeapon.h"

struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TArchive;
struct TGTickParams;
struct TXMLPropertyFormatter;

struct TWeaponComponentPack : public TWeaponComponentBase {
	static const char* XML_GetName() { return "Pack"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10441950
	RTTI_DECLARE(TWeaponComponentPack, TWeaponComponentBase) // FUNCTION: SHH 0x10441970 // FUNCTION: SHH 0x104419a0 // FUNCTION: SHH 0x10441a20 // FUNCTION: SHH 0x10441a50
private:
	int m_MaxNumberPacked; /* +0x010 */
	bool m_MaxPackedIncludesHeld; /* +0x014 */
	int m_WeaponSlot; /* +0x018 */
	int m_WeaponsPerSlot; /* +0x01C */
public:
	TWeaponComponentPack();
	virtual ~TWeaponComponentPack();
	virtual bool BeginAction(const int actionToFulfill, void* actionData);
	virtual bool EndAction(const int actionToFinish);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual bool HasActionAvailable(const int actionToFulfill, void* actionData);
	virtual bool Init(IWeapon* owner);
	virtual void InitInLevel();
	virtual bool Question(eWeaponQuestions questionAsked, void* questionData);
	virtual bool ReInitialize();
	virtual bool SerializeSaveGame(TArchive& archive);
	virtual void Tick(const TGTickParams& params);
	virtual void WeaponStateEntering(const eWeaponStates);
	virtual void WeaponStateExiting();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
}; // sizeof 0x20

#endif
