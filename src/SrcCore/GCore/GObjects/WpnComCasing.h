#ifndef WPNCOMCASING_H
#define WPNCOMCASING_H

#include "IWeapon.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct TRndModel;

struct TWeaponComponentCasing : public TWeaponComponentBase
{





	virtual const char* XML_GetInstName() const { return XML_GetName(); }
	RTTI_DECLARE(TWeaponComponentCasing, TWeaponComponentBase)
	static const char* XML_GetName() { return "Casing"; }
	TWeaponComponentCasing();
	virtual bool Init(IWeapon* owner);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Tick(const TGTickParams& params);
	virtual void PreCache(TXMLPropertyFormatter& f);
	virtual bool BeginAction(const int actionToFulfill, void* actionData);
	virtual bool EndAction(const int actionToFinish);
protected:
	TString m_modelName;
	bool m_ejectInstantly;
	TString m_attachmentName;
	float m_speedMin;
	float m_speedMax;
	float m_cylRadius;
	float m_cylHeight;
	float m_spinMin;
	float m_spinMax;
	float m_stopTime;
	float m_deathTime;
	float m_mass;
	float m_friction;
	float m_angularDamping;
	float m_linearDamping;
	TString m_sfxName;
	float m_minVelForSfx;
	float m_restitution;
	TResource<TRndModel> m_pModel;
};

#endif
