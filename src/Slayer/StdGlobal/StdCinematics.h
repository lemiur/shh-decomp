#ifndef STDCINEMATICS_H
#define STDCINEMATICS_H

#include "../Standard/StdDynArray.h"
#include "../Standard/StdFileName.h"
#include "../Standard/StdMathQuat.h"
#include "../Standard/StdString.h"

template <class T> struct TResource;
namespace HavokAnimationAPI { struct THavokAnimData; }
struct TArchiveReadFile;
struct TFileDependency;

struct TAnimatedCinematicData
{
	TAnimatedCinematicData();
	~TAnimatedCinematicData();
	int ObjectCount() const { return m_dObject.Length(); }
	const char* ObjectName(int index) const { return m_dObject[index]->m_entityName.GetBufPtr(); }
	const char* ObjectDefaultMesh(int index) const;
	bool ObjectSkinned(int index) const;
	int GetShotCount() const { return m_dShot.Length(); }
	int GetShotIndex(float time) const;
	TString GetShotName(int index);
	float GetShotStartTime(int index) const { return m_dShot[index].m_startTime; }
	float GetShotEndTime(int index) const { return m_dShot[index].m_endTime; }
	bool ContainsCameraData() const { return m_pCamera != 0; }
	bool ValidCameraShot(int shot) const { return shot >= 0 && shot < m_pCamera->m_dAnimationData.Length(); }
	bool ValidObjectShot(int objectIndex, int shotIndex) const { if (objectIndex >= m_dObject.Length()) return false; return shotIndex < m_dObject[objectIndex]->m_dAnimationData.Length(); }
	TResource<HavokAnimationAPI::THavokAnimData>& GetCameraAnim(int shot) const { return m_pCamera->m_dAnimationData[shot]; }
	TResource<HavokAnimationAPI::THavokAnimData>& GetObjectAnim(int objectIndex, int shotIndex) const { return m_dObject[objectIndex]->m_dAnimationData[shotIndex]; }
	bool GetObjectShotStartingPos(int objectIndex, int shotIndex, TVector& position, TQuat& rotation);
	bool GetObjectShotStartingPos(int objectIndex, int shotIndex, TMatrix4& transform);
	bool IsObjectVisible(int index, float time) const;
	float Duration() const { return m_duration; }
	bool LoadAnims();
	void FreeAnims();
	int GetAnimSize() const;
	bool IsAnimationLoaded() const;
	static void* Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void Resource_Init(void* pData);
	static void Resource_Unload(void* pData);
	static void Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies);
	static int s_iLoadStack;

protected:
	void IntegrateSequentialShot(TAnimatedCinematicData* pNextShot);

	struct TShot
	{
		float m_startTime;
		float m_endTime;
	};

	struct TInitialTransform
	{
		TVector m_translation;
		TQuat m_rotation;
	};

	struct TCinematicObject
	{
		TString m_entityName;
		TString m_meshName;
		bool m_skinned;
		int m_boneCount;
		TArray<TString> m_dAnimationFilename;
		TArray<TResource<HavokAnimationAPI::THavokAnimData> > m_dAnimationData;
		TArray<TInitialTransform> m_dStartingTransform;

		bool LoadAnims();
		void FreeAnims();
		int GetAnimSize();
		~TCinematicObject();
	};

	TFileName m_filename;
	TString m_nameOfNextShot;
	TArray<TString> m_dShotNameList;
	float m_duration;
	TArray<TShot> m_dShot;
	TCinematicObject* m_pCamera;
	TArray<TCinematicObject*> m_dObject;
	bool m_IsAnimationLoaded;
};

#endif
