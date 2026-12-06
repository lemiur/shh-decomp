#ifndef GOTYPES_H
#define GOTYPES_H

#include "../../../Slayer/Standard/TPropertySystem.h"
#include "../../../Slayer/Standard/StdString.h"
#include "../../../Slayer/Standard/StdColor.h"
#include "../../../Slayer/Standard/StdIDString.hpp"
#include "../../../Slayer/Standard/StdMathVector.h"
#include "../IInstancePtr.hpp"
#include "../../../Slayer/Standard/StdMathTransform.h"
#include "GPhysicsData.h"
// The home of TPropertyGroupInterface is not recorded; it is kept with its first user here.
struct TPropertySystem;
struct TPropertyGroupInterface {
	virtual void Prop_Serialize(TPropertySystem*) = 0; // vtbl slot 0
}; // sizeof 0x4

enum CINESTATE {
	CINESTATE_STOP = 0,
	CINESTATE_PLAY = 1,
	CINESTATE_RESUME = 2,
	CINESTATE_DIRECTOR_PLAYING = 3,
}; // sizeof 0x4

struct IObject;
struct TInstRenderData;
namespace physics { struct TCollisionRep; }

struct TGDamage;

struct TPropertySystem;
struct TGHealth : public TPropertyGroupInterface /* +0x0 */ {
	float current; /* +0x004 */
	float max; /* +0x008 */
	bool isDead; /* +0x00C */
	TGHealth(float max) { this->max = max; current = max; isDead = false; } // gotypes.h:123
	void Damage(float rDamage); // gotypes.cpp:38
	void Damage(const TGDamage& aGDamage); // gotypes.cpp:31
	virtual void Prop_Serialize(TPropertySystem* pPropertySystem); // override, gotypes.cpp:46
	void Init() { max = current; } // gotypes.h:130
}; // sizeof 0x10

struct TParamsMapSet {
	bool jumpToShell; /* +0x000 */
	bool nextInSequence; /* +0x001 */
	const char* pNewName; /* +0x004 */
	int spawnIndex; /* +0x008 */
	bool mapCompleted; /* +0x00C */
	TParamsMapSet(const char* pName, int idx) { nextInSequence = false; jumpToShell = false; pNewName = pName; spawnIndex = idx; mapCompleted = false; } // gotypes.h:283
	TParamsMapSet() { jumpToShell = false; nextInSequence = true; pNewName = 0; spawnIndex = -1; mapCompleted = false; } // gotypes.h:282
}; // sizeof 0x10

struct TGTickParams {
	float elapsed; /* +0x000 */
	bool fixedTick; /* +0x004 */
	bool lastFixedTickInFrame; /* +0x005 */
	float interpolateElapsed; /* +0x008 */
	TGTickParams() { interpolateElapsed = 0.0f; elapsed = 0.0f; lastFixedTickInFrame = false; } // gotypes.h:519
}; // sizeof 0xC

struct IObject;
struct TOwnership {
	IObject* child; /* +0x000 */
	IObject* parent; /* +0x004 */
	IObject* sibling; /* +0x008 */
	TOwnership() { child = parent = sibling = 0; } // gotypes.h:538
}; // sizeof 0xC

struct IObject;
struct TDListFields {
	IObject* pNext; /* +0x000 */
	IObject* pPrev; /* +0x004 */
	unsigned char inList; /* +0x008 */
	unsigned char listBack; /* +0x009 */
	unsigned char pad[2]; /* +0x00A */
	TDListFields() { Reset(); } // gotypes.h:550
	void Reset() { pNext = pPrev = 0; inList = listBack = 0; } // gotypes.h:551
}; // sizeof 0xC

struct TNetworkInfo
{
	TNetworkInfo(int _playerId, const TString& _msg, bool _isImportant, float _fTimeSinceEvent)
	{
		playerId = _playerId;
		msg = _msg;
		isImportant = _isImportant;
		fTimeSinceEvent = _fTimeSinceEvent;
	}
	TNetworkInfo(const TNetworkInfo& copy) // FUNCTION: SHH 0x101a3900
	{
		playerId = copy.playerId;
		msg = copy.msg;
		isImportant = copy.isImportant;
		fTimeSinceEvent = copy.fTimeSinceEvent;
	}
	int playerId; /* +0x000 */
	TString msg; /* +0x004 */
	bool isImportant; /* +0x008 */
	float fTimeSinceEvent; /* +0x00C */

}; // sizeof 0x10

struct TGDamage {
	TGDamage() // gotypes.h:87 // FUNCTION: SHH 0x10158640
	{
		pObject = 0;
		pObjectAttacker = 0;
		damage = 0.0f;
		vImpactPoint.Set(0.0f, 0.0f, 0.0f);
		vImpactVelocity.Set(0.0f, 0.0f, 0.0f);
		nDamageType = 0;
		m_physicsRep = 0;
	}
	IObject* pObject; /* +0x000 */
	IObject* pObjectAttacker; /* +0x004 */
	physics::TCollisionRep* m_physicsRep; /* +0x008 */
	float damage; /* +0x00C */
	TVector vImpactPoint; /* +0x010 */ // check alignment
	TVector vImpactVelocity; /* +0x020 */ // check alignment
	unsigned int nDamageType; /* +0x030 */
}; // sizeof 0x40

struct TTriggerInfo
{
	float fTimeSinceEvent; /* +0x000 */
	TString strDest; /* +0x004 */
	TString strSource; /* +0x008 */
	bool bResult; /* +0x00C */
	bool bUntrigger; /* +0x00D */
	bool bCinematicsTrigger; /* +0x00E */
	TString strSequence; /* +0x010 */
	bool bRelative; /* +0x014 */
	int nTriggerStackDepth; /* +0x018 */
	unsigned int nEventID; /* +0x01C */
	int m_TriggerFilter; /* +0x020 */
	TTriggerInfo()
	{
		fTimeSinceEvent = 0.0f;
		bResult = true;
		bUntrigger = false;
		bCinematicsTrigger = false;
		bRelative = false;
		nTriggerStackDepth = 0;
		nEventID = 0;
		m_TriggerFilter = 0;
	}
	TTriggerInfo(const TString& _strDest, const TString& _strSource, bool _bResult, int _nTriggerStackDepth, bool _bUntrigger, bool _bCinematicsTrigger, const TString* _pstrSequence, bool _bRelative, int TriggerFilter) : m_TriggerFilter(TriggerFilter)
	{
		fTimeSinceEvent = 0.0f;
		bResult = _bResult;
		strDest = _strDest;
		strSource = _strSource;
		bUntrigger = _bUntrigger;
		bCinematicsTrigger = _bCinematicsTrigger;
		if (_pstrSequence)
			strSequence = *_pstrSequence;
		bRelative = _bRelative;
		nTriggerStackDepth = _nTriggerStackDepth;
	}

}; // sizeof 0x24

struct TStreamCinematicStatus
{
	float elapsed; /* +0x000 */
	float totalTime; /* +0x004 */
	bool dynamicLoad; /* +0x008 */
	bool dynamicLoading; /* +0x009 */
	bool inMemory; /* +0x00A */
	int nObject; /* +0x00C */
	float elapsedInSegment; /* +0x010 */
	int iSegment; /* +0x014 */
	int nTotalSegment; /* +0x018 */
	int nObjectsInSegment; /* +0x01C */
	TArray<TIDString> dUnfoundObjects; /* +0x020 */

}; // sizeof 0x40

struct TColorString
{
	TColorString();
	TColorString(const char* s);
	TColorString(const TString& s);
	TColorString(const TRGBA color, const TString& s);
	TColorString(const TRGBA color, const char* s);

	TRGBA m_color;
	TString m_string;
};


namespace physics { struct TCollisionRep; }
struct IObject;
struct TVector;
struct TScriptDef;

// The PDB records the touch event layout without a declaration path.
struct TEventParams_Touch
{
	IObject* m_pObject;
	int m_handle;
	int m_subIndex;
	int m_otherHandle;
	int m_otherSubIndex;
	const physics::TCollisionRep* m_rep;
	const physics::TCollisionRep* m_otherRep;
};

struct TCollisionBound
{
	float m_radius;
	float m_height;
	float m_width;
	float m_length;
	enum
	{
		CB_NONE = 0,
		CB_CYLINDER = 1,
		CB_SPHERE = 2,
		CB_BOX = 3,
	} m_type;
	physics::TCollisionRep* m_handle;
	IObject* m_pOwner;
	PHYSICS_CLASS m_nMyClass;

	TCollisionBound();
	void Init(IObject* owner, PHYSICS_CLASS myClass, const TVector& offset);
	bool Update();
	void Resize(float units);
	void Prop_Serialize(TScriptDef* pScriptDef);
	void SetOwner(IObject* pObject) { m_pOwner = pObject; }
	bool ContainsWorldPoint(const TVector& v) const;
	bool ContainsPoint(const TVector& v) const;
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, unsigned int nRenderFilter); // PC only
};

namespace CollisionClass
{
	// Descriptive names for the groups exposed by the collision property.
	enum
	{
		SCENE = 1,
		STATIC_OBJECTS = 2,
		MOVING_BRUSHES = 4,
		CHARACTERS = 8,
		PICKUPS = 0x10,
		OFFENSIVE_CAPSULES = 0x20,
		DEFENSIVE_CAPSULES = 0x40
	};

	void Prop_Serialize(TScriptDef* pScriptDef, unsigned int& flags);
}

struct TIgnoreList
{
	enum { MaxItemsDefault = 16 };

	TIgnoreList(int maxItems);
	TIgnoreList(const TArray<TTypeInfoPrim>& runtimeIDList, int maxItems);
	void Prop_Serialize(TScriptDef* scriptDef);
	bool Ignores(IObject* obj) const;
	int Length() const;
	void AddIgnoreClass(const TTypeInfoPrim& typeInfo);
private:
	int m_maxItems;
	TArray<TTypeInfoPrim> m_runtimeIDList;
	TArray<TTypeInfoPrim> m_ignoreClasses;
	TArray<IInstancePtr<IObject> > m_ignoreInstances;
};

struct TEventOutput_Bump
{
	TEventOutput_Bump() : m_ignoreCollision(false) {}
	bool m_ignoreCollision;
};
struct TEventParams_Bump {
	TVector m_contactPoint; /* +0x000 */
	TVector m_normal; /* +0x010 */
	TVector m_incomingVelocity; /* +0x020 */
	const physics::TCollisionRep* m_rep; /* +0x030 */
	const physics::TCollisionRep* m_otherRep; /* +0x034 */
	float m_time; /* +0x038 */
	IObject* m_pTouched; /* +0x03C */
	unsigned int m_surfaceMaterialId; /* +0x040 */
	TEventParams_Bump() : m_rep(0), m_otherRep(0), m_surfaceMaterialId(0) {} // gotypes.h:376
}; // sizeof 0x50

struct TEventParams_LoseParent {
	IObject* m_pObject; /* +0x000 */
}; // sizeof 0x4

struct TEventParams_PostPhysics {
	TArray<IInstancePtr<IObject> > m_dAttachedSurface; /* +0x000 */
}; // sizeof 0x20

struct TCollisionResponseParams {
	TVector vNormal; /* +0x000 */
	TVector vVelocity; /* +0x010 */
	TRotation rotAngularVelocity; /* +0x020 */
	float fElasticity; /* +0x040 */
	float fFrictionStopEffect; /* +0x044 */
	float fRandomness; /* +0x048 */
	TVector vCollisionPoint; /* +0x050 */
	TVector vCenterOfMass; /* +0x060 */
	float fMaxSpeed; /* +0x070 */
	float fMaxAngleDegrees; /* +0x074 */
	TCollisionResponseParams(const TVector&, const TVector&, const TRotation&);
}; // sizeof 0x80

struct TEventParams_InitiateDeath
{
	float m_delayTime;
	bool m_disallow;
	const TGDamage* m_pDamage;
};

struct TEventParams_GainParent
{
	IObject* m_pObject;
};

struct TEventParams_GainChild
{
	IObject* m_pObject;
};

struct TEventParams_LoseChild
{
	IObject* m_pObject;
};

struct TEventParams_UnTouch
{
	IObject* m_pObject;
	int m_handle;
	int m_subIndex;
	const physics::TCollisionRep* m_rep;
	const physics::TCollisionRep* m_otherRep;
};

struct TEventParams_TakeDamage
{
	IObject* m_pAttacker;
	const TGDamage* m_pDamage;
	const TGHealth* m_healthBefore;
	TGHealth* m_healthAfter;
	bool m_bDestroyObject;
	const TVector* m_vImpactPoint;
};

struct TGenericTable;

struct TReactionDesc
{
	TReactionDesc() {} // FUNCTION: SHH 0x1020ff30

	TString attacker;
	TString defender;
	TString hitLocation;
	TArray<TString> dReactionEntryNames;
	TString reaction;
	TString reactionAttacker;
	int momentumX;
	int momentumY;
	int momentumZ;
	int momentumBlock;
	float damage;
	float modifiedDamage;
	int damageTicks;
	float stunDamage;
};

struct TReactionDescDetailed
{
	TReactionDescDetailed() { Clear(); } // FUNCTION: SHH 0x1020ffe0
	void Clear() // FUNCTION: SHH 0x102100f0
	{
		bHitBlockingCharacter = false;
		moveTypes.Clear();
		attackerClassTypes.Clear();
		defenderClassTypes.Clear();
		modifiedPowerLevel = -1;
		modifiedDamage = -1.0f;
		modifiedRankFlags = -1;
		damageTicks = -1;
		stunDamage = -1.0f;
		powerLevel_table = NULL;
		damage_table = NULL;
		damageAttacker_table = NULL;
		lengthMod_table = NULL;
		lengthModBlock_table = NULL;
		modifiedMomentumVector.Zero();
		modifiedMomentumBlockValue = 0.0f;
		momentumVector.Zero();
		momentumBlockValue = 0.0f;
		momentum_table = NULL;
		homingOffset_table = NULL;
		homingTicks_table = NULL;
		reaction_table = NULL;
		reactionAttacker_table = NULL;
		sound_table = NULL;
		soundVolume = 0.0f;
		effect_table = NULL;
		characterSkinDamageType_table = NULL;
		tween_table = NULL;
		skip_table = NULL;
		tweenAttacker_table = NULL;
		skipAttacker_table = NULL;
		range_table = NULL;
	}

	int powerLevel;
	int rankFlags;
	int rankLevel;
	int modifiedPowerLevel;
	int modifiedRankLevel;
	int modifiedRankFlags;
	TArray<TString> moveTypes;
	TArray<TString> attackerClassTypes;
	TArray<TString> defenderClassTypes;
	const TGenericTable* powerLevel_table;
	float modifiedDamage;
	float damage;
	int damageTicks;
	float stunDamage;
	const TGenericTable* damage_table;
	int damageAttacker;
	const TGenericTable* damageAttacker_table;
	short lengthMod;
	const TGenericTable* lengthMod_table;
	short lengthModBlock;
	const TGenericTable* lengthModBlock_table;
	short minRange;
	short maxRange;
	const TGenericTable* range_table;
	TVector modifiedMomentumVector;
	float modifiedMomentumBlockValue;
	TVector momentumVector;
	float momentumBlockValue;
	bool bHitBlockingCharacter;
	const TGenericTable* momentum_table;
	int homingTicks;
	const TGenericTable* homingTicks_table;
	int homingOffset;
	const TGenericTable* homingOffset_table;
	TString reaction;
	const TGenericTable* reaction_table;
	TString reactionAttacker;
	const TGenericTable* reactionAttacker_table;
	TString sound;
	float soundVolume;
	const TGenericTable* sound_table;
	TIDString effect;
	const TGenericTable* effect_table;
	TIDString woundDamageType;
	const TGenericTable* effect_woundDamageType;
	TString strCharacterSkinDamageType;
	const TGenericTable* characterSkinDamageType_table;
	int tween;
	const TGenericTable* tween_table;
	int skip;
	const TGenericTable* skip_table;
	int tweenAttacker;
	const TGenericTable* tweenAttacker_table;
	int skipAttacker;
	const TGenericTable* skipAttacker_table;
};

struct TEventParams_Die
{
	IObject* m_pKilledBy;
	bool m_allowDeath;
	const TGDamage* m_pDamage;
};

struct TEventParams_Timer
{
	int handle; /* +0x000 */
	int requestedDelay; /* +0x004 */
	int actualDelay; /* +0x008 */
}; // sizeof 0xC

struct TEventParams_CausedDamage
{
	IObject* m_pVictim;
	const TGDamage* m_pDamage;
	float m_amount;
};

#endif
