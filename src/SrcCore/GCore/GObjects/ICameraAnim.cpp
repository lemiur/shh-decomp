// ICameraAnim.cpp -- animation-driven camera playback
#include "XMLHeader.h"
#include "VariableOperationNames.h"
#include "AIDebugStateNames.h"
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
#include "SceneBoneAnimAPI.h"
#include "../../../Slayer/Engine/EAnimation/CineCameraNode.h"
#include "CameraTools.h"
#include "StdMathQuat.h"
#include "../GameConsoleDebugDisplays.h"
#include "GCharGrappling.h"
#include "GameCharState.h"
#include "../../GScriptCore/Scripting.h"
#include "StdQuickSort.h"
#include "CharScriptImplement.h"
#include "./PC/StdMathMatrix_pc.hpp"
bool IAnimCamManager::m_isCamLockedToCharAnimTimeScale = true;













// Returns the character whose position the camera animation is relative to: the one with the stored ID, or the
// player if no ID is set. Asserts if there is none.
ICharacter* TCameraPlaying::GetCharacterYouAreRelativeTo() const // FUNCTION: SHH 0x10489650
{
	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (m_relativeToCharacterID)
		pChar = rtti_cast<ICharacter>(TGO::GetObject(m_relativeToCharacterID, false));


	ASSERT(pChar);
	return pChar;
}


































































































INSTANCE_IMPLEMENT(IAnimCamManager, IEntity) // FUNCTION: SHH 0x104896d0 // FUNCTION: SHH 0x104896e0 // FUNCTION: SHH 0x104896f0 // FUNCTION: SHH 0x10489700 // FUNCTION: SHH 0x10489710





// Starts without any camera animations and marks itself as a singleton.
IAnimCamManager::IAnimCamManager() // FUNCTION: SHH 0x10489750
	: m_lastPathSet(0), m_lastPotentialPathToPlay(0)
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}

// Nothing to release: CleanupSingleton is empty, and the animations are dropped when a map unloads.
IAnimCamManager::~IAnimCamManager() // FUNCTION: SHH 0x104897e0
{
	CleanupSingleton();
}
// Does nothing; each animation is precached on request by PreCacheAnim.
void IAnimCamManager::PreCache() // FUNCTION: SHH 0x10489870
{}



// Adds nothing to the base class.
bool IAnimCamManager::Init() // FUNCTION: SHH 0x10489880
{
	return IEntity::Init();
}


// Does nothing.
void IAnimCamManager::CleanupSingleton() // FUNCTION: SHH 0x104898a0
{}

// When a map unloads, stops the animated camera and, if the level heap is in use, drops all animations.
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




// Precaches the animation file.
void IAnimCamManager::TCamAnim::PreCache() // FUNCTION: SHH 0x10489940
{
	IStandard->base.pIF->Res()->PreCache(m_filename, RESOURCETYPE_SKELETON_ANIM, 0);
}
// Loads the animation and locks it in memory. Warns if the file is corrupt, but still counts as loaded.
void IAnimCamManager::TCamAnim::Load() // FUNCTION: SHH 0x104899b0
{
	ASSERT(m_isLoaded == FALSE);
	IStandard->base.pIF->Res()->GetResource(m_animHandle, m_filename, RESOURCETYPE_SKELETON_ANIM);
	IStandard->base.pIF->Res()->Lock(m_animHandle.m_pResBase, 0);
	if (!m_animHandle.IsPtrValid())
	{
		Warning(WARNING_Cinematics, TString("Corrupt camera animation file %s", *m_filename));
	}
	m_isLoaded = true;
}

// Unlocks the animation and returns true if the level heap is in use; else does nothing and returns false.
bool IAnimCamManager::TCamAnim::Unload() // FUNCTION: SHH 0x10489bb0
{
	if (!Mem_IsInLevelHeap())
		return false;

	IStandard->base.pIF->Res()->Unlock(m_animHandle.m_pResBase, false, false);

	return true;
}
// Precaches a camera animation; returns false if the file does not exist.
bool IAnimCamManager::PreCacheAnim(const char* fileName) // FUNCTION: SHH 0x10489c00
{
	bool bRet = false;
	if (IStandard->base.pIF->Res()->QueryResourceExists(fileName, RESOURCETYPE_SKELETON_ANIM))
	{
		IStandard->base.pIF->Res()->PreCache(fileName, RESOURCETYPE_SKELETON_ANIM, 0);
		bRet = true;
	}
	return bRet;
}


// Loads a camera animation and returns its handle, or -1 if the file does not exist. Loading the same file
// again gives a second handle.
int IAnimCamManager::Load(const char* fileName) // FUNCTION: SHH 0x10489cd0
{
	int index = -1;

	bool bExists = IStandard->base.pIF->Res()->QueryResourceExists(fileName, RESOURCETYPE_SKELETON_ANIM);
	if (bExists)
	{
		index = m_camAnims.Length();
		m_camAnims.Add(TCamAnim(fileName));
		m_camAnims[m_camAnims.Length() - 1].Load();
	}
	else
	{
		Warning(WARNING_Scripting, TString("IAnimCamManager::Load: resource \"%s\" doesn't exist.", fileName));
	}
	return index;
}

// Returns the handle of a camera animation that is already loaded, or -1. Ignores case.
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

// Picks the path with the lowest priority number, at random among equals; it must have a clear view of the
// character if it asks for one. Returns its index in the set or -1; the least obscured path may be a fallback.
int IAnimCamManager::Choose(const TAnimatedCameraPotentialPathSet& pathSet) // FUNCTION: SHH 0x10489f50
{
	if (!ValidHandle(pathSet.GetAnimCamHandle()))
	{
		Warning(WARNING_Scripting, "Invalid animated camera handle when attempting to choose best camera path!");
		return -1;
	}

	const TAnimatedCameraPotentialPath* pPathsSorted[TAnimatedCameraPotentialPathSet::MAX_POTENTIAL_PATHS];
	for (int q = 0; q < TAnimatedCameraPotentialPathSet::MAX_POTENTIAL_PATHS; ++q)
	{
		pPathsSorted[q] = (q < pathSet.GetNumPotentialPaths()) ? &pathSet.GetPotentialPathConst(q) : 0;
	}

	struct TSortPathsList : public TQuickSort<const TAnimatedCameraPotentialPath*>
	{
		virtual bool OnSortItem(const TAnimatedCameraPotentialPath*& item1, const TAnimatedCameraPotentialPath*& item2) // FUNCTION: SHH 0x1048aa50
		{
			int pri1 = item1 ? item1->m_priority : 999999;
			int pri2 = item2 ? item2->m_priority : 999999;
			return pri1 < pri2;
		}
	};

	TSortPathsList().Sort(pPathsSorted, 0, TAnimatedCameraPotentialPathSet::MAX_POTENTIAL_PATHS - 1);



	for (int baseNdx = 0; baseNdx < TAnimatedCameraPotentialPathSet::MAX_POTENTIAL_PATHS;)
	{
		int numDupes = 0;
		int probeNdx = 0;
		bool keepGoing = true;
		while (keepGoing && (baseNdx + probeNdx) < TAnimatedCameraPotentialPathSet::MAX_POTENTIAL_PATHS)
		{
			if (!pPathsSorted[baseNdx + probeNdx])
				keepGoing = false;
			else if (pPathsSorted[baseNdx]->m_priority == pPathsSorted[baseNdx + probeNdx]->m_priority)
				++numDupes;
			else
				keepGoing = false;
			++probeNdx;
		}

		if (numDupes > 1)
		{
			for (int dupeNdx = 1; dupeNdx < numDupes; ++dupeNdx)
			{
				if (TGO::RandInt(numDupes) == 0)
				{
					const TAnimatedCameraPotentialPath* pSwap = pPathsSorted[baseNdx];
					pPathsSorted[baseNdx] = pPathsSorted[baseNdx + dupeNdx];
					pPathsSorted[baseNdx + dupeNdx] = pSwap;
				}
			}
		}

		baseNdx += numDupes;
		if (numDupes == 0)
			break;
	}















	{
		int ndx = 0;
		int startQuad = 0;
		int endQuad = 0;
		while (pPathsSorted[ndx])
		{
			startQuad = WhatQuadIsAnimCamInAtTime(pathSet.GetAnimCamHandle(), pPathsSorted[ndx]->m_pathNdx, 0.0f);
			endQuad = WhatQuadIsAnimCamInAtTime(pathSet.GetAnimCamHandle(), pPathsSorted[ndx]->m_pathNdx, GetDuration(pathSet.GetAnimCamHandle()));
			TConsoleDebugDisplayAnimatedCamera::SetAttempt(ndx, pPathsSorted[ndx]->m_pathNdx, pPathsSorted[ndx]->m_blendInSecs, pPathsSorted[ndx]->m_blendOutSecs, pPathsSorted[ndx]->m_bMoveWhileTweening, pPathsSorted[ndx]->m_interpType, startQuad, endQuad, ANIMCAM_RESULT_NOTATTEMPTED);
			++ndx;
		}


		TConsoleDebugDisplayAnimatedCamera::SetNumAttempts(ndx);
	}
	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(pathSet.GetRelativeToCharacterID(), false));

	if (!pChar)
		pChar = static_cast<ICharacter*>(TGO::GetPlayer());



	int thisSortedPathNdx = 0;
	bool gotIt = false;
	float leastObscuredTime = 999999.0f;
	int leastObscuredSortedPathNdx = -1;
	int chosenPath = -1;




	while (!gotIt && pPathsSorted[thisSortedPathNdx])
	{
		const TAnimatedCameraPotentialPath* pThisPath = pPathsSorted[thisSortedPathNdx];
		TConsoleDebugDisplayAnimatedCamera::SetCurAttempt(thisSortedPathNdx);

		if (pThisPath->m_pathNdx < GetNumPaths(pathSet.GetAnimCamHandle()))
		{



			float thisPathObscureTime = GetTotalObscuredTime(pathSet.GetAnimCamHandle(), pThisPath->m_pathNdx, pChar, pathSet.GetObscureCollisionRayLength());

			if (thisPathObscureTime < leastObscuredTime)
			{
				leastObscuredTime = thisPathObscureTime;
				leastObscuredSortedPathNdx = thisSortedPathNdx;
			}

			if (!pThisPath->m_checkCollision || thisPathObscureTime < 0.1f)
			{

				TConsoleDebugDisplayAnimatedCamera::SetAttempt(thisSortedPathNdx, pThisPath->m_pathNdx, pThisPath->m_blendInSecs, pThisPath->m_blendOutSecs, pThisPath->m_bMoveWhileTweening, pThisPath->m_interpType, -1, -1, ANIMCAM_RESULT_PLAYING);
				gotIt = true;
				chosenPath = pThisPath->m_origIndexInPotentialPathSet;
				break;
			}
			else
			{
				TConsoleDebugDisplayAnimatedCamera::SetAttempt(thisSortedPathNdx, pThisPath->m_pathNdx, pThisPath->m_blendInSecs, pThisPath->m_blendOutSecs, pThisPath->m_bMoveWhileTweening, pThisPath->m_interpType, -1, -1, ANIMCAM_RESULT_COLLIDED);
			}
		}
		else
		{
			Warning(WARNING_Scripting, "Out of range path index in animated camera!");
			TConsoleDebugDisplayAnimatedCamera::SetAttempt(thisSortedPathNdx, pThisPath->m_pathNdx, pThisPath->m_blendInSecs, pThisPath->m_blendOutSecs, pThisPath->m_bMoveWhileTweening, pThisPath->m_interpType, -1, -1, ANIMCAM_RESULT_OUTOFRANGE);
		}
		++thisSortedPathNdx;
	}
























	if (!gotIt && pathSet.IsChoosingLeastObscuredOK())
	{
		if (leastObscuredSortedPathNdx >= 0)
		{
			chosenPath = pPathsSorted[leastObscuredSortedPathNdx]->m_origIndexInPotentialPathSet;
		}
		else
		{
			ASSERT(FALSE);
			return 0;
		}
	}



	return chosenPath;
}





















// Plays one path of a camera animation on the primary camera, with a blend in and out in seconds. Returns false
// if that camera cannot play animations. The bMoveWhileTweening argument is ignored.
bool IAnimCamManager::PlayPath(int animCamHandle, int pathNdx, float blendIn, float blendOut, bool bMoveWhileTweening, TINTERPTYPE interpType, int relativeToCharacterID, float startAtTime) // FUNCTION: SHH 0x1048aab0
{
	TCameraPlaying newCam;
	newCam.m_camAnim = animCamHandle;
	newCam.m_animationHandle = m_camAnims[newCam.m_camAnim].GetHandle();
	newCam.m_path = pathNdx;
	newCam.m_relativeToCharacterID = relativeToCharacterID;
	newCam.m_interpType = interpType;
	newCam.m_totalDuration = GetDuration(newCam.m_camAnim);
	newCam.m_animStartAt = 0.0f;
	newCam.m_animEndAt = newCam.m_totalDuration;
	newCam.m_tweenInStartAt = 0.0f;
	newCam.m_tweenInEndAt = blendIn;
	newCam.m_tweenOutStartAt = newCam.m_totalDuration - blendOut;
	newCam.m_tweenOutEndAt = newCam.m_totalDuration;
	newCam.m_elapsedTime = startAtTime;
	ICameraControlManager* pManager = TGO::GetCameraManager();
	ASSERT(pManager);
	TCamComAnimatedCamera* pCamera = rtti_cast<TCamComAnimatedCamera>(pManager->GetPrimaryCamera()->FindComponent(0x10));
	if (pCamera)
	{
		pCamera->Play(newCam);
		return true;
	}
	else
	{
		Warning(WARNING_Scripting, "Attempting to play an animated camera when the active camera does not have an animated camera component.");
	}
	return false;
}











// Chooses the best path of the set and plays it. Returns the index of the path, or -1 if none is suitable.
// Remembers the choice for PlayLast.
int IAnimCamManager::Play(const TAnimatedCameraPotentialPathSet& pathSet) // FUNCTION: SHH 0x1048aca0
{
	m_lastPathSet = pathSet;
	int potentialPathToPlay = Choose(pathSet);
	if (potentialPathToPlay == -1)
		return -1;
	m_lastPotentialPathToPlay = potentialPathToPlay;
	const TAnimatedCameraPotentialPath& thePath = pathSet.GetPotentialPathConst(potentialPathToPlay);
	PlayPath(pathSet.GetAnimCamHandle(), thePath.m_pathNdx, thePath.m_blendInSecs, thePath.m_blendOutSecs, thePath.m_bMoveWhileTweening, thePath.m_interpType, pathSet.GetRelativeToCharacterID(), 0.0f);
	return potentialPathToPlay;
}
// Plays the path that was chosen last once more, without checking the view again. Returns its index.
int IAnimCamManager::PlayLast() // FUNCTION: SHH 0x1048ada0
{
	const TAnimatedCameraPotentialPath& path = m_lastPathSet.GetPotentialPathConst(m_lastPotentialPathToPlay);
	PlayPath(m_lastPathSet.GetAnimCamHandle(), path.m_pathNdx, path.m_blendInSecs, path.m_blendOutSecs, path.m_bMoveWhileTweening, path.m_interpType, m_lastPathSet.GetRelativeToCharacterID(), 0.0f);
	return m_lastPotentialPathToPlay;
}










// Stops the animated camera at once, without blending out. Warns if the primary camera cannot play animations.
void IAnimCamManager::StopAll() // FUNCTION: SHH 0x1048ae80
{
	ICameraControlManager* pManager = TGO::GetCameraManager();
	ASSERT(pManager);
	TCamComAnimatedCamera* pCamera = rtti_cast<TCamComAnimatedCamera>(pManager->GetPrimaryCamera()->FindComponent(0x10));
	if (pCamera)
		pCamera->Stop(false);
	else
		Warning(WARNING_Scripting, "Attempting to stop an animated camera when the active camera does not have an animated camera component.");
}
// Returns the quadrant (0 to 3) around the character in which the camera is at the given time.
int IAnimCamManager::WhatQuadIsAnimCamInAtTime(int cam, int path, float time) // FUNCTION: SHH 0x1048af70
{
	TMatrix4 outMtx;
	float dummy_fov = 0.0f;
	GetTimeData(cam, time, outMtx, dummy_fov, path);
	return VectorToQuadrant(outMtx.GetTranslation());
}
// Gets the camera's transform and field of view at a time on a path; false for an invalid handle or animation.
bool IAnimCamManager::GetTimeData(int cam, float time, TMatrix4& out, float& fov, int path) // FUNCTION: SHH 0x1048afd0
{
	if (ValidHandle(cam))
	{
		TCineCameraNode nodeData;
		if (TAnimationAPI::Anim_GetCameraData(m_camAnims[cam].GetHandle(), time, nodeData, path))
		{
			TQuat q(nodeData.rotation.x, nodeData.rotation.y, nodeData.rotation.z, nodeData.rotation.w);
			out = MMatrixFromQuat(q);
			out.rl = TVector(nodeData.translation);
			fov = ConvertFOV(nodeData.fov);
			return true;
		}
	}
	return false;
}
// Returns the length of a camera animation in seconds, or 0 for an invalid handle.
float IAnimCamManager::GetDuration(int cam) // FUNCTION: SHH 0x1048b210
{
	if (ValidHandle(cam))
		return TAnimationAPI::Anim_GetLength(m_camAnims[cam].GetHandle());
	return 0.0f;
}






















// Returns true while the primary camera plays a camera animation.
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



// Estimates for how many seconds of the path something blocks the line from the character's eyes to the camera.
// A grapple partner does not count as an obstacle. The rayLength argument is ignored.
float IAnimCamManager::GetTotalObscuredTime(int cam, int camAnimNdx, ICharacter* pCharacter, float rayLength) // FUNCTION: SHH 0x1048b380
{
	if (camAnimNdx > GetNumPaths(cam))
	{ ASSERTMSG(FALSE, "IAnimCamManager::GetTotalObscuredTime: out of range path.");
		return 1.0f;
	}
	IAnimCamManager* pAnimCam = static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton());
	float duration = pAnimCam->GetDuration(cam);
	float dt = 0.03f;
	float minMoveSq = 36.0f;
	float maxDt = 0.1f;
	TMatrix4 camMtx; camMtx.Identity();
	TMatrix4 lastCamMtx; lastCamMtx.Identity();
	float lastCheckTime = 0.0f;
	float dummy_time = 0.0f;
	TVector CharacterPosition = TGO::GetEyeLocation(pCharacter);
	TVector accumMove(0.0f, 0.0f, 0.0f);
	float totalObscured = 0.0f;
	TArray<IObject*> dIgnore;
	dIgnore.Add(pCharacter);
	if (pCharacter && pCharacter->pScriptData && pCharacter->pScriptData->m_grappleManager && pCharacter->pScriptData->m_grappleManager->IsGrappling())
		dIgnore.Add(pCharacter->pScriptData->m_grappleManager->GetPartner(0));
	for (float t = 0.0f; t < duration; t += dt)
	{
		float camFOV = 0.0f;
		TCamComAnimatedCamera::DoGetCameraModMatrix(dt, camMtx, camFOV, dummy_time, pCharacter, cam, camAnimNdx, t);
		accumMove += camMtx.rl - lastCamMtx.rl;
		if ((accumMove ^ accumMove) >= minMoveSq ||
			lastCamMtx == TMatrix4::IDENTITY ||
			(t - lastCheckTime) >= maxDt ||
			t >= duration - 0.1f)
		{
			accumMove.Set(0.0f, 0.0f, 0.0f);
			TMatrix4 ExtractedMotion(true);
			if (pCharacter && pCharacter->pState && pCharacter->pState->GetCurrentSequence() && pCharacter->pState->GetCurrentSequence()->GetAnim().IsPtrValid())
			{
				TAnimationAPI::Skel_GetOriginTransformForAnimInModelSpace(pCharacter->pState->GetCurrentSequence()->GetAnim(), t, ExtractedMotion, true);
			}
			TVector NewCharacterPosition = CharacterPosition;
			TAnimCamTraceCollPt& collPt = TConsoleDebugDisplayAnimatedCamera::GetNextTraceCollPt();
			collPt.m_CameraPosition = camMtx.rl;
			collPt.m_CharacterPosition = NewCharacterPosition;
			collPt.m_hasCollided = false;
			collPt.m_time = t;
			TCollision coll;
			IObject* pHitObject = 0;
			if (TGO::TestCollision_LineTrace(coll, NewCharacterPosition, camMtx.rl, 0.0f, 0x4000014, &pHitObject, &dIgnore))
			{
				collPt.m_hasCollided = true;
				totalObscured += dt;
			}
			lastCamMtx = camMtx;
			lastCheckTime = dt; // original quirk: stores dt instead of t
		}
	}
	return totalObscured;
}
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
int IAnimCamManager::GetCurrentCameraQuadrant() // FUNCTION: SHH 0x1048bbb0
{
	TMatrix4 playerMtx(TGO::GetPlayer()->Mtx_GetWorld());
	playerMtx.rl.x = 0.0f;
	playerMtx.rl.y = 0.0f;
	playerMtx.rl.z = 0.0f;

	TMatrix4 mtx;
	Matrix4Inverse(&mtx, &playerMtx);

	TVector camToPlayer = (*mtx.Get_Matrix3()) * (TGO::GetCamera()->Mtx_GetPosition() - TGO::GetPlayer()->Mtx_GetPosition());
	return VectorToQuadrant(camToPlayer);

}
int IAnimCamManager::GetNumPaths(int cam) // FUNCTION: SHH 0x1048bca0
{
	return TAnimationAPI::Anim_GetNumCameraPaths(m_camAnims[cam].GetHandle());
}
void IAnimCamManager::SetLooping(bool bLooping) // FUNCTION: SHH 0x1048bd10
{
	TCamComAnimatedCamera::SetLooping(bLooping);
}
// FUNCTION: SHH 0x1048c980 ??1TSortPathsList@?6??Choose@IAnimCamManager@@UAEHABUTAnimatedCameraPotentialPathSet@@@Z@QAE@XZ
// FUNCTION: SHH 0x1048c9a0 ?OnSortItemImpl@?$TQuickSort@PBUTAnimatedCameraPotentialPath@@@@MAE_NPAE0@Z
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
