// ICameraAnim.cpp -- animation-driven camera playback
#include <ICameraAnim.h>
#include "GO.h"
#include "ICharacter.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdAssert.h"
#include "StdSequenceOptimizers.hpp"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "CamComAnimatedCamera.h"
#include "ICameraControl.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"





























ICharacter* TCameraPlaying::GetCharacterYouAreRelativeTo() const // FUNCTION: SHH 0x10489650
{
	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (m_relativeToCharacterID)
		pChar = rtti_cast<ICharacter>(TGO::GetObject(m_relativeToCharacterID, false));


	ASSERT(pChar);
	return pChar;
}


































































































INSTANCE_IMPLEMENT(IAnimCamManager, IEntity) // FUNCTION: SHH 0x104896d0 // FUNCTION: SHH 0x104896e0 // FUNCTION: SHH 0x104896f0 // FUNCTION: SHH 0x10489700 // FUNCTION: SHH 0x10489710






IAnimCamManager::IAnimCamManager() // FUNCTION: SHH 0x10489750
	: m_lastPathSet(0), m_lastPotentialPathToPlay(0)
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}


IAnimCamManager::~IAnimCamManager() // FUNCTION: SHH 0x104897e0
{
	CleanupSingleton();
}

void IAnimCamManager::PreCache() // FUNCTION: SHH 0x10489870
{}




bool IAnimCamManager::Init() // FUNCTION: SHH 0x10489880
{
	return IEntity::Init();
}



void IAnimCamManager::CleanupSingleton() // FUNCTION: SHH 0x104898a0
{}


void IAnimCamManager::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x104898b0
{
	if (eEvent == MAPEVENT_Unload)
	{
		StopAll();

		for (int i = m_camAnims.Length() - 1; i >= 0; --i)
		{
			if (m_camAnims[i].Unload())
				m_camAnims.Remove(i);
		}
	}
}





void IAnimCamManager::TCamAnim::PreCache() // STUB: SHH 0x10489940 // The reconstructed body still differs from retail in the compiler comparison.
{
	IStandard->base.pIF->Res()->PreCache(TFileName(m_filename, LOWERCASE), RESOURCETYPE_SKELETON_ANIM, 0);
}














bool IAnimCamManager::TCamAnim::Unload() // FUNCTION: SHH 0x10489bb0
{
	if (!Mem_IsInLevelHeap())
		return false;

	IStandard->base.pIF->Res()->Unlock(m_animHandle.m_pResBase, false, false);

	return true;
}

bool IAnimCamManager::PreCacheAnim(const char* fileName) // STUB: SHH 0x10489c00 // The reconstructed body still differs from retail in the compiler comparison.
{

	if (IStandard->base.pIF->Res()->QueryResourceExists(TFileName(fileName, LOWERCASE), RESOURCETYPE_SKELETON_ANIM))
	{
		IStandard->base.pIF->Res()->PreCache(TFileName(fileName, LOWERCASE), RESOURCETYPE_SKELETON_ANIM, 0);
		return true;
	}
	return false;
}




int IAnimCamManager::Load(const char* fileName) // STUB: SHH 0x10489cd0 // The reconstructed body still differs from retail in the compiler comparison.
{
	int index = -1;

	bool bExists = IStandard->base.pIF->Res()->QueryResourceExists(TFileName(fileName, LOWERCASE), RESOURCETYPE_SKELETON_ANIM);
	if (bExists)
	{
		index = m_camAnims.Length();
		m_camAnims.Add(TCamAnim(TString(fileName)));
		m_camAnims[m_camAnims.Length() - 1].Load();
	}
	else
	{
		Warning(WARNING_Scripting, TString("IAnimCamManager::Load: resource \"%s\" doesn't exist.", fileName));
	}
	return index;
}


int IAnimCamManager::GetCameraIndex(const char* fileName) // FUNCTION: SHH 0x10489ec0
{


	TCamAnim* first = m_camAnims.Begin();
	TCamAnim* last = m_camAnims.End();
	int index = 0;
	for (; first != last; ++first, ++index)
	{
		if (StrICmp(*first->GetFileName(), fileName) == 0)
			return index;
	}

	return -1;
}

// FUNCTION: SHH 0x1048c6e0 ??0TAnimatedCameraPotentialPathSet@@QAE@H@Z
// FUNCTION: SHH 0x1048c760 ??1TAnimatedCameraPotentialPath@@QAE@XZ
// FUNCTION: SHH 0x1048c770 ??0TAnimatedCameraPotentialPath@@AAE@XZ
// FUNCTION: SHH 0x1048c7d0 ??1TAnimatedCameraPotentialPathSet@@QAE@XZ
// FUNCTION: SHH 0x1048c800 ?GetTypeInfo@IAnimCamManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1048c830 ?IsTypeOf@IAnimCamManager@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1048c8c0 ?GetParentTypeInfo@IAnimCamManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1048c8f0 ?GetTypeName@IAnimCamManager@@UAEPBDXZ
// FUNCTION: SHH 0x1048c910 ?IsEditorType@IAnimCamManager@@UBE_NXZ
// FUNCTION: SHH 0x1048c920 ??_EIAnimCamManager@@UAEPAXI@Z
// FUNCTION: SHH 0x1048c960 ??1TCamAnim@IAnimCamManager@@QAE@XZ
// FUNCTION: SHH 0x1048c9d0 ??0?$TArray@UTCamAnim@IAnimCamManager@@@@QAE@XZ
// FUNCTION: SHH 0x1048ca50 ??1?$TArray@UTCamAnim@IAnimCamManager@@@@UAE@XZ
// FUNCTION: SHH 0x1048cb50 ?OnHeapSwitch@?$TArray@UTCamAnim@IAnimCamManager@@@@UAEXXZ
// FUNCTION: SHH 0x1048cb90 ?OnHeapReset@?$TArray@UTCamAnim@IAnimCamManager@@@@UAEXXZ
// FUNCTION: SHH 0x1048cc60 ?Add@?$TArray@UTCamAnim@IAnimCamManager@@@@QAEHABUTCamAnim@IAnimCamManager@@@Z
// FUNCTION: SHH 0x1048ce80 ?Remove@?$TArray@UTCamAnim@IAnimCamManager@@@@QAE_NH@Z
// FUNCTION: SHH 0x1048cef0 ??_E?$TArray@UTCamAnim@IAnimCamManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1048cf30 ?At@?$TArray@UTCamAnim@IAnimCamManager@@@@QAEAAUTCamAnim@IAnimCamManager@@H@Z
// FUNCTION: SHH 0x1048d020 ?Erase@?$TArray@UTCamAnim@IAnimCamManager@@@@QAEXPAUTCamAnim@IAnimCamManager@@0@Z
// FUNCTION: SHH 0x1048d120 ?Expand@?$TArray@UTCamAnim@IAnimCamManager@@@@AAEXH@Z
// FUNCTION: SHH 0x1048d1c0 ?MoveToNewBuffer@?$TArray@UTCamAnim@IAnimCamManager@@@@AAEXXZ
// FUNCTION: SHH 0x1048d240 ??$Destroy@PAUTCamAnim@IAnimCamManager@@@opt@@YAXPAUTCamAnim@IAnimCamManager@@0@Z
// FUNCTION: SHH 0x1048d2a0 ?SetAllocLength@?$TArray@UTCamAnim@IAnimCamManager@@@@QAEXH@Z
// FUNCTION: SHH 0x1048d410 ?Allocate@?$TArray@UTCamAnim@IAnimCamManager@@@@CAPAUTCamAnim@IAnimCamManager@@H@Z
// FUNCTION: SHH 0x1048d460 ??$UninitializedCopy@PAUTCamAnim@IAnimCamManager@@PAU12@@opt@@YAXPAUTCamAnim@IAnimCamManager@@00@Z
// FUNCTION: SHH 0x1048d540 ??$MoveOpt@PAUTCamAnim@IAnimCamManager@@PAU12@@detail@opt@@YAXPAUTCamAnim@IAnimCamManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1048d630 ?CreateInstance@?$TScriptDefTemplate@UIAnimCamManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1048d7b0 ?GetTypeInfo@?$TScriptDefTemplate@UIAnimCamManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1048d7e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAnimCamManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1048d980 ??_G?$TScriptDefTemplate@UIAnimCamManager@@@@UAEPAXI@Z

// STUB: SHH 0x104899b0 ?Load@TCamAnim@IAnimCamManager@@QAEXXZ // Needs the original animated-camera playback or resource management call sequence.
// STUB: SHH 0x10489f50 ?Choose@IAnimCamManager@@UAEHABUTAnimatedCameraPotentialPathSet@@@Z // Needs the animation resource and camera path sampling call chain.
// STUB: SHH 0x1048aa50 ?OnSortItem@TSortPathsList@?6??Choose@IAnimCamManager@@UAEHABUTAnimatedCameraPotentialPathSet@@@Z@UAE_NAAPBUTAnimatedCameraPotentialPath@@1@Z // Needs the animation resource and camera path sampling call chain.
// STUB: SHH 0x1048aab0 ?PlayPath@IAnimCamManager@@UAE_NHHMM_NW4TINTERPTYPE@@HM@Z // Needs the original animated-camera playback or resource management call sequence.
// STUB: SHH 0x1048aca0 ?Play@IAnimCamManager@@UAEHABUTAnimatedCameraPotentialPathSet@@@Z // Needs the original animated-camera playback or resource management call sequence.
// STUB: SHH 0x1048ada0 ?PlayLast@IAnimCamManager@@UAEHXZ // Needs the original animated-camera playback or resource management call sequence.
// STUB: SHH 0x1048ae80 ?StopAll@IAnimCamManager@@UAEXXZ // Needs the original animated-camera playback or resource management call sequence.
int IAnimCamManager::WhatQuadIsAnimCamInAtTime(int cam, int path, float time) // FUNCTION: SHH 0x1048af70
{
	TMatrix4 outMtx;
	float dummy_fov = 0.0f;
	GetTimeData(cam, time, outMtx, dummy_fov, path);
	return VectorToQuadrant(outMtx.GetTranslation());
}
// STUB: SHH 0x1048afd0 ?GetTimeData@IAnimCamManager@@UAE_NHMAAUTMatrix4@@AAMH@Z // Needs the animation resource and camera path sampling call chain.
float IAnimCamManager::GetDuration(int cam) // FUNCTION: SHH 0x1048b210
{
	if (ValidHandle(cam))
		return TAnimationAPI::Anim_GetLength(m_camAnims[cam].GetHandle());
	return 0.0f;
}







































































































































































































































































































bool IAnimCamManager::IsPlaying() // FUNCTION: SHH 0x1048b2c0
{
	ICameraControlManager* pManager = TGO::GetCameraManager();
	ASSERT(pManager);

	TCamComAnimatedCamera* pCamera = rtti_cast<TCamComAnimatedCamera>(
		pManager->GetPrimaryCamera()->FindComponent(0x10));
	if (pCamera)
		return pCamera->IsPlaying();
	return false;
}
bool IAnimCamManager::IsObscured(int cam, int camAnimNdx, ICharacter* pCharacter, float obscureEpsilon, float rayLength) // FUNCTION: SHH 0x1048b330
{
	return GetTotalObscuredTime(cam, camAnimNdx, pCharacter, rayLength) >= obscureEpsilon;
}
// STUB: SHH 0x1048b380 ?GetTotalObscuredTime@IAnimCamManager@@QAEMHHPAUICharacter@@M@Z // Needs the animation resource and camera path sampling call chain.
int IAnimCamManager::VectorToQuadrant(const TVector& fromVec) // FUNCTION: SHH 0x1048bb50
{
	if (fromVec.x < 0.0)
	{
		if (fromVec.z > 0.0)
			return 0;
		else
			return 2;
	}
	else
	{
		if (fromVec.z > 0.0)
			return 1;
		else
			return 3;
	}
}
int IAnimCamManager::GetCurrentCameraQuadrant() // STUB: SHH 0x1048bbb0 // The matrix and vector temporaries occupy different frame slots in retail.
{
	TMatrix4 playerMtx(TGO::GetPlayer()->Mtx_GetWorld());
	playerMtx.rl.x = 0.0f;
	playerMtx.rl.y = 0.0f;
	playerMtx.rl.z = 0.0f;

	TMatrix4 mtx;
	Matrix4Inverse(&mtx, &playerMtx);

	return VectorToQuadrant(*mtx.Get_Matrix3() * (TGO::GetCamera()->Mtx_GetPosition() - TGO::GetPlayer()->Mtx_GetPosition()));
}
int IAnimCamManager::GetNumPaths(int cam) // FUNCTION: SHH 0x1048bca0
{
	return TAnimationAPI::Anim_GetNumCameraPaths(m_camAnims[cam].GetHandle());
}
void IAnimCamManager::SetLooping(bool bLooping) // FUNCTION: SHH 0x1048bd10
{
	TCamComAnimatedCamera::SetLooping(bLooping);
}
// STUB: SHH 0x1048c980 ??1TSortPathsList@?6??Choose@IAnimCamManager@@UAEHABUTAnimatedCameraPotentialPathSet@@@Z@QAE@XZ // Needs the animation resource and camera path sampling call chain.
// STUB: SHH 0x1048c9a0 ?OnSortItemImpl@?$TQuickSort@PBUTAnimatedCameraPotentialPath@@@@MAE_NPAE0@Z // Needs the original animated-camera playback or resource management call sequence.
