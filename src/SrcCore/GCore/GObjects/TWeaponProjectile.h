#ifndef TWEAPONPROJECTILE_H
#define TWEAPONPROJECTILE_H

#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "GOTypes.h"
#include "IStripFX.h"
#include "../../GMesh/GMMeshSpec.h"
#include "../../GScriptCore/ProjectileMacro.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
struct TXMLPropertyFormatter;
struct TFXStripTracerTemplate;

struct IBulletTracerStripFX : public IStripFX
{
	INSTANCE_DECLARE(IBulletTracerStripFX, IStripFX, false) // FUNCTION: SHH 0x104d2be0 // FUNCTION: SHH 0x104d2c10 // FUNCTION: SHH 0x104d2d40 // FUNCTION: SHH 0x104d2d70 // FUNCTION: SHH 0x104d2d90
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual bool UseIObjectMatrixToPosition() const { return true; } // FUNCTION: SHH 0x104d2da0
	TResource<TFXStripTracerTemplate> m_props;
};

// TRoundRangeInformation: layout and methods from the PDB (home: tweaponprojectile.h).
struct TRoundRangeInformation {
	float m_RangeLimit; /* +0x000 */
	float m_DamageInRange; /* +0x004 */
	float m_ImpulseInRange; /* +0x008 */
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:2224
	TRoundRangeInformation() : m_RangeLimit(0.0f), m_DamageInRange(-1.0f), m_ImpulseInRange(0.0f) {} // tweaponprojectile.h:61
}; // sizeof 0xC

struct TWeaponProjectile;
struct TWeaponProjectileTemplate;
struct IObject;
struct TFXHandle;
struct TGMMesh;
namespace physics { struct TRigidBody; }
struct TRndPixelLight;
namespace scripting { struct TSequence; }
struct ICharacter;
struct TRegisterCapsule;
struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TEventParams_TakeDamage;
struct TEventParams_Touch;
struct TCollision;
struct TSurfaceMini;
namespace physics { namespace tests { struct TWorldTraceOutput; } }
struct TGTickParams;
struct TProjectileInfo;
struct TEventParams_ProjImpact;

enum eExplosionTriggerType
{
	EXPLOSION_TRIGGER_CONTACT = 0,
	EXPLOSION_TRIGGER_TIMER = 1,
	EXPLOSION_TRIGGER_PROXIMITY = 2,
	EXPLOSION_TRIGGER_COUNT = 3,
};

struct TAreaInformation
{
	float m_Damage;
	int m_DamageType;
	float m_Radius;
	float m_RadiusFalloff;
	float m_FalloffMinDamage;
	float m_Duration;
	TIDString m_Explosion;
	bool m_ShakeScreen;
	float m_Opacity;
	TString m_SoundName;
	float m_Force;
	TAreaInformation()
		: m_Damage(0.0f), m_DamageType(0), m_Radius(0.0f), m_RadiusFalloff(0.0f)
		, m_FalloffMinDamage(0.0f), m_Duration(0.0f), m_ShakeScreen(false)
		, m_Opacity(0.0f), m_Force(0.0f)
	{
	}
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:2237
};

struct TRoundBehaviorLight
{
	float m_lightLifetime;
	float m_lightRange;
	float m_lightIntensity;
	float m_lightFadeInTime;
	float m_lightFadeOutTime;
	TRGB m_lightColor;
	void BeginUpdate(TWeaponProjectile* proj); // tweaponprojectile.cpp:2258
	void UpdateProjectile(TWeaponProjectile* proj, float elapsed); // tweaponprojectile.cpp:2273
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:2336
};

struct TRoundBehaviorExplosive
{
	int triggertype;
	eExplosionTriggerType m_ExplosionTriggerType;
	union ExplosionTriggerParameter
	{
		float m_ExplosionFuseTime;
		float m_ExplosionMinDistArmed;
		float m_ExplosionProximitySensorDistance;
	}; // sizeof 0x4
	TRoundBehaviorExplosive::ExplosionTriggerParameter m_ExplosionTriggerParameter;
	float m_placeDelayArmTime;
	TAreaInformation m_PrimaryBlast;
	TAreaInformation m_SecondaryBlast;
	TRoundBehaviorLight* m_LightInfo;
	TRoundBehaviorExplosive(); // tweaponprojectile.cpp:2356
	void BeginUpdate(TWeaponProjectile* proj); // tweaponprojectile.cpp:2367
	bool PreCache(); // tweaponprojectile.cpp:2445
	void UpdateProjectile(TWeaponProjectile* proj, float elapsed); // tweaponprojectile.cpp:2459
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:2526
};

struct TRoundBehaviorMotion
{
	float m_SelfPropelledAcceleration;
	float m_GravityScale;
	float m_Mass;
	float m_controlAcceleration;
	float m_controlDeceleration;
	float m_controlMaxTurn;
	float m_MaxSpeed;
	float m_MinSpeed;
	float m_StartSpeed;
	void BeginUpdate(TWeaponProjectile*);
	void UpdateProjectile(TWeaponProjectile* proj, float elapsed); // tweaponprojectile.cpp:2560
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:2565
};

struct TRoundBehaviorStick
{
	void BeginUpdate(TWeaponProjectile*);
	void UpdateProjectile(TWeaponProjectile* proj, float elapsed); // tweaponprojectile.cpp:2584
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:2589
};

struct TRoundBehaviorHoming
{
	float m_MaxHomingAngle;
	float m_MaxTurningSpeed;
	float m_MaxTrackDistance;
	void BeginUpdate(TWeaponProjectile*);
	void UpdateProjectile(TWeaponProjectile* proj, float elapsed); // tweaponprojectile.cpp:2599
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:2608
};

struct TRoundBehaviorGrow
{
	float m_waitBeginGrowTime;
	float m_growTime;
	float m_finalScale;
	float m_startScale;
	void BeginUpdate(TWeaponProjectile*);
	void UpdateProjectile(TWeaponProjectile* proj, float elapsed); // tweaponprojectile.cpp:2621
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:2628
};

struct TRoundBehaviorCollision
{
	bool hitObjects;
	bool hitScene;
	bool hitPickups;
	bool hitProjectiles;
	bool hitCharacters;
	bool hitGenericBounds;
	unsigned int m_testAgainstFlags;
	bool m_hitPlayerOnly;
	bool m_hitReactingCharacters;
	bool m_causeReactionOnReactingCharacters;
	float m_collisionRadius;
	TRoundBehaviorCollision(); // tweaponprojectile.cpp:2649
	void UpdateProjectile(TWeaponProjectile* proj, float elapsed); // tweaponprojectile.cpp:2653
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:2658
};

struct TRoundTemplate
{
	TGMMeshSpec m_MeshInfo;
	TGMMesh* m_Mesh;
	float m_lifeTime;
	int m_maxNumCanHit;
	int m_RoundDamageType;
	bool m_bHasMotion;
	TRoundBehaviorMotion* m_motionBehavior;
	bool m_bHasHoming;
	TRoundBehaviorHoming* m_homingBehavior;
	bool m_bHasStick;
	TRoundBehaviorStick* m_stickBehavior;
	bool m_bHasExplosive;
	TRoundBehaviorExplosive* m_explosiveBehavior;
	bool m_bHasCollision;
	TRoundBehaviorCollision* m_collisionBehavior;
	bool m_bHasGrow;
	TRoundBehaviorGrow* m_growBehavior;
	bool m_bHasLight;
	TRoundBehaviorLight* m_lightBehavior;
	TArray<TRoundRangeInformation> m_RoundRangeData;
	float m_TracerRate;
	TString m_tracerTexture;
	float m_tracerWidth;
	float m_tracerLifetime;
	float m_tracerTexLength;
	float m_tracerNumSegments;
	float m_tracerBaseAlphaMax;
	float m_tracerBaseAlphaMin;
	bool m_traceFromActualPos;
	TIDString m_bulletTrailFXName;
	float m_WhizSoundRange;
	float m_ImpactSoundRange;
	TString meshFile;
	TRoundTemplate(); // tweaponprojectile.cpp:1870
	~TRoundTemplate(); // tweaponprojectile.cpp:1875
	bool PreCache(); // tweaponprojectile.cpp:1903
	void UpdateProjectile(TWeaponProjectile* proj, float elapsed) const; // tweaponprojectile.cpp:1934
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:1973
};

struct TWeaponProjectileTemplate : public TProjectileTemplate
{
	static const char* XML_GetName() { return "WPTemplate"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x104cd220
	int m_numRoundsPerShot;
	bool m_SpreadEffect;
	float m_MaxSpreadConeAngle;
	float m_MuzzleVelocity;
	TIDString m_decalClassId;
	TRoundTemplate m_RoundInfo;
	float coneAngle;
	TWeaponProjectileTemplate();
	~TWeaponProjectileTemplate();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual bool PreCache();
	virtual TProjectile* Spawn(IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion);
	void UpdateProjectile(TWeaponProjectile* proj, float elapsed) const;
};

struct TWeaponProjectile : public TProjectile
{
private:
	int m_id;
	const TWeaponProjectileTemplate* m_templateData;
	TVector m_position;
	TVector m_direction;
	TVector m_spawnPosition;
	unsigned int m_ownerID;
	unsigned int m_characterOwnerID;
	TGHealth m_health;
	TVector m_collisionPoint;
	IObject* m_homingTarget;
	int m_stickID;
	TVector m_stickOffset;
	bool m_currentlyStuck;
	float m_currentSpeed;
	float m_growElapsedTime;
	int m_numObjectsHit;
	float m_lifetimeElapsedTime;
	float m_lightFadeElapsedTime;
	float m_lightLifetimeElapsedTime;
	bool m_lightFadeUp;
	float m_primaryBlastElapsedTime;
	float m_secondaryBlastElapsedTime;
	bool m_explosiveArmed;
	bool m_proximityArmed;
	PHYSICS_CLASS m_physClass;
	unsigned int m_physClassTest;
	TFXHandle* m_pFXEvent;
	bool m_trailDrawn;
	TGMMesh* m_Mesh;
	physics::TRigidBody* m_collisionRep;
	TRndPixelLight* m_pLight;
	bool m_deleteLight;
	const scripting::TSequence* m_attackerSequence;
	TMatrix4 m_gunMuzzleMatrix;
public:
	TWeaponProjectile(); // tweaponprojectile.cpp:171
	virtual ~TWeaponProjectile(); // override, tweaponprojectile.cpp:175
	void Reset(); // tweaponprojectile.cpp:184
	const scripting::TSequence* GetAttackerSequence() const;
	const TWeaponProjectileTemplate* GetData() { return m_templateData; } // tweaponprojectile.h:502
	bool GetExplosiveArmed() { return m_explosiveArmed; } // tweaponprojectile.h:503
	float GetLifeTimeElapsed() { return m_lifetimeElapsedTime; } // tweaponprojectile.h:504
	int GetOwnerID() const;
	const TString& GetProjectileName();
	bool GetProximityArmed() { return m_proximityArmed; } // tweaponprojectile.h:507
	const TVector& GetSpawnPosition() { return m_spawnPosition; } // tweaponprojectile.h:508
	const TVector& GetTargetDirection() const;
	const TVector& GetDirection() const;
	physics::TCollisionRep* GetCollisionRep() { return m_collisionRep; } // tweaponprojectile.h:511
	const TVector& GetPosition() { return m_position; } // tweaponprojectile.h:512
	int GetID() { return m_id; } // tweaponprojectile.h:513
	TRndPixelLight* GetLight() { return m_pLight; } // tweaponprojectile.h:514
	float GetLightLifetimeElapsed() { return m_lightLifetimeElapsedTime; } // tweaponprojectile.h:515
	float GetLightFadeElapsed() { return m_lightFadeElapsedTime; } // tweaponprojectile.h:516
	bool GetLightFadeUp() { return m_lightFadeUp; } // tweaponprojectile.h:517
	bool GetDeleteLight() { return m_deleteLight; } // tweaponprojectile.h:518
	TGMMesh* GetMesh() const;
	void SetCharacterOwnerID(const int);
	void SetExplosiveArmed(bool Arm) { m_explosiveArmed = Arm; } // tweaponprojectile.h:525
	void SetOwnerID(const int);
	void SetProximityArmed(bool Arm) { m_proximityArmed = Arm; } // tweaponprojectile.h:527
	void SetId(int id) { m_id = id; } // tweaponprojectile.h:528
	void SetLight(TRndPixelLight* pLight) { m_pLight = pLight; } // tweaponprojectile.h:529
	void SetLightLifetimeElapsed(float time) { m_lightLifetimeElapsedTime = time; } // tweaponprojectile.h:530
	void SetLightFadeElapsed(float time) { m_lightFadeElapsedTime = time; } // tweaponprojectile.h:531
	void SetLightFadeUp(bool fadeUp) { m_lightFadeUp = fadeUp; } // tweaponprojectile.h:532
	void SetDeleteLight(bool bDelete) { m_deleteLight = bDelete; } // tweaponprojectile.h:533
	virtual void BroadcastAILineEvent(const TVector& start, const TVector& end); // vtbl slot 3, tweaponprojectile.cpp:236
	void DeleteNextTick() { m_bDeleteMe = true; } // tweaponprojectile.h:539
	void Detonate(); // tweaponprojectile.cpp:258
	virtual void DoImpactMesh(ICharacter* pChar, TRegisterCapsule* capsuleHit, const TVector& vPoint); // vtbl slot 4, tweaponprojectile.cpp:268
	bool IsLightOff(); // tweaponprojectile.cpp:969
	void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output); // tweaponprojectile.cpp:273
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params); // vtbl slot 5, tweaponprojectile.cpp:337
	void Event_Touch(const TEventParams_Touch& params); // tweaponprojectile.cpp:354
	virtual void ExecuteHitCharacter(ICharacter* pCharacter, TRegisterCapsule* pCapsule, const char* pUseLabel); // vtbl slot 6, tweaponprojectile.cpp:384
	virtual void ExecuteHitObject(IObject* pObject); // vtbl slot 7, tweaponprojectile.cpp:465
	void FadeLight(); // tweaponprojectile.cpp:498
	void Fizzle(); // tweaponprojectile.cpp:512
	virtual ICharacter* GetAttackOwningCharacter() const; // vtbl slot 8, tweaponprojectile.cpp:520
	void HitWater(const TVector& hitPoint, const TVector& hitNormal, int surfaceID); // tweaponprojectile.cpp:836
	virtual bool Ignores(IObject* pObject); // vtbl slot 9, tweaponprojectile.cpp:867
	bool Init(); // tweaponprojectile.cpp:902
	bool IsTargeting(IObject* pTarget); // tweaponprojectile.cpp:976
	virtual bool LineTrace(TCollision& output, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject *>* pdpIgnore); // vtbl slot 10, tweaponprojectile.cpp:984
	virtual void OnHitSomething(TVector& v1, TVector& v2, physics::tests::TWorldTraceOutput& coll, IObject* pObject, TArray<IObject *>& dpIgnore, float rElapsed); // vtbl slot 11, tweaponprojectile.cpp:1030
	IObject* Owner();
	bool QueryAttackerClassify(TArray<TString>& dList) const; // tweaponprojectile.cpp:1302
	bool QueryReactionClassify(TArray<TString>& dList) const; // tweaponprojectile.cpp:1310
	void RampDamage(float&, IObject*);
	virtual void Render_Debug(); // override, tweaponprojectile.cpp:1318
	virtual void RenderSetup(const TGTickParams& params); // vtbl slot 12, tweaponprojectile.cpp:1323
	void ScaleTime(float);
	virtual void SetData(const TWeaponProjectileTemplate* data, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner); // vtbl slot 13, tweaponprojectile.cpp:1346
	bool Tick(float elapsed); // tweaponprojectile.cpp:1477
protected:
	void UpdateTracerTrail(TVector& v1, TVector& v2); // tweaponprojectile.cpp:990
	void CauseReaction(IObject*, TRegisterCapsule*);
	void CheckMaxHomingAngle();
	bool GetBonePosition(IObject*, const TIDString&, TVector&);
	TVector GetSourcePosition();
	TVector GetTargetPosition();
	void HandleGrowth(float);
	void HandleHits(float);
	void HandleHover(float);
	void HandleImpact(float);
	void HandleLife(float);
	void HitTarget(const TMatrix4& collMat, const TVector& collNormal, IObject* pTarget, TRegisterCapsule* pCapsule, int SubIndex); // tweaponprojectile.cpp:537
	void HitWall(const TVector& hitPoint, const TVector& hitNormal, const TVector& hitVelocity, const TIDString& materialType); // tweaponprojectile.cpp:725
	bool InterpolateDimension(float&, float, float);
	virtual void InitImpact(const TEventParams_ProjImpact& params); // vtbl slot 14, tweaponprojectile.cpp:910
	void LoadMesh();
	TMatrix4 MeshMatrix();
	void Orientate(const TVector&, bool);
	void SetBounds(bool);
	void TickProjectileControl(float);
	void TickRandomNoise(float);
	void UpdateFX();
	IObject* Victim();
};

#endif
