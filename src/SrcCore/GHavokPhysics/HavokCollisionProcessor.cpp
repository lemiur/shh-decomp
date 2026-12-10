#include "HavokCollisionProcessor.h"
#include "HavokWorld.h"
#include "HavokWorldApi.h"
#include "../../Slayer/Standard/StdMem_Track.h"

using namespace physics;

// GLOBAL: SHH 0x11df5038
TRagdollCollisionListener* TRagdollCollisionListener::ms_pInstance;






TGlobalCollisionListener::TGlobalCollisionListener(TWorld* world) // FUNCTION: SHH 0x10f78780
{
	m_world = world;
	m_world->GetHavokWorld()->addCollisionListener(this);
}
void TGlobalCollisionListener::contactPointAddedCallback(hkpContactPointAddedEvent& event) // STUB: SHH 0x10f78870 // The contact-point callback body still needs reconstruction.
{
	// The PC contact event layout and dispatch targets are unresolved.
}




































































void TGlobalCollisionListener::contactPointRemovedCallback(hkpContactPointRemovedEvent& event) // FUNCTION: SHH 0x10f78e70
{

}
void TGlobalCollisionListener::contactProcessCallback(hkpContactProcessEvent& event) // FUNCTION: SHH 0x10f78e80
{

}
void TGlobalCollisionListener::contactPointConfirmedCallback(hkpContactPointConfirmedEvent& event) // FUNCTION: SHH 0x10f78e90
{

}


void TRagdollCollisionListener::contactPointAddedCallback(hkpContactPointAddedEvent& event) // FUNCTION: SHH 0x10f78ea0
{
	TGlobalCollisionListener::contactPointAddedCallback(event);
}


















TRagdollCollisionListener* TRagdollCollisionListener::Instance(TWorld* world) // FUNCTION: SHH 0x10f78ec0
{
	if (!ms_pInstance)
	{
		ms_pInstance = new TRagdollCollisionListener(world);
	}
	return ms_pInstance;
}

TGlobalCollisionListener::~TGlobalCollisionListener() // FUNCTION: SHH 0x10f78800
{
	m_world->GetHavokWorld()->removeCollisionListener(this);
}

// FUNCTION: SHH 0x10f791c0 // Compiler-generated global listener deleting destructor.
// FUNCTION: SHH 0x10f79200 // Compiler-generated ragdoll listener deleting destructor.

void hkpCollisionListener::contactProcessCallback(hkpContactProcessEvent& event) // FUNCTION: SHH 0x10f79150
{
}

// FUNCTION: SHH 0x10f79160 ??1hkpCollisionListener@@UAE@XZ
// FUNCTION: SHH 0x10f79180 ??_EhkpCollisionListener@@UAEPAXI@Z
