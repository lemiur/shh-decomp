#ifndef CHARSCRIPTIMPLEMENT_H
#define CHARSCRIPTIMPLEMENT_H

#include "../../GScriptCore/Scripting.h"
#include "StdRtti.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "StdFileName.h"
#include "StdMathVector.h"
#include "StdMathMatrix.h"
#include "TargetHoming.h"
#include "../../GMesh/GMBoneGroup.h"

struct ICharacter;
struct TIDString;
struct TRegisterCapsule;
struct TCapsuleRef {
	TCapsuleRef(ICharacter* pCharacter, const TIDString& name); // charscriptimplement.cpp:47
	TCapsuleRef(ICharacter* pCharacter, const TCapsuleRef& copy); // charscriptimplement.cpp:54
	TCapsuleRef(TRegisterCapsule* pCapsule); // charscriptimplement.cpp:61
	TRegisterCapsule* GetCapsule() { return m_pCapsule; } // charscriptimplement.h:85
	int GetCapsuleIndex() const { return m_index; } // charscriptimplement.h:87
private:
	TRegisterCapsule* Find(ICharacter* pCharacter, const TIDString& name); // charscriptimplement.cpp:67
	int m_index; /* +0x000 */
	TRegisterCapsule* m_pCapsule; /* +0x004 */
}; // sizeof 0x8














































































































// One animation of a layer rule, with the group of bones that it is meant for and the sequence categories that
// allow or prevent it.
struct TRule_LayerRuleData
{
	TRule_LayerRuleData();
	TRule_LayerRuleData(const char* pAnimName, const TCBoneGroup& bones, float speed, int startFrame, const TBitField<96>& requiredCategory, const TBitField<96>& preventCategory) // FUNCTION: SHH 0x105b2010 // Open. The PDB inline constructor is reconstructed. The unfinished LayerRule caller prevents VC8 from emitting its retail copy.
	{
		m_pAnimName = pAnimName;
		m_bones = bones;
		m_speed = speed;
		m_startFrame = startFrame;
		m_requiredCategory = requiredCategory;
		m_preventCategory = preventCategory;
	}

	const char* m_pAnimName;
	TBitField<96> m_requiredCategory;
	TBitField<96> m_preventCategory;
	TCBoneGroup m_bones;
	bool m_bStatus;
	float m_speed;
	int m_startFrame;
};
// A set of layer animations for one slot. UpdateLayerRule finds the first allowed one but doesn't play it.
struct TRule_LayerRule
{
	TRule_LayerRule();
	TRule_LayerRule(int id)
	{
		m_bStatus = false;
		m_id = id;
		m_animSlot = -1;
	}

	int m_id;
	bool m_bStatus;
	int m_animSlot;
	TArray<TRule_LayerRuleData> m_dData;
};

namespace scripting { struct TSequence; }

struct ICharacterCapsules;
struct IPickup;
struct TAttackTable;
struct TCharScript_LocalHealth;
struct TCharScript_Render;
struct TCharState;
struct TDodgeTable;
struct TGCharInteraction;
struct TGrappleManager;
struct TReactionTable;
struct TRule_Magnet;
struct TRule_PickupRule;
struct TTargetFinder;
struct TTargetHomer;
struct TAIBranch { scripting::TSequence* pSequence; float weight; TAIBranch(scripting::TSequence* pSeq, float fWeight) : pSequence(pSeq), weight(fWeight) {} };

struct TIKRule
{
	TIKRule();
	TIKRule(const char*, const TCBoneGroup&, const short&, float, float, TBitField<96>, unsigned int, unsigned int);
	TIKRule(const char*, const TCBoneGroup&, const short&, const short&, float, float, float, float, TBitField<96>, unsigned int, unsigned int);
	float m_anglePrimary;
	float m_fovPrimary;
	float m_angleSecondary;
	float m_fovSecondary;
	const char* m_pAnimName;
	TBitField<96> m_requiredCategory;
	unsigned int m_requiredState;
	TCBoneGroup m_bones;
	short m_boneIndexPrimary;
	short m_boneIndexSecondary;
	unsigned int m_optionalFlags;
};
// The IK rules for one class of pickup.
struct TRule_PickupRule
{
	TRule_PickupRule();
	TRule_PickupRule(TTypeInfoPrim);
	TTypeInfoPrim m_typeInfo;
	TArray<TIKRule> m_dIKRule;
};

struct TRule_Magnet
{
	int type;
	scripting::TSequence* pFaceSequence;
	scripting::TSequence* pBackSequence;
	int seqTweenTicks;
	float minRange;
	float maxRange;
	float minVertRange;
	float maxVertRange;
	float fov;
	float attackAngle;
	float speed;
	float hOffset;
	float vOffset;
};
// A sequence for using an item, chosen by the item's class or hand. No list of these is ever filled.
struct TGCharInteraction
{
	scripting::TSequence* pSeq;
	TString itemClassName;
	int facingMin;
	int facingMax;
	int hDistMin;
	int hDistMax;
	int vDistMin;
	int vDistMax;
	unsigned int seqCatagory;
	THoming homing;
	int special;
	TBitField<96> categoryRequirement;
};
// Groups of materials, bones and body parts of a character, to break off as chunks. Hiding has no effect.
struct TCharScript_Render
{
	struct TGroup
	{
		TIDString m_name;
		TArray<char const *> m_dMaterialName;
		TArray<TCapsuleRef> m_dBones;
		TArray<int> m_dBodyParts;
		bool m_bVisible;
	};
	struct TBoneCreator
	{
		TIDString m_nameOfBone;
		TIDString m_nameOfMesh;
		bool m_bUseGinFile;
		short m_boneId;
		int m_effectID;
		float m_randomScale;
		int m_meshHandle;
		float m_chunkGravity;
		TBoneCreator();
	};
	TCharScript_Render();
	TCharScript_Render(ICharacter* pCharRef, const TCharScript_Render& copy);
	~TCharScript_Render();
	bool SetChunksFilename(ICharacter* pCharacter, const char* pName);
	void DefMaterialGroup(const TIDString& pName);
	bool AddMaterialToGroup(const char* pMaterial);
	int AddBodyPartName(ICharacter* pCharacter, const TIDString& meshname, const TIDString& nameOfBone, int effectId, bool bPrecache);
	bool AddBodyPartToGroup(int index);
	bool AddBoneToGroup(const TCapsuleRef& capsule);
	bool HideMaterialGroup(const TIDString& pGroupName, ICharacter* pCharacter, const TVector& vChSVelocity, float fRotSpeed, float fRandomize, int nEffectID);
	bool EnableMaterialGroup(const TIDString& pGroupName, ICharacter* pCharacter);
	bool DisableMaterialGroup(const TIDString& pGroupName, ICharacter* pCharacter);
	TCharScript_Render::TGroup* FindGroup(const TIDString& pName);
	const char* GetAssignedChunkName() const;
	const TFileName& GetFileName() const;
	TCharScript_Render::TBoneCreator& GetBoneCreator(int);
private:
	bool SetMaterialGroupState(const TIDString& pGroupName, ICharacter* pCharacter, bool bActive);
	void CreateCopy(ICharacter*, const TCharScript_Render&);
	const char* m_chunksAssignedName;
	TFileName m_chunksFilename;
	TArray<TCharScript_Render::TGroup *> m_dGroup;
	TCharScript_Render::TGroup* m_pCurrent;
	TArray<TCharScript_Render::TBoneCreator> m_dBoneCreator;
};

struct TCharScript_LocalHealth_EventHandler;
struct IPickup;
// Hit points for groups of a character's capsules, separate from its overall health.
struct TCharScript_LocalHealth
{
	struct HPGroup
	{
		TIDString m_GroupName;
		float m_HitPoints;
		float m_InitHitPoints;
		TArray<TCapsuleRef> m_dHPGroup;
		enum EPartState
		{
			PART_ACTIVE = 0,
			PART_BLOCKED = 1,
			PART_DESTROYED = 2,
		};
		TCharScript_LocalHealth::HPGroup::EPartState m_partState;
		HPGroup();
		void ResetToInitalState();
	};
	TCharScript_LocalHealth();
	TCharScript_LocalHealth(ICharacter* pRefChar, const TCharScript_LocalHealth& copy);
	virtual ~TCharScript_LocalHealth();
	bool DefineGroup(const TIDString& pGroupName, float hitPoints);
	bool AddToGroup(const TCapsuleRef& capsule, const TIDString& pGroupName);
	float GetHitPoints(const TIDString& pGroupName);
	bool SetGroupHitPoints(const TIDString& pGroupName, float newHitPoints);
	bool UpdateGroupHitPoints(const TIDString& pGroupName, float hpDelta);
	bool UpdateHitPoints(const TIDString& BoneName, float HPDelta);
	bool RemoveGroup(const TIDString& pGroupName);
	TCharScript_LocalHealth::HPGroup* FindGroup(const TIDString& pGroupName);
	void SetEventHandler(TCharScript_LocalHealth_EventHandler*);
	TCharScript_LocalHealth_EventHandler* GetEventHandler() const;
	bool BlockPartDestruction(const TIDString& groupName);
	bool UnblockPartDestruction(const TIDString& groupName);
private:
	friend struct TConsoleDismember;
	TArray<TCharScript_LocalHealth::HPGroup *> m_dHPGroups;
	TCharScript_LocalHealth::HPGroup* m_pCurrentGroup;
	TCharScript_LocalHealth_EventHandler* m_pEventHandler;
	void NotifyEventHandler(const TIDString& groupName, const TIDString& boneName);
};
// A character's rules for walls, pickups, layers and item animations, and its scripted turning.
struct TCharScript_Navigation
{
	struct TRule_WallNav
	{
		scripting::TSequence* pSequence;
		scripting::TSequence* pSequenceLeft;
		float distance;
		int tweenTicks;
		float maxDistance;
		float minDistance;
		float cosAngleOfIncidence;
		int snapFrame;
		bool AngledJump;
		TString category;
		float minHeight;
	};
	struct TRule_CarryRule
	{
		TRule_CarryRule();
		TRule_CarryRule(const char*, TCBoneGroup, scripting::TSequence*, TBitField<96>, bool, unsigned int);
		const char* m_pItemName;
		scripting::TSequence* m_pSequence;
		TCBoneGroup m_boneGroup;
		TBitField<96> m_requiredCat;
		bool m_bRecursive;
		unsigned int m_requiredState;
	};
	struct TRule_PickupDropRule
	{
		TRule_PickupDropRule();
		TRule_PickupDropRule(const char*, const char*, const char*);
		const char* m_pItemName;
		const char* m_pPickUpAnim;
		const char* m_pDropAnim;
	};
	struct TRule_PutAwayTakeOutRule
	{
		TRule_PutAwayTakeOutRule();
		TRule_PutAwayTakeOutRule(const char*, const char*, const char*, const char*, int, int, int, int, TBitField<96>);
		const char* m_pItemName;
		const char* m_pSlotName;
		const char* m_pTakeOutAnim;
		const char* m_pPutAwayAnim;
		int m_takeOutTriggerTick;
		int m_putAwayTriggerTick;
		int m_skipTakeOut;
		int m_skipPutAway;
		TBitField<96> m_requiredCategory;
	};
	struct TRule_WeaponLayerRule
	{
		TRule_WeaponLayerRule();
		TRule_WeaponLayerRule(const char*, const char*, const char*, int, float, float, TBitField<96>, TBitField<96>, int);
		const char* m_pItemName;
		const char* m_pAimAnim;
		const char* m_pRecoilAnim;
		int m_recoilTicks;
		TBitField<96> m_seqCategory;
		TBitField<96> m_excludeCategory;
		float m_pan;
		float m_tilt;
		int m_boneGroup;
	};
	struct TRule_ReloadRule
	{
		TRule_ReloadRule();
		TRule_ReloadRule(const char*, const char*, int, float);
		const char* m_pItemName;
		const char* m_pReloadAnim;
		int m_reloadEventDelayTicks;
		float m_speed;
	};
	struct TRule_IdleRule
	{
		TRule_IdleRule();
		TRule_IdleRule(const char*, const char*, TBitField<96>);
		const char* m_pItemName;
		const char* m_pIdleAnim;
		TBitField<96> m_requiredCat;
	};
	struct TRule_WallSplat
	{
		TRule_WallSplat();
		TRule_WallSplat(scripting::TSequence* pSequence, int tween, int skip, bool bUpperBody, bool bLowerBody, float angle, float fov, const TBitField<96>& requiredCategory, const TBitField<96>& preventCategory, float minVelocity, unsigned int fallMode, bool bTempRule, const char* pScript); // charscriptimplement.h:388
		scripting::TSequence* m_pSequence;
		int m_tween;
		int m_skip;
		bool m_bUpperBody;
		bool m_bLowerBody;
		float m_angle;
		float m_fov;
		float m_minVelocity;
		TBitField<96> m_requiredCategory;
		TBitField<96> m_preventCategory;
		int m_fallMode;
		bool m_bTempRule;
		TString m_script;
	};
	TArray<TRule_PickupRule> dPickupRules;
	TRule_PickupRule* GetPickupRule(TTypeInfoPrim); // charscriptimplement.cpp:91
	TRule_PickupRule* GetPickupRule(IPickup* pPickup); // charscriptimplement.cpp:102
	bool enabled_WallNav;
	TArray<TCharScript_Navigation::TRule_WallNav *> dRule_WallNav;
	bool enabled_WallSplat;
	TArray<TCharScript_Navigation::TRule_WallSplat> dRule_WallSplat;
	TArray<TRule_LayerRule> dRule_LayerRule;
	TArray<TCharScript_Navigation::TRule_PickupDropRule> dRule_PickupDropRule;
	short m_lastPrimaryIKBone;
	short m_lastSecondaryIKBone;
	int m_ticksDoingPrimaryIKBone;
	int m_ticksDoingSecondaryIKBone;
	TArray<TCharScript_Navigation::TRule_CarryRule> dRule_CarryRule;
	TArray<TRule_Magnet> dRule_Magnet;
	TArray<TCharScript_Navigation::TRule_PutAwayTakeOutRule> dRule_PutAwayTakeOutRule;
	TArray<TCharScript_Navigation::TRule_WeaponLayerRule> dRule_WeaponLayerRule;
	TArray<TCharScript_Navigation::TRule_ReloadRule> dRule_ReloadRule;
	TArray<TCharScript_Navigation::TRule_IdleRule> dRule_IdleRule;
	TArray<TGCharInteraction> m_dInteractions;
	TArray<TGCharInteraction> m_dPickupRules;
	const TVector* pOmniFace;
	TVector vScriptDir;
	float fScriptOffset;
	float fScriptSpeed;
	int iScriptDir;
	TCharScript_Navigation()
	{
		m_lastPrimaryIKBone = -1;
		m_lastSecondaryIKBone = -1;
		m_ticksDoingPrimaryIKBone = 0;
		m_ticksDoingSecondaryIKBone = 0;
		enabled_WallNav = true;
		enabled_WallSplat = true;
		pOmniFace = 0;
		fScriptSpeed = 0.0f;
	}
	virtual ~TCharScript_Navigation()
	{
		ClearAndDelete(dRule_WallNav);
	}
	TCharScript_Navigation::TRule_WallNav* Search_WallNav(float distance, const TVector& _velocity, const TVector& normal, const char* category, float height); // charscriptimplement.cpp:72
	void Tick(float elapsed, ICharacter* pCharacter); // charscriptimplement.cpp:117
};
// Movement that is queued for the character's next physics step, and its ground state.
struct TCharScript_Physical
{
	TVector queuedMotion;
	TVector lastMotion;
	TVector queuedDeltas;
	TArray<TVector> dQueuedMomentum;
	bool disableGroundCheck;
	bool onGroundLastFrame;
	bool onBrushLastFrame;
	bool hasCheckedForGroundBrush;
	TCharScript_Physical()
	{
		disableGroundCheck = false;
		onGroundLastFrame = false;
		onBrushLastFrame = false;
		hasCheckedForGroundBrush = false;
		queuedMotion.x = 0.0f;
		queuedMotion.y = 0.0f;
		queuedMotion.z = 0.0f;
		lastMotion.Set(0.0f, 0.0f, 0.0f);
		queuedDeltas.Set(0.0f, 0.0f, 0.0f);
	}
};
// The reaction, grapple, attack and dodge tables that a character uses at the moment.
struct TCharScript_Interact
{
	TReactionTable* pBodyTable;
	TArray<TReactionTable *> pReactTable;
	TReactionTable* pGrappleTable;
	TArray<TAttackTable *> pAttackTable;
	TArray<TDodgeTable *> pDodgeTable;
	TCharScript_Interact()
	{
		pBodyTable = 0;
		pGrappleTable = 0;
	}
	~TCharScript_Interact() {}
};
// Per-character data shared by the scripts, AI and physics. All instances are linked in one list.
struct TCharScriptData
{
	unsigned int flags;
	float hitWallAngle;
	TVector hitWallNormal;
	TVector lastHitWallLocation;
	TVector lastHitWallFacing;
	TVector slipDirNormal;
	const TMatrix4* pMatrix;
	ICharacter* pCharacter;
	ICharacterCapsules* pCapsules;
	TCharState* pState;
	TArray<TAIBranch *> m_dAIBranches;
	int lCommandLockCount;
	bool m_bForceStateSwitch;
	bool m_bUsingCharacterRelativeControls;
	TCharScript_Physical physical; /* +0x0A0 */ // check alignment (holds TVector)
	TCharScript_Navigation nav; /* +0x100 */ // check alignment (holds TVector)
	TCharScript_Interact interact;
	TGCharInteraction* m_pInteractRecord;
	TCharScript_Render* m_pGroupMeshRender;
	TCharScript_LocalHealth* m_pLocalHealthManager;
	TTargetFinder* m_pTargetFinder;
	TTargetHomer* m_pTargetHomer;
	TGrappleManager* m_grappleManager;
	TMatrix3 omniMatrix;
	TMatrix3 inverse_omniMatrix;
	TMatrix3 charMatrix;
	TMatrix3 inverse_charMatrix;
	TCharScriptData(ICharacter* pCharacter); // charscriptimplement.cpp:761
	virtual ~TCharScriptData(); // charscriptimplement.cpp:797
	void FinishInit(); // charscriptimplement.cpp:822
	void InitState(TCharState* _pState, TReactionTable* pBodyTable, TArray<TReactionTable *>& pReactions, TReactionTable* pGrappleTable, TArray<TAttackTable *>& pAttackTable, TArray<TDodgeTable *>& pDodgeTable) // charscriptimplement.h:720
	{
		pState = _pState;
		interact.pBodyTable = pBodyTable;
		interact.pReactTable = pReactions;
		interact.pAttackTable = pAttackTable;
		interact.pGrappleTable = pGrappleTable;
		interact.pDodgeTable = pDodgeTable;
	}
	bool IsActive(); // charscriptimplement.cpp:707
	void Activate(); // charscriptimplement.cpp:714
	void Activation_Push(const char* pSource); // charscriptimplement.cpp:725
	void Activation_Pop(); // charscriptimplement.cpp:729
	void PreAITick(float elapsed); // charscriptimplement.cpp:683
	void PostAITick(float elapsed); // charscriptimplement.cpp:699
	void ForceStateSwitch(bool bForceOn) { m_bForceStateSwitch = bForceOn; } // charscriptimplement.h:737
	void ConvertCharToGlob(const TVector& charSpace, TVector& globSpace); // charscriptimplement.cpp:734
	void ConvertGlobToChar(const TVector& globSpace, TVector& charSpace); // charscriptimplement.cpp:739
	void ConvertCtrlToGlob(const TVector& ctrlSpace, TVector& globSpace); // charscriptimplement.cpp:744
	void ConvertGlobToCtrl(const TVector& globSpace, TVector& ctrlSpace); // charscriptimplement.cpp:749
	void ConvertCharToCtrl(const TVector& charSpace, TVector& ctrlSpace); // charscriptimplement.cpp:754
protected:
	TCharScriptData* pPrev;
	TCharScriptData* pNext;
	static TCharScriptData* pScriptDataList;
};
// Stores a rule for hitting a wall: sequence, direction, speed and category limits. No code plays it.
inline TCharScript_Navigation::TRule_WallSplat::TRule_WallSplat(scripting::TSequence* pSequence, int tween, int skip, bool bUpperBody, bool bLowerBody, float angle, float fov, const TBitField<96>& requiredCategory, const TBitField<96>& preventCategory, float minVelocity, unsigned int fallMode, bool bTempRule, const char* pScript) // FUNCTION: SHH 0x105c8fb0
{
	m_pSequence = pSequence;
	m_tween = tween;
	m_skip = skip;
	m_bUpperBody = bUpperBody;
	m_bLowerBody = bLowerBody;
	m_angle = angle;
	m_fov = fov;
	m_requiredCategory = requiredCategory;
	m_minVelocity = minVelocity;
	m_preventCategory = preventCategory;
	m_fallMode = fallMode;
	m_bTempRule = bTempRule;
	m_script = pScript;
}
// Receives a call when the hit points of one of the character's groups change or run out.
struct TCharScript_LocalHealth_EventHandler
{
protected:
	ICharacter* m_pHandledCharacter;

public:
	TCharScript_LocalHealth_EventHandler(ICharacter* pCharacter);
	virtual ~TCharScript_LocalHealth_EventHandler();
	virtual void Event_GroupHitPointModified(const TIDString& groupName, const TIDString& boneName);
	virtual void Event_GroupDestroyed(const TIDString& groupName, const TIDString& boneName);
	ICharacter* GetHandledCharacter() const;
};

#endif
