#ifndef ICHARACTER_H
#define ICHARACTER_H

#include "IEntity.h"
#include "StdDynArray.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMem_Track.h"
#include "AnimPreview.h"
#include "GPhysicsData.h"
#include "IWoundManager.h"
#include "TCharacterHeadTracker.h"
#include "ReactionSystem.h"
#include "../../GMesh/GMMeshSpec.h"
#include "../../GScriptCore/Scripting.h"
#include "../../../Slayer/StdGlobal/StdGlobalLocalizedText.h"

struct TXMLPropertyFormatter;
struct TInstRenderDataMesh;
struct TDialogueCharTable;
struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TEventParams_Touch;
struct TEventParams_UnTouch;
struct TRndLight;
namespace physics { struct TPhantom; }
#include "TMeshInfo.h"
namespace physics { struct TCharacterProxy; }
struct TCharacterProfile;
struct TGMAnimMeshAHO;
namespace scripting { struct TScriptCharacter; }
struct TCharState;
struct TCharScriptData;
struct IObject;
struct TCommitCharacterPhysics;
struct ICharacterCapsules;
struct TReactionExt;
struct TDelayedScript;
struct TCharEventManager;
struct TCharacterLoadInfo;
struct TCharacterBoneInfo;
struct TFootstepManager;
struct IInteractiveMesh;
struct TGameFacialAnimation;
struct TAI;
struct TGTickParams;
struct TResourceManager;
struct TCharacterInventory;
struct ITriggerSequence;
struct TAITrans;
struct IPickup;
struct TWatchText;
namespace scripting { struct TSequence; }
struct TAttackInfo;
struct TAttackTable;
struct TGMMesh;
struct TGTargetProspect;
struct TGTargeterTransform;
struct TEventParams_Bump;
struct TAttackCollision;
struct TImmunityEntry;
struct TRegisterCapsule;
struct TGDamage;
struct TArchive;
namespace physics { struct TCollisionRep; }
struct TGMAttachment;
struct TRotation;
struct TBoundBox;
struct TDebugDrawOptions;
struct TResource_Base;
struct TSequenceUsageTracker;
struct TWeaponProjectile;
struct IScriptProjectile;
struct TEventParams_LoseParent;
struct ITriggerActivate;
struct TEventParams_HearNoise;
struct TEventParams_TakeDamage;
struct TEventOutput_Bump;
template <class T> class hkArray;
struct hkpRootCdPoint;
struct hkpSimplexSolverInput;
struct hkpCharacterObjectInteractionEvent;
struct hkpCharacterObjectInteractionResult;
struct TEventParams_PostPhysics;
struct TEventParams_InitiateDeath;
struct TEventParams_Die;
struct IStreamedCinematicManager;
struct TEventParams_Timer;
struct TScriptMessage;
struct ICharacterParams;
struct TAttackCollisionBoneData;
struct ITeleportTarget;




















// The per-character XML file that names the footstep rules, event files, capsule files and bone info file to
// load for a character.
struct TCharacterLoadInfo {
	// vfptr /* +0x000 */, 3-slot vtable
	static const char* XML_GetRootName() { return "CharacterLoadInfo"; } // icharacter.h:117
	TCharacterLoadInfo(); // icharacter.cpp:198
	virtual ~TCharacterLoadInfo(); // vtbl slot 0, icharacter.cpp:202
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 1, icharacter.cpp:206
	virtual void PreCache(); // vtbl slot 2, icharacter.cpp:214
	TArray<TString> m_eventFiles; /* +0x004 */
	TArray<TString> m_capsuleFiles; /* +0x024 */
	TString m_customFootstepRuleFile; /* +0x044 */
	TString m_customBoneInfoFile; /* +0x048 */
}; // sizeof 0x4C

// The names of a character's head, chest and aim-target bones, and of the attachment for each hand's weapon.
struct TCharacterBoneInfo {
	// vfptr /* +0x000 */, 3-slot vtable
	static const char* XML_GetRootName() { return "CharacterBoneInfo"; } // icharacter.h:131
	TCharacterBoneInfo(); // icharacter.cpp:264
	virtual ~TCharacterBoneInfo(); // vtbl slot 0, icharacter.cpp:268
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 1, icharacter.cpp:272
	virtual void PreCache(); // vtbl slot 2, icharacter.cpp:281
	TIDString m_headBoneName; /* +0x004 */
	TIDString m_chestBoneName; /* +0x010 */
	TIDString m_targetingBone; /* +0x01C */
	TIDString m_rightWeaponAttachment; /* +0x028 */
	TIDString m_leftWeaponAttachment; /* +0x034 */
}; // sizeof 0x40
// Splits the body height into low, middle and high hit zones, and keeps debug counters for recent hits.
struct TDynamicHeightData {
	float p1;
	float p2;
	int debugHitCount[3];
	TDynamicHeightData() : p1(0.33f), p2(0.66f)
	{
		for (int i = 0; i < 3; ++i)
			debugHitCount[i] = 0;
	}
};

// The gravity scale and environment collision setting that a character had before a cinematic, to be put back
// after it. Whether animations moved it is saved too, but never read.
struct TCinematicsSaveInfo {
	bool bInitialized;
	bool bAnimTranslate;
	float fScaleGravity;
	bool bEnvironCollisions;
	TCinematicsSaveInfo() : bInitialized(false) {}
};

enum EDialogHitZone {
	HZ_Undefined = 0,
	HZ_Head = 1,
	HZ_Middle = 2,
	HZ_Low = 3,
};
// What the dialogue system remembers about a character: recent hits, items, enemies and spoken lines.
struct TDialogueData {
	bool m_bDisabled;
	float OldHealth;
	unsigned int acquiredNewEnemy;
	ICharacter* OldEnemy;
	float LastAttemptedSpeakTime;
	float LastSpeakTime;
	int LastSpokenLine;
	TString Command;
	TString OldCommand;
	int m_lastPickup;
	int m_lastHitTarget;
	int m_lastHitBy;
	int m_lastAttackItemHit;
	int m_lastItemHitBy;
	int m_lastHitClearTicks;
	int m_lastGiveItem;
	TString m_bufferDialog;
	int m_bufferTicks;
	int m_lastState;
	TBitField<96> m_lastCategory;
	EDialogHitZone m_lastHitZone;
	float m_lastHitDamage;
	bool m_wasDead;
	TVector m_lastVelocity;
	TDialogueCharTable* m_charTable;
	TDialogueData() // FUNCTION: SHH 0x10539ec0
	{
		m_bDisabled = false;
		acquiredNewEnemy = 0;
		OldHealth = 0.0f;
		OldEnemy = 0;
		LastAttemptedSpeakTime = 0.0f;
		LastSpeakTime = 0.0f;
		LastSpokenLine = -1;
		m_lastPickup = 0;
		m_lastHitTarget = 0;
		m_lastHitBy = 0;
		m_lastAttackItemHit = 0;
		m_lastItemHitBy = 0;
		m_lastGiveItem = 0;
		m_lastHitClearTicks = 0;
		m_bufferTicks = 0;
		m_lastHitZone = HZ_Undefined;
		m_lastHitDamage = 0.0f;
		m_charTable = 0;
		m_lastState = 0;
		m_wasDead = false;
		m_lastVelocity.Set(0.0f, 0.0f, 0.0f);
	}
};
// Scales the damage and momentum of hits up to a power level, optionally only for some ranks or one attacker.
struct TImmunityEntry
{
	TImmunityEntry();
	TImmunityEntry(int level, int rankFlags, float damagePercent, float momentumPercent, const char* pScript,
		bool bPlayReactions, unsigned int immunityOptions, unsigned int specificObject)
	{
		m_immunityLevel = level;
		m_immunityRankFlags = rankFlags;
		m_immunityDamagePercent = damagePercent;
		m_immunityMomentumPercent = momentumPercent;
		m_pScript = pScript;
		m_bPlayReactions = bPlayReactions;
		m_immunityOptions = immunityOptions;
		m_immuneToSpecificObject = specificObject;
	}

	int m_immunityLevel;
	int m_immunityRankFlags;
	float m_immunityDamagePercent;
	float m_immunityMomentumPercent;
	bool m_bPlayReactions;
	unsigned int m_immunityOptions;
	unsigned int m_immuneToSpecificObject;
	const char* m_pScript;
};

// A script waiting to run on a character, and the seconds left until it does.
struct TDelayedScript {
	TDelayedScript(const TIDString& ScriptName, float delayTime) : m_ScriptName(ScriptName), m_delayTime(delayTime)
	{
	}

	TIDString m_ScriptName;
	float m_delayTime;
};


// Trigger object that turns mesh parts on or off, on the characters chosen in the editor or else on the player.
struct IModifyCharacter : public IEntity {
	INSTANCE_DECLARE(IModifyCharacter, IEntity, true) // FUNCTION: SHH 0x10539af0 // FUNCTION: SHH 0x10539b20 // FUNCTION: SHH 0x10539bb0 // FUNCTION: SHH 0x10539be0 // FUNCTION: SHH 0x10539c00
	struct TCharacterModification {
		IInstancePtr<ICharacter> m_pCharacter;
		TIDString m_idsPart;
		bool m_bEnable;
		TCharacterModification(); // icharacter.cpp:445
		void SlayEd_QueryDrawInfo(IModifyCharacter* pIModifyCharacter, TArray<TInstRenderData *>& dList); // icharacter.cpp:455
		void Prop_Serialize(TScriptDef* pScriptdef); // icharacter.cpp:473
		bool Init(); // icharacter.cpp:486
		void Trigger(); // icharacter.cpp:502
	};
	TArray<IModifyCharacter::TCharacterModification> m_dModifications;
	IModifyCharacter(); // icharacter.cpp:440
	virtual const char* SlayEd_QueryDrawSpriteID(); // vtbl slot 130, icharacter.cpp:450
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // vtbl slot 131, icharacter.cpp:463
	virtual void Prop_Serialize(); // override, icharacter.cpp:480
	virtual bool Init(); // override, icharacter.cpp:494
	virtual void Trigger(); // override, icharacter.cpp:511
};









// Singleton that reads the character variation XML files: which mesh parts each variation shows, plus bone name
// mappings and foot IK tuning values. It also turns single mesh parts of a character on and off.
struct ICharacterVariationManager : public IObject {
	INSTANCE_DECLARE(ICharacterVariationManager, IObject, false) // FUNCTION: SHH 0x10539ca0 // FUNCTION: SHH 0x10539cd0 // FUNCTION: SHH 0x10539d50 // FUNCTION: SHH 0x10539d80 // FUNCTION: SHH 0x10539da0
	struct TXML {
		struct TBoneMap {
			TIDString m_idsGenericBoneName;
			TIDString m_idsCharacterBoneName;
			void XML_Serialize(TXMLPropertyFormatter& f); // icharacter.cpp:1250
			TString lowercase;
		};
		struct TIKTuningParameters {
			float m_toeBoneScalar;
			bool m_KneeTmInvertRtVec;
			float m_minAnkleHeightMS;
			float m_maxAnkleHeightMS;
			float m_footPlantedAnkleHeightMS;
			float m_footRaisedAnkleHeightMS;
			float m_MaxKneeAngle;
			float m_MinKneeAngle;
			float m_raycastDistanceUp;
			float m_raycastDistanceDown;
			float m_groundAscendingGain;
			float m_groundDescendingGain;
			float m_footPlantedGain;
			float m_footRaisedGain;
			float m_onOffGain;
			bool m_footPlacementOn;
			TIKTuningParameters(); // icharacter.cpp:1245
			void XML_Serialize(TXMLPropertyFormatter& f); // icharacter.cpp:1206
		};
		struct TCharacter {
			struct TVariation {
				struct TIfPartOff;

				struct TRandomPickPartOff {
					TArray<TIDString> m_dTurnPartOff;
					void XML_Serialize(TXMLPropertyFormatter& f); // icharacter.cpp:1019
					bool InitCharacterVariation(ICharacter* pChar); // icharacter.cpp:1000
				};
				struct TRandomPickPartOn {
					TArray<TIDString> m_dTurnPartOn;
					void XML_Serialize(TXMLPropertyFormatter& f); // icharacter.cpp:996
					bool InitCharacterVariation(ICharacter* pChar); // icharacter.cpp:977
				};
				struct TIfPartOn {
					TIDString m_name;
					TArray<TIDString> m_dTurnPartOff;
					TArray<TIDString> m_dTurnPartOn;
					TArray<TIDString> m_dRandomPartOnOff;
					TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff> m_dRandomPickPartOff;
					TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn> m_dRandomPickPartOn;
					TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff> m_dIfPartOff;
					TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn> m_dIfPartOn;
					void XML_Serialize(TXMLPropertyFormatter& f); // icharacter.cpp:1069
					bool InitCharacterVariation(ICharacter* pChar); // icharacter.cpp:1024
				};
				struct TIfPartOff {
					TIDString m_name;
					TArray<TIDString> m_dTurnPartOff;
					TArray<TIDString> m_dTurnPartOn;
					TArray<TIDString> m_dRandomPartOnOff;
					TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff> m_dRandomPickPartOff;
					TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn> m_dRandomPickPartOn;
					TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff> m_dIfPartOff;
					TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn> m_dIfPartOn;
					void XML_Serialize(TXMLPropertyFormatter& f); // icharacter.cpp:1123
					bool InitCharacterVariation(ICharacter* pChar); // icharacter.cpp:1081
				};
				TIDString m_idsVariationName;
				TArray<TIDString> m_dTurnPartOff;
				TArray<TIDString> m_dTurnPartOn;
				TArray<TIDString> m_dRandomPartOnOff;
				TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff> m_dRandomPickPartOff;
				TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn> m_dRandomPickPartOn;
				TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff> m_dIfPartOff;
				TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn> m_dIfPartOn;
				void XML_Serialize(TXMLPropertyFormatter& f); // icharacter.cpp:965
				bool InitCharacterVariation(ICharacter* pChar); // icharacter.cpp:925
			};
			struct TLod {
				TIDString m_idsMeshPartName;
				TArray<TIDString> m_dMeshPartLodNames;
			};
			TIDString m_idsCharacterName;
			ICharacterVariationManager::TXML::TCharacter::TVariation m_sharedVariation;
			TArray<ICharacterVariationManager::TXML::TCharacter::TVariation> m_dVariation;
			TArray<ICharacterVariationManager::TXML::TBoneMap> m_dBoneMap;
			TArray<ICharacterVariationManager::TXML::TIKTuningParameters> m_IK_TuningParams;
			TArray<TIDString> m_meshNames;
			TArray<ICharacterVariationManager::TXML::TCharacter::TLod> m_dCharacterParts;
			void CreateLodNames(ICharacter* pChar); // icharacter.cpp:764
			void XML_Serialize(TXMLPropertyFormatter& f); // icharacter.cpp:755
			bool InitCharacterVariation(ICharacter* pChar); // icharacter.cpp:737
		};
		TArray<ICharacterVariationManager::TXML::TCharacter> m_dCharacter;
		TArray<ICharacterVariationManager::TXML::TBoneMap> m_dBoneMap;
		ICharacterVariationManager::TXML::TIKTuningParameters m_IK_TuningParams;
		void XML_Serialize(TXMLPropertyFormatter& f); // icharacter.cpp:730
		bool InitCharacterVariation(ICharacter* pChar, TIDString); // icharacter.cpp:714
	};
private:
	ICharacterVariationManager::TXML m_XML;
	bool m_bInited;
public:
	ICharacterVariationManager(); // icharacter.cpp:524
	virtual ~ICharacterVariationManager(); // override, icharacter.cpp:530
	bool InitXML(); // icharacter.cpp:579
	virtual bool Init(); // override, icharacter.cpp:534
	virtual void PreCache(); // override, icharacter.cpp:543
	void SlayEd_SetVariation(ICharacter* pChar, TInstRenderDataMesh* pMesh, TIDString); // icharacter.cpp:673
	bool InitCharacterVariation(ICharacter* pChar); // icharacter.cpp:704
	void GetVariationNamesForCharacter(ICharacter* pChar, TArray<TIDString>& dVariatonNames); // icharacter.cpp:678
	void GetMappedBoneName(TIDString& idsMappedBoneName, TIDString, TIDString); // icharacter.cpp:1135
	void GetIKTuningParameters(ICharacterVariationManager::TXML::TIKTuningParameters& IKParams, TIDString); // icharacter.cpp:1179
	void TurnPartOn(ICharacter* pChar, TIDString); // icharacter.cpp:879
	void TurnPartOff(ICharacter* pChar, TIDString); // icharacter.cpp:902
	bool IsPartOn(ICharacter* pChar, TIDString); // icharacter.cpp:851
	bool PartExists(ICharacter* pChar, TIDString); // icharacter.cpp:807
	void GetPartList(ICharacter* pChar, TArray<TIDString>& dPartList); // icharacter.cpp:822
	void GetPartList(TIDString, TArray<TIDString>&); // icharacter.cpp:834
};














































// The PC base is 0x10 bytes larger than its X360 counterpart.
struct ICharacter : public IEntity {
	enum {
		CHARTIMER_TELEPORT_TARGETRELATIVE = 1,
		CHARTIMER_TELEPORT_TARGETPOINT = 2,
	};
	enum TeleportBehavior {
		TELEPORT_SEQUENTIAL = 0,
		TELEPORT_RANDOM = 1,
		TELEPORT_CLOSEST_TO_PLAYER = 2,
		TELEPORT_FARTHEST_FROM_PLAYER = 3,
	};
	INSTANCE_DECLARE(ICharacter, IEntity, false) // FUNCTION: SHH 0x1053a0c0 // FUNCTION: SHH 0x1053a0f0 // FUNCTION: SHH 0x1053a180 // FUNCTION: SHH 0x1053a1b0 // FUNCTION: SHH 0x1053a1d0
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual void SlayEd_Init();
	virtual int SlayEd_Tick(float fElapsed);
	virtual bool SlayEd_AlignToGround() const { return true; } // FUNCTION: SHH 0x1053a470
	virtual void Event_Touch(const TEventParams_Touch& params); // override, icharacter.cpp:3188
	virtual void Event_UnTouch(const TEventParams_UnTouch& params); // override, icharacter.cpp:3192
	virtual bool AddLightExclusion(TRndLight* pLight); // override, icharacter.cpp:7859
	virtual bool RemoveLightExclusion(TRndLight* pLight); // override, icharacter.cpp:7872
	physics::TPhantom* m_pAttachedPhantom;
	TCharacterInformation* pBaseInformation;
	bool m_lowresMesh;
	unsigned int m_MeshIdentifier;
	unsigned int m_TextureIndexStart;
	unsigned int m_TextureIndexTrigger;
	const char* m_pTextureSuffixOverride;
	TVector m_animationTranslationLastApplied;
	TVector m_renderOffsetPosition;
	TVector m_renderOffsetIntendedPosition;
	TVector m_idleOffsetPositionTarget;
	TVector m_idleOffsetPositionCurrent;
	TVector m_parentMovement;
	TVector m_PhysicsOffset;
	float m_targetScale;
	float m_timeToTargetScale;
	bool m_UseCharacterCapsules;
	bool m_UseHiResShadows;
	bool m_templateForCharacterManager;
	float m_scriptInterpTarget[4];
	float m_scriptInterpCurrent[4];
	float m_scriptInterpDelta[4];
	physics::TCharacterProxy* m_worldCollisionRep;
	TCharacterProfile* m_profile;
	bool initialized;
	TString m_className;
	TGMMeshSpec m_meshSpec;
	TGMAnimMeshAHO* m_pMesh;
	bool m_excludeCombatAnims;
	bool m_disallowNearFade;
	float m_accuracy;
	float m_firstFixedTickPassTimeElapse;
	TDialogueData DLG;
	scripting::TScriptCharacter* m_script;
	TCharState* pState;
	TCharScriptData* pScriptData;
	int inputId;
	bool m_debugInputMode;
	int m_soundHandle;
	IInstancePtr<IObject> m_pTriggerWhenHit;
	IInstancePtr<IObject> m_pTriggerWhenDying;
	IInstancePtr<IObject> m_pTriggerWhenDyingFromPlayer;
	IInstancePtr<IObject> m_pTriggerWhenNoHealth;
	IInstancePtr<IObject> m_pTriggerWhenStunned;
	float m_lowHealthLevel;
	float m_fCriticalHealth;
	TArray<IInstancePtr<IObject> > m_ddScriptTriggerEventList[5];
	IInstancePtr<IObject> m_pTriggerWhenSpawned;
	bool m_bIsPlayer;
	bool m_bFallingDeath;
	bool m_AllowPhysicsControllerToDelete;
	bool m_DeletePhysicsController;
	TCommitCharacterPhysics* m_pPhysicsControl;
	int m_PrevPhysicsControl;
	bool m_physicsControlDone;
	bool m_applyGravity;
	int m_nTickZeroTranslation;
	TCinematicsSaveInfo m_cineSaveInfo;
	bool m_bTickDisabledViaCinematics;
	bool m_bExternalCineControlled;
	bool m_bExternalCineControlledOnSpline;
	bool m_enabledEnvironCollisions;
	bool m_enabledCharacterCollisions;
	bool m_canBeATarget;
	bool m_bStrickToGround;
	static TVector g_initialCharacterBoundOffset;
	int CreateBoundToAttachmentCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TIDString& idsAttachmentName, const TVector& offset); // icharacterphysics.cpp:998
	int CreateBoundToBoneCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TIDString& idsBoneName, const TVector& offset); // icharacterphysics.cpp:1020
	int CreateBoundToOffsetCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TVector& offset); // icharacterphysics.cpp:1042
	int CreateBoundToAttachmentCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsAttachmentName, const TVector& offset); // icharacterphysics.cpp:1064
	int CreateBoundToBoneCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsBoneName, const TVector& offset); // icharacterphysics.cpp:1087
	int CreateBoundToOffsetCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TVector& offset); // icharacterphysics.cpp:1110
	int CreateCharacterProxyBoundCylinderByAttachment(bool bCharacterBound, float radius, const TIDString& idsAttachment1Name, const TIDString& idsAttachment2Name, const TVector& offset); // icharacterphysics.cpp:1134
	int CreateCharacterProxyBoundCylinderByBone(bool bCharacterBound, float radius, const TIDString& idsBone1Name, const TIDString& idsBone2Name, const TVector& offset); // icharacterphysics.cpp:1158
	int CreateBoundToAttachmentCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsAttachmentName, const TVector& offset); // icharacterphysics.cpp:1182
	int CreateBoundToBoneCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsBoneName, const TVector& offset); // icharacterphysics.cpp:1205
	int CreateBoundToOffsetCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TVector& offset); // icharacterphysics.cpp:1228
	int CreateCharacterProxyBoundCapsuleByAttachment(bool bCharacterBound, float radius, const TIDString& idsAttachment1Name, const TIDString& idsAttachment2Name, const TVector& offset); // icharacterphysics.cpp:1252
	int CreateCharacterProxyBoundCapsuleByBone(bool bCharacterBound, float radius, const TIDString& idsBone1Name, const TIDString& idsBone2Name, const TVector& offset); // icharacterphysics.cpp:1276
	void AddBoundToWorld(int boundHandle); // icharacterphysics.cpp:1300
	void RemoveBoundFromWorld(int boundHandle); // icharacterphysics.cpp:1311
	void SetBoundIsUpdating(int boundHandle, bool bUpdating); // icharacterphysics.cpp:1322
	void DestroyBound(int boundHandle); // icharacterphysics.cpp:1332
	bool BoundUpdating(int boundHandle) const; // icharacterphysics.cpp:1342
	bool BoundInWorld(int boundHandle) const; // icharacterphysics.cpp:1352
	bool BoundExists(int boundHandle) const; // icharacterphysics.cpp:1362
	EBoundType GetBoundType(int boundHandle) const; // icharacterphysics.cpp:1372
	float GetBoundRadius(int boundHandle) const; // icharacterphysics.cpp:1382
	float GetBoundHeight(int boundHandle) const; // icharacterphysics.cpp:1392
	TVector GetBoundEndPoint1(int boundHandle) const; // icharacterphysics.cpp:1411
	TVector GetBoundEndPoint2(int boundHandle) const; // icharacterphysics.cpp:1423
	bool CharacterHasCombatBounds() const; // icharacterphysics.cpp:1445
	int GetNumberOfBoundsInWorld() const; // icharacterphysics.cpp:1435
	void SetCombatBoundsEnabled(bool enable); // icharacterphysics.cpp:1454
	void SetCharacterBoundsEnabled(bool enable); // icharacterphysics.cpp:1476
	void SetDynamicBoundsEnabled(bool enable); // icharacterphysics.cpp:1499
	void UpdateBoundOffset(int boundHandle, const TVector& offset); // icharacterphysics.cpp:1516
	void OffsetCharacterProxy(const TVector& offset, float timeToOffset); // icharacterphysics.cpp:1527
	void OverridePrimaryBoundRadius(float radius); // icharacterphysics.cpp:1536
	float m_characterPhantomRadius;
	PHYSICS_CLASS m_combatBoundFilter;
	PHYSICS_CLASS m_characterBoundsFilter;
	PHYSICS_CLASS m_objectBoundsFilter;
	EBoundType m_characterBoundType;
	EBoundType m_combatBoundType;
	int m_characterBoundHandle;
	int m_characterBoundSecondaryHandle;
	bool m_bUsingSecondaryCharacterHandle;
	int m_combatBoundHandle;
	int m_combatBoundSecondaryHandle;
	int m_objectBoundsHandle;
	float m_fPrimaryBoundRadius;
	float m_fPrimaryBoundHeight;
	bool m_bUsingSecondaryCombatHandle;
	bool m_bCombatBoundEnabled;
	bool m_bOverridePrimaryBoundRadius;
	void InitCharacterAndCombatBounds(); // icharacterphysics.cpp:1773
	void UpdatePrimaryBoundDimensions(); // icharacterphysics.cpp:1687
	void RemoveCharacterBoundFromWorld(); // icharacterphysics.cpp:1542
	void RemoveCombatBoundFromWorld(); // icharacterphysics.cpp:1554
	void AddCharacterBoundToWorld(); // icharacterphysics.cpp:1566
	void AddCombatBoundToWorld(); // icharacterphysics.cpp:1578
	float GetCombatBoundRadius() const; // icharacterphysics.cpp:1589
	float GetCombatBoundHeight() const; // icharacterphysics.cpp:1607
	const TVector GetCombatBoundEndPoint1() const; // icharacterphysics.cpp:1628
	const TVector GetCombatBoundEndPoint2() const; // icharacterphysics.cpp:1647
	bool CombatBoundExists(); // icharacterphysics.cpp:1667
	void SetCombatBoundRadius(float radius); // icharacterphysics.cpp:1879
	void SetCombatBound(float height, float radius, bool useOldRadius); // icharacterphysics.cpp:1948
	void SetCombatBound(const TVector& ep1, const TVector& ep2, float radius); // icharacterphysics.cpp:1916
	virtual void CombatBound_Scale(float scaleRadius, float scaleHeight); // vtbl slot 130, icharacterphysics.cpp:1994
	void ResetCombatBound(); // icharacterphysics.cpp:2038
	virtual float GetPrimaryBoundRadius() const; // vtbl slot 131, icharacterphysics.cpp:1677
	float GetPrimaryBoundHeight() const; // icharacterphysics.cpp:1682
	const TVector GetPrimaryBoundEndPoint1() const; // icharacterphysics.cpp:1747
	const TVector GetPrimaryBoundEndPoint2() const; // icharacterphysics.cpp:1760
	virtual void PrimaryBound_Scale(float scaleRadius, float scaleHeight); // vtbl slot 132, icharacterphysics.cpp:2184
	void SetPrimaryBoundRadius(float radius); // icharacterphysics.cpp:2054
	void SetPrimaryBound(const TVector& ep1, const TVector& ep2, float radius); // icharacterphysics.cpp:2091
	void SetPrimaryBound(float height, float radius, bool useOldRadius); // icharacterphysics.cpp:2122
	void ResetPrimaryBound(); // icharacterphysics.cpp:2168
	float m_primaryBoundHeight;




































































































































































	// Returns false while a script or a swarm has marked the character as not to be targeted; attack target
	// tests then skip it.
	virtual bool CanBeATarget() const { return m_canBeATarget; } // FUNCTION: SHH 0x1053a1e0
	ICharacterCapsules* pCapsules;
	struct TPhysicsData {
		TPhysicsData() : m_allowStepUp(false), m_blockedByWall(false), m_surfaceNormal(0.0f, 1.0f, 0.0f) {}
		bool m_allowStepUp;
		bool m_blockedByWall;
		TVector m_surfaceNormal;
	};
	ICharacter::TPhysicsData m_physics;
	float m_unconvertedMomentumBlockValue;
	TVector m_unconvertedMomentumVector;
	TMatrix4 m_unconvertedMomentumAttackerMatrix;
	int m_unconvertedMomentumAttacker;
	bool m_randomMomentumDirection;
	float m_elapsedSinceTick;
	unsigned int m_lastHitBy;
	unsigned int m_lastGuyIHit;
	bool m_bHitByFallingBody;
	TReactionExt* m_lastReaction;
	int m_lastReactionPowerLevel;
	bool m_bCinematicDeath;
	bool m_bCinematicApplySpeedScale;
	bool m_bInvincible;
	float m_deathCountdown;
	float m_delayDestroy;
	TVector m_intendedFacingDir;
	bool m_onSceneGeometryLastFrame;
	TVector m_floorNormal;
	TVector m_lastGroundContactPoint;
	float m_DistanceToGround;
	int m_minTween;
	bool m_applyAutoMinTween;
	TDynamicHeightData m_dynamicHeightData;
	float m_antiHoming;
	TArray<TDelayedScript> m_dDelayedScripts;
	bool m_bIgnoreCharacterCollisions;
	bool m_hackInitialized;
	bool m_bUpdateProspects;
	int m_setAttackPowerLevel;
	int m_shiftAttackPowerLevel;
	int m_shiftDefensePowerLevel;
	int m_shiftDefenseBlockPowerLevel;
	int m_shiftAttackBlockPowerLevel;
	int m_setAttackRankFlags;
	int m_storedAttackPowerLevel;
	float m_initialHealthPercent;
	int m_openLevel;
	float m_fadeTime;
	float m_timeSinceDeathInitiated;
	TIDString m_hitScriptExecute;
	int m_hitScriptTarget;
	TVector m_weaponTarget;
	float m_animateHeadMaxCamDist;
	short m_chestBoneIndex;
	short m_idTargetingBone;
	TCharacterHeadTracker m_headtrackmgr;
	int m_lastDieDialogThread;
	bool m_bDrawDebugLines;
	TArray<TVector> m_debugLines;
	bool m_bInitialCapsuleDefensiveEnabled;
	TString m_initialAnimationDesc;
	bool m_bAIEnabledDuringCutscenes;
	TArray<TCharEventManager *> m_eventManagers;
protected:
	const TCharacterLoadInfo* m_pLoadInfo;
	const TCharacterBoneInfo* m_pBoneInfo;









































































	// Creates the empty load info record that the character's XML file is read into. A game class can return
	// its own type.
	virtual TCharacterLoadInfo* CreateLoadInfo() { return new TCharacterLoadInfo; } // FUNCTION: SHH 0x1053a200
	virtual void DestroyLoadInfo(TCharacterLoadInfo* pInfo) { delete pInfo; } // FUNCTION: SHH 0x1053a290
	virtual TCharacterBoneInfo* CreateBoneInfo() { return new TCharacterBoneInfo; } // FUNCTION: SHH 0x1053a2e0
	virtual void DestroyBoneInfo(TCharacterBoneInfo* pInfo) { delete pInfo; } // FUNCTION: SHH 0x1053a370
public:
	const TCharacterLoadInfo* GetLoadInfo() const;

	const TCharacterBoneInfo* GetBoneInfo() const { return m_pBoneInfo; } // icharacter.h:936

	TIDString GetRightWeaponAttachment() { ASSERT(m_pBoneInfo); return m_pBoneInfo->m_rightWeaponAttachment; } // icharacter.h:938
	TIDString GetLeftWeaponAttachment() { ASSERT(m_pBoneInfo); return m_pBoneInfo->m_leftWeaponAttachment; } // icharacter.h:939
	TFootstepManager* m_pFootstepManager;
protected:
	int m_nIdleTransitionCountdown;
public:





	// Hook for switching foot placement on or off, for example during an interactive mesh. The base character
	// has no foot IK, so nothing happens here.
	virtual void EnableFootIK(bool bEnable) {} // FUNCTION: SHH 0x1053a3c0
	virtual void EnableAllIK(bool bEnable); // vtbl slot 139, icharacter.cpp:7958
	IInteractiveMesh* m_pLastInteractiveMesh;
	IInteractiveMesh* m_pInteractiveMesh;
	bool m_bScriptOverride;
	virtual void Event_IMSBegin(IInteractiveMesh* pInteractiveMesh); // vtbl slot 140, icharacter.cpp:7931
	virtual void Event_IMSInterrupt(); // vtbl slot 141, icharacter.cpp:7938
	virtual void Event_IMSEnd(); // vtbl slot 142, icharacter.cpp:7943
	virtual void Event_IMSEquip(); // vtbl slot 143, icharacter.cpp:7953


	IInteractiveMesh* GetInteractiveMesh() { return m_pInteractiveMesh; } // icharacter.h:962
	IInteractiveMesh* GetLastInteractiveMesh() { return m_pLastInteractiveMesh; } // icharacter.h:963
	IWoundManager::TWounds m_wounds;
	TIDString m_idsVariationName;
	TArray<TIDString> m_dVariationNames;
	ICharacterVariationManager::TXML::TCharacter* m_pCharacterVarition;
	TArray<TArray<int> > m_ddGrowingBound;
	int m_growingBoundSet;
	int m_growingBound;
	float m_growingBoundTimer;
	float m_growingBoundTime;
	int CreateGrowingBoundSet(float extraRadius, float extraHeight, int numBounds, float YOffset); // icharactertick.cpp:439
	int CreateGrowingBoundSet(float innerRadius, float outerRadius, float innerHeight, float outerHeight, int numBounds, float YOffset); // icharactertick.cpp:388
	bool IsGrowingBoundActive(); // icharactertick.cpp:444
	void TickGrowingBounds(float elapsed); // icharactertick.cpp:491
	bool EnableGrowingBound(bool bEnable, int boundSet, float speed); // icharactertick.cpp:461
	float GetGrowingBoundRadius(); // icharactertick.cpp:449
	TGameFacialAnimation& GetFA(); // icharacter.cpp:7885










	TAI* GetAI() { return ai; } // icharacter.h:990
	const TAI* GetAI() const;
	const TAI* GetConstAI() const;
	// Per-tick hook for inverse kinematics. The base class does nothing, and the caller ignores the result.
	virtual bool DoIK_Tick(const TGTickParams& params) { return true; } // FUNCTION: SHH 0x1053a3d0
	virtual void SetAccuracy(float accuracy) { m_accuracy = accuracy; } // FUNCTION: SHH 0x1053a3f0
	void GetAnimTime(float& time) const; // icharacter.cpp:7553
	void Cinematic_Play(short idxBoneAnim); // icharacter.cpp:7570
	void Cinematic_Stop(); // icharacter.cpp:7583
	static void GetCharacterAnimationData(const TString& scriptName, TArray<TString>& dName, TResourceManager* pRes); // icharacter.cpp:7266
	static void GetCharacterSequences(const TString& scriptName, TArray<char const *>& sequenceNames, TArray<char const *>& animationNames); // icharacter.cpp:7271
	static void GetCharacterNames(TArray<char const *>& names); // icharacter.cpp:7314
	static void GetMeshAnimExpressionList(TArray<char const *>& names); // icharacter.cpp:7337
	static bool GetMeshAnimFrameDescriptions(const TString& animName, TArray<char const *>& names); // icharacter.cpp:7341
	virtual void KilledByDebugCommand(); // vtbl slot 146, icharacter.cpp:3923
	virtual void GetScriptCharacterHierarchyNames(TArray<char const *>& names); // vtbl slot 147, icharacter.cpp:7332
	void RegisterBoneGroup(int slot, const char* boneGroupName); // icharacter.cpp:7414
	virtual void UpdateCarryRule(int tween, bool bForceLayer); // vtbl slot 148, icharacter.cpp:7419

















	// Always returns false; nothing in the game calls or overrides it.
	virtual bool HandleFallingDeath() { return false; } // FUNCTION: SHH 0x1053a420
	localization::TText GetSpeakerName(); // icharacter.cpp:7535
	const TIDString& GetSpeakerID() const;
	void GetAlternateSpeakerNames(TArray<char const *>& dOutput); // icharacter.h:1029
	virtual TCharacterInventory* SpawnInventory(); // vtbl slot 150, icharacter.cpp:2354
	void DeleteEventManagers(); // icharacter.cpp:6562
	virtual bool CharRequiresFixedTick(); // vtbl slot 151, icharactertick.cpp:296
	virtual TVector GetAimAtPosition(); // vtbl slot 152, icharacter.cpp:7540
	int ConvertIncomingNormalToSide(const TVector& n); // icharacter.cpp:6542
	void SetupPowerSlide(const TVector& distance, float time, float power); // icharacter.cpp:7645
	void UpdateLayerRule(); // icharacter.cpp:3518

	const ITriggerSequence* GetTriggerSequence() { return m_pTriggerSequence; } // icharacter.h:1038
	// Lets a game class run an AI transition itself by returning true; the base class never does.
	virtual bool SpecialHandleTrans(const TAITrans& trans) { return false; } // FUNCTION: SHH 0x1053a430
	void HandleRumble(IObject* pAttackObject, ICharacter* pAttackerCharacter, float damage); // icharacter.cpp:6391
	bool InventoryValid();


	// Returns the character's inventory, or a null pointer if none has been spawned.
	virtual TCharacterInventory* Inventory() { return m_pInventory; } // FUNCTION: SHH 0x1053a450
	virtual IPickup* LoadInventoryItem(TTypeInfoPrim, unsigned int, bool); // vtbl slot 155, icharacter.cpp:3246
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, icharacter.cpp:1660
	virtual bool Sleep_AttemptToSleep(); // override, icharacter.cpp:1851
	void ExecuteScript(const TIDString& ScriptName, float delayTime, void* pData); // icharacter.cpp:7367
	bool IsSnapFriction();
	bool GetInfo(const scripting::TSequence* pSequence, TAttackInfo& info); // icharacter.cpp:5034
	bool GetInfoByTable(const scripting::TSequence* pSequence, TAttackInfo& info, TAttackTable* pTable); // icharacter.cpp:5056
	virtual const char* ClassName(); // vtbl slot 156, icharacter.cpp:1274
	virtual float GetDefaultHeight(); // vtbl slot 157, icharacter.cpp:1281
	virtual float GetDefaultRadius(); // vtbl slot 158, icharacter.cpp:1282
	virtual bool Set_Mesh(int index); // vtbl slot 159, icharacter.cpp:2039
	virtual bool Load_Mesh(); // vtbl slot 160, icharacter.cpp:2077
	virtual bool Mesh_Get(TGMMeshSpec*& spec, TGMMesh*& mesh); // override, icharacter.cpp:2151
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const; // override, icharacter.cpp:6765
















	// A character is always the owner of its own attacks. Items and projectiles return their holder or shooter
	// instead.
	virtual ICharacter* GetAttackOwningCharacter() const { return const_cast<ICharacter*>(this); } // FUNCTION: SHH 0x1053a480
	bool Condition_IsValid(const char* val) const; // icharacter.cpp:6967
	virtual ICharacter* GetEnemy(bool bIncludeSearchEnemy); // vtbl slot 161, icharacter.cpp:7232
	virtual bool IsMoving(bool ignoreParent); // vtbl slot 162, icharacter.cpp:6931
	virtual bool CanPlayAmbientDialogue(); // vtbl slot 163, icharacter.cpp:6953
	bool IsCurrentState(const char* name) const; // icharacter.cpp:6958

	bool ProcessEvent(const char* pEvent); // icharacter.h:1086
	void Rumble(const char* pName, float time, float fadeUpTime, float fadeDownTime, bool bLoop, int rumbleSource, float range); // icharacter.cpp:5024
	void StopRumble(const char* pName); // icharacter.cpp:5029
	virtual void Teleport(const TMatrix4& matrix, bool affectRotation, bool affectCamera, bool bClearSequence, bool onGround, bool removeController, bool bNotifyAI); // vtbl slot 164, icharacter.cpp:4477
	void Teleport_TargetRelative(unsigned int nTargetID, float distance, float targetAngle, float angleFOV, int nDelayTicks); // icharacter.cpp:4572
	void Teleport_ToTargetPoint(float fDelayTime); // icharacter.cpp:4680
	bool CanSeeCharacter(ICharacter* pCheckAgainst); // icharacter.cpp:7795
	virtual void Script_Setup(); // override, icharacter.cpp:8010
	void EnablePhysicsDebugMode(bool enable); // icharacterphysics.cpp:319
	void SetRigidBodiesKeyframed(bool Keyframed); // icharacterphysics.cpp:2547








	float Stun_GetCurrent() { return m_StunCurrentPoints; } // icharacter.h:1104
	float Stun_GetPercent() { return m_StunCurrentPoints / m_StunMaxPoints; } // icharacter.h:1105
	float Stun_GetMax() { return m_StunMaxPoints; } // icharacter.h:1106
	void Stun_Setup(float fCurStun, float fMaxStun) { m_StunCurrentPoints = fCurStun; m_StunMaxPoints = fMaxStun; } // icharacter.h:1107
	void Stun_Change(float amount); // icharacter.cpp:5043
	float Stun_GetRegenRate();
	void Stun_SetRegenRate(float regen) { m_StunRegenRate = regen; } // icharacter.h:1110
	void Stun_SetBlockDamagePercent(float percent) { m_StunBlockDamagePercent = percent; } // icharacter.h:1111
	void Stun_SetDamageMultiplier(float multi) { m_StunDamageMultiplier = multi; } // icharacter.h:1112
	static void SetPlayerStun(void* lpvData); // icharacter.cpp:7891
	static void SetPlayerMaxStun(void* lpvData); // icharacter.cpp:7899
	static void SetTargetStun(void* lpvData); // icharacter.cpp:7907
	static void SetTargetMaxStun(void* lpvData); // icharacter.cpp:7918
	void Momentum_ConvertOldSystem(bool horiz, bool vert); // icharacter.cpp:4938
	void ApplyMomentumDistance(bool horiz, bool vert, float time, float power, float scale); // icharacter.cpp:7594
	void Momentum_Clear(); // icharacter.cpp:4933
	bool ModifyAttackerPowerLevel(ICharacter* pAttacker, int& powerLevel); // icharacter.cpp:5067
	virtual bool Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence); // vtbl slot 165, icharacter.cpp:5178
	virtual bool QueryAttackerClassify(TArray<TString>& dList) const; // override, icharacter.cpp:5167
	virtual bool Reaction_Handle(const TEventParams_Bump* params, const TReactionExt& reaction, unsigned int hitLocation, const TAttackCollision* pAttackCollision, TImmunityEntry* pImmunity, int damageType); // vtbl slot 166, icharacter.cpp:5922


	// Hook for a game class to change the damage of a hit before it is applied. The base class leaves it
	// unchanged.
	virtual void ModifyDamage(float& damage, IObject* pAttackObject, ICharacter* pAttackOwnerCharacter, int damageType, unsigned int hitLocation) {} // FUNCTION: SHH 0x1053a4a0
	virtual unsigned int Reaction_QueryHitLocation(ICharacter* attacker, const TVector& defenderLocalHitPos, const TVector& defenderLocalHitVelocity, const TRegisterCapsule* pCapsule); // vtbl slot 168, icharacter.cpp:6478
	virtual bool QueryReactionClassify(TArray<TString>& dList) const; // override, icharacter.cpp:6557
	void TickPhysicsController(float elapsed); // icharactertick.cpp:114
	virtual void Tick(const TGTickParams& params); // override, icharactertick.cpp:544
	bool TickCheckForEarlyExit(const TGTickParams& params); // icharactertick.cpp:362
	void HackTickInitCalls(const TGTickParams& params); // icharactertick.cpp:312
	void TickCinematic(const TGTickParams& params); // icharactertick.cpp:287
	virtual void TickScript(const TGTickParams& params); // vtbl slot 169, icharactertick.cpp:152
	virtual bool Cine_IsEventTypeSupported(int nType); // override, icharacter.cpp:4223
	virtual void Cine_Tick(float fElapsed); // override, icharacter.cpp:4279
	virtual bool Cine_IsPlaying(); // override, icharacter.cpp:4228
	virtual bool Cine_IsOnSpline(); // override, icharacter.cpp:4233
	void Cine_AdjustAnimationSpeed(float fElapsed); // icharacter.cpp:4248
	virtual const char* Cine_GetScriptName(); // override, icharacter.cpp:4218
	void PlayFootstep(const char* footstepType, const char* option, const TIDString& boneName, float volume, float range, const float pitch); // icharacter.cpp:4097
	void PlayLoopingFootstep(const char* loopID, const char* footstepType, const char* option, const TIDString& boneName, float volume, float range); // icharacter.cpp:4142
	void StopLoopingFootstep(const char* loopID); // icharacter.cpp:4148
	bool CanDieFromDamage(const TGDamage* damage); // icharacter.cpp:1906
	void SpawnCapsules(); // icharacter.cpp:3114
	void DumpCapsules(); // icharacter.cpp:3139
	virtual void Ghost(); // override, icharacter.cpp:4779
	virtual void UnGhost(); // override, icharacter.cpp:4800
	virtual void Trigger(); // override, icharacter.cpp:4857
	scripting::TSequence* FindSequence(const char* name) const; // icharacter.cpp:4867
	scripting::TSequence* FindSequence(const TIDString) const; // icharacter.cpp:4872
	bool IsInSequence(const TIDString) const; // icharacter.cpp:4877
	bool TriggerToSequence(IInstance* pCaller, const char* pSequenceName, float tweenTime, unsigned int skip, bool bDelayTransition, float speedScale, bool allowSelfTrans); // icharacter.cpp:4882
	bool TriggerToSequence(scripting::TSequence* pSequence, float tweenTime, unsigned int skip, bool bDelayTransition, float speedScale); // icharacter.cpp:4898
	bool GetSequenceByDescription(TString& output, const TString& input); // icharacter.cpp:4758
	bool ForceToSequence(const char* pSeqName, float tween, float offset, TString& resultError); // icharacter.cpp:2158
	virtual void Serialize(TArchive& aArchive); // override, icharacter.cpp:2171
	virtual bool SerializePersistentData(TArchive& aArchive); // override, icharacter.cpp:2181
	TRegisterCapsule* QueryCapsule(int index); // icharacter.cpp:2204
	TRegisterCapsule* QueryCapsule(const physics::TCollisionRep* rep); // icharacter.cpp:2211
	TGMAttachment* Attachment_AddWorld(const TIDString& strName, const TMatrix4& worldPosition, short boneIndex); // icharacter.cpp:7169
	TGMAttachment* Attachment_AddLocal(const TIDString& strName, const TMatrix4& localPosition, short boneIndex); // icharacter.cpp:7199
	virtual TGMAttachment* Attachment_Add(const TIDString& strName, const TMatrix4& worldPosition); // vtbl slot 170, icharacter.cpp:7134
	void ToggleInputStreamId(); // icharacter.cpp:3146
	void SetInputStreamId(int id); // icharacter.cpp:3296








	// Returns the input stream that drives this character. Values of INPUT_STREAM_COUNT or more mean that no
	// controller does.
	virtual int QueryInputStreamId() { return inputId; } // FUNCTION: SHH 0x1053a4b0
	bool IsInputDebugMode() const; // icharactertranslation.cpp:76
	virtual void ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t); // vtbl slot 171, icharactertranslation.cpp:80
	bool IsAICinematicDisabled(); // icharacter.cpp:4238
	bool IsAIGotoAllowed(); // icharacter.cpp:4243
	bool GetAnimTickMovement(float dt, TVector& translation, TRotation& rotation); // icharactertick.cpp:72
	TVector GetTranslation(scripting::TSequence* pSequence); // icharacter.cpp:4273
	virtual TVector GameAdjustQueuedMotion(const TVector& incoming, float elapsed); // vtbl slot 172, icharacterphysics.cpp:2233
	virtual void TickPhysics(const TGTickParams& params); // vtbl slot 173, icharacterphysics.cpp:2280
	virtual void ResetPhysics(const TGTickParams& params); // vtbl slot 174, icharacterphysics.cpp:2238
	virtual bool BlockVelocityChanges(); // vtbl slot 175, icharacter.cpp:7352
	TVector Phys_GetGroundPosition(const TVector& p); // icharacterphysics.cpp:841
	virtual void Phys_RemoveController(); // vtbl slot 176, icharacterphysics.cpp:2371
	bool Phys_SetObjectCollisions(bool);
	void Phys_SetTranslationEnabled(bool bEnable); // icharacterphysics.cpp:2539
	bool Phys_SetEnvironCollisions(bool enabled); // icharacterphysics.cpp:2403
	bool Phys_GetEnvironCollisions(); // icharacterphysics.cpp:2422
	bool Phys_SetCharacterCollisions(bool enabled); // icharacterphysics.cpp:2428
	bool Phys_GetCharacterCollisions(); // icharacterphysics.cpp:2506
	bool Phys_TurnOffAllCollisions(); // icharacterphysics.cpp:2463
	bool Phys_RestoreCollisions(); // icharacterphysics.cpp:2484
	bool Phys_SetDeathCollision(bool enabled); // icharacterphysics.cpp:2511
	virtual bool Phys_GetAABB(TBoundBox& bound) const; // vtbl slot 177, icharacterphysics.cpp:864








	void Phys_SetStickToGround(bool enable) { m_bStrickToGround = enable; } // icharacter.h:1209
	bool Phys_GetStickToGround() { return m_bStrickToGround; } // icharacter.h:1210
	void Phys_AddAdditionalVelocity(const TVector&);
	void Phys_SetAdditionalVelocity(const TVector&);
	const TVector& Phys_GetAdditionalVelocity();
	bool GetCameraShotLocation(TMatrix4& m); // icharacter.cpp:6774
	bool GetBoneIndex(const TIDString& pBoneName, short& boneOut); // icharacter.cpp:6822


	short GetTargetingBoneIndex() { return m_idTargetingBone; } // icharacter.h:1218
	bool SetTargetingBone(short boneIndex); // icharacter.cpp:6784
	bool SetTargetingBone(const char* name); // icharacter.cpp:6796
	void ResetTargetingBone(); // icharacter.cpp:6812
	virtual bool GetBoneWorldMatrixByName(const TIDString& pBoneName, TMatrix4& m); // vtbl slot 178, icharacter.cpp:6833
	virtual bool GetBoneWorldMatrixByIndex(short index, TMatrix4& m); // vtbl slot 179, icharacter.cpp:6846
	bool GetHeadBoneWorldMatrix(TMatrix4& m); // icharacter.cpp:6874
	bool GetChestBoneWorldMatrix(TMatrix4& m); // icharacter.cpp:6897
	bool GetTargetingBoneWorldMatrix(TMatrix4& m); // icharacter.cpp:6914
	bool SetHeadBoneIndex(const TIDString& bonename); // icharacter.cpp:2325
	bool SetChestBoneIndex(const TIDString& bonename); // icharacter.cpp:2336
	bool SetTargetingBoneIndex(const TIDString& bonename); // icharacter.cpp:2343
	virtual void Dynamic_Spawn(ICharacter* pSource); // vtbl slot 180, icharacter.cpp:6573
	int FindCapsuleIndex(const TIDString& name) const; // icharacter.cpp:7383
	TRegisterCapsule* FindCapsule(const TIDString& name); // icharacter.cpp:7396
	virtual float Render_ComputeAlphaFadeDistance(const TMatrix4& cameraMatrix); // override, icharacterrender.cpp:85
	void Render_InitiateFadeSequence(float from, float to, float duration, unsigned int flags); // icharacterrender.cpp:90
	virtual void RenderSetup(const TGTickParams& params); // override, icharacterrender.cpp:845
	virtual void Render_Debug(const TDebugDrawOptions& options); // override, icharacterrender.cpp:122





	const TVector& Render_GetBoundOffset(); // icharacter.h:1242
	void Render_SetBoundOffset(const TVector& vOffset) { m_vRndBoundOffset = vOffset; } // icharacter.h:1243
	virtual TVector Render_GetOffset(); // vtbl slot 181, icharacterrender.cpp:101
	virtual TVector Render_GetPosition(); // vtbl slot 182, icharacterrender.cpp:114
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies); // override, icharacterrender.cpp:747
	void Mtx_SetWorldNoInterp(const TMatrix4& input, bool UpdateProxy); // icharacterrender.cpp:792
	void Mtx_SnapInterpolation(); // icharacterrender.cpp:803
	void MarkUnloadedStreamingModel(); // icharacterrender.cpp:813
	void Health_InitialSetup(float health); // icharacter.cpp:7041
	virtual void Health_InitialSetup(float Health, float Max); // vtbl slot 183, icharacter.cpp:7046
	float Health_Get() const; // icharacter.cpp:7060




	bool Health_Critical() { return m_fCriticalHealth + 0.001f >= m_health.current; } // icharacter.h:1257
	float Health_GetMax() const; // icharacter.cpp:7065
	void Health_SetMax(float max); // icharacter.cpp:7070
	void Health_SetAmount(float amt); // icharacter.cpp:7075
	virtual void Health_Change(float delta, bool overrideGodeMode, IObject* pAttacker); // vtbl slot 184, icharacter.cpp:7088
	void BindSequenceTrigger(int objID, const scripting::TSequence* pSequence, int onAnimTick, int offAnimTick, bool onEnter, bool onExit); // icharacter.cpp:7719
	void CheckSequenceTriggers(int tick); // icharacter.cpp:7725
	void CheckSequenceEnterTriggers(const scripting::TSequence* pSequence); // icharacter.cpp:7759
	void CheckSequenceExitTriggers(const scripting::TSequence* pSequence); // icharacter.cpp:7774
	ICharacter(); // icharacter.cpp:1383
	virtual ~ICharacter(); // override, icharacter.cpp:1600
	virtual void Prop_ConstructDefaults(); // override, icharacter.cpp:1889
	virtual void Prop_Serialize(); // override, icharacter.cpp:1911
	virtual void PreCache(); // override, icharacter.cpp:2379
	virtual bool InitMinimal(); // vtbl slot 185, icharacter.cpp:2217
	virtual bool Init(); // override, icharacter.cpp:2735
	virtual bool InitRequest(); // override, icharacter.cpp:2725
	virtual void DynamicSpawnSetIndex(int index); // vtbl slot 186, icharacter.cpp:3196
	bool ShouldPrecache();
	bool InitScriptMinimal(); // icharacter.cpp:3003
	bool InitScript(); // icharacter.cpp:3032
	static void StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // icharacter.cpp:2598
	static void StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // icharacter.cpp:2690
	static void StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // icharacter.cpp:2615
	static void StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // icharacter.cpp:2659
	void RegisterStreamingCharacter(); // icharacter.cpp:2705
	virtual void InitInLevel(); // override, icharacter.cpp:3302
	virtual void InformEnteringSequence(const scripting::TSequence* pSequence, int tweenTicks, int skipTicks, int slot); // vtbl slot 187, icharacter.cpp:3567
	virtual void InformLeavingSequence(const scripting::TSequence* pSequence, int slot); // vtbl slot 188, icharacter.cpp:3694
	virtual void InformEnteredSequence(const scripting::TSequence* pSequence); // vtbl slot 189, icharacter.cpp:3509
	virtual void InformLoopedSequence(const scripting::TSequence* pSequence); // vtbl slot 190, icharacter.cpp:3500
	virtual void GatherSequences(TSequenceUsageTracker* pSequences); // override, icharacter.cpp:3361
	void OfferCounterToTarget(const char* key, bool activate, float chanceToCounterOverride, bool failBlockOnCounterRollFail); // icharacter.cpp:3385
	void OfferCounterToGroup(const char* key, bool activate, float Radius, bool checkHalfCircle, int coolDownTicks, float chanceToCounterOverride, bool failBlockOnCounterRollFail); // icharacter.cpp:3407
	void OfferDodgeToTarget(const char* key, bool activate, int index); // icharacter.cpp:3463
	void PlayFacialAnimation(int facialAnimId, float time, float weight, int facialAnimOldId, float timeOld, float weightOld); // icharacter.cpp:7821








	// Returns the character's animation preview, which only the editor plays. In the game, cinematic events
	// merely rewind it and play their animations as sequences of the character's script.
	virtual TAnimPreview* GetAnimPreview() { return &m_animPreview; } // FUNCTION: SHH 0x1053a4d0
	void Event_ScriptFrame(int frame); // icharacter.cpp:3759

	// Called after a script on this character spawns a projectile. The base class does nothing.
	virtual void Event_ScriptSpawnedProjectile(TWeaponProjectile* pProjectile) {} // FUNCTION: SHH 0x1053a4f0
	virtual void Event_PlayStreamedCinematic(); // vtbl slot 192, icharacter.cpp:7831
	virtual void Event_HitByProjectile(IScriptProjectile* pProjectile, TImmunityEntry* pImmunity); // vtbl slot 193, icharacter.cpp:6436
	virtual void Event_LoseParent(const TEventParams_LoseParent& params); // override, icharacterphysics.cpp:253
	virtual void Event_DestroyedObject(IObject* pObject); // vtbl slot 194, icharacter.cpp:3800
	virtual void Event_KilledEnemy(ICharacter* pEnemy); // vtbl slot 195, icharacter.cpp:3813
	virtual void Event_TriggerActivate(ITriggerActivate* pTriggerActivate) {} // FUNCTION: SHH 0x1053a500
	virtual void Event_HearNoise(TEventParams_HearNoise& params); // override, icharacter.cpp:3773
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params); // override, icharacter.cpp:3779
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output); // override, icharacterphysics.cpp:435
	virtual void Event_ProcessProxyConstraints(const hkArray<hkpRootCdPoint>& manifold, hkpSimplexSolverInput& input); // override, icharacterphysics.cpp:338
	virtual void Event_PostProxyPhysics(float elapsed, TVector& pos); // override, icharacterphysics.cpp:430
	virtual void Event_PreProxyPhysics(float elapsed, TVector& desiredVelocity, TVector& deltaVelocity); // override, icharacterphysics.cpp:395
	virtual void Event_ProxyObjectInteraction(const hkpCharacterObjectInteractionEvent& input, hkpCharacterObjectInteractionResult& output); // override, icharacterphysics.cpp:315
	virtual void Event_BumpObject(const TEventParams_Bump& params, TEventOutput_Bump& output); // vtbl slot 197, icharacterphysics.cpp:754
	virtual void Event_PreHitReactingCharacter(const TEventParams_Bump& params, TAttackCollision& data, ICharacter* character) {} // FUNCTION: SHH 0x1053a510
	virtual void Event_HitReactingCharacter(const TEventParams_Bump& params, TAttackCollision& data, ICharacter* pChar) {} // FUNCTION: SHH 0x1053a520
	virtual void Event_WallSplat(const TEventParams_Bump& params, TEventOutput_Bump& output, float distanceToWall); // vtbl slot 200, icharacterphysics.cpp:870
	virtual void Event_PostPhysics(TEventParams_PostPhysics& physics); // override, icharacterphysics.cpp:983
	virtual void Event_InitiateDeath(TEventParams_InitiateDeath& params); // override, icharacter.cpp:3866
	virtual void Event_InitiateDeathFade(); // vtbl slot 201, icharacter.cpp:3828
	virtual void Respawn(TEventParams_Die& params); // vtbl slot 202, icharacter.cpp:3895
	virtual void Event_Die(TEventParams_Die& params); // override, icharacter.cpp:3931
	virtual void Event_Delete(); // override, icharacter.cpp:3953
	virtual void Object_Remove(); // override, icharacter.cpp:3977
	virtual void Event_CineStart(IStreamedCinematicManager* cine); // override, icharacter.cpp:4330
	virtual void Event_CineEnd(); // override, icharacter.cpp:4363
	virtual void Event_CutSceneStart(); // vtbl slot 203, icharacter.cpp:4311
	virtual void Event_CutSceneStop(); // vtbl slot 204, icharacter.cpp:4326
	virtual void Event_Footstep(unsigned int nType); // vtbl slot 205, icharacter.cpp:4154
	virtual bool Event_Timer(const TEventParams_Timer& params); // override, icharacter.cpp:4182
	virtual void Event_HitBy(ICharacter* pAttacker) {} // FUNCTION: SHH 0x1053a530
	virtual void Event_HitBy(const TAttackCollision& data) {} // FUNCTION: SHH 0x1053a540
	virtual void Event_FriendWasAttacked(ICharacter* pFriend, ICharacter* pAttacker) {} // FUNCTION: SHH 0x1053a550
	virtual void Event_HeldItemPutAway(IPickup* pPickup); // vtbl slot 209, icharacter.cpp:7709
	virtual void Event_GaveHit(const scripting::TSequence* pSequence, ICharacter* pDefender); // vtbl slot 210, icharacter.cpp:7713
	virtual bool Event_PlayReaction(const TAttackCollision* collision, const scripting::TSequence* reaction) { return true; } // FUNCTION: SHH 0x1053a560
	virtual void Event_ReactionTrans(const scripting::TSequence* reaction) {} // FUNCTION: SHH 0x1053a580
	virtual void Event_ReceivedMessage_Script(TScriptMessage* pMessage); // vtbl slot 213, icharacter.cpp:4212
	virtual bool Movement_Drop(TVector& Movement); // vtbl slot 214, icharacterphysics.cpp:105
	void UpdateDistanceToGround(); // icharacterphysics.cpp:85
	virtual void HandleBumpWorld(const TEventParams_Bump& params, TEventOutput_Bump& output, bool bHitWall); // vtbl slot 215, icharacterphysics.cpp:808
	virtual void DieAsPlayer(TEventParams_Die& params); // vtbl slot 216, icharacter.cpp:4404
	void DeathBegin(float delayTime); // icharacter.cpp:4415
	virtual void InstantKill(IObject* pKilledBy); // override, icharacter.cpp:4424
	virtual void SetFriction(float friction); // vtbl slot 217, icharacterphysics.cpp:270





	// Sets how strongly the character's velocity is slowed over time. Entering a new sequence resets it to 0.
	virtual void SetLinearDamping(float damping) { m_linearDamping = damping; } // FUNCTION: SHH 0x1053a590
	virtual float GetLinearDamping() const { return m_linearDamping; } // FUNCTION: SHH 0x1053a5c0
	virtual void SnapFriction(); // vtbl slot 220, icharacterphysics.cpp:265
	virtual void FX_Init(); // vtbl slot 221, icharacter.cpp:7228
	virtual void SendTriggerEvent(int idx, bool untrigger); // vtbl slot 222, icharacter.cpp:7253
	float HowWellCanISeeObject(IObject* pObject, float rangeInInches, float FOVInDegrees, bool bPerformLineOfSightTrace); // icharacteranimai.cpp:186
	bool VectorInFOV(const TVector& target, float horizontalFOV, float verticalFOV, bool bUseHeadAlignment); // icharacter.cpp:6709
	bool ObjectInFOV(IObject* pObject, float angleDirection, float angleRange, bool bUseHeadAlignment); // icharacter.cpp:6582
	bool VectorInFOVForScript(const TVector& target, float angleDirection, float angleRange, bool bUseHeadAlignment); // icharacter.cpp:6591
	TMatrix4 GetSightMatrix(); // icharacter.cpp:6684
	void SetupAIControllers(); // icharacter.cpp:1900
	virtual void DefineControllers(); // vtbl slot 223, icharacter.cpp:1895
	virtual TAI* AI(); // vtbl slot 224, icharacter.cpp:6973
	bool IsAIControlled() const; // icharacter.cpp:6988
	bool ExecutingGoto(IObject* pGotoPt) const; // icharacter.cpp:7004
	bool ModifySightRadius(float&, ICharacter*);
	float GetSightModifier() const;
	void SetSightModifier(float);
	void EnableAI(bool fEnable); // icharacter.cpp:6998
	bool Mtx_GetCapsuleMatrix(TMatrix4& world); // icharacter.cpp:7346
	virtual int PlayDialogLine(const char* type, const char* tag, bool bForceTime, bool bPlayDuringCine, const char* conditionOverride); // vtbl slot 225, icharacter.cpp:2101
	virtual bool IsPlayingDieDialog(); // vtbl slot 226, icharacter.cpp:2085
	virtual bool IsMatchForDialogName(const char* pName); // vtbl slot 227, icharacter.cpp:2090
	void BufferDialogLine(TString, int); // icharacter.cpp:2145
	void TickDialog(); // icharactertick.cpp:935
	unsigned int SetDialogHitZone(const TVector& defenderLocalHitPos, const TRegisterCapsule* pCapsule); // icharacter.cpp:6441















	// Returns the ammo the character carries in a shared pool. Always 0: no character class implements ammo
	// pools.
	virtual int GetCurrentAmmoPoolAmount(int ammoPoolID) { return 0; } // FUNCTION: SHH 0x1053a5e0
	virtual int GetMaxAmmoPoolAmount(int ammoPoolID) { return 0; } // FUNCTION: SHH 0x1053a600
	virtual void ChangeCurrentAmmoPoolAmount(int ammoPoolID, int amountToChange) {} // FUNCTION: SHH 0x1053a620
	void AllowHeadTracking(bool);
	static ICharacterParams m_characterParams;
	void LockToTriggerSequence(ITriggerSequence* pTriggerSequence); // icharacter.cpp:1862
	const char* GetExpressionNameFromAnimationCategory(); // icharacteranimai.cpp:333
	void PlayExpression(const char* name, float duration, float interpTime); // icharacteranimai.cpp:364
	void SetMood(const char* moodName); // icharacteranimai.cpp:369
	void PlayFacialSequence(const char* name, unsigned char iSpeed); // icharacteranimai.cpp:357













	// Hook to add more objects that the head may look at. Nothing calls it, and the base class adds nothing.
	virtual void GetSecondaryHeadTrackingTargets(TArray<IObject *>& dList, float maxRange) {} // FUNCTION: SHH 0x1053a630
	virtual void AnimateHead(float elapsed); // vtbl slot 232, icharacteranimai.cpp:269
	void EnableFootstepsHACK(); // icharacter.cpp:7837
	void DisableFootstepsHACK(); // icharacter.cpp:7844
	float GetScriptEditorTick() const; // icharacter.cpp:4925






	bool GetUnlimitedAmmo() { return m_UnlimitedAmmo; } // icharacter.h:1437
	void SetUnlimitedAmmo(bool unlimited) { m_UnlimitedAmmo = unlimited; } // icharacter.h:1438

	void SetAnimTranslationOnlyScalingFactor(float factor) { m_animTranslationOnlyScalingFactor = factor; } // icharacter.h:1440
	float GetAnimTranslationOnlyScalingFactor() const;
	void HandleCharacterBumping(float deltaTime); // icharactertick.cpp:834
	bool Blocking(); // icharacter.cpp:6464
	bool IsThreadPlaying(int thread); // icharacter.cpp:3821





	// Hook for a game class to add its own lines to the character debug window. The base class adds none.
	virtual void GetDebugInfo(TArray<TString>& dExtraInfo) {} // FUNCTION: SHH 0x1053a640
	virtual void QueryAdditionalSimpleDebugInfo(TArray<TString>& dInfo); // vtbl slot 234, icharacter.cpp:5879
	static void SetPlayerHealth(void* lpvData); // icharacter.cpp:3201
	static void SetPlayerMaxHealth(void* lpvData); // icharacter.cpp:3209
	static void SetTargetHealth(void* lpvData); // icharacter.cpp:3217
	static void SetTargetMaxHealth(void* lpvData); // icharacter.cpp:3228
	static void SetPlayerUnlimitedAmmo(void* lpvData); // icharacter.cpp:3239
	virtual float QueryRenderAlpha(bool applyNearFade); // override, icharacterrender.cpp:61
	void ElapseRenderAlpha(float elapsed); // icharacterrender.cpp:37
	const TString& InitialAnimation();
	unsigned int GetTargetTypes(); // icharacter.cpp:7026
	void Immunity_Add(const TImmunityEntry& immunity); // icharacter.cpp:5145
	void Immunity_Clear(unsigned int options); // icharacter.cpp:5103
	TImmunityEntry* Immunity_Check(int powerLevel, int rankFlags, ICharacter* pAttacker); // icharacter.cpp:5122






	bool IsMeshNamed(const char* name) const { return pBaseInformation == 0 ? false : StrICmp(pBaseInformation->GetCurrentDescription(m_MeshIdentifier), name) == 0; } // icharacter.h:1471
	void BeginScriptProfiler(const char* name); // icharacter.cpp:7695
	void EndScriptProfiler(const char* name); // icharacter.cpp:7702
	unsigned int m_buddyCharacterID;
	int m_hitsGivenThisSequence;





	void SetHordeManager(void* manager) { m_pHordeManager = manager; } // icharacter.h:1481
	void HordeManage(bool bShutdown) { m_bHordeShutdown = bShutdown; } // icharacter.h:1482
	bool IsHordeManaged() { return m_bHordeShutdown; } // icharacter.h:1483
	void* GetHordeManager();
	bool m_bHordeShutdown;
	void* m_pHordeManager;
	TString m_footstepState;
protected:
	virtual void InitPhysics(); // vtbl slot 235, icharacter.cpp:3164
	void CompletedComboSetOnTarget(const TEventParams_Bump*, const TReactionExt&, const TAttackCollisionBoneData*);
	void DoTableEffect(const TEventParams_Bump* params, const TReactionExt& reaction, const TAttackCollision* pAttackCollision); // icharacter.cpp:5896
	virtual bool VerticalIntersection(ICharacter* pCharacter, TVector& horizontalDelta); // vtbl slot 236, icharacterphysics.cpp:276
	void TickDeath(float deltaTime); // icharactertick.cpp:911
	bool AI_Init(); // icharacter.cpp:7012
	virtual void DumpData(); // vtbl slot 237, icharacter.cpp:4003




	// Tells whether the body of a dead character may be deleted; always true for the base character. Nothing
	// asks for it.
	virtual bool DestroyDeadInstances() { return true; } // FUNCTION: SHH 0x1053a650
	void TickDelayedScripts(float deltaTime); // icharactertick.cpp:922
	TAnimPreview m_animPreview;
	TArray<TImmunityEntry> m_dImmunity;
	struct TObjectTriggerSeqBind {
		TObjectTriggerSeqBind();
		TObjectTriggerSeqBind(int objID, const scripting::TSequence* pSequence, int onAnimTick, int offAnimTick, bool onEnter, bool onExit)
			: m_objectID(objID), m_onAnimTick(onAnimTick), m_offAnimTick(offAnimTick),
			  m_onEnter(onEnter), m_onExit(onExit), m_pSequence(pSequence)
		{
		}
		int m_objectID;
		int m_onAnimTick;
		int m_offAnimTick;
		bool m_onEnter;
		bool m_onExit;
		const scripting::TSequence* m_pSequence;
	};
	TArray<ICharacter::TObjectTriggerSeqBind> m_dSeqBoundTriggers;
	float m_timeSinceLastUpdate;
	float m_lod;
	bool m_notifiedKillerOfDeath;
	static bool Script_QueryDrawInfo(TString& dstName, int indexSubcategory, const TString& className); // icharacter.cpp:6567
	struct TFadeSequence {
		float elapsed;
		float total;
		float from;
		float to;
		unsigned int flags;
	};
	TArray<ICharacter::TFadeSequence> m_dFadeSequence;
	TCharacterInventory* m_pInventory;
	ICharacter::TeleportBehavior m_nTeleportBehavior;
	TArray<IInstancePtr<ITeleportTarget> > m_dTeleportTarget;
	int m_nLastTeleportIx;
	ITriggerSequence* m_pTriggerSequence;
	TAI* ai;
	TIDString m_speakerID;
	localization::TText m_pSpeakerName;
	TArray<int> m_dBumpList;
	bool m_bFrictionSnap;
	float m_friction;
	float m_linearDamping;
	int m_hitsThisSequence;
	bool m_bReactionsInCinematics;
	TVector m_vRndBoundOffset;
	struct TTargetRelativeData {
		unsigned int nTargetID;
		float fDistance;
		float fAngle;
		float fAngleFOV;
	};
	ICharacter::TTargetRelativeData m_aTeleportTargetRelativeData;
	bool m_bSerializedData;
	bool m_UnlimitedAmmo;
	float m_animTranslationOnlyScalingFactor;
	float m_StunCurrentPoints;
	float m_StunMaxPoints;
	float m_StunRegenRate;
	float m_StunBlockDamagePercent;
	float m_StunDamageMultiplier;
public:
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags); // override, icharacter.cpp:7964
};
// Tests a reaction rule's extra conditions with the script of the character that was hit.
struct TGCharConditionChecker : public TGReactionConditionChecker
{
	ICharacter* pChar;
	virtual bool Check(const TAttackInfo* pAttack, const TReactionRule* pReaction, unsigned int hitLoc) const;
	virtual ~TGCharConditionChecker();
};

// The watch-mode names, indexed by TDynamicParams::watchMode and ended by a null entry.
extern const char* pWatchDesc[];

#endif
