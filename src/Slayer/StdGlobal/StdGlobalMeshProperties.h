#ifndef STDGLOBALMESHPROPERTIES_H
#define STDGLOBALMESHPROPERTIES_H

#include "../Standard/StdDynArray.h"
#include "../Standard/StdIDString.hpp"
#include "../Standard/StdMathMatrix.h"
#include "../Standard/StdMathQuat.h"
#include "../Standard/StdString.h"

struct TArchive;
struct TXMLPropertyFormatter;
struct TSurfaceOptions;
struct TMeshAttachmentInfo
{
	struct TAttachment
	{
		TIDString m_name;
		TIDString m_boneName;
		TVector m_translation;
		TQuat m_rotation;
		TAttachment() : m_translation(TVector::ZERO), m_rotation(true) {}
		void XML_Serialize(TXMLPropertyFormatter& f);
	};
	TArray<TMeshAttachmentInfo::TAttachment> m_attachmentPoints;
	void XML_Serialize(TXMLPropertyFormatter& f);
	static const char* GetRootName() { return "MeshAttachmentInfo"; }
};

struct TMeshCapsuleInfo
{
	struct TCapsule
	{
		TIDString m_name;
		TIDString m_boneName;
		float m_radius;
		float m_userData1;
		float m_userData2;
		TVector m_endPoint1;
		TVector m_endPoint2;
		TCapsule() : m_radius(0.0f), m_userData1(0.0f), m_userData2(0.0f), m_endPoint1(TVector::ZERO), m_endPoint2(TVector::ZERO) {}
		void XML_Serialize(TXMLPropertyFormatter& f);
	};
	TMeshCapsuleInfo()
	{
		int i = 5; // Original debug breakpoint anchor visible in retail ResourceSerialize_MeshProperties.
	}
	~TMeshCapsuleInfo()
	{
		int i = 5; // Original debug breakpoint anchor visible in retail ResourceFree_MeshProperties.
	}
	TArray<TMeshCapsuleInfo::TCapsule> m_capsules;
	void XML_Serialize(TXMLPropertyFormatter& f);
	static const char* GetRootName() { return "MeshCapsuleInfo"; }
};

struct TMeshBoundInfo
{
	enum TBoundType
	{
		MESHBOUND_Sphere = 0,
		MESHBOUND_Cylinder = 1,
		MESHBOUND_Box = 2,
		MESHBOUND_Capsule = 3,
		MESHBOUND_Mesh = 4,
		MESHBOUND_Hull = 5,
		MESHBOUND_Count = 6,
	};
	enum TRigidBodyMotion
	{
		MOTION_dynamic = 0,
		MOTION_keyframed = 1,
		MOTION_fixed = 2,
		MOTION_count = 3,
	};
	struct TRigidPropsInfo
	{
		TString m_name;
		unsigned int m_collisionFilterInfo;
		signed char m_collisionResponse;
		unsigned short m_processContactCallbackDelay;
		TVector m_position;
		TQuat m_rotation;
		TVector m_linearVelocity;
		TVector m_angularVelocity;
		TMatrix3 m_inertiaTensor;
		TVector m_centerOfMass;
		float m_mass;
		float m_linearDamping;
		float m_angularDamping;
		float m_friction;
		float m_restitution;
		float m_maxLinearVelocity;
		float m_maxAngularVelocity;
		float m_allowedPenetrationDepth;
		signed char m_motionType;
		signed char m_rigidBodyDeactivatorType;
		signed char m_solverDeactivation;
		signed char m_qualityType;
		signed char m_autoRemoveLevel;
	};
	struct TFaceInformation
	{
		TArray<TString> m_faceHvkMaterial;
		TArray<bool> m_faceNavFlags;
	};
	struct TBound
	{
		TIDString m_name;
		TString m_dstFile;
		void Binary_Serialize(TArchive& archive);
		void XML_Serialize(TXMLPropertyFormatter& f);
		virtual TMeshBoundInfo::TBoundType GetType() const = 0;
	};
	struct TSphere : public TMeshBoundInfo::TBound
	{
		float m_radius;
		TQuat m_transform;
		TVector m_offset;
		TSphere() : m_radius(0.0f), m_transform(true), m_offset(TVector::ZERO) {}
		void Binary_Serialize(TArchive& archive);
		void XML_Serialize(TXMLPropertyFormatter& f);
		virtual TBoundType GetType() const { return MESHBOUND_Sphere; }
		static void Transform(TMeshBoundInfo::TSphere& dst, const TMeshBoundInfo::TSphere& src, const TMatrix4& transform);
	};
	struct TCylinder : public TMeshBoundInfo::TBound
	{
		float m_radius;
		float m_height;
		TQuat m_transform;
		TVector m_offset;
		TCylinder() : m_radius(0.0f), m_height(0.0f), m_transform(true), m_offset(TVector::ZERO) {}
		void Binary_Serialize(TArchive& archive);
		void XML_Serialize(TXMLPropertyFormatter& f);
		virtual TBoundType GetType() const { return MESHBOUND_Cylinder; }
		static void Transform(TMeshBoundInfo::TCylinder& dst, const TMeshBoundInfo::TCylinder& src, const TMatrix4& transform);
	};
	struct TBox : public TMeshBoundInfo::TBound
	{
		TVector m_dims;
		TQuat m_transform;
		TVector m_offset;
		TBox() : m_dims(TVector::ZERO), m_transform(true), m_offset(TVector::ZERO) {}
		void Binary_Serialize(TArchive& archive);
		void XML_Serialize(TXMLPropertyFormatter& f);
		virtual TBoundType GetType() const { return MESHBOUND_Box; }
		void QueryBoundBoxPoints(TVector dst[8], const TMatrix4* pAdditionalTransform) const;
		static void Transform(TVector dst[8], const TVector src[8], const TMatrix4& transform);
	};
	struct TCapsule : public TMeshBoundInfo::TBound
	{
		float m_radius;
		TVector m_endPoint1;
		TVector m_endPoint2;
		TQuat m_transform;
		TVector m_offset;
		TCapsule() : m_radius(0.0f), m_endPoint1(TVector::ZERO), m_endPoint2(TVector::ZERO), m_transform(true), m_offset(TVector::ZERO) {}
		void Binary_Serialize(TArchive& archive);
		void XML_Serialize(TXMLPropertyFormatter& f);
		virtual TBoundType GetType() const { return MESHBOUND_Capsule; }
	};
	struct TMesh : public TMeshBoundInfo::TBound
	{
		TArray<float> m_vertices;
		TArray<unsigned short> m_indices;
		TArray<TMeshBoundInfo::TFaceInformation> m_faces;
		TQuat m_transform;
		TVector m_offset;
		TMesh() : m_transform(true), m_offset(TVector::ZERO) {}
		void Binary_Serialize(TArchive& archive);
		void XML_Serialize(TXMLPropertyFormatter& f);
		virtual TBoundType GetType() const { return MESHBOUND_Mesh; }
		static void BuildMeshBound(TMeshBoundInfo::TMesh& output, const TArray<TVector>& input, TArray<TSurfaceOptions>& surfaceIn);
	};
	struct THull : public TMeshBoundInfo::TBound
	{
		TArray<float> m_vertices;
		TQuat m_transform;
		TVector m_offset;
		THull() : m_transform(true), m_offset(TVector::ZERO) {}
		void Binary_Serialize(TArchive& archive);
		void XML_Serialize(TXMLPropertyFormatter& f);
		virtual TBoundType GetType() const { return MESHBOUND_Hull; }
		static void BuildMeshBound(TMeshBoundInfo::THull&, const TArray<TVector>&);
	};
	TArray<TMeshBoundInfo::TSphere> m_boundingSpheres;
	TArray<TMeshBoundInfo::TCylinder> m_boundingCylinders;
	TArray<TMeshBoundInfo::TBox> m_boundingBoxes;
	TArray<TMeshBoundInfo::TCapsule> m_boundingCapsules;
	TArray<TMeshBoundInfo::TMesh> m_boundingMeshes;
	TArray<TMeshBoundInfo::THull> m_boundingHulls;
	void Clear();
	struct TRigidBodySerialized
	{
		TArray<TMeshBoundInfo::TSphere> m_boundingSpheres;
		TArray<TMeshBoundInfo::TCylinder> m_boundingCylinders;
		TArray<TMeshBoundInfo::TBox> m_boundingBoxes;
		TArray<TMeshBoundInfo::TCapsule> m_boundingCapsules;
		TArray<TMeshBoundInfo::TMesh> m_boundingMeshes;
		TArray<TMeshBoundInfo::THull> m_boundingHulls;
		TMeshBoundInfo::TRigidPropsInfo m_boundProps;
		TMeshBoundInfo::TRigidBodyMotion m_boundMotion;
	};
	TArray<TMeshBoundInfo::TRigidBodySerialized> m_rigidbodies;
	bool HasCollisionData() const;
	void XML_Serialize(TXMLPropertyFormatter& f);
	void Binary_Serialize(TArchive& archive);
	static const char* GetRootName();
};

inline TArchive& operator<<(TArchive& archive, TMeshBoundInfo::TSphere& bound)
{
	bound.Binary_Serialize(archive);
	return archive;
}

inline TArchive& operator<<(TArchive& archive, TMeshBoundInfo::TCylinder& bound)
{
	bound.Binary_Serialize(archive);
	return archive;
}

inline TArchive& operator<<(TArchive& archive, TMeshBoundInfo::TBox& bound)
{
	bound.Binary_Serialize(archive);
	return archive;
}

inline TArchive& operator<<(TArchive& archive, TMeshBoundInfo::TCapsule& bound)
{
	bound.Binary_Serialize(archive);
	return archive;
}

inline TArchive& operator<<(TArchive& archive, TMeshBoundInfo::TMesh& bound)
{
	bound.Binary_Serialize(archive);
	return archive;
}

inline TArchive& operator<<(TArchive& archive, TMeshBoundInfo::THull& bound)
{
	bound.Binary_Serialize(archive);
	return archive;
}

struct TMeshConstraintInfo
{
	enum TConstraintType
	{
		MESHCONSTRAINT_BALL = 0,
		MESHCONSTRAINT_HINGE = 1,
		MESHCONSTRAINT_LIMITEDHINGE = 2,
		MESHCONSTRAINT_RAGDOLL = 3,
		MESHCONSTRAINT_Count = 4,
	};
	struct TBaseConstraint
	{
		TIDString m_name;
		TIDString m_rigidBodyA;
		TIDString m_rigidBodyB;
		TVector m_pivotA;
		TVector m_pivotB;
		float m_BreakThreshold;
		float m_Strength;
		float m_Damping;
		TString m_dstFile;
		TBaseConstraint();
		virtual TMeshConstraintInfo::TConstraintType GetType() const = 0;
	};
	struct TBallAndSocket : public TMeshConstraintInfo::TBaseConstraint
	{
		TBallAndSocket();
		virtual TMeshConstraintInfo::TConstraintType GetType() const;
	};
	struct THinge : public TMeshConstraintInfo::TBaseConstraint
	{
		TVector m_AxisA;
		TVector m_AxisB;
		THinge();
		virtual TMeshConstraintInfo::TConstraintType GetType() const;
	};
	struct TLimitedHinge : public TMeshConstraintInfo::THinge
	{
		TVector m_perpAxisA;
		TVector m_perpAxisB;
		float m_minAngle;
		float m_maxAngle;
		float m_maxFrictionTorque;
		float m_angularLimitsTau;
		TLimitedHinge();
		virtual TMeshConstraintInfo::TConstraintType GetType() const;
	};
	struct TRagdollConstraint : public TMeshConstraintInfo::TBaseConstraint
	{
		TVector m_TwistAxisA;
		TVector m_TwistAxisB;
		float m_TwistMin;
		float m_TwistMax;
		TVector m_PlaneAxisA;
		TVector m_PlaneAxisB;
		float m_PlaneMin;
		float m_PlaneMax;
		float m_ConeAngularLimit;
		float m_MaxTorqueFriction;
		float m_AngularLimitsTauFactor;
		TRagdollConstraint();
		virtual TMeshConstraintInfo::TConstraintType GetType() const;
	};
	TArray<TMeshConstraintInfo::TBallAndSocket> m_BallAndSockets;
	TArray<TMeshConstraintInfo::THinge> m_Hinges;
	TArray<TMeshConstraintInfo::TLimitedHinge> m_LimitedHinges;
	TArray<TMeshConstraintInfo::TRagdollConstraint> m_Ragdolls;
	bool HasConstraintData() const;
	static const char* GetRootName();
};

#endif
