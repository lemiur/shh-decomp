#include "CamComAnimatedCamera.h"
















TCamComAnimatedCamera::TCamComAnimatedCamera() : m_bTickThisComponenet(false) // FUNCTION: SHH 0x1046ffd0
{
}

TCamComAnimatedCamera::~TCamComAnimatedCamera() // FUNCTION: SHH 0x10470000
{
}

void TCamComAnimatedCamera::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10470020
{

}

void TCamComAnimatedCamera::Trigger() // FUNCTION: SHH 0x10470030
{
	m_bTickThisComponenet = true;
}

void TCamComAnimatedCamera::UnTrigger() // FUNCTION: SHH 0x10470050
{
	m_bTickThisComponenet = false;
}

// void TCamComAnimatedCamera::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // STUB: SHH 0x10470070 // Needs the retail control flow and member operations.
// {










































































































































































































































// }

// void TCamComAnimatedCamera::Play(const TCameraPlaying& newCam) // STUB: SHH 0x10470950 // Needs the retail control flow and member operations.
// {




















// }

// void TCamComAnimatedCamera::Stop(bool bTweenOut) // STUB: SHH 0x10470a20 // Needs the retail control flow and member operations.
// {














// }

void TCamComAnimatedCamera::GotoState(eCamComAnimatedCameraState newState) // FUNCTION: SHH 0x10470ab0
{
}




// void TCamComAnimatedCamera::DoGetCameraModMatrix(float elapsed, TMatrix4& newMat, float& fov, float& p_time, ICharacter* pCharacter, int p_camAnim, int forcePath, float timeOverride) // STUB: SHH 0x10470ac0 // Needs the retail control flow and member operations.
// {

































// }


// void TCamComAnimatedCamera::GetDebugStrings(TArray<TColorString>& dStrings) // STUB: SHH 0x10470cd0 // Needs the retail control flow and member operations.
// {














































// }

// bool TCamComAnimatedCamera::AnimatedCameraPlaying(bool bCallFromCameraManager) // STUB: SHH 0x104712c0 // Needs the retail control flow and member operations.
// {











// }


// void TCamComAnimatedCamera::AnimatedCamera_ExecuteTransition(int slot, ICharacter* pCharacter) // STUB: SHH 0x10471300 // Needs the retail control flow and member operations.
// {


















// }


// Compiler-generated in this object:
// FUNCTION: SHH 0x10471a90 ??_ETCamComAnimatedCamera@@UAEPAXI@Z














// STUB: SHH 0x10471ad0 ??1TInterpTime@@QAE@XZ // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10471ae0 ?Interpolate@TGO@@SA?AUTVector@@ABU2@0M@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10471b50 ??0TCamComAnimatedCameraState@@QAE@XZ // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10471cc0 ??0TCameraPlaying@@QAE@XZ // Needs the corresponding declaration, inline body or caller.
