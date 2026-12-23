#include "RigidBodyDynamics.h"
#include "InstanceManager.h"
#include "GO.h"
#include "TInstRenderData.h"
#include "../../GHavokPhysics/HavokShapes.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokPhantom.h"
INSTANCE_IMPLEMENT(IPhysicsEnabler, IEntity) // FUNCTION: SHH 0x10309b10 // FUNCTION: SHH 0x10309b20 // FUNCTION: SHH 0x10309b30 // FUNCTION: SHH 0x10309b40 // FUNCTION: SHH 0x10309b50
IPhysicsEnabler::IPhysicsEnabler() : m_initiallyEnabled(true) // FUNCTION: SHH 0x10309b90
{
}
// Exposes the entities whose collision this object switches, and whether it is on when the level starts.
void IPhysicsEnabler::Prop_Serialize() // FUNCTION: SHH 0x10309c00
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Initially Enabled?", m_initiallyEnabled, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Entities", m_objects, 128, 0)->nSlayEdPropType = 2;
}
void IPhysicsEnabler::InitInLevel() // FUNCTION: SHH 0x10309c70
{
	Parent::InitInLevel();
	if (!m_initiallyEnabled)
	{
		for (int i = 0; i < m_objects.Length(); i++)
		{
			if (m_objects.At(i) && m_objects.At(i)->GetPhysics())
				m_objects.At(i)->GetPhysics()->EnableAllCollision(false);
		}
	}
}
void IPhysicsEnabler::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderData) // FUNCTION: SHH 0x10309d70
{
	renderData.Add(new TInstRenderDataSprite("TriggerActivate", 32.0f));
	for (int i = 0; i < m_objects.Length(); i++)
		renderData.Add(new TInstRenderDataLink(this, m_objects.At(i), TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
}
void IPhysicsEnabler::Trigger() // FUNCTION: SHH 0x10309fd0
{
	for (int i = 0; i < m_objects.Length(); i++)
		m_objects.At(i)->GetPhysics()->EnableAllCollision(true);
}
void IPhysicsEnabler::UnTrigger() // FUNCTION: SHH 0x1030a050
{
	for (int i = 0; i < m_objects.Length(); i++)
		m_objects.At(i)->GetPhysics()->EnableAllCollision(false);
}

INSTANCE_IMPLEMENT(IRigidBodyRadialImpulse, IEntity) // FUNCTION: SHH 0x1030a0d0 // FUNCTION: SHH 0x1030a0e0 // FUNCTION: SHH 0x1030a0f0 // FUNCTION: SHH 0x1030a100 // FUNCTION: SHH 0x1030a110
IRigidBodyRadialImpulse::IRigidBodyRadialImpulse() : m_strength(4000.0f), m_radius(256.0f), m_attenuate(true), m_impulseAtImpact(true), m_triggered(false) // FUNCTION: SHH 0x1030a150
{
	managerFlags |= MANAGERFLAG_UNK8;

	m_CollisionFlags = 0x6001c;
}
// Exposes strength, radius and what blocks the push; neither of the two yes/no options has any effect.
void IRigidBodyRadialImpulse::Prop_Serialize() // FUNCTION: SHH 0x1030a1d0
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("Strength", m_strength, 0, 0.0f, 1.0e38f);
	GetClassScriptDef()->Prop_AddFlt("Radius", m_radius, 0, 0.0f, 1.0e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Attenuate?", m_attenuate, 0);
	GetClassScriptDef()->Prop_AddBool("Apply Impulse At Impact Point?", m_impulseAtImpact, 0);

	GetClassScriptDef()->Prop_AddFlg_Begin_("Collision Flags", m_CollisionFlags, 0, __FILE__, __LINE__);

	GetClassScriptDef()->Prop_AddFlgBit("Scene", m_CollisionFlags, 0, 0x4);
	GetClassScriptDef()->Prop_AddFlgBit("Keyframed", m_CollisionFlags, 0, 0x8);
	GetClassScriptDef()->Prop_AddFlgBit("Dynamic", m_CollisionFlags, 0, 0x10);
	GetClassScriptDef()->Prop_AddFlgBit("Player", m_CollisionFlags, 0, 0x20);
	GetClassScriptDef()->Prop_AddFlgBit("AI", m_CollisionFlags, 0, 0x40);
	GetClassScriptDef()->Prop_AddFlgBit("Projectile Blocker", m_CollisionFlags, 0, 0x400);
	GetClassScriptDef()->Prop_AddFlgBit("Camera Blocker", m_CollisionFlags, 0, 0x800);
	GetClassScriptDef()->Prop_AddFlgBit("Ragdoll", m_CollisionFlags, 0, 0x4000);
	GetClassScriptDef()->Prop_AddFlgBit("Debris", m_CollisionFlags, 0, 0x8000);
	GetClassScriptDef()->Prop_AddFlgBit("Character Blocker", m_CollisionFlags, 0, 0x20000);

	GetClassScriptDef()->Prop_AddFlg_End();
}
// Draws the impulse icon and a red sphere with the impulse radius in the editor.
void IRigidBodyRadialImpulse::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList) // FUNCTION: SHH 0x1030a4a0
{
	renderList.Add(new TInstRenderDataSprite("p_radialimpulse", 32.0f));
	renderList.Add(new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_radius, TRGB(1.0f, 0.0f, 0.0f)));
}
// Creates a sphere that pushes the objects it touches if nothing is in the way; the next Tick removes it.
void IRigidBodyRadialImpulse::Trigger() // FUNCTION: SHH 0x1030a710
{
	physics::InitPhysics(this);
	physics::TPhantomProps props;
	props.m_myClass = PHYSICS_CLASS_PROJECTILE;
	m_sphere = physics::collision::CreatePhantom(this, props, physics::CreateShape(physics::TSphereProps(m_radius)));
	m_sphere->Enable();
	m_triggered = true;
}
// Pushes the touched object away from the centre unless something else blocks the line between them.
void IRigidBodyRadialImpulse::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x1030a830
{




	TCollision testOutput;
	TVector p1 = Mtx_GetPosition();
	TVector p2 = params.m_pObject->Mtx_GetPosition();
	TArray<IObject*> ignoreList;


	ignoreList.Add(params.m_pObject);



	if (TGO::TestCollision_LineTrace(testOutput, p1, p2, 0.0f, m_CollisionFlags, 0, &ignoreList))

		return;
	TVector impulseVec = Normal(p2 - p1) * m_strength;
	physics::sim::ApplyPointImpulse(params.m_pObject, impulseVec, p2);
}
// Removes the sphere on the first Tick after Trigger.
void IRigidBodyRadialImpulse::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1030aad0
{
	if (m_triggered)
	{

		physics::collision::DeletePhysicsEntity(m_sphere);
		m_triggered = false;
	}
}

INSTANCE_IMPLEMENT(IRigidBodyLineImpulse, IEntity) // FUNCTION: SHH 0x1030ab10 // FUNCTION: SHH 0x1030ab20 // FUNCTION: SHH 0x1030ab30 // FUNCTION: SHH 0x1030ab40 // FUNCTION: SHH 0x1030ab50
IRigidBodyLineImpulse::IRigidBodyLineImpulse() : m_strength(4000.0f), m_range(256.0f), m_impulseAtImpact(true), m_stopAtFirstHit(false), m_CollisionFlags(0x28c018) // FUNCTION: SHH 0x1030ab90
{

}
// Exposes strength, range, where the push is applied, and which types of collision the line can hit.
void IRigidBodyLineImpulse::Prop_Serialize() // FUNCTION: SHH 0x1030ac00
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("Strength", m_strength, 0, 0.0f, 1.0e38f);
	GetClassScriptDef()->Prop_AddFlt("Range", m_range, 0, 0.0f, 1.0e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Apply Impulse At Impact Point?", m_impulseAtImpact, 0);

	GetClassScriptDef()->Prop_AddFlg_Begin_("Collision Flags", m_CollisionFlags, 0, __FILE__, __LINE__);

	GetClassScriptDef()->Prop_AddFlgBit("Scene", m_CollisionFlags, 0, 0x4);
	GetClassScriptDef()->Prop_AddFlgBit("Keyframed", m_CollisionFlags, 0, 0x8);
	GetClassScriptDef()->Prop_AddFlgBit("Dynamic", m_CollisionFlags, 0, 0x10);
	GetClassScriptDef()->Prop_AddFlgBit("Player", m_CollisionFlags, 0, 0x20);
	GetClassScriptDef()->Prop_AddFlgBit("AI", m_CollisionFlags, 0, 0x40);
	GetClassScriptDef()->Prop_AddFlgBit("Projectile Blocker", m_CollisionFlags, 0, 0x400);
	GetClassScriptDef()->Prop_AddFlgBit("Camera Blocker", m_CollisionFlags, 0, 0x800);
	GetClassScriptDef()->Prop_AddFlgBit("Ragdoll", m_CollisionFlags, 0, 0x4000);
	GetClassScriptDef()->Prop_AddFlgBit("Debris", m_CollisionFlags, 0, 0x8000);
	GetClassScriptDef()->Prop_AddFlgBit("Character Blocker", m_CollisionFlags, 0, 0x20000);

	GetClassScriptDef()->Prop_AddFlg_End();
}
// Draws the impulse icon and a line along the Z axis, as long as the range, in the editor.
void IRigidBodyLineImpulse::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList) // FUNCTION: SHH 0x1030aeb0
{
	renderList.Add(new TInstRenderDataSprite("p_lineimpulse", 32.0f));
	renderList.Add(new TInstRenderDataLine(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, 0.0f, m_range)));
}
// Traces a line along the Z axis and pushes the object it hits, at the hit point or at its origin.
void IRigidBodyLineImpulse::Trigger() // FUNCTION: SHH 0x1030b100
{




	if (true)
	{
		physics::tests::TWorldTraceOutput output;
		TVector from = Mtx_GetWorld().rl;
		TVector to = Mtx_GetWorld().rl + (Mtx_GetWorld().rz * m_range);
		physics::tests::LineTrace(output, from, to, m_CollisionFlags);
		if (output.m_hitObject)
			physics::sim::ApplyPointImpulse(output.m_hitObject, Mtx_GetWorld().rz * m_strength, m_impulseAtImpact ? output.m_details.contactPoint : output.m_hitObject->Mtx_GetWorld().rl);
	}
}

INSTANCE_IMPLEMENT(IRigidBodyObjectImpulse, IEntity) // FUNCTION: SHH 0x1030b280 // FUNCTION: SHH 0x1030b290 // FUNCTION: SHH 0x1030b2a0 // FUNCTION: SHH 0x1030b2b0 // FUNCTION: SHH 0x1030b2c0
// Starts with strength 0 and no objects, so it pushes nothing until the level sets both.
IRigidBodyObjectImpulse::IRigidBodyObjectImpulse() : m_strength(0.0f) // FUNCTION: SHH 0x1030b300
{
	m_dpObjects.Clear();
}
// Exposes the objects to push and the strength; a negative strength pulls them towards this entity.
void IRigidBodyObjectImpulse::Prop_Serialize() // FUNCTION: SHH 0x1030b390
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtrList("Hit Object", m_dpObjects, 256, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Strength", m_strength, 0, -1.0e38f, 1.0e38f);
}
// Draws the impulse icon and a red link to each object to push in the editor.
void IRigidBodyObjectImpulse::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList) // FUNCTION: SHH 0x1030b410
{
	renderList.Add(new TInstRenderDataSprite("p_lineimpulse", 32.0f));
	for (int i = 0, iEnd = m_dpObjects.Length(); i < iEnd; i++)
	{
		renderList.Add(new TInstRenderDataLink(this, m_dpObjects.At(i), g_colorRed, true, 1.0f, false));
	}
	Parent::SlayEd_QueryDrawInfo(renderList);
}
// Pushes each listed object straight away from this entity, equally hard at any distance.
void IRigidBodyObjectImpulse::Trigger() // FUNCTION: SHH 0x1030b680
{
	Parent::Trigger();
	const TMatrix4& mtx = Mtx_GetWorld();
	for (int i = 0, iEnd = m_dpObjects.Length(); i < iEnd; i++)
	{
		IObject* pObj = m_dpObjects.At(i);
		TVector dir = pObj->Mtx_GetWorld().rl - mtx.rl;
		dir.Normalize();
		physics::sim::ApplyLinearImpulse(pObj, dir * m_strength);
	}
}


// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x1030bf90 ??_GIPhysicsEnabler@@UAEPAXI@Z
// FUNCTION: SHH 0x1030c140 ??_GIRigidBodyRadialImpulse@@UAEPAXI@Z
// FUNCTION: SHH 0x1030c2a0 ??_GIRigidBodyLineImpulse@@UAEPAXI@Z
// FUNCTION: SHH 0x1030c3e0 ??_GTInstRenderDataLine@@UAEPAXI@Z
// FUNCTION: SHH 0x1030c550 ??_EIRigidBodyObjectImpulse@@UAEPAXI@Z
// FUNCTION: SHH 0x1030c5e0 ?CreateInstance@?$TScriptDefTemplate@UIPhysicsEnabler@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1030c760 ?GetTypeInfo@?$TScriptDefTemplate@UIPhysicsEnabler@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1030c790 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPhysicsEnabler@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1030c930 ??_G?$TScriptDefTemplate@UIPhysicsEnabler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1030c980 ?CreateInstance@?$TScriptDefTemplate@UIRigidBodyRadialImpulse@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1030cb00 ?GetTypeInfo@?$TScriptDefTemplate@UIRigidBodyRadialImpulse@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1030cb30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIRigidBodyRadialImpulse@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1030ccd0 ??_G?$TScriptDefTemplate@UIRigidBodyRadialImpulse@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1030cd20 ?CreateInstance@?$TScriptDefTemplate@UIRigidBodyLineImpulse@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1030cea0 ?GetTypeInfo@?$TScriptDefTemplate@UIRigidBodyLineImpulse@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1030ced0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIRigidBodyLineImpulse@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1030d070 ??_E?$TScriptDefTemplate@UIRigidBodyLineImpulse@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1030d0c0 ?CreateInstance@?$TScriptDefTemplate@UIRigidBodyObjectImpulse@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1030d240 ?GetTypeInfo@?$TScriptDefTemplate@UIRigidBodyObjectImpulse@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1030d270 ?CreateDefaultInstance@?$TScriptDefTemplate@UIRigidBodyObjectImpulse@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1030d410 ??_E?$TScriptDefTemplate@UIRigidBodyObjectImpulse@@@@UAEPAXI@Z
