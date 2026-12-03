#ifndef RIGIDBODYDYNAMICS_H
#define RIGIDBODYDYNAMICS_H

#include "IEntity.h"
#include "../../../Slayer/Standard/StdDynArray.hpp"

struct TInstRenderData;
struct TEventParams_Touch;
struct TGTickParams;
namespace physics { struct TPhantom; }

struct IPhysicsEnabler : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IPhysicsEnabler, IEntity, true) // FUNCTION: SHH 0x1030be70 // FUNCTION: SHH 0x1030bea0 // FUNCTION: SHH 0x1030bf30 // FUNCTION: SHH 0x1030bf60 // FUNCTION: SHH 0x1030bf80
	IPhysicsEnabler(); // rigidbodydynamics.cpp:10
	virtual void InitInLevel(); // override, rigidbodydynamics.cpp:20
	virtual void Prop_Serialize(); // override, rigidbodydynamics.cpp:14
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderData); // vtbl slot 130, rigidbodydynamics.cpp:32
	virtual void Trigger(); // override, rigidbodydynamics.cpp:38
	virtual void UnTrigger(); // override, rigidbodydynamics.cpp:43
private:
	bool m_initiallyEnabled; /* +0x210 (PC: +0x220) */
	TArray<IInstancePtr<IObject> > m_objects; /* +0x214 (PC: +0x224) */
}; // sizeof 0x250 (X360: 0x240)

struct IRigidBodyRadialImpulse : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IRigidBodyRadialImpulse, IEntity, true) // FUNCTION: SHH 0x1030c020 // FUNCTION: SHH 0x1030c050 // FUNCTION: SHH 0x1030c0e0 // FUNCTION: SHH 0x1030c110 // FUNCTION: SHH 0x1030c130
	IRigidBodyRadialImpulse(); // rigidbodydynamics.cpp:50
	virtual void Prop_Serialize(); // override, rigidbodydynamics.cpp:57
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList); // vtbl slot 130, rigidbodydynamics.cpp:81
	virtual void Event_Touch(const TEventParams_Touch& params); // override, rigidbodydynamics.cpp:97
	virtual void Trigger(); // override, rigidbodydynamics.cpp:87
	virtual void Tick(const TGTickParams& params); // override, rigidbodydynamics.cpp:120
private:
	float m_strength; /* +0x210 (PC: +0x220) */
	float m_radius; /* +0x214 (PC: +0x224) */
	bool m_attenuate; /* +0x218 (PC: +0x228) */
	bool m_impulseAtImpact; /* +0x219 (PC: +0x229) */
	bool m_triggered; /* +0x21A (PC: +0x22A) */
	physics::TPhantom* m_sphere; /* +0x21C (PC: +0x22C) */
	unsigned int m_CollisionFlags; /* +0x220 (PC: +0x230) */
}; // sizeof 0x240 (X360: 0x230)

struct IRigidBodyLineImpulse : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IRigidBodyLineImpulse, IEntity, true) // FUNCTION: SHH 0x1030c180 // FUNCTION: SHH 0x1030c1b0 // FUNCTION: SHH 0x1030c240 // FUNCTION: SHH 0x1030c270 // FUNCTION: SHH 0x1030c290
	IRigidBodyLineImpulse(); // rigidbodydynamics.cpp:131
	virtual void Prop_Serialize(); // override, rigidbodydynamics.cpp:136
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList); // vtbl slot 130, rigidbodydynamics.cpp:159
	virtual void Trigger(); // override, rigidbodydynamics.cpp:165
private:
	float m_strength; /* +0x210 (PC: +0x220) */
	float m_range; /* +0x214 (PC: +0x224) */
	bool m_impulseAtImpact; /* +0x218 (PC: +0x228) */
	bool m_stopAtFirstHit; /* +0x219 (PC: +0x229) */
	unsigned int m_CollisionFlags; /* +0x21C (PC: +0x22C) */
}; // sizeof 0x230 (X360: 0x220)

struct IRigidBodyObjectImpulse : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IRigidBodyObjectImpulse, IEntity, true) // FUNCTION: SHH 0x1030c430 // FUNCTION: SHH 0x1030c460 // FUNCTION: SHH 0x1030c4f0 // FUNCTION: SHH 0x1030c520 // FUNCTION: SHH 0x1030c540
	IRigidBodyObjectImpulse(); // rigidbodydynamics.cpp:184
	virtual void Prop_Serialize(); // override, rigidbodydynamics.cpp:189
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList); // vtbl slot 130, rigidbodydynamics.cpp:196
	virtual void Trigger(); // override, rigidbodydynamics.cpp:206
private:
	TArray<IInstancePtr<IObject> > m_dpObjects; /* +0x210 (PC: +0x220) */
	float m_strength; /* +0x230 (PC: +0x240) */
}; // sizeof 0x250 (X360: 0x240)

#endif
