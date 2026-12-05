#ifndef HAVOKCONSTRAINTAPI_H
#define HAVOKCONSTRAINTAPI_H

#include "../../Slayer/Tools/HavokTools/HavokReflection.h"
#include "HavokRigidBodyApi.h"

// The constraint interfaces used by the engine wrapper.
class hkpConstraintData : public hkReferencedObject
{
public:
	unsigned long m_userData; /* +0x008 */
};

class hkpConstraintInstance : public hkReferencedObject
{
public:
	enum ConstraintPriority
	{
		PRIORITY_INVALID = 0,
		PRIORITY_PSI,
		PRIORITY_TOI,
		PRIORITY_TOI_HIGHER,
		PRIORITY_TOI_FORCED
	};
protected: class hkpConstraintOwner* m_owner; public:
	void setPriority(ConstraintPriority priority); class hkpConstraintOwner* getOwner() const { return m_owner; }
};

class hkTransform;
class hkVector4;

class hkpHingeConstraintData : public hkpConstraintData
{
public:
	hkpHingeConstraintData();
	void setInWorldSpace(const hkTransform& bodyATransform, const hkTransform& bodyBTransform, const hkVector4& pivot, const hkVector4& axis);
};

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
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
	hkpBallAndSocketConstraintData();
	void setInWorldSpace(const hkTransform& bodyATransform, const hkTransform& bodyBTransform, const hkVector4& pivot);
};

#endif
