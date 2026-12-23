#ifndef WPNCOMSHOOT_H
#define WPNCOMSHOOT_H
#include "VariableOperationNames.h"
#include "IWeapon.h"

struct TXMLPropertyFormatter;
struct ILightProjector;

struct TShootRangeInformation {
	float m_RangeLimit; /* +0x000 */
	float m_AccuracyInRange; /* +0x004 */
	float m_ToHitSpeed; /* +0x008 */
	void XML_Serialize(TXMLPropertyFormatter& f); // wpncomshoot.cpp:612
}; // sizeof 0xC

struct TShellCasingsFX {
	TShellCasingsFX() : m_shellCasingAttachmentPoint(0) {}
	void Setup(const TIDString& shellCasingFXId, const TIDString& shellCasingAttachmentId);
	void Init(IObject* owner);
	void Trigger(const IObject* owner);
	TIDString m_shellCasingFXId; /* +0x000 */
	TIDString m_shellCasingAttachmentId; /* +0x00C */
private:
	const TGMAttachment* m_shellCasingAttachmentPoint; /* +0x018 */
}; // sizeof 0x1C

struct TWeaponComponentShoot : public TWeaponComponentBase /* +0x0 */ {
	static const char* XML_GetName() { return "Shoot"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10441f30
	RTTI_DECLARE(TWeaponComponentShoot, TWeaponComponentBase) // FUNCTION: SHH 0x10441f50 // FUNCTION: SHH 0x10441f80 // FUNCTION: SHH 0x10442000 // FUNCTION: SHH 0x10442030
private:
	float m_FiringRate; /* +0x010 */
	float m_ElapsedSinceLastFire; /* +0x014 */
	int m_reticuleType; /* +0x018 */
	float m_AmmoPerShot; /* +0x01C */
	int m_AmmoUsedID; /* +0x020 */
	TArray<TShootRangeInformation> m_ShootRangeInformation; /* +0x024 */
	int m_FireGroup; /* +0x044 */
	TArray<TFXHandle *> m_pMuzzleFireFX; /* +0x048 */
	TIDString m_muzzleFireFXName; /* +0x068 */
	ILightProjector* m_pLightMuzzleFlashForward; /* +0x074 */
	ILightProjector* m_pLightMuzzleFlashBack; /* +0x078 */
	ILightProjector* m_pLightFlashlight; /* +0x07C */
	TShellCasingsFX m_shellCasingFX; /* +0x080 */
	GSound m_SoundFire; /* +0x09C */
	TString m_SoundFireFile; /* +0x0C4 */
	GSound m_SoundNoAmmo; /* +0x0C8 */
	TString m_SoundNoAmmoFile; /* +0x0F0 */
	float m_FireSoundRange; /* +0x0F4 */
	TString m_RumbleFire; /* +0x0F8 */
	int m_Ranking; /* +0x0FC */
	bool m_bInitialized; /* +0x100 */
	int RoundsPerSec; /* +0x104 */
public:
	float GetFiringRate() { return m_FiringRate; }
	float GetElapsedSinceLastFire() { return m_ElapsedSinceLastFire; }
	int GetFireGroup() { return m_FireGroup; }
	void SetFiringRate(float rate);
	TWeaponComponentShoot();
	virtual ~TWeaponComponentShoot(); // override
	virtual bool BeginAction(const int actionToFulfill, void* actionData); // override
	virtual bool EndAction(const int actionFinished); // override
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output); // override
	virtual bool HasActionAvailable(const int actionToFulfill, void* actionData); // override
	virtual bool Init(IWeapon* owner); // override
	virtual void InitInLevel(); // override
	virtual void PreCache(TXMLPropertyFormatter& f); // override
	virtual bool Question(eWeaponQuestions questionAsked, void* questionData); // override
	virtual bool ReInitialize(); // override
	virtual bool SerializeSaveGame(TArchive& archive); // override
	virtual void Tick(const TGTickParams& params); // override
	virtual void WeaponStateEntering(const eWeaponStates); // override
	virtual void WeaponStateExiting(); // override
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override
}; // sizeof 0x108

#endif
