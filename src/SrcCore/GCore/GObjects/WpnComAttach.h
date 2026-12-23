#ifndef WPNCOMATTACH_H
#define WPNCOMATTACH_H
#include "VariableOperationNames.h"
#include "IWeapon.h"
#include "StdIDString.hpp"

struct IObject;
struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TArchive;
struct TGTickParams;
struct TMatrix4;
struct TXMLPropertyFormatter;

struct TWeaponAttachMsg {
	IObject* m_pAttachTo; /* +0x000 */
	TIDString m_idsAttachPntName; /* +0x004 */
}; // sizeof 0x10

struct TWeaponComponentAttach : public TWeaponComponentBase {
	static const char* XML_GetName() { return "Attach"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10440fd0
	RTTI_DECLARE(TWeaponComponentAttach, TWeaponComponentBase) // FUNCTION: SHH 0x10440ff0 // FUNCTION: SHH 0x10441020 // FUNCTION: SHH 0x104410a0 // FUNCTION: SHH 0x104410d0
private:
	IObject* m_pAttachTo; /* +0x010 */
	TIDString m_idsAttachPntName; /* +0x014 */
public:
	TWeaponComponentAttach();
	virtual ~TWeaponComponentAttach();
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
