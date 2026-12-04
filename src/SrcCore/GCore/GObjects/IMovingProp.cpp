#include "IMovingProp.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"









































































INSTANCE_IMPLEMENT(IMovingProp, IMesh) // FUNCTION: SHH 0x10429a30 // FUNCTION: SHH 0x10429a40 // FUNCTION: SHH 0x10429a50 // FUNCTION: SHH 0x10429a60 // FUNCTION: SHH 0x10429a70







// IMovingProp::IMovingProp() // STUB: SHH 0x10429ab0 // Needs the PC mesh flags and parent-template initialization.
// {






























// }

IMovingProp::~IMovingProp() // FUNCTION: SHH 0x10429c50
{

}

// bool IMovingProp::SerializePersistentData(TArchive& aArchive) // STUB: SHH 0x10429cd0 // Needs archive state layout and inherited persistence semantics.
// {


















// }

// bool IMovingProp::Init() // STUB: SHH 0x10429dd0 // Needs the moving mesh startup and spline setup.
// {

































































// }

void IMovingProp::InitBounds() // FUNCTION: SHH 0x1042a290
{
	IMesh::InitBounds();
}


// void IMovingProp::Tick(const TGTickParams& params) // STUB: SHH 0x1042a2b0 // Needs spline advance and sound timing.
// {








































































// }

// void IMovingProp::Prop_Serialize() // STUB: SHH 0x1042a730 // Needs the moving mesh property schema.
// {

































// }

void IMovingProp::Trigger() // FUNCTION: SHH 0x1042aa90
{
	DoAction(m_nTriggerAction);
}
void IMovingProp::UnTrigger() // FUNCTION: SHH 0x1042aab0
{
	DoAction(m_nUnTriggerAction);
}

void IMovingProp::Event_CineStart(IStreamedCinematicManager* cine) // FUNCTION: SHH 0x1042aad0
{
	IMesh::Event_CineStart(cine);
	if (mMovingSoundStart.IsValid())
		mMovingSoundStart.Play();
	if (mMovingSoundLoop.IsValid())
		mMovingSoundLoop.Play();
}

void IMovingProp::Event_CineEnd() // FUNCTION: SHH 0x1042ab30
{
	IMesh::Event_CineEnd();
	if (mMovingSoundEnd.IsValid())
		mMovingSoundEnd.Play();
}

// void IMovingProp::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // STUB: SHH 0x1042ab70 // Needs bump routing for the moving mesh.
// {





















// }

void IMovingProp::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1042acc0
{
	IMesh::Mtx_SetWorld(input, bUpdateRigidBodies);
}

// void IMovingProp::GenerateBound(TMeshBoundInfo::TBox& bound, TGMMesh* mesh) // STUB: SHH 0x1042ace0 // Needs mesh bounds reduction.
// {





// }

// void IMovingProp::DoAction(unsigned int nAction) // STUB: SHH 0x1042aee0 // Needs the motion action switch and spline state transitions.
// {



































































// }


// Compiler-generated in this object:
// FUNCTION: SHH 0x1042ba20 ??_EIMovingProp@@UAEPAXI@Z
// FUNCTION: SHH 0x1042be70 ??_G?$TScriptDefTemplate@UIMovingProp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1042bb20 ?CreateInstance@?$TScriptDefTemplate@UIMovingProp@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMovingProp>::CreateInstance();
// FUNCTION: SHH 0x1042bca0 ?GetTypeInfo@?$TScriptDefTemplate@UIMovingProp@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IMovingProp>::GetTypeInfo();
// FUNCTION: SHH 0x1042bcd0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMovingProp@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMovingProp>::CreateDefaultInstance();
// STUB: SHH 0x1042b9a0 ?SlayEd_CanBeStreamed@IMovingProp@@UAE_NXZ // Retail materializes Boolean validity for both stream and sector references before branching.
// STUB: SHH 0x1042ba60 ??$Prop_AddInstPtr@UISectorInfo@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UISectorInfo@@@@G@Z // Needs the corresponding inline body or a retail caller that emits it.
