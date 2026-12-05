#ifndef IWEAPON_H
#define IWEAPON_H

#include "StdDynArray.hpp"
#include "IPickup.h"
#include "StdIDString.hpp"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "CameraTools.h"
#include "StdRtti.h"

enum eWeaponStates {
	WEAPONSTATE_EXIST = 0,
	WEAPONSTATE_BUSY = 1,
	WEAPONSTATE_READY = 2,
	WEAPONSTATE_USE = 3,
	WEAPONSTATE_DROPPING = 4,
	WEAPONSTATE_FADE = 5,
	WEAPONSTATE_COUNT = 6,
};

enum eWeaponActions
{
	WEAPON_ACTION_ADDAMMO = 0,
	WEAPON_ACTION_DROP = 1,
	WEAPON_ACTION_EQUIP = 2,
	WEAPON_ACTION_FIREAMMO = 3,
	WEAPON_ACTION_MELEE = 4,
	WEAPON_ACTION_PACK = 5,
	WEAPON_ACTION_PICKUP = 6,
	WEAPON_ACTION_RELOAD = 7,
	WEAPON_ACTION_SCOPE = 8,
	WEAPON_ACTION_SETAMMO = 9,
	WEAPON_ACTION_SHOOT = 10,
	WEAPON_ACTION_SHOOT_AUTO = 11,
	WEAPON_ACTION_SHOOT_BURST = 12,
	WEAPON_ACTION_UPDATEHOLD = 13,
	WEAPON_ACTION_DEBUG_CLIP_INFO = 14,
	WEAPON_ACTION_ATTACH = 15,
	WEAPON_ACTION_GLOW_TOGGLE = 16,
	WEAPON_ACTION_GLOW_ON = 17,
	WEAPON_ACTION_GLOW_OFF = 18,
	WEAPON_ACTION_GLOW_SET_SCALE = 19,
	WEAPON_ACTION_GHOSTED = 20,
	WEAPON_ACTION_UNGHOSTED = 21,
	WEAPON_ACTION_INSPECT = 22,
	WEAPON_ACTION_START_HEAD_TRACKING = 23,
	WEAPON_ACTION_STOP_HEAD_TRACKING = 24,
	WEAPON_ACTION_COUNT = 25,
};

enum eShootFromMode {
	SHOOTFROM_GUN = 0,
	SHOOTFROM_CAMERA = 1,
	SHOOTFROM_CAMERAPOSONCHARPLANE = 2,
	SHOOTFROM_CHARPOSONCAMERAVEC = 3,
	SHOOTFROM_INFRONTOFCAMERA = 4,
};

enum eWeaponComponentTypes {
	WEAPON_COMPONENT_BASE = 0,
	WEAPON_COMPONENT_AMMO = 1,
	WEAPON_COMPONENT_DROP = 2,
	WEAPON_COMPONENT_EQUIP = 3,
	WEAPON_COMPONENT_MELEE = 4,
	WEAPON_COMPONENT_PACK = 5,
	WEAPON_COMPONENT_PICKUP = 6,
	WEAPON_COMPONENT_SCOPE = 7,
	WEAPON_COMPONENT_SHOOT = 8,
	WEAPON_COMPONENT_SHOOTAUTO = 9,
	WEAPON_COMPONENT_SHOOTBURST = 10,
	WEAPON_COMPONENT_OMNILIGHT = 11,
	WEAPON_COMPONENT_ATTACH = 12,
	WEAPON_COMPONENT_COUNT = 13,
};

enum eWeaponStartingPhysics {
	WEAPON_DYNAMIC = 0,
	WEAPON_KEYFRAMED = 1,
	WEAPON_FIXED = 2,
};

struct TWeaponFireQuestionInfo {
	int fireGroup; /* +0x000 */
	int fireMode; /* +0x004 */
}; // sizeof 0x8

struct TWeaponReticuleTypeQuestionInfo : public TWeaponFireQuestionInfo /* +0x0 */ {
	TWeaponReticuleTypeQuestionInfo() : TWeaponFireQuestionInfo(), m_out_reticuleType(0) {}
	int m_out_reticuleType; /* +0x008 */
}; // sizeof 0xC

struct TWeaponMaxRangeQuestionInfo : public TWeaponFireQuestionInfo /* +0x0 */ {
	TWeaponMaxRangeQuestionInfo() : TWeaponFireQuestionInfo(), m_out_max_range(0.0f) {}
	float m_out_max_range; /* +0x008 */
}; // sizeof 0xC

struct TWeaponMuzzleVelocityQuestionInfo : public TWeaponFireQuestionInfo /* +0x0 */ {
	TWeaponMuzzleVelocityQuestionInfo() : TWeaponFireQuestionInfo(), m_out_velocity(0.0f) {}
	float m_out_velocity; /* +0x008 */
}; // sizeof 0xC

struct TAmmoFireInfo {
	int m_ammoID; /* +0x000 */
	int m_ammoUsed; /* +0x004 */
	float m_accuracy; /* +0x008 */
}; // sizeof 0xC

struct TWeaponAmmoQuestionInfo {
	TWeaponAmmoQuestionInfo() : m_out_clip_ammo(0), m_out_unloaded_ammo(0) {}
	int m_out_clip_ammo; /* +0x000 */
	int m_out_unloaded_ammo; /* +0x004 */
}; // sizeof 0x8

struct TWeaponAccuracyQuestionInfo {
	float accuracy; /* +0x000 */
	float distance; /* +0x004 */
	int group; /* +0x008 */
	int mode; /* +0x00C */
}; // sizeof 0x10

struct TAmmoSetInfo {
	int m_clipAmount; /* +0x000 */
	int m_unloadedAmount; /* +0x004 */
}; // sizeof 0x8

namespace HavokAnimationAPI { struct THavokAnimData; }
struct TXMLPropertyFormatter;
struct TWeaponComponentBase;
struct IWeapon;
struct TFXHandle;
struct IStreamedCinematicManager;
struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TEventParams_Die;
struct TEventParams_TakeDamage;
struct TArchive;
struct TInstRenderData;
struct TGTickParams;
struct ICharacter;

enum eWeaponQuestions {
	WEAPON_QUESTION_ACCURACY = 0,
	WEAPON_QUESTION_AIMING = 1,
	WEAPON_QUESTION_AMMOAMOUNT = 2,
	WEAPON_QUESTION_AMMOINCLIP = 3,
	WEAPON_QUESTION_AMMOMAXIMUMS = 4,
	WEAPON_QUESTION_AMMOPERSHOT = 5,
	WEAPON_QUESTION_CANRELOAD = 6,
	WEAPON_QUESTION_EQUIPPED = 7,
	WEAPON_QUESTION_FASTFIRE = 8,
	WEAPON_QUESTION_FASTRELOAD = 9,
	WEAPON_QUESTION_FIREPOINT = 10,
	WEAPON_QUESTION_ISFIRING = 11,
	WEAPON_QUESTION_MAXRANGE = 12,
	WEAPON_QUESTION_MELEE = 13,
	WEAPON_QUESTION_MODIFYDAMAGE = 14,
	WEAPON_QUESTION_MUZZLEVELOCITY = 15,
	WEAPON_QUESTION_RANGED = 16,
	WEAPON_QUESTION_RANK = 17,
	WEAPON_QUESTION_RANK_MELEE = 18,
	WEAPON_QUESTION_RANK_RANGED = 19,
	WEAPON_QUESTION_READYTOFIRE = 20,
	WEAPON_QUESTION_RETICULETYPE = 21,
	WEAPON_QUESTION_UPGRADELEVEL = 22,
	WEAPON_QUESTION_SUPPORTS_GLOW = 23,
	WEAPON_QUESTION_BEING_INSPECTED = 24,
	WEAPON_QUESTION_COUNT = 25,
};

struct TWeaponComponentBase : public TRTTI /* +0x0 */ {
	RTTI_DECLARE(TWeaponComponentBase, TRTTI) // FUNCTION: SHH 0x10440c20 // FUNCTION: SHH 0x10440c50 // FUNCTION: SHH 0x10440cf0 // FUNCTION: SHH 0x10440d20 // iweapon.h:242
	virtual const char* XML_GetInstName() const; // vtbl slot 5, iweapon.h:241
	static const char* XML_GetName(); // iweapon.h:241
	unsigned int GetType() { return m_type; } // iweapon.h:264
	IWeapon* GetOwner() { return m_owner; } // iweapon.h:265
	bool GetInUse() { return m_inUse; } // iweapon.h:266
	void SetType(unsigned int newType) { m_type = newType; } // iweapon.h:272
	void SetOwner(IWeapon* newOwner) { m_owner = newOwner; }
	void SetInUse(bool inUse) { m_inUse = inUse; } // iweapon.h:274
	TWeaponComponentBase(); // iweapon.cpp:104
	virtual ~TWeaponComponentBase(); // override, iweapon.cpp:109
	virtual bool BeginAction(const int actionToFulfill, void* actionData); // vtbl slot 6, iweapon.cpp:113
	virtual bool EndAction(const int actionToFinished); // vtbl slot 7, iweapon.cpp:118
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output); // vtbl slot 8, iweapon.cpp:123
	virtual bool HasActionAvailable(const int actionToFulfill, void* actionData); // vtbl slot 9, iweapon.cpp:128
	virtual bool Init(IWeapon* owner); // vtbl slot 10, iweapon.cpp:133
	virtual void InitInLevel(); // vtbl slot 11, iweapon.cpp:139
	virtual void PreCache(TXMLPropertyFormatter& f); // vtbl slot 12, iweapon.h:301
	virtual bool Question(eWeaponQuestions questionAsked, void* questionData); // vtbl slot 13, iweapon.h:304
	virtual bool ReInitialize(); // vtbl slot 14, iweapon.cpp:143
	virtual bool SerializeSaveGame(TArchive& archive); // vtbl slot 15, iweapon.cpp:148
	virtual void Tick(const TGTickParams& params); // vtbl slot 16, iweapon.cpp:153
	virtual void WeaponStateEntering(const eWeaponStates); // vtbl slot 17, iweapon.cpp:157
	virtual void WeaponStateExiting(); // vtbl slot 18, iweapon.cpp:161
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 19, iweapon.cpp:165
private:
	unsigned int m_type; /* +0x004 */
	IWeapon* m_owner; /* +0x008 */
	bool m_inUse; /* +0x00C */
}; // sizeof 0x10

struct TWeaponXMLPreCacher {
	struct TAnimation {
		TString m_strAnimName; /* +0x000 */
		void XML_Serialize(TXMLPropertyFormatter& f); // iweapon.cpp:1139
	}; // sizeof 0x4
	TString m_Mesh; /* +0x000 */
	TString m_ChunkMesh; /* +0x004 */
	TIDString m_idsBreakFX; /* +0x008 */
	TArray<TWeaponXMLPreCacher::TAnimation> m_animations; /* +0x014 */
	TArray<TWeaponComponentBase *> m_dummy; /* +0x034 */
	TString m_destroyedWeaponName; /* +0x054 */
	void XML_Serialize(TXMLPropertyFormatter& f); // iweapon.cpp:1154
	void Precache(); // iweapon.cpp:1173
}; // sizeof 0x58

struct TWeaponAnimationData {
	TIDString m_animationName; /* +0x000 */
	TResource<HavokAnimationAPI::THavokAnimData> m_animationHandle; /* +0x00C */
	void XML_Serialize(TXMLPropertyFormatter& f); // iweapon.cpp:91
}; // sizeof 0x10

// Member offsets in the comments are PC (X360 + 0x10 from IInstance).
struct IWeapon : public IPickup /* +0x0 */ {
	INSTANCE_DECLARE(IWeapon, IPickup, true) // FUNCTION: SHH 0x10440db0 // FUNCTION: SHH 0x10440de0 // FUNCTION: SHH 0x10440e80 // FUNCTION: SHH 0x10440eb0 // FUNCTION: SHH 0x10440ed0 // FUNCTION: SHH 0x10440f90
	TString m_name; /* +0x640 */
	TString m_fileName; /* +0x644 */
	int m_defaultFireGroup; /* +0x648 */
	int m_defaultFireMode; /* +0x64C */
	int m_EquipType; /* +0x650 */
	int m_ClaimedID; /* +0x654 */
	bool m_collideWithCharacter; /* +0x658 */
	TString m_destroyedWeapon; /* +0x65C */
	TIDString m_breakFX; /* +0x660 */
	TFXHandle* m_breakFXHandle; /* +0x66C */
	TString m_breakSoundFile; /* +0x670 */
	GSound m_breakSound; /* +0x674 */
	TVector m_breakOffsetPos; /* +0x6A0 */
	TArray<TWeaponComponentBase *> m_components; /* +0x6B0 */
	TSmoother<float> m_accuracyMod; /* +0x6D0 */
	bool m_readyToBreak; /* +0x6E4 */
	TArray<TWeaponAnimationData> m_animations; /* +0x6E8 */
	float m_currentAnimElapsed; /* +0x708 */
	float m_currentAnimLength; /* +0x70C */
	float m_currentAnimTween; /* +0x710 */
	float m_animTween; /* +0x714 */
	bool m_animCurrentlyPlaying; /* +0x718 */
	bool m_animIsLooping; /* +0x719 */
	bool m_animHasPlayed; /* +0x71A */
	bool m_keepHeldWhenDead; /* +0x71B */
private:
	bool m_serializeWorldMatrix; /* +0x71C */
public:
	unsigned int m_startingPhysics; /* +0x720 */
	int m_ammoLastFrame; /* +0x724 */
	bool m_bWpnPosUpdated; /* +0x728 */
	TMatrix4 m_WpnPos; /* +0x730 */
	TString instanceName; /* +0x770 */
	TString fileName; /* +0x774 */
	TString chunkName; /* +0x778 */
	eWeaponStates m_prevState; /* +0x77C */
	eWeaponStates m_currentState; /* +0x780 */
	IWeapon(); // iweapon.cpp:185
	virtual ~IWeapon(); // override, iweapon.cpp:195
	IWeapon& operator=(IWeapon& srcWeapon); // iweapon.cpp:225
	virtual bool BeginAction(const int actionToFulfill, void* actionData); // vtbl slot 316, iweapon.cpp:350
	virtual void ChangeState(const eWeaponStates); // vtbl slot 317, iweapon.cpp:572
	virtual bool DoesBallisticHitTarget(int targetID); // vtbl slot 318, iweapon.cpp:597
	virtual bool EndAction(const int actionToFinish); // vtbl slot 319, iweapon.cpp:674
	virtual void Event_CineStart(IStreamedCinematicManager* pStrmCinMgr); // override, iweapon.cpp:688
	virtual void Event_CineEnd(); // override, iweapon.cpp:694
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output); // override, iweapon.cpp:700
	virtual void Event_Die(TEventParams_Die& params); // override, iweapon.cpp:727
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params); // override, iweapon.cpp:732
	virtual void FireEvent(int group, int mode, int style, const TVector& target); // override, iweapon.cpp:760
	virtual const char* GetName() const { return *m_name; } // override, iweapon.h:477 // FUNCTION: SHH 0x10440ee0
	virtual int HasActionAvailable(const int actionToFulfill, void* actionData); // vtbl slot 320, iweapon.cpp:888
	virtual bool Init(); // override, iweapon.cpp:899
	virtual void InitInLevel(); // override, iweapon.cpp:1037
	void Parent_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output); // iweapon.cpp:1082
	virtual void PlayAnimation(char* animName, bool loop, float speed, short skipTicks, float fTweenTime); // override, iweapon.cpp:1088
	virtual void PreCache(); // override, iweapon.cpp:1124
	static void PreCache(const TString& weaponName); // iweapon.cpp:1236
	static void PreCache(const char* weaponName); // iweapon.cpp:1207
	virtual void Prop_Serialize(); // override, iweapon.cpp:1249
	virtual bool ReInitialize(); // vtbl slot 321, iweapon.cpp:1266
	virtual bool SerializeSaveGame(TArchive& archive); // override, iweapon.cpp:1288
	virtual bool SerializePersistentData(TArchive& aArchive); // override, iweapon.cpp:1304
	static void SetShootFromMode(eShootFromMode shootFromMode, float param); // iweapon.cpp:1281
	static eShootFromMode GetShootFromMode(); // iweapon.cpp:878
	static float GetShootFromModeParam(); // iweapon.cpp:883
	void SetAmmoLastFrame(int);
	int GetAmmoLastFrame();
	virtual void SlayEd_Init(); // override on PC, iweapon.cpp:1330
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override on PC, iweapon.cpp:1358
	virtual void StopAnimation(); // override, iweapon.cpp:1368
	virtual void Tick(const TGTickParams& params); // override, iweapon.cpp:1383
	virtual void Ghost(); // override, iweapon.cpp:1482
	virtual void UnGhost(); // override, iweapon.cpp:1493
	virtual TMatrix4 UpdateHeldPosition(float elapsedTime, bool bApplyNewMatrix); // override, iweapon.cpp:1503
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 322, iweapon.cpp:1796
	bool m_bHasRangedComponent; /* +0x784 */
	virtual bool Weapon_HasRangedComponent() { return m_bHasRangedComponent; } // override, iweapon.h:536 // FUNCTION: SHH 0x10440f10
	bool m_bHasMeleeComponent; /* +0x785 */
	virtual bool Weapon_HasMeleeComponent() { return m_bHasMeleeComponent; } // override, iweapon.h:538 // FUNCTION: SHH 0x10440f30
	virtual bool Weapon_CanAutoFire(); // override, iweapon.cpp:1527
	virtual bool Weapon_CanBurstFire(); // override, iweapon.cpp:1532
	virtual bool Weapon_CanFastFire(); // vtbl slot 323, iweapon.cpp:1537
	virtual bool Weapon_CanFastReload(); // vtbl slot 324, iweapon.cpp:1551
	virtual bool Weapon_FireReady(int group, int mode); // override, iweapon.cpp:1565
	virtual float Weapon_GetAccuracy(int group, int mode, float distance); // vtbl slot 325, iweapon.cpp:1634
	virtual void Weapon_GetAmmoAmount(int& ammoInClip, int& ammoLeft); // vtbl slot 326, iweapon.cpp:1584
	virtual void Weapon_GetAmmoPerShot(int& ammoPerShot); // vtbl slot 327, iweapon.cpp:1606
	virtual void Weapon_GetAmmoMaximums(int& clipSize, int& maxAmmoUnloaded); // vtbl slot 328, iweapon.cpp:1595
	virtual void Weapon_SetAmmoAmount(int ammoInClip, int ammoUnloaded); // vtbl slot 329, iweapon.cpp:1758
	virtual int Weapon_GetRankingMelee(); // vtbl slot 330, iweapon.cpp:1657
	virtual int Weapon_GetRankingRanged(); // vtbl slot 331, iweapon.cpp:1670
	virtual int Weapon_GetReticuleType(int group, int mode); // vtbl slot 332, iweapon.cpp:1615
	void Weapon_GetUpgradeLevel(int& level); // iweapon.cpp:1683
	virtual bool Weapon_HasAmmo(); // override, iweapon.cpp:1694
	virtual bool Weapon_IsAbleToReload(); // override, iweapon.cpp:1710
	virtual bool Weapon_IsFiring(); // vtbl slot 333, iweapon.cpp:1726
	virtual bool Weapon_GeneralComponentQuestion(int eQuestion, void* pData); // vtbl slot 334, iweapon.cpp:1738
	virtual void Weapon_ReloadAmmo(bool bUnlimited); // override, iweapon.cpp:1750
	virtual void Weapon_SetAccuracyMod(float accuracyMod, float interpSecs) { m_accuracyMod.SetNewTarget(accuracyMod); m_accuracyMod.SetSmoothTime(interpSecs); } // vtbl slot 335, iweapon.h:562 // FUNCTION: SHH 0x10440f50
	virtual bool Weapon_AddAmmo(int amount); // override, iweapon.cpp:1518
	virtual void GetComponents(const char* componentName, TArray<TWeaponComponentBase *>& dComponentList) const; // vtbl slot 336, iweapon.cpp:1769
	virtual TWeaponComponentBase* GetComponent(const char* componentName) const; // vtbl slot 337, iweapon.cpp:1781
	virtual void BeHeld(ICharacter* pCharacter, bool bShow); // override, iweapon.cpp:444
	virtual int Break(); // override, iweapon.cpp:519
	virtual bool CanEquip() const; // override, iweapon.cpp:562
	virtual bool CanPack(ICharacter* pCharacter) const; // override, iweapon.cpp:567
	virtual void Pack(); // override, iweapon.cpp:1076
	virtual void BePickedUp(ICharacter* pCharacter); // override, iweapon.cpp:477
	virtual void BeOwned(ICharacter* pCharacter); // override, iweapon.cpp:470
	virtual void BeDropped(); // override, iweapon.cpp:364
	bool GlowDisabled() const { return m_bGlowDisabled; } // iweapon.h:597
	void GlowDisabled(bool val) { m_bGlowDisabled = val; } // iweapon.h:598
protected:
	static eShootFromMode sm_shootFromMode;
	static float sm_shootFromModeParam;
	bool m_bGlowDisabled; /* +0x786 */
}; // sizeof 0x790 (X360: 0x780)

struct TWeaponComponentPrecacheController
{
	TWeaponComponentBase* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

#endif
