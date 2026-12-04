#ifndef WPNCOMAMMO_H
#define WPNCOMAMMO_H

#include "IWeapon.h"
#include "StdIDString.hpp"
#include "../../../Slayer/Standard/StdString.h"

struct TGMAttachment;
struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TArchive;
struct TGTickParams;
struct TXMLPropertyFormatter;
struct TMatrix4;
struct TVector;

struct TWeaponComponentAmmo : public TWeaponComponentBase {
	static const char* XML_GetName() { return "Ammo"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10441260
	RTTI_DECLARE(TWeaponComponentAmmo, TWeaponComponentBase) // FUNCTION: SHH 0x10441280 // FUNCTION: SHH 0x104412b0 // FUNCTION: SHH 0x10441330 // FUNCTION: SHH 0x10441360
private:
	int m_projectileTemplateID; /* +0x010 */
	int m_CurrentAmmoInClip; /* +0x014 */
	int m_AmmoPerClip; /* +0x018 */
	int m_UnloadedAmmo; /* +0x01C */
	int m_MaxUnloadedAmmo; /* +0x020 */
	int m_AmmoToReload; /* +0x024 */
	bool m_LoseAmmoLeftInClipOnReload; /* +0x028 */
	bool m_debugDrawAmmo; /* +0x029 */
	float m_stimulusGenTime; /* +0x02C */
	const TGMAttachment* m_pMuzzleAttachment; /* +0x030 */
	TIDString m_muzzleAttachmentPointName; /* +0x034 */
	TString ProjectileName; /* +0x040 */
public:
	int GetAmmoToReload() { return m_AmmoToReload; }
	int GetCurrentAmmoInClip() { return m_CurrentAmmoInClip; }
	int GetCurrentAmmoInClip() const { return m_CurrentAmmoInClip; }
	int GetAmmoPerClip() { return m_AmmoPerClip; }
	int GetUnloadedAmmo() { return m_UnloadedAmmo; }
	int GetUnloadedAmmo() const { return m_UnloadedAmmo; }
	int GetMaxUnloadedAmmo() const { return m_MaxUnloadedAmmo; }
	const TGMAttachment* GetMuzzleAttachment() const { return m_pMuzzleAttachment; }
	void SetCurrentAmmoInClip(int ammo) { m_CurrentAmmoInClip = ammo; }
	void SetUnloadedAmmo(int ammo) { m_UnloadedAmmo = ammo; }
	void SetMaxUnloadedAmmo(int ammo) { m_MaxUnloadedAmmo = ammo; }
	void SetAmmoPerClip(int clip) { m_AmmoPerClip = clip; }
	void SetAmmoToReload(int ammo) { m_AmmoToReload = ammo; }
	TWeaponComponentAmmo();
	virtual ~TWeaponComponentAmmo();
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
	void GetFireFromPoint(TMatrix4& firePoint, TVector& projectilePath, TVector& projectileOffset);
}; // sizeof 0x44

#endif
