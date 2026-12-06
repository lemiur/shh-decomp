#ifndef ICAMERAANIM_H
#define ICAMERAANIM_H

#include "../IInstancePtr.hpp"
#include "IEntity.h"
#include "../TCameraInterp.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "StdAssert.h"

struct ICharacter;
namespace HavokAnimationAPI { struct THavokAnimData; }

struct TAnimatedCameraPotentialPath
{
	TAnimatedCameraPotentialPath(int pri, int pathNdx, float blendInSecs, float blendOutSecs, bool bMoveWhileBlending, TINTERPTYPE interpType)
		: m_priority(pri), m_pathNdx(pathNdx), m_blendInSecs(blendInSecs), m_blendOutSecs(blendOutSecs),
		  m_bMoveWhileTweening(bMoveWhileBlending), m_checkCollision(true), m_origIndexInPotentialPathSet(0), m_interpType(interpType)
	{}
private:
	friend struct TAnimatedCameraPotentialPathSet;
	TAnimatedCameraPotentialPath()
		: m_priority(0), m_pathNdx(0), m_blendInSecs(0.0f), m_blendOutSecs(0.0f), m_bMoveWhileTweening(true)
	{}
public:
	~TAnimatedCameraPotentialPath() {}
	void SetCheckCollision(bool bValue) { m_checkCollision = bValue; }

	int m_priority;
	int m_pathNdx;
	float m_blendInSecs;
	float m_blendOutSecs;
	bool m_bMoveWhileTweening;
	bool m_checkCollision;
	int m_origIndexInPotentialPathSet;
	TINTERPTYPE m_interpType;
};

#ifndef GCORE_API
#ifdef GCORE_IMPORT
#define GCORE_API __declspec(dllimport)
#else
#define GCORE_API
#endif
#endif

struct TAnimatedCameraPotentialPathSet
{
	enum
{
		MAX_POTENTIAL_PATHS = 16,
	};
	TAnimatedCameraPotentialPathSet(int animCamHandle)
		: m_obscureCollisionRayLength(0.8f), m_choosingLeastObscuredEnabled(false),
		  m_relativeToCharacterID(0), m_animCamHandle(animCamHandle), m_numPotentialPaths(0)
	{}
	~TAnimatedCameraPotentialPathSet() {}
	GCORE_API void AddPotentialPath(const TAnimatedCameraPotentialPath& potentialPath);
	void RemoveAllPotentialPaths() { m_numPotentialPaths = 0; }
	int GetNumPotentialPaths() const { return m_numPotentialPaths; }
	void SetChooseLeastObscuredAsLastResort(bool);
	bool IsChoosingLeastObscuredOK() const { return m_choosingLeastObscuredEnabled; }
	void SetObscureCollisionRayLength(float);
	float GetObscureCollisionRayLength() const { return m_obscureCollisionRayLength; }
	int GetAnimCamHandle() const { return m_animCamHandle; }












	const TAnimatedCameraPotentialPath& GetPotentialPathConst(int ndx) const { ASSERT(ndx >= 0 && ndx < m_numPotentialPaths); return m_potentialPaths[ndx]; }
	TAnimatedCameraPotentialPath& GetPotentialPath(int ndx) { ASSERT(ndx >= 0 && ndx < m_numPotentialPaths); return m_potentialPaths[ndx]; }
	int GetRelativeToCharacterID() const { return m_relativeToCharacterID; }
	void SetRelativeToCharacterID(int charID) const { const_cast<TAnimatedCameraPotentialPathSet*>(this)->m_relativeToCharacterID = charID; }
protected:
	float m_obscureCollisionRayLength;
	bool m_choosingLeastObscuredEnabled;
	int m_relativeToCharacterID;
	int m_animCamHandle;
	int m_numPotentialPaths;
	TAnimatedCameraPotentialPath m_potentialPaths[MAX_POTENTIAL_PATHS];
};

struct TCameraPlaying
{
	TCameraPlaying() : m_camAnim(-1), m_path(0), m_totalDuration(0.0f), m_animStartAt(0.0f), m_animEndAt(0.0f), m_tweenInStartAt(0.0f), m_tweenInEndAt(0.0f), m_tweenOutStartAt(0.0f), m_tweenOutEndAt(0.0f), m_interpType(ITP_LINEAR), m_elapsedTime(0.0f), m_relativeToCharacterID(0), m_isRunning(false) {} // icameraanim.h:100
	ICharacter* GetCharacterYouAreRelativeTo() const;
	int m_camAnim;
	TResource<HavokAnimationAPI::THavokAnimData> m_animationHandle;
	int m_path;
	float m_totalDuration;
	float m_animStartAt;
	float m_animEndAt;
	float m_tweenInStartAt;
	float m_tweenInEndAt;
	float m_tweenOutStartAt;
	float m_tweenOutEndAt;
	TINTERPTYPE m_interpType;
	float m_elapsedTime;
	int m_relativeToCharacterID;
	bool m_isRunning;
};

struct IAnimCamManager : public IEntity
{
	INSTANCE_DECLARE(IAnimCamManager, IEntity, false)
	IAnimCamManager();
	virtual ~IAnimCamManager();
	virtual bool Init();
	virtual void CleanupSingleton();
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags);
	virtual int Load(const char* fileName);
	bool PreCacheAnim(const char* fileName);
	virtual int Play(const TAnimatedCameraPotentialPathSet& pathSet);
	virtual int PlayLast();
	virtual bool PlayPath(int animCamHandle, int pathNdx, float blendIn, float blendOut, bool bMoveWhileTweening, TINTERPTYPE interpType, int relativeToCharacterID, float startAtTime);
	virtual int Choose(const TAnimatedCameraPotentialPathSet& pathSet);
	virtual void StopAll();
	virtual bool GetTimeData(int cam, float time, TMatrix4& out, float& fov, int path);
	virtual float GetDuration(int cam);
	virtual bool IsPlaying();
	bool IsObscured(int cam, int camAnimNdx, ICharacter* pCharacter, float obscureEpsilon, float rayLength);
	float GetTotalObscuredTime(int cam, int camAnimNdx, ICharacter* pCharacter, float rayLength);
	int GetNumPaths(int cam);
	int WhatQuadIsAnimCamInAtTime(int cam, int path, float time);
	virtual void PreCache();
	int GetCameraIndex(const char* fileName);
	static int GetCurrentCameraQuadrant();
	static int VectorToQuadrant(const TVector& fromVec);
	static bool IsCamLockedToCharAnimTimeScale() { return m_isCamLockedToCharAnimTimeScale; }
	static void SetLockedToCharAnimTimeScale(bool bLocked) { m_isCamLockedToCharAnimTimeScale = bLocked; }
	const TAnimatedCameraPotentialPathSet& GetLastPathSet() const { return m_lastPathSet; }
	void SetLooping(bool bLooping);
protected:
	static bool m_isCamLockedToCharAnimTimeScale;
	TAnimatedCameraPotentialPathSet m_lastPathSet;
	int m_lastPotentialPathToPlay;
	struct TCamAnim
	{
		TCamAnim();
		TCamAnim(const TString& filename) : m_filename(filename), m_animHandle(), m_isLoaded(false) {}
		void PreCache();
		void Load();
		bool Unload();
		TResource<HavokAnimationAPI::THavokAnimData> GetHandle() const;
		const TString& GetFileName() const { return m_filename; }
	protected:
		TString m_filename;
		TResource<HavokAnimationAPI::THavokAnimData> m_animHandle;
		bool m_isLoaded;
	};
	TArray<IAnimCamManager::TCamAnim> m_camAnims;
	bool ValidHandle(int hnd) { return hnd >= 0 && hnd < m_camAnims.Length(); }
};






















inline TResource<HavokAnimationAPI::THavokAnimData> IAnimCamManager::TCamAnim::GetHandle() const { ASSERT(m_isLoaded); return m_animHandle; }

#endif
