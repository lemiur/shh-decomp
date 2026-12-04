#ifndef WPNCOMSHOOTAUTO_H
#define WPNCOMSHOOTAUTO_H

#include "WpnComShoot.h"

struct TWeaponComponentShootAuto : public TWeaponComponentShoot {
	static const char* XML_GetName() { return "ShootAuto"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x104421d0
	RTTI_DECLARE(TWeaponComponentShootAuto, TWeaponComponentBase) // FUNCTION: SHH 0x104421f0 // FUNCTION: SHH 0x10442220 // FUNCTION: SHH 0x104422a0 // FUNCTION: SHH 0x104422d0
private:
	GSound m_WindUpSound; /* +0x108 */
	GSound m_WindDownSound; /* +0x130 */
	float m_WindUpSpeed; /* +0x158 */
	float m_WindUpPercent; /* +0x15C */
	float m_AutomaticInaccuracy; /* +0x160 */
	float m_AutomaticMaximumInaccuracy; /* +0x164 */
	float m_AutomaticFireAccuracyDecrementRate; /* +0x168 */
	float m_AutomaticFireAccuracyDecrementAmount; /* +0x16C */
	float m_AutomaticFireAccuracyRegenRate; /* +0x170 */
	float m_AutomaticFireLastShotElapsed; /* +0x174 */
	float roundsPerSec; /* +0x178 */
public:
	float GetAutomaticFireAccuracyDecrementAmount();
	void SetAutomaticFireAccuracyDecrementAmount(float);
	TWeaponComponentShootAuto();
	virtual ~TWeaponComponentShootAuto();
	virtual bool BeginAction(const int actionToFulfill, void* actionData);
	virtual bool EndAction(const int actionFinished);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual bool HasActionAvailable(const int actionToFulfill, void* actionData);
	virtual bool Init(IWeapon* owner);
	virtual void InitInLevel();
	virtual void PreCache(TXMLPropertyFormatter& f);
	virtual bool Question(eWeaponQuestions questionAsked, void* questionData);
	virtual bool ReInitialize();
	virtual bool SerializeSaveGame(TArchive& archive);
	virtual void Tick(const TGTickParams& params);
	virtual void WeaponStateEntering(const eWeaponStates);
	virtual void WeaponStateExiting();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
}; // sizeof 0x17C

#endif
