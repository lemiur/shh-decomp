#ifndef HAVOKSERIALIZATION_H
#define HAVOKSERIALIZATION_H

#include "HavokStream.h"
#include "../../Standard/StdDynArray.h"
#include "../../StdGlobal/StdGlobalResource.h"

struct TArchive;
struct TMeshBoundInfo;
class hkpMoppBvTreeShape;
class hkpMeshShape;
class hkpPhysicsSystem;
class hkaRagdollInstance;
class hkaSkeletonMapper;
class hkPackfileData;

namespace physics
{
	enum TResType
	{
		RES_SectorCollision,
		RES_HavokCollision,
		RES_Count
	};

	struct TCollisionDataBase
	{
		int m_eType;
		TCollisionDataBase() { m_eType = RES_Count; }
		virtual ~TCollisionDataBase() {} // FUNCTION: SHH 0x108b3960
	};

	struct TSectorCollisionData : public TCollisionDataBase
	{
		TArray<float> m_vertexBuffer;
		TArray<unsigned short> m_indexBuffer;
		hkpMoppBvTreeShape* m_moppShape;
		hkpMeshShape* m_pMeshShape;

		TSectorCollisionData();
		virtual ~TSectorCollisionData();
	};

	struct TMeshCollisionData : public TCollisionDataBase
	{
		TArray<hkpPhysicsSystem*> m_physicsSystems;
		hkaRagdollInstance* m_ragdollInstance;
		hkaSkeletonMapper* m_mapperAtoB;
		hkaSkeletonMapper* m_mapperBtoA;
		hkPackfileData* m_pPackfileData;
		char* m_pPhysicsData;

		TMeshCollisionData();
		virtual ~TMeshCollisionData();
	};

	struct TFaceContainer
	{
		struct TFace
		{
			TArray<TString> m_dMaterialNameList;
		};

		TArray<TFace> m_dFaceList;
	};

	struct TFileStreamReader : public hkStreamReader
	{
		TFileStreamReader(TArchive& archive);
		virtual hkBool isOk() const;
		virtual int read(void* buf, int bytes);
		virtual int skip(int bytes);
		virtual hkResult seek(int offset, SeekWhence whence);
		virtual int tell() const;
		virtual hkBool seekTellSupported() const;

	private:
		TArchive& m_archive;
	};

	namespace exporter
	{
		const char* GetErrorString();
		extern char errorString[];
		bool ExportMeshCollision(const TString& outputFilename, TMeshBoundInfo& collisionData);
	}

	namespace import
	{
		struct THavokDataLoader
		{
			static void Init();
			static TResource<void> Lock(const TString& filename, TResType type, unsigned int flags);
			static void Free(TResource<void>& data);
			static void Cleanup();

		private:
			static void* ResourceSerialize(TArchive& archive, int archiveLen, const TFileName& filename, void* extendedData);
			static void ResourceFree(void* data);
			enum EThreadContext { TC_Main, TC_Streaming, TC_Count };
			static TResType m_currentType[TC_Count];
		};

		TSectorCollisionData* ImportSceneSector(TArchive& a);
		TMeshCollisionData* ImportHavokCollision(TArchive& archive, int archiveLength);
		const TResource<TSectorCollisionData> ImportSceneSector(const TString& filepath);
		const TResource<TMeshCollisionData> ImportHavokCollision(const TString& filepath);
		void Init();
		void Cleanup();
		void Shutdown();
	}

	void ResetLoader();
}

#endif
