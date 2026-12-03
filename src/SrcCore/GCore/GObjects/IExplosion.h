#ifndef IEXPLOSION_H
#define IEXPLOSION_H

#include "IEntity.h"
#include "../GSound.h"

struct TAttackCollision;
struct TReactionTable;
namespace physics { struct TCollisionRep; }
struct IExplosion;
struct IObject;
struct TEventParams_Touch;
struct TScriptDef;
struct TExplosionProperties
{
	typedef void (*TDealDamageCallback)(IExplosion*, IObject*, const TEventParams_Touch&);
	TExplosionProperties(); // iexplosion.cpp:37
	void Init(IObject* pParent); // iexplosion.cpp:43
	void PreCache(IObject* pParent); // iexplosion.cpp:62
	void SlayEd_QueryDrawInfo(IObject* pParent, TArray<TInstRenderData*>& dList);
	void Prop_Serialize(TScriptDef* pDef); // iexplosion.cpp:72
	TVector m_offset;
	TIDString m_fxID;
	IObject* m_pParent;
	const char* m_reactionName;
	GSound mSound;
	void (*m_dealDamage)(IExplosion*, IObject*, const TEventParams_Touch&);
	TVector m_fxRotationOffset;
	float m_startRadius;
	float m_endRadius;
	float m_explosionForce;
	float m_maxDamage;
	float m_minDamage;
	float m_lifetime;
	bool m_explodeOnce;
	bool m_hitReactingCharacters;
	bool m_attenuateDamage;
	bool m_attenuateForce;
}; // sizeof 0x80

struct IExplosion : public IEntity
{
	INSTANCE_DECLARE(IExplosion, IEntity, true)
	IExplosion(); // iexplosion.cpp:117
	virtual ~IExplosion(); // iexplosion.cpp:125
	virtual void Prop_Serialize(); // iexplosion.cpp:134
	virtual void PreCache(); // iexplosion.cpp:142
	virtual bool Init(); // iexplosion.cpp:149
	virtual void Tick(const TGTickParams& params); // iexplosion.cpp:181
	virtual void Trigger(); // iexplosion.cpp:234
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output); // iexplosion.cpp:321
	virtual void Event_Touch(const TEventParams_Touch& params); // iexplosion.cpp:328
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params); // iexplosion.cpp:460
	virtual void OnlyCauseDamageTo(IObject* onlyDamageThisObject); // iexplosion.cpp:227
	virtual void Render_Debug(const TDebugDrawOptions& options); // iexplosion.cpp:218
	void RemoveFromVictimList(IObject* pObjToRemove); // iexplosion.cpp:295
	TExplosionProperties m_props;
	float GetRadius() const { return m_radius; }
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
private:
	void Explode(); // iexplosion.cpp:248
	void Extinguish(); // iexplosion.cpp:305
	bool m_active;
	bool m_deleteMe;
	float m_elapsed;
	float m_radius;
	TAttackCollision* m_pReaction;
	TReactionTable* m_pReactionTable;
	physics::TCollisionRep* m_explosionHandle;
	TArray<int> m_victimList;
	IObject* m_pOnlyDamageThisObject;
};

#endif
