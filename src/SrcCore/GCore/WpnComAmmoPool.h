#ifndef WPNCOMAMMOPOOL_H
#define WPNCOMAMMOPOOL_H

#include "GObjects/WpnComAmmo.h"

struct TWeaponComponentAmmoPool : public TWeaponComponentAmmo
{








	virtual const char* XML_GetInstName() const { return XML_GetName(); }
	RTTI_DECLARE(TWeaponComponentAmmoPool, TWeaponComponentBase)
	static const char* XML_GetName() { return "AmmoPool"; }
private:
	int m_ammoPoolID;
	bool m_playerOnlyPool;
public:
	TWeaponComponentAmmoPool();
	virtual ~TWeaponComponentAmmoPool();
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
};

#endif
