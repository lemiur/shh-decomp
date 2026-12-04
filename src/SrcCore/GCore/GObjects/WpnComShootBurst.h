#ifndef WPNCOMSHOOTBURST_H
#define WPNCOMSHOOTBURST_H

#include "WpnComShoot.h"

struct TWeaponComponentShootBurst : public TWeaponComponentShoot {
	static const char* XML_GetName() { return "ShootBurst"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x104423f0
	RTTI_DECLARE(TWeaponComponentShootBurst, TWeaponComponentBase) // FUNCTION: SHH 0x10442410 // FUNCTION: SHH 0x10442440 // FUNCTION: SHH 0x104424c0 // FUNCTION: SHH 0x104424f0
private:
	float m_BurstFireRate; /* +0x108 */
	float m_ElapsedSinceLastBurst; /* +0x10C */
	int m_BurstRounds; /* +0x110 */
	int m_AmmoInQueue; /* +0x114 */
	bool m_immediateBurst; /* +0x118 */
	float m_BurstAccuracy; /* +0x11C */
	float m_RapidShotPenalty; /* +0x120 */
	float m_RapidShotRate; /* +0x124 */
	int BurstsPerSec; /* +0x128 */
public:
	TWeaponComponentShootBurst();
	virtual ~TWeaponComponentShootBurst();
	virtual bool BeginAction(const int actionToFulfill, void* actionData);
	virtual bool EndAction(const int actionFinished);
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
}; // sizeof 0x12C

#endif
