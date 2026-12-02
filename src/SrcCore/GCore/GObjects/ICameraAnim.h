#ifndef ICAMERAANIM_H
#define ICAMERAANIM_H

#include "../IInstancePtr.hpp"
#include "IEntity.h"
#include "../TCameraInterp.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct ICharacter;
namespace HavokAnimationAPI { struct THavokAnimData; }


struct TAnimatedCameraPotentialPath
{
	TAnimatedCameraPotentialPath(int pri, int pathNdx, float blendInSecs, float blendOutSecs, bool bMoveWhileBlending, TINTERPTYPE interpType);
private:
	TAnimatedCameraPotentialPath();
public:
	~TAnimatedCameraPotentialPath();
	void SetCheckCollision(bool bValue);
	int m_priority; 
	int m_pathNdx; 
	float m_blendInSecs; 
	float m_blendOutSecs; 
	bool m_bMoveWhileTweening; 
	bool m_checkCollision; 
	int m_origIndexInPotentialPathSet; 
	TINTERPTYPE m_interpType; 
};

struct TAnimatedCameraPotentialPathSet
{
	enum {
		MAX_POTENTIAL_PATHS = 16,
	};
	TAnimatedCameraPotentialPathSet(int animCamHandle);
	~TAnimatedCameraPotentialPathSet();
	void AddPotentialPath(const TAnimatedCameraPotentialPath& potentialPath);
	void RemoveAllPotentialPaths();
	int GetNumPotentialPaths() const;
	void SetChooseLeastObscuredAsLastResort(bool);
	bool IsChoosingLeastObscuredOK() const;
	void SetObscureCollisionRayLength(float);
	float GetObscureCollisionRayLength() const;
	int GetAnimCamHandle() const;
	const TAnimatedCameraPotentialPath& GetPotentialPathConst(int ndx) const;
	TAnimatedCameraPotentialPath& GetPotentialPath(int ndx);
	int GetRelativeToCharacterID() const;
	void SetRelativeToCharacterID(int charID) const;
protected:
	float m_obscureCollisionRayLength; 
	bool m_choosingLeastObscuredEnabled; 
	int m_relativeToCharacterID; 
	int m_animCamHandle; 
	int m_numPotentialPaths; 
	TAnimatedCameraPotentialPath m_potentialPaths[16]; 
};

struct IAnimCamManager : public IEntity
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef IEntity Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const IAnimCamManager* CheckRTTI();
	static TScriptDef* GetClassScriptDef();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static IInstance* GetSingleton();
	virtual bool IsEditorType() const;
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
	const TAnimatedCameraPotentialPathSet& GetLastPathSet() const;
	void SetLooping(bool bLooping);
protected:
	static bool m_isCamLockedToCharAnimTimeScale;
	TAnimatedCameraPotentialPathSet m_lastPathSet; 
	int m_lastPotentialPathToPlay; 
	struct TCamAnim
	{
		TCamAnim();
		TCamAnim(const TString& filename);
		void PreCache();
		void Load();
		bool Unload();
		TResource<HavokAnimationAPI::THavokAnimData> GetHandle() const;
		const TString& GetFileName() const;
	protected:
		TString m_filename; 
		TResource<HavokAnimationAPI::THavokAnimData> m_animHandle; 
		bool m_isLoaded; 
	};
	TArray<IAnimCamManager::TCamAnim> m_camAnims; 
	bool ValidHandle(int hnd);
};

#endif
