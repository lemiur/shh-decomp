#include "SHV_IDeathAnimCamManager.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "ICameraAnim.h"
#include "GO.h"
#include "SHV_ICharacterSilentHill.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../Slayer/Standard/PC/StdMathVector_pc.hpp"
#include "../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"


INSTANCE_IMPLEMENT(IDeathCamAnimManager, IObject) // FUNCTION: SHH 0x10d32c90 // FUNCTION: SHH 0x10d32ca0 // FUNCTION: SHH 0x10d32cb0 // FUNCTION: SHH 0x10d32cc0 // FUNCTION: SHH 0x10d32cd0



IDeathCamAnimManager::IDeathCamAnimManager() : m_bInitialized(false) // FUNCTION: SHH 0x10d32d10
{
	managerFlags |= MANAGERFLAG_SINGLETON;

}



IDeathCamAnimManager::~IDeathCamAnimManager() // FUNCTION: SHH 0x10d32d90
{
	for (TDeathCamSpecification** pCamera = m_dDeathCams.Begin(); pCamera != m_dDeathCams.End(); ++pCamera)
	{
		delete *pCamera;
	}
	m_dDeathCams.Clear();
}




















bool IDeathCamAnimManager::Init() // FUNCTION: SHH 0x10d32e70
{
	if (!IObject::Init())
		return false;

	if (m_bInitialized)
		return true;

	TDeathCamSpecification* pSpec = 0;
	for (TDeathCamSpecification** ppSpec = m_dDeathCams.Begin(); ppSpec != m_dDeathCams.End(); ++ppSpec)
	{
		TDeathCamSpecification* pDeathCam = *ppSpec;
		for (TDeathCamSpecification::TAvailableCamera* pCam = pDeathCam->m_dAvailableCameras.Begin(); pCam != pDeathCam->m_dAvailableCameras.End(); ++pCam)
		{
			TDeathCamSpecification::TAvailableCamera& thisCam = *pCam;
			thisCam.m_handle = static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->Load(thisCam.m_pszCameraCinName);
			ASSERTMSG(thisCam.m_handle != -1, TString("Couldn't load death animation camera %s, make sure you've got the latest assets.", thisCam.m_pszCameraCinName));
		}
	}
	m_bInitialized = true;
	return true;
}


void TDeathCamSpecification::AddCamera(const char* pszCameraCinName) // FUNCTION: SHH 0x10d33040
{
	m_dAvailableCameras.Add(TAvailableCamera(pszCameraCinName));
}

// FUNCTION: SHH 0x10d34410 ??0?$TArray@PAUTDeathCamSpecification@@@@QAE@XZ
// FUNCTION: SHH 0x10d34490 ??1?$TArray@PAUTDeathCamSpecification@@@@UAE@XZ
// FUNCTION: SHH 0x10d34580 ?Clear@?$TArray@PAUTDeathCamSpecification@@@@QAEXXZ
// FUNCTION: SHH 0x10d34600 ?OnHeapSwitch@?$TArray@PAUTDeathCamSpecification@@@@UAEXXZ
// FUNCTION: SHH 0x10d34640 ?OnHeapReset@?$TArray@PAUTDeathCamSpecification@@@@UAEXXZ
// FUNCTION: SHH 0x10d34700 ??_E?$TArray@PAUTDeathCamSpecification@@@@UAEPAXI@Z

template TArray<TDeathCamSpecification*>::TArray();
template TArray<TDeathCamSpecification*>::~TArray();
template void TArray<TDeathCamSpecification*>::Clear();
template void TArray<TDeathCamSpecification*>::OnHeapSwitch();
template void TArray<TDeathCamSpecification*>::OnHeapReset();

bool TDeathCamSpecification::TAvailableCamera::IsObscured(ICharacter* pCharacter) // FUNCTION: SHH 0x10d33070
{
	IAnimCamManager* pAnimCam = static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton());
	float duration = pAnimCam->GetDuration(m_handle);
	float dt = 0.03f;
	float minMoveSq = 36.0f;
	float maxDt = 0.1f;
	TMatrix4 camMtx; camMtx.Identity();
	TMatrix4 lastCamMtx; lastCamMtx.Identity();
	float lastCheckTime = 0.0f;
	for (float t = 0.0f; t < duration; t += dt)
	{
		float camFOV = 0.0f;
		TMatrix4 rootTM;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pCharacter->m_pMesh->GetSkelInst(), 0, rootTM);
		rootTM.rl *= pCharacter->Render_GetScale();
		TMatrix4 charTM(pCharacter->Mtx_GetWorld());
		charTM.rl += pCharacter->Render_GetOffset();
		TVector expectedPos; expectedPos = charTM.rl;
		TMatrix4 newMat;
		newMat = rootTM * charTM;
		TMatrix4 relTM;
		static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->GetTimeData(m_handle, t, relTM, camFOV, 0);
		relTM.rl *= pCharacter->Render_GetScale();
		newMat.rl += (pCharacter->Mtx_GetPosition() + pCharacter->Render_GetOffset()) - expectedPos;
		relTM *= newMat;
		camMtx = relTM;
		TMatrix4 mtxChar;
		mtxChar = newMat;
		TVector diff = camMtx.rl - lastCamMtx.rl;
		ICharacterSilentHill* pCharSH = rtti_cast<ICharacterSilentHill>(pCharacter); // R36: unused local kept by /Od
		if (diff.LengthSquared() >= minMoveSq ||
			lastCamMtx == TMatrix4::IDENTITY ||
			(t - lastCheckTime) >= maxDt ||
			t >= duration - 0.1f)
		{
			TCollision coll;
			IObject* pHitObject = 0;
			if (TGO::TestCollision_LineTrace(coll, mtxChar.rl, camMtx.rl, 10.0f, 0x6001c, &pHitObject, 0))
			{
				Log(TString("death cam failed collision check: t=%.3f p1=<%.3f %.3f %.3f> p2=<%.3f %.3f %.3f>",
					t, camMtx.rl.x, camMtx.rl.y, camMtx.rl.z, mtxChar.rl.x, mtxChar.rl.y, mtxChar.rl.z));
				if (pHitObject != pCharacter)
				{
					Log(TString("TDeathCamSpecification::TAvailableCamera::IsObscured(): %s cannot be played because character would be obscured.", m_pszCameraCinName));
					return true;
				}
			}
			lastCamMtx = camMtx;
			lastCheckTime = dt; // R36: original stores dt instead of t (same as IAnimCamManager::GetTotalObscuredTime)
		}
	}
	return false;
}


















bool TDeathCamSpecification::Play(ICharacter* pCharacter) // FUNCTION: SHH 0x10d339d0
{
	if (m_dAvailableCameras.Length() == 0)
		return false;
	int count;
	TAvailableCamera* cam = m_dAvailableCameras.Begin();
	int offset = TGO::RandInt(m_dAvailableCameras.Length());
	cam += offset;
	if (cam == m_dAvailableCameras.End())
		cam = m_dAvailableCameras.Begin();

	for (count = 0; count < m_dAvailableCameras.Length(); ++cam, ++count)
	{
		if (cam == m_dAvailableCameras.End())
			cam = m_dAvailableCameras.Begin();

		TAvailableCamera& thisCam = *cam;
		if (thisCam.m_handle == -1)
			continue;

		ASSERT(FALSE);
	}
	return false;
}
TIDString L_GetAnimNameFromCharacter(ICharacter* lpCharacter) // FUNCTION: SHH 0x10d33af0
{
	return TIDStringLiteral(lpCharacter->m_script->GetPrimarySequence()->GetAnimName());
}
bool IDeathCamAnimManager::PlayAppropriateCam(ICharacter* pCharacter) // FUNCTION: SHH 0x10d33b40
{
	TIDString idsAnim = L_GetAnimNameFromCharacter(pCharacter);
	for (TDeathCamSpecification** ppSpec = m_dDeathCams.Begin(); ppSpec != m_dDeathCams.End(); ++ppSpec)
	{
		TDeathCamSpecification* pSpec = *ppSpec;
		if (pSpec->m_idsAnimName == idsAnim)
		{
			return pSpec->Play(pCharacter);
		}
	}
	Log(TString("IDeathCamAnimManager::PlayAppropriateCam: no death cams found for animation %s.", *idsAnim.ToString()));
	return false;
}
// FUNCTION: SHH 0x10d34160 ?GetTypeInfo@IDeathCamAnimManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10d34190 ?IsTypeOf@IDeathCamAnimManager@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10d34210 ?GetParentTypeInfo@IDeathCamAnimManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10d34240 ?GetTypeName@IDeathCamAnimManager@@UAEPBDXZ
// FUNCTION: SHH 0x10d34260 ?IsEditorType@IDeathCamAnimManager@@UBE_NXZ
// FUNCTION: SHH 0x10d34270 ??_EIDeathCamAnimManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10d342b0 ?Add@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@QAEHABUTAvailableCamera@TDeathCamSpecification@@@Z
// FUNCTION: SHH 0x10d34740 ?Expand@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@AAEXH@Z
// FUNCTION: SHH 0x10d347e0 ?MoveToNewBuffer@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@AAEXXZ
// FUNCTION: SHH 0x10d348c0 ?SetAllocLength@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@QAEXH@Z
// FUNCTION: SHH 0x10d34af0 ?Allocate@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@CAPAUTAvailableCamera@TDeathCamSpecification@@H@Z
// FUNCTION: SHH 0x10d34b40 ?Erase@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@QAEXPAUTAvailableCamera@TDeathCamSpecification@@0@Z
// FUNCTION: SHH 0x10d34c40 ?CreateInstance@?$TScriptDefTemplate@UIDeathCamAnimManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10d34dc0 ?GetTypeInfo@?$TScriptDefTemplate@UIDeathCamAnimManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10d34df0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDeathCamAnimManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10d34f90 ??_E?$TScriptDefTemplate@UIDeathCamAnimManager@@@@UAEPAXI@Z

template int TArray<TDeathCamSpecification::TAvailableCamera>::Add(const TDeathCamSpecification::TAvailableCamera&);
template void TArray<TDeathCamSpecification::TAvailableCamera>::Expand(int);
template void TArray<TDeathCamSpecification::TAvailableCamera>::MoveToNewBuffer();
template void TArray<TDeathCamSpecification::TAvailableCamera>::SetAllocLength(int);
template TDeathCamSpecification::TAvailableCamera* TArray<TDeathCamSpecification::TAvailableCamera>::Allocate(int);
template void TArray<TDeathCamSpecification::TAvailableCamera>::Erase(TDeathCamSpecification::TAvailableCamera*, TDeathCamSpecification::TAvailableCamera*);
