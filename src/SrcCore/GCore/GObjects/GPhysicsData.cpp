#include "GPhysicsData.h"
#include "IObject.h"
#include "InstanceManager.h"
#include "TProperty.h"

// Starts enabled and takes over the physics interface of the owner, if there is one. The flag for collision
// events starts on, but no code reads it.
physics::TCollisionRep::TCollisionRep(IObject* owner) // FUNCTION: SHH 0x10261350
	: m_enableCollisionEvents(true), m_pSurfaceMaterial(0), m_owner(owner), m_id(-1), m_enabled(true), m_physics(0)
{
	if (owner) m_physics = owner->GetPhysics();
}
// Exposes mass, damping, friction, bounciness, top speed and two option flags, which have no effect.
void physics::TRigidBodyData::Prop_Serialize(TScriptDef* scriptDef) // FUNCTION: SHH 0x102613d0
{
	scriptDef->Prop_AddFlg_Begin_("Options", m_options, 0, __FILE__, __LINE__);
	scriptDef->Prop_AddFlgBit("Calculate mass automatically", m_options, 0, CalculateMass);
	scriptDef->Prop_AddFlgBit("Initially Asleep?", m_options, 0, InitiallyAsleep);
	scriptDef->Prop_AddFlg_End();
	scriptDef->Prop_AddFlt("Mass", m_mass, 0, 0.0f, 1e38f)->SetHelpText("Mass of this object in kilograms");
	scriptDef->Prop_AddFlt("Linear Damping", m_linearDamping, 0, 0.0f, 1.0f)->SetHelpText("Damping applied to linear velocity. 0.5 means linear movement is dampened by 50% every frame.");
	scriptDef->Prop_AddFlt("Angular Damping", m_angularDamping, 0, 0.0f, 1.0f)->SetHelpText("Damping applied to angular velocity. 0.5 means angular rotation is dampened by 50% every frame.");
	scriptDef->Prop_AddFlt("Friction", m_friction, 0, 0.0f, 1.0f)->SetHelpText("Friction coefficient.. 0=The object has no friction and slides, 1=Object has high friction and very difficult to move.");
	scriptDef->Prop_AddFlt("Restitution", m_restitution, 0, 0.0f, 1.0f)->SetHelpText("Restitution coefficient (bounciness). 0=Object loses 100% of its energy when it comes in contact with a surface and will not bounce.");
	scriptDef->Prop_AddFlt("Maximum Linear Velocity", m_maxLinearVelocity, 0, 0.0f, 1e38f);


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10261610 ?GetTypeInfo@TCollisionRep@physics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10261640 ?IsTypeOf@TCollisionRep@physics@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102616e0 ?GetParentTypeInfo@TCollisionRep@physics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10261710 ?GetTypeName@TCollisionRep@physics@@UAEPBDXZ
// FUNCTION: SHH 0x10261730 ?IsEnabled@TCollisionRep@physics@@UBE_NXZ
// FUNCTION: SHH 0x10261750 ??_ETCollisionRep@physics@@MAEPAXI@Z
