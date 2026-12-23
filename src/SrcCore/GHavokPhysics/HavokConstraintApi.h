#ifndef HAVOKCONSTRAINTAPI_H
#define HAVOKCONSTRAINTAPI_H

#include "../../Slayer/Tools/HavokTools/HavokReflection.h"
#include "HavokRigidBodyApi.h"

// The constraint interfaces used by the engine wrapper.
class hkpConstraintData : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONSTRAINT);
	enum ConstraintType { CONSTRAINT_TYPE_BALLANDSOCKET = 0, CONSTRAINT_TYPE_HINGE = 1, CONSTRAINT_TYPE_LIMITEDHINGE = 2, CONSTRAINT_TYPE_POINTTOPATH = 3, CONSTRAINT_TYPE_PRISMATIC = 6, CONSTRAINT_TYPE_RAGDOLL = 7 };
	virtual void m_vt03() {}

	virtual int getType() const;
	unsigned long m_userData; /* +0x008 */
};

class hkpConstraintInstance : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONSTRAINT);
	enum ConstraintPriority
	{
		PRIORITY_INVALID = 0,
		PRIORITY_PSI,
		PRIORITY_TOI,
		PRIORITY_TOI_HIGHER,
		PRIORITY_TOI_FORCED
	};
protected: class hkpConstraintOwner* m_owner; public:
	hkpConstraintInstance(hkpEntity* entityA, hkpEntity* entityB, hkpConstraintData* data, ConstraintPriority priority = PRIORITY_PSI);
	void setPriority(ConstraintPriority priority); class hkpConstraintOwner* getOwner() const { return m_owner; } hkpEntity* getEntityA() const { return m_entities[0]; } hkpEntity* getEntityB() const { return m_entities[1]; } hkpConstraintData* getData() const { return m_data; }
	hkpConstraintData* m_data; /* +0x00c */
	struct hkpModifierConstraintAtom* m_constraintModifiers; /* +0x010 */
	hkpEntity* m_entities[2]; /* +0x014 */
	unsigned char m_priority; /* +0x01c */
	hkBool m_wantRuntime; /* +0x01d */
	const char* m_name; /* +0x020 */
	unsigned long m_userData; /* +0x024 */
	struct hkpConstraintInternal* m_internal; /* +0x028 */
};

class hkTransform;
class hkVector4;

class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

struct hkpConstraintAtom
{
	unsigned short m_type; /* +0x000 */
};

struct hkpBridgeConstraintAtom : public hkpConstraintAtom
{
	void (*m_buildJacobianFunc)(hkpConstraintData*, const hkpConstraintQueryIn&, hkpConstraintQueryOut&); /* +0x004 */
	hkpConstraintData* m_constraintData; /* +0x008 */
};

struct hkpBridgeAtoms
{
	hkpBridgeConstraintAtom m_bridgeAtom; /* +0x000 */
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
	hkVector4 m_translationA; /* +0x010 */
	hkVector4 m_translationB; /* +0x020 */
};

struct hkpStiffSpringConstraintAtom : public hkpConstraintAtom
{
	float m_length; /* +0x004 */
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
	hkpStiffSpringConstraintData();
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots; /* +0x000 */
		hkpStiffSpringConstraintAtom m_spring; /* +0x030 */
	};

	void setInWorldSpace(const hkTransform& bodyATransform, const hkTransform& bodyBTransform, const hkVector4& pivotAW, const hkVector4& pivotBW)
	{
		m_atoms.m_pivots.m_translationA.setTransformedInversePos(bodyATransform, pivotAW);
		m_atoms.m_pivots.m_translationB.setTransformedInversePos(bodyBTransform, pivotBW);
		hkVector4 sep;
		sep.setSub4(pivotAW, pivotBW);
		m_atoms.m_spring.m_length = sep.length3();
	}

	Atoms m_atoms; /* +0x010 */
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
	hkTransform m_transformA; /* +0x010 */
	hkTransform m_transformB; /* +0x050 */
};

class hkpConstraintMotor;

struct hkpLinMotorConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled; /* +0x002 */
	unsigned char m_motorAxis; /* +0x003 */
	short m_initializedOffset; /* +0x004 */
	short m_previousTargetPositionOffset; /* +0x006 */
	float m_targetPosition; /* +0x008 */
	hkpConstraintMotor* m_motor; /* +0x00c */
};

struct hkpLinFrictionConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled; /* +0x002 */
	unsigned char m_frictionAxis; /* +0x003 */
	float m_maxFrictionForce; /* +0x004 */
};

struct hkpAngConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_firstConstrainedAxis; /* +0x002 */
	unsigned char m_numConstrainedAxes; /* +0x003 */
};

struct hkpLinConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_axisIndex; /* +0x002 */
};

struct hkpLinLimitConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_axisIndex; /* +0x002 */
	float m_min; /* +0x004 */
	float m_max; /* +0x008 */
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
	hkpPrismaticConstraintData();
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms; /* +0x000 */
		hkpLinMotorConstraintAtom m_motor; /* +0x090 */
		hkpLinFrictionConstraintAtom m_friction; /* +0x0a0 */
		hkpAngConstraintAtom m_ang; /* +0x0a8 */
		hkpLinConstraintAtom m_lin0; /* +0x0ac */
		hkpLinConstraintAtom m_lin1; /* +0x0b0 */
		hkpLinLimitConstraintAtom m_linLimit; /* +0x0b4 */
	};

	void setInWorldSpace(const hkTransform& bodyATransform, const hkTransform& bodyBTransform, const hkVector4& pivot, const hkVector4& axis);
	void setMaxLinearLimit(float mmax) { m_atoms.m_linLimit.m_max = mmax; }
	void setMinLinearLimit(float mmin) { m_atoms.m_linLimit.m_min = mmin; }

	Atoms m_atoms; /* +0x010 */
};

struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
};

struct hkp2dAngConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_freeRotationAxis; /* +0x002 */
};

class hkpHingeConstraintData : public hkpConstraintData
{
public:
	hkpHingeConstraintData();
	void setInBodySpace(const hkVector4& pivotA, const hkVector4& pivotB, const hkVector4& axisA, const hkVector4& axisB);
	void setInWorldSpace(const hkTransform& bodyATransform, const hkTransform& bodyBTransform, const hkVector4& pivot, const hkVector4& axis);

	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms; /* +0x000 */
		hkp2dAngConstraintAtom m_2dAng; /* +0x090 */
		hkpBallSocketConstraintAtom m_ballSocket; /* +0x094 */
	};

	Atoms m_atoms; /* +0x010 */
};

struct hkpAngMotorConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled; /* +0x002 */
	unsigned char m_motorAxis; /* +0x003 */
	short m_initializedOffset; /* +0x004 */
	short m_previousTargetAngleOffset; /* +0x006 */
	short m_correspondingAngLimitSolverResultOffset; /* +0x008 */
	float m_targetAngle; /* +0x00c */
	hkpConstraintMotor* m_motor; /* +0x010 */
};

struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled; /* +0x002 */
	unsigned char m_firstFrictionAxis; /* +0x003 */
	unsigned char m_numFrictionAxes; /* +0x004 */
	float m_maxFrictionTorque; /* +0x008 */
};

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled; /* +0x002 */
	unsigned char m_limitAxis; /* +0x003 */
	float m_minAngle; /* +0x004 */
	float m_maxAngle; /* +0x008 */
	float m_angularLimitsTauFactor; /* +0x00c */
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
	hkpLimitedHingeConstraintData();
	void setInBodySpace(const hkVector4& pivotA, const hkVector4& pivotB, const hkVector4& axisA, const hkVector4& axisB, const hkVector4& axisAPerp, const hkVector4& axisBPerp);
	void setMinAngularLimit(float rad) { m_atoms.m_angLimit.m_minAngle = rad; }
	void setMaxAngularLimit(float rad) { m_atoms.m_angLimit.m_maxAngle = rad; }
	void setAngularLimitsTauFactor(float mag) { m_atoms.m_angLimit.m_angularLimitsTauFactor = mag; }
	void setMaxFrictionTorque(float tmag) { m_atoms.m_angFriction.m_maxFrictionTorque = tmag; }
	hkpConstraintMotor* getMotor() const { return m_atoms.m_angMotor.m_motor; }

	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms; /* +0x000 */
		hkpAngMotorConstraintAtom m_angMotor; /* +0x090 */
		hkpAngFrictionConstraintAtom m_angFriction; /* +0x0a4 */
		hkpAngLimitConstraintAtom m_angLimit; /* +0x0b0 */
		hkp2dAngConstraintAtom m_2dAng; /* +0x0c0 */
		hkpBallSocketConstraintAtom m_ballSocket; /* +0x0c4 */
	};

	Atoms m_atoms; /* +0x010 */
};

class hkpBreakableConstraintData : public hkpConstraintData
{
public:
	hkpBreakableConstraintData(hkpConstraintData* constraintData);
	void setThreshold(float threshold) { m_solverResultLimit = threshold; }
	void setRemoveWhenBroken(hkBool tf) { m_removeWhenBroken = tf; }

	hkpBridgeAtoms m_atoms; /* +0x00c */
	hkpConstraintData* m_constraintData; /* +0x018 */
	unsigned short m_childRuntimeSize; /* +0x01c */
	unsigned short m_childNumSolverResults; /* +0x01e */
	float m_solverResultLimit; /* +0x020 */
	hkBool m_removeWhenBroken; /* +0x024 */
	hkBool m_revertBackVelocityOnBreak; /* +0x025 */
	class hkpBreakableListener* m_listener; /* +0x028 */
};

class hkpConstraintMotor : public hkReferencedObject
{
public:
	signed char m_type; /* +0x008 */
};

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor
{
public:
	float m_minForce; /* +0x00C */
	float m_maxForce; /* +0x010 */
};

class hkpPositionConstraintMotor : public hkpLimitedForceConstraintMotor
{
public:
	float m_tau; /* +0x014 */
	float m_damping; /* +0x018 */
	float m_proportionalRecoveryVelocity; /* +0x01C */
	float m_constantRecoveryVelocity; /* +0x020 */
};

struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled; /* +0x002 */
	short m_initializedOffset; /* +0x004 */
	short m_previousTargetAnglesOffset; /* +0x006 */
	hkMatrix3 m_targetFrameAinB; /* +0x010 */
	hkpConstraintMotor* m_motors[3]; /* +0x040 */
};

struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled; /* +0x002 */
	unsigned char m_twistAxis; /* +0x003 */
	unsigned char m_refAxis; /* +0x004 */
	float m_minAngle; /* +0x008 */
	float m_maxAngle; /* +0x00c */
	float m_angularLimitsTauFactor; /* +0x010 */
};

struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled; /* +0x002 */
	unsigned char m_twistAxisInA; /* +0x003 */
	unsigned char m_refAxisInB; /* +0x004 */
	unsigned char m_angleMeasurementMode; /* +0x005 */
	unsigned char m_memOffsetToAngleOffset; /* +0x006 */
	float m_minAngle; /* +0x008 */
	float m_maxAngle; /* +0x00c */
	float m_angularLimitsTauFactor; /* +0x010 */
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
	hkpRagdollConstraintData();
	void setInBodySpace(const hkVector4& pivotA, const hkVector4& pivotB, const hkVector4& planeAxisA, const hkVector4& planeAxisB, const hkVector4& twistAxisA, const hkVector4& twistAxisB);
	void setPlaneMinAngularLimit(float rad) { m_atoms.m_planesLimit.m_minAngle = rad; }
	void setPlaneMaxAngularLimit(float rad) { m_atoms.m_planesLimit.m_maxAngle = rad; }
	void setTwistMinAngularLimit(float rad) { m_atoms.m_twistLimit.m_minAngle = rad; }
	void setTwistMaxAngularLimit(float rad) { m_atoms.m_twistLimit.m_maxAngle = rad; }
	void setConeAngularLimit(float rad) { m_atoms.m_coneLimit.m_maxAngle = rad; }
	void setAngularLimitsTauFactor(float mag)
	{
		m_atoms.m_twistLimit.m_angularLimitsTauFactor = mag;
		m_atoms.m_coneLimit.m_angularLimitsTauFactor = mag;
		m_atoms.m_planesLimit.m_angularLimitsTauFactor = mag;
	}
	void setMaxFrictionTorque(float tmag);
	hkpConstraintMotor* getPlaneMotor() const;
	hkpConstraintMotor* getConeMotor() const;
	hkpConstraintMotor* getTwistMotor() const;

	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms; /* +0x000 */
		hkpRagdollMotorConstraintAtom m_ragdollMotors; /* +0x090 */
		hkpAngFrictionConstraintAtom m_angFriction; /* +0x0e0 */
		hkpTwistLimitConstraintAtom m_twistLimit; /* +0x0ec */
		hkpConeLimitConstraintAtom m_coneLimit; /* +0x100 */
		hkpConeLimitConstraintAtom m_planesLimit; /* +0x114 */
		hkpBallSocketConstraintAtom m_ballSocket; /* +0x128 */
	};

	Atoms m_atoms; /* +0x010 */
}; // sizeof 0x140

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
	hkpBallAndSocketConstraintData();
	void setInBodySpace(const hkVector4& pivotA, const hkVector4& pivotB);
	void setInWorldSpace(const hkTransform& bodyATransform, const hkTransform& bodyBTransform, const hkVector4& pivot);
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots; /* +0x000 */
		hkpBallSocketConstraintAtom m_ballSocket; /* +0x030 */
	};

	Atoms m_atoms; /* +0x010 */
};

#endif
