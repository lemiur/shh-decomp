#ifndef WPNCOMEQUIP_H
#define WPNCOMEQUIP_H

#include "IWeapon.h"

struct TGMAttachment;
struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TArchive;
struct TGTickParams;
struct TMatrix4;
struct TXMLPropertyFormatter;

struct TWeaponComponentEquip : public TWeaponComponentBase {
	static const char* XML_GetName() { return "Equip"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10441440
	RTTI_DECLARE(TWeaponComponentEquip, TWeaponComponentBase) // FUNCTION: SHH 0x10441460 // FUNCTION: SHH 0x10441490 // FUNCTION: SHH 0x10441510 // FUNCTION: SHH 0x10441540
private:
	int m_handedness; /* +0x010 */
	bool m_CharacterLocked; /* +0x014 */
	bool m_CanBeKnockedLoose; /* +0x015 */
	TGMAttachment* m_MainHandAttachment; /* +0x018 */
	bool m_UseSecondary; /* +0x01C */
	bool m_bHeldPositionUpdated; /* +0x01D */
public:
	TWeaponComponentEquip();
	virtual ~TWeaponComponentEquip();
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
	TMatrix4 UpdateHeldPosition();
	virtual void WeaponStateEntering(const eWeaponStates);
	virtual void WeaponStateExiting();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
}; // sizeof 0x20

#endif
