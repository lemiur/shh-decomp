#ifndef IMOVINGPROP_H
#define IMOVINGPROP_H

#include "IMesh.h"
#include "../GSound.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"

namespace physics { struct TShapeCreator; }










struct IMovingProp : public IMesh
{
	INSTANCE_DECLARE(IMovingProp, IMesh, true) // FUNCTION: SHH 0x1042b870 // FUNCTION: SHH 0x1042b8a0 // FUNCTION: SHH 0x1042b940 // FUNCTION: SHH 0x1042b970 // FUNCTION: SHH 0x1042b990

	bool m_bInitiallyMoving;
	bool m_neverSleep;
	float m_storeScale;
	bool m_bInitiallyLooping;
	bool m_bLoopsBackAndForth;
	bool m_bSplineOverridesToggleDirection;
	unsigned int m_nTriggerAction;
	unsigned int m_nUnTriggerAction;
	bool m_bLooping;
	GSound mMovingSoundStart;
	GSound mMovingSoundLoop;
	GSound mMovingSoundEnd;

	IMovingProp();
	virtual ~IMovingProp();
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void InitBounds();
	virtual void Prop_Serialize();
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Event_CineStart(IStreamedCinematicManager* cine);
	virtual void Event_CineEnd();
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual bool SlayEd_CanBeStreamed() { return (m_tieToStreamGroup != 0) || (m_tieToSector != 0); }

private:
	void GenerateBound(TMeshBoundInfo::TBox& bound, TGMMesh* mesh);
	void CreateCustomShape(physics::TShapeCreator*, const TArray<const TMeshBoundInfo::TBound*>&, float);
	float CalculateMeshMass(TGMMesh*);
	TVector CalculateCenterOfMass(TGMMesh*);
	void DoAction(unsigned int nAction);
};

#endif
