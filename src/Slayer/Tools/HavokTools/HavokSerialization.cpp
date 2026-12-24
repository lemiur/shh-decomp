#include "HavokSerialization.h"
#include "XMLHeader.h"
#include "../../Standard/StdArchive.h"
#include "../../Standard/StdAssert.h"
#include "StdDynArray.hpp"
#include "../../Standard/StdMem_Track.h"
#include "../../Standard/StdSimple.h"
#include "../../StdGlobal/EGInterface.h"
#include "../../StdOS/StdThreading.h"
#include "../../../SrcCore/GCore/GObjects/GPhysicsData.h"
#include "../../../SrcCore/GHavokPhysics/HavokShapeClasses.h"
#include <stdio.h>
using namespace physics;
static const char* s_physClassNames[] =
{
	"Normal",
	"No Block Line Of Sight",
	"No Block Sight Block Bullet",
	"Block All Except Camera",
	"Block Character",
	"No Collision",
	"Block camera",
	"Block AI",
	"Block Player",
	0
};

static PHYSICS_CLASS s_physClasses[] =
{
	PHYSICS_CLASS_SCENE,
	PHYSICS_CLASS_PROJECTILEBLOCKER,
	PHYSICS_CLASS_PROJECTILEBLOCKER,
	PHYSICS_CLASS_ALL_CHARACTERS_INVISIBLE,
	PHYSICS_CLASS_ALL_CHARACTERS_SOLID,
	PHYSICS_CLASS_NONE,
	PHYSICS_CLASS_CAMERABLOCKER,
	PHYSICS_CLASS_AI_ONLY,
	PHYSICS_CLASS_PLAYER_ONLY
};

// GLOBAL: SHH 0x11aa5190
TResType physics::import::THavokDataLoader::m_currentType[TC_Count];

// GLOBAL: SHH 0x11aa5090
char physics::exporter::errorString[256];
#include "../../Standard/StdOperatorNew.h"
#include "SurfaceMaterial.h"
#include "../../StdGlobal/StdGlobalMeshProperties.h"
struct TPhysicsMeshMaterial : public hkpMeshMaterial { const TBaseProperty* m_pMaterial; };
inline void Error(const TErrorString& msg) { TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL)); IStandard->base.pError(msg.GetBuffer()); } // FUNCTION: SHH 0x108b3a70

// Returns the physics class for a class name from a face, or PHYSICS_CLASS_SCENE for any other name.
PHYSICS_CLASS GetPhysClassFromFaceString(const char* physClassStr) // FUNCTION: SHH 0x108b02d0
{
	int i = 0;
	while (s_physClassNames[i])
	{
		if (StrICmp(s_physClassNames[i], physClassStr) == 0)
			return s_physClasses[i];

		++i;
	}
	return PHYSICS_CLASS_SCENE;
}

// Returns the first special physics class among a face's material names, or else PHYSICS_CLASS_SCENE.
PHYSICS_CLASS GetPhysClassFromFaceList(const TArray<TString>& physClassList) // FUNCTION: SHH 0x108b0330
{
	for (int i = 0, num = physClassList.Length(); i < num; ++i)
	{
		PHYSICS_CLASS ePhysClass = GetPhysClassFromFaceString(physClassList[i].GetBufPtr());
		if (ePhysClass != PHYSICS_CLASS_SCENE)
			return ePhysClass;
	}

	return PHYSICS_CLASS_SCENE;
}


#include "HavokStandard.h"
enum { HCL_ID = 0x1b5f, NEW_HCL_ID = 0x1b60, FIX_HCL_ID = 0x1b61, LENGTH_OF_MATERIAL_BUFFER = 64 };
namespace physics
{
	struct TFileStreamWriter : public hkStreamWriter
	{
		TFileStreamWriter(const TString& path);
		virtual ~TFileStreamWriter();
		virtual hkBool isOk() const;
		virtual int write(const void* buf, int bytes);
		virtual void flush();
		virtual hkBool seekTellSupported() const;
		virtual hkResult seek(int offset, SeekWhence whence);
		virtual int tell() const;
	private:
		FILE* m_file;
	};
	namespace exporter { bool ExportSceneSector(const TString& outputFilename, const TMeshBoundInfo::TMesh& collisionData); }
}























































// Builds a Havok triangle mesh and gives every face its surface properties and its physics class. The faces
// come from pFaceContainer, or from pCollisionData when that is 0. The mesh keeps pointing to the two buffers,
// so they must outlive it.
namespace physics {
hkpMeshShape* CreateMeshShape(const TArray<float>& vertexBuffer, const TArray<unsigned short>& dIndexBuffer, const TMeshBoundInfo::TMesh* pCollisionData, TFaceContainer* pFaceContainer) // FUNCTION: SHH 0x108b03a0
{	ASSERT(pCollisionData || pFaceContainer);



	int NumberOfFaces = 0;
	if (!pFaceContainer)
		NumberOfFaces = pCollisionData->m_faces.Length();
	else
		NumberOfFaces = pFaceContainer->m_dFaceList.Length();
	TSurfaceEdgePropertyManager* pSurfaceManager = TSurfaceEdgePropertyManager::GetInstance();

	unsigned short* pMeshFaceIndices = new unsigned short[NumberOfFaces];






	TPhysicsMeshMaterial* pMeshFaceMaterialList = new TPhysicsMeshMaterial[NumberOfFaces];










	ASSERTMSG(NumberOfFaces < 0x0ffff, TString("WORLD COLLISION: The max number of surfaces for a collision mesh is %d, this mesh has %d. This will cause errors related to systems based on surface materials.", 0x0ffff, NumberOfFaces));


	static int s_debugFaceIndex = 2724;
	if (!pFaceContainer)
	{
		for (int i = 0, Count = NumberOfFaces; i < Count; ++i)
		{
			if (s_debugFaceIndex == i) { int pp = 0; }
			TPhysicsMeshMaterial& MeshFaceMaterial = pMeshFaceMaterialList[i];
			const TMeshBoundInfo::TFaceInformation& FaceInfo = pCollisionData->m_faces[i];
			if (FaceInfo.m_faceHvkMaterial.Length() > 1) { int DebugTemp = 0; }
			MeshFaceMaterial.m_pMaterial = pSurfaceManager->Find(FaceInfo.m_faceHvkMaterial[0]);
			MeshFaceMaterial.m_filterInfo = GetPhysClassFromFaceList(FaceInfo.m_faceHvkMaterial);
			pMeshFaceIndices[i] = (unsigned short)i;
		}
	}
	else
	{
		for (int i = 0, Count = NumberOfFaces; i < Count; ++i)
		{
			if (s_debugFaceIndex == i) { int pp = 0; }
			TPhysicsMeshMaterial& MeshFaceMaterial = pMeshFaceMaterialList[i];
			TFaceContainer::TFace& Face = pFaceContainer->m_dFaceList[i];
			if (Face.m_dMaterialNameList.Length() > 1) { int DebugTemp = 0; }
			MeshFaceMaterial.m_pMaterial = pSurfaceManager->Find(Face.m_dMaterialNameList[0]);
			MeshFaceMaterial.m_filterInfo = GetPhysClassFromFaceList(Face.m_dMaterialNameList);
			pMeshFaceIndices[i] = (unsigned short)i;
		}
	}






















































	hkpMeshShape::Subpart part;
	part.m_numTriangles = dIndexBuffer.Length() / 3;
	part.m_vertexBase = &vertexBuffer[0];
	part.m_vertexStriding = 12;
	part.m_numVertices = vertexBuffer.Length() / 3;
	part.m_indexBase = &dIndexBuffer[0];
	part.m_indexStriding = 6;
	part.m_stridingType = hkpMeshShape::INDICES_INT16;
	part.m_materialIndexBase = pMeshFaceIndices;
	part.m_materialIndexStriding = 2;
	part.m_materialIndexStridingType = hkpMeshShape::MATERIAL_INDICES_INT16;
	part.m_numMaterials = NumberOfFaces;
	part.m_materialBase = pMeshFaceMaterialList;
	part.m_materialStriding = 8;



	hkpMeshShape* pMeshShape = operator_new::Instantiate<hkpMeshShape>();
	hkDefaultTriangleDegeneracyTolerance = 0.001f;

	pMeshShape->addSubpart(part);
	return pMeshShape;
}
}
// Returns the reason why the last export failed to open its archive.
const char* physics::exporter::GetErrorString() // FUNCTION: SHH 0x108b08a0
{
	return errorString;
}
// Obsolete: only warns, writes nothing and returns false.
bool physics::exporter::ExportMeshCollision(const TString& outputFilename, TMeshBoundInfo& collisionData) // FUNCTION: SHH 0x108b08b0
{
	Warning(WARNING_MiscArt, "HCL collision for meshes is obsolete!");
	return false;
}



// Writes the collision of a scene sector to an .hcl file: vertices in meters, indexes, the MOPP search tree and
// the material names of each face. Returns false when there is no collision or the file can't be opened.
bool physics::exporter::ExportSceneSector(const TString& outputFilename, const TMeshBoundInfo::TMesh& collisionData) // FUNCTION: SHH 0x108b0940
{
	TString filename(outputFilename);
	filename.Path_ReplaceExtension(".hcl");
	if (collisionData.m_vertices.IsEmpty())
	{
		Log(TString("There is no collision. No collision will be exported"));
		return false;
	}
	TFileStreamWriter writer(filename);
	Log(TString("Exporting havok scene collision file: %s", *filename));
	{
		hkOArchive archive(&writer, false);
		if (!archive.isOk())
		{
			sprintf(errorString, "Failed to serialize scene collision file '%s' because archive could not be opened", *filename);
			return false;
		}
		TArray<float> vertexBuffer(collisionData.m_vertices);
		for (int i = 0; i < vertexBuffer.Length(); ++i)
		{
			float fVal = (float)((double)vertexBuffer[i] * INCH_TO_METER);
			vertexBuffer.At(i) = fVal;
		}
		Log(TString("Creating Mesh Shape"));
		hkpMeshShape* pMeshShape = CreateMeshShape(vertexBuffer, collisionData.m_indices, &collisionData, 0);
		pMeshShape->setRadius(0.005f);
		hkpMoppCompilerInput mci;
		hkpMoppCode* moppCode = hkpMoppUtility::buildCode(pMeshShape, mci);






		ASSERT(moppCode);
		Log(TString("Write out HCL_ID %i", FIX_HCL_ID));
		archive.write32(FIX_HCL_ID);
		archive.write32(vertexBuffer.Length());
		for (int i = 0; i < vertexBuffer.Length(); ++i)
			archive.writeFloat32(vertexBuffer[i]);
		archive.write32(collisionData.m_indices.Length());
		for (int i = 0; i < collisionData.m_indices.Length(); ++i)
			archive.write16u(collisionData.m_indices[i]);
		Log(TString("Writing MOPP"));
		hkpMoppCodeStreamer::writeMoppCodeToArchive(moppCode, archive);
		Log(TString("Writing Faces: %i", collisionData.m_faces.Length()));
		archive.write32(collisionData.m_faces.Length());
		for (int i = 0; i < collisionData.m_faces.Length(); ++i)
		{
			archive.write32(collisionData.m_faces[i].m_faceHvkMaterial.Length());
			for (int j = 0; j < collisionData.m_faces[i].m_faceHvkMaterial.Length(); ++j)
			{
				archive.write32(collisionData.m_faces[i].m_faceHvkMaterial[j].Length());
				archive.writeArrayGeneric(collisionData.m_faces[i].m_faceHvkMaterial[j].GetBufPtr(), 1, collisionData.m_faces[i].m_faceHvkMaterial[j].Length());
			}
		}
		pMeshShape->removeReference();
		moppCode->removeReference();
	}
	return true;
}

























// Reads the collision of a scene sector from an .hcl file and builds the Havok shapes for it. Files from an
// older exporter still load, with a warning; the oldest have no materials. Returns 0 when the archive can't be
// read, or else data that the caller must delete.
TSectorCollisionData* physics::import::ImportSceneSector(TArchive& a) // FUNCTION: SHH 0x108b1430
{	memory::TScopeMemTracker catScope("Havok Scene Collision", MEMORYGROUP_LEVEL_DESIGN);





	TSectorCollisionData* pSectorCollisionData = 0;
	TFileStreamReader reader(a);
	hkIArchive archive(&reader, false);
	if (archive.isOk()) { int id = archive.read32();
		ASSERTMSG(id == HCL_ID || id == NEW_HCL_ID || id == FIX_HCL_ID, TString("This does not appear to be a valid HCL file"));

		if (id != FIX_HCL_ID)

			Warning(WARNING_Programming, TString("Please re-export %s HCL file. For better collision export", a.GetName()));


		pSectorCollisionData = new TSectorCollisionData;
		pSectorCollisionData->m_eType = RES_SectorCollision;


		pSectorCollisionData->m_vertexBuffer.SetLength(archive.read32(), 0.0f);
		for (int i = 0; i < pSectorCollisionData->m_vertexBuffer.Length(); ++i)
			pSectorCollisionData->m_vertexBuffer[i] = archive.readFloat32();


		pSectorCollisionData->m_indexBuffer.SetLength(archive.read32(), 0);
		for (int i = 0; i < pSectorCollisionData->m_indexBuffer.Length(); ++i)
			pSectorCollisionData->m_indexBuffer[i] = archive.read16u();


		hkpMoppCode* pMoppCode = hkpMoppCodeStreamer::readMoppCodeFromArchive(archive);


		TFaceContainer m_FaceList;

		if (id == NEW_HCL_ID || id == FIX_HCL_ID)
		{
			int numFaces = archive.read32();
			m_FaceList.m_dFaceList.SetLength(numFaces, TFaceContainer::TFace());
			for (int i = 0; i < numFaces; ++i)
			{
				TFaceContainer::TFace& face = m_FaceList.m_dFaceList.At(i);

				int numMats = archive.read32();


				face.m_dMaterialNameList.SetLength(numMats, TString());
				for (int j = 0; j < numMats; ++j)
				{
					TString& materialName = face.m_dMaterialNameList.At(j);

					int sizeOfString = archive.read32();


					ASSERTMSG(sizeOfString < LENGTH_OF_MATERIAL_BUFFER, TString("The scene has a material name bigger than the internal buffer. Increase the size of this buffer."));

					char materialBuff[LENGTH_OF_MATERIAL_BUFFER] = "";
					archive.readArrayGeneric(materialBuff, 1, sizeOfString);
					materialName.Set(materialBuff);
				}
			}
		}


		hkpMeshShape* pMeshShape = CreateMeshShape(pSectorCollisionData->m_vertexBuffer, pSectorCollisionData->m_indexBuffer, 0, &m_FaceList);


		pMeshShape->setRadius(0.005f);
		pSectorCollisionData->m_moppShape = operator_new::Instantiate<hkpMoppBvTreeShape>(pMeshShape, pMoppCode);


		pMoppCode->removeReference();
		pSectorCollisionData->m_pMeshShape = pMeshShape;
		return pSectorCollisionData;
	} return 0; }

// Loads a model's physics systems, ragdoll and skeleton mappers from a Havok file. Returns 0 on failure.
TMeshCollisionData* physics::import::ImportHavokCollision(TArchive& archive, int archiveLength) // FUNCTION: SHH 0x108b1c20
{ memory::TScopeMemTracker catScope("Havok Prop Collision", MEMORYGROUP_LEVEL_DESIGN);


	char* pPhysicsData = new char[archiveLength];


	archive.Serialize(pPhysicsData, archiveLength);

	hkBinaryPackfileReader reader;
	reader.loadEntireFileInplace(pPhysicsData, archiveLength);

	if (hkVersionUtil::updateToCurrentVersion(reader, hkVersionRegistry::getInstance()) != HK_SUCCESS)
	{
		Error(TErrorString("Couldn't update version of Havok physics data %s.", archive.GetName()));
		return 0;
	}

	hkPackfileData* pPackfileData = reader.getPackfileData();
	pPackfileData->addReference();

	hkRootLevelContainer* container = static_cast<hkRootLevelContainer*>(reader.getContents(hkRootLevelContainerClass.getName()));
	if (!container)
	{
		Error(TErrorString("ERROR => failed to load physics asset from %s!", archive.GetName()));
		return 0;
	}



	hkpPhysicsData* physicsData = static_cast<hkpPhysicsData*>(container->findObjectByType("hkpPhysicsData"));






	hkaRagdollInstance* ragdollInstance = 0;
	hkaSkeletonMapper* mapperAtoB = 0;
	hkaSkeletonMapper* mapperBtoA = 0;

	ragdollInstance = static_cast<hkaRagdollInstance*>(container->findObjectByType("hkaRagdollInstance"));

	mapperAtoB = static_cast<hkaSkeletonMapper*>(container->findObjectByType("hkaSkeletonMapper"));
	mapperBtoA = static_cast<hkaSkeletonMapper*>(container->findObjectByType("hkaSkeletonMapper", mapperAtoB));

	if (ragdollInstance)
	{
		hkResult res = hkaRagdollUtils::reorderAndAlignForRagdoll(ragdollInstance->m_rigidBodies, ragdollInstance->m_constraints, false);
		if (res != HK_SUCCESS)
			Warning(WARNING_Programming, TString("Ragdoll constaints and rigid bodies could not be ordered correctly."));
	}
	TMeshCollisionData* collisionData = 0;
	ASSERTMSG(physicsData, TErrorString("Bad physics asset: %s contains no physics data", archive.GetName()));
	if (physicsData)
	{

		collisionData = new TMeshCollisionData();
		collisionData->m_eType = RES_HavokCollision;

		const int numSystems = physicsData->getPhysicsSystems().getSize();
		collisionData->m_physicsSystems.Reserve(numSystems);
		for (int i = 0; i < numSystems; ++i)
			collisionData->m_physicsSystems.Add(physicsData->getPhysicsSystems()[i]);
		if (ragdollInstance)
			collisionData->m_ragdollInstance = ragdollInstance;
		collisionData->m_mapperAtoB = mapperAtoB;
		collisionData->m_mapperBtoA = mapperBtoA;

		collisionData->m_pPhysicsData = pPhysicsData;
		collisionData->m_pPackfileData = pPackfileData;
	}
	return collisionData;
}



































// Registers this loader for both collision resource types, with no load in progress.
void physics::import::THavokDataLoader::Init() // FUNCTION: SHH 0x108b21a0
{
	for (unsigned short i = 0; i < TC_Count; ++i)
		m_currentType[i] = RES_Count;

	TResourceManager::RegisterAssetType(RESOURCETYPE_HAVOK_COLLISION, false, ResourceSerialize, 0, ResourceFree, 0, 0, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_HAVOK_DATA, false, ResourceSerialize, 0, ResourceFree, 0, 0, 0);
}

// Locks a collision file, loading it if needed. Notes the type; all but the main thread share one note.
TResource<void> physics::import::THavokDataLoader::Lock(const TString& filename, TResType type, unsigned int flags) // FUNCTION: SHH 0x108b2220
{
	unsigned short iThreadContext = Threading_GetCurrentThreadIndex() != 0;
	m_currentType[iThreadContext] = type;
	TResource<void> resource;

	if (type != RES_HavokCollision)
	{

		IStandard->base.pIF->pRes->GetResource(resource, filename, RESOURCETYPE_HAVOK_COLLISION);
		IStandard->base.pIF->Res()->Lock(resource.m_pResBase, 0);
	}
	else
	{

		IStandard->base.pIF->pRes->GetResource(resource, filename, RESOURCETYPE_HAVOK_DATA);
		IStandard->base.pIF->Res()->Lock(resource.m_pResBase, 0);
	}
	return resource;
}
void physics::import::THavokDataLoader::Free(TResource<void>& data) // FUNCTION: SHH 0x108b23e0
{
	if (data.IsPtrValid())
		IStandard->base.pIF->Res()->Unlock(data.m_pResBase, false, false);
}

// Clears the notes of the type being loaded: one for the main thread and one that all others share.
void physics::import::THavokDataLoader::Cleanup() // FUNCTION: SHH 0x108b2440
{
	for (unsigned short i = 0; i < TC_Count; ++i)
		m_currentType[i] = RES_Count;
}
// Loads sector or model collision, by the type Lock() noted for the main thread or for all the others.
void* physics::import::THavokDataLoader::ResourceSerialize(TArchive& archive, int archiveLen, const TFileName& filename, void* extendedData) // FUNCTION: SHH 0x108b2480
{
	void* pData = 0;
	unsigned short iThreadContext = Threading_GetCurrentThreadIndex() != 0;
	TResType currentType = m_currentType[iThreadContext];

	switch (currentType)
	{
	case RES_SectorCollision:
		pData = ImportSceneSector(archive);
		break;
	case RES_HavokCollision:
		pData = ImportHavokCollision(archive, archiveLen);
		break;
	}


	ASSERTMSG(pData != NULL, TString("Unknown sub resource type."));
	return pData;
}

// Deletes sector or model collision data. Data of an unknown type raises an assert.
void physics::import::THavokDataLoader::ResourceFree(void* data) // FUNCTION: SHH 0x108b25b0
{
	bool bDeleted = false;
	if (!data)
		return;

	TCollisionDataBase* pCollData = static_cast<TCollisionDataBase*>(data);
	switch (pCollData->m_eType)
	{
	case RES_SectorCollision:
		delete static_cast<TSectorCollisionData*>(data);
		bDeleted = true;
		break;
	case RES_HavokCollision:
		delete static_cast<TMeshCollisionData*>(data);
		bDeleted = true;
		break;
	}
	if (!bDeleted && data)
	{
		ASSERT(0);
		delete static_cast<TCollisionDataBase*>(data);
	}
}

// Returns the collision of a scene sector, locked in the resource system.
const TResource<TSectorCollisionData> physics::import::ImportSceneSector(const TString& filepath) // FUNCTION: SHH 0x108b26b0
{
	return reinterpret_cast<const TResource<TSectorCollisionData>&>(THavokDataLoader::Lock(filepath, RES_SectorCollision, 0));
}
// Returns the collision and ragdoll data of a model, locked in the resource system.
const TResource<TMeshCollisionData> physics::import::ImportHavokCollision(const TString& filepath) // FUNCTION: SHH 0x108b26e0
{
	return reinterpret_cast<const TResource<TMeshCollisionData>&>(THavokDataLoader::Lock(filepath, RES_HavokCollision, 0));
}
// Registers the collision loader with the resource system.
void physics::import::Init() // FUNCTION: SHH 0x108b2710
{
	THavokDataLoader::Init();
}
// Resets the collision loader. It does not free any loaded data.
void physics::import::Cleanup() // FUNCTION: SHH 0x108b2720
{
	THavokDataLoader::Cleanup();
}
// Does nothing.
void physics::import::Shutdown() // FUNCTION: SHH 0x108b2730
{
}
// Creates the file for writing. When that fails, isOk() returns false.
TFileStreamWriter::TFileStreamWriter(const TString& path) // FUNCTION: SHH 0x108b2740
{
	m_file = 0;
	m_file = fopen(*path, "wb");
}
// Closes the file, if it was opened.
TFileStreamWriter::~TFileStreamWriter() // FUNCTION: SHH 0x108b27b0
{
	if (m_file)
		fclose(m_file);
}
// Returns true when the file could be opened.
hkBool TFileStreamWriter::isOk() const // FUNCTION: SHH 0x108b27f0
{
	return m_file && !feof(m_file);
}
// Writes a block of bytes. Returns 1 on success or 0, not the number of bytes written.
int TFileStreamWriter::write(const void* buf, int bytes) // FUNCTION: SHH 0x108b2840
{
	return fwrite(buf, bytes, 1, m_file);
}
// Sends all buffered output to the file.
void TFileStreamWriter::flush() // FUNCTION: SHH 0x108b2870
{
	fflush(m_file);
}
// Moves the write position, counted from the start, from the current position or from the end.
hkResult TFileStreamWriter::seek(int offset, SeekWhence whence) // FUNCTION: SHH 0x108b2890
{
	int origin = SEEK_CUR;
	if (whence == STREAM_SET)
		origin = SEEK_SET;
	else if (whence == STREAM_END)
		origin = SEEK_END;

	return static_cast<hkResult>(fseek(m_file, offset, origin) != 0);
}
// Returns the write position in bytes from the start.
int TFileStreamWriter::tell() const // FUNCTION: SHH 0x108b28e0
{
	return ftell(m_file);
}





















// Lets Havok read from an engine archive. The archive must outlive the reader.
TFileStreamReader::TFileStreamReader(TArchive& archive) : m_archive(archive) // FUNCTION: SHH 0x108b2900
{
}
// Returns true when the archive was opened for reading. Reaching the end does not change that.
hkBool TFileStreamReader::isOk() const // FUNCTION: SHH 0x108b2950
{
	return m_archive.IsReading();
}
// Reads from the archive and always reports the full number of bytes as read.
int TFileStreamReader::read(void* buf, int bytes) // FUNCTION: SHH 0x108b2980
{
	m_archive.Serialize(buf, bytes);
	return bytes;
}
// Meant to skip bytes, but moves to that position counted from the start. Returns how far it moved.
int TFileStreamReader::skip(int bytes) // FUNCTION: SHH 0x108b29b0
{
	int start = m_archive.Pos();
	m_archive.SeekPosition(bytes);
	return m_archive.Pos() - start;
}
// Returns the read position in the archive.
int TFileStreamReader::tell() const // FUNCTION: SHH 0x108b2a10
{
	return m_archive.Pos();
}


// Releases the Havok shapes and frees the material arrays that CreateMeshShape() allocated for them.
TSectorCollisionData::~TSectorCollisionData() // FUNCTION: SHH 0x108b2a30
{
	if (m_moppShape)
	{
		m_moppShape->removeReference();
		m_moppShape = 0;
	}
	if (m_pMeshShape)
	{
		for (unsigned int i = 0; i < (unsigned int)m_pMeshShape->m_subparts.getSize(); ++i)
		{
			const hkpMeshShape::Subpart& subpart = m_pMeshShape->m_subparts[i];
			if (subpart.m_materialIndexBase)
			{
				void* pMatIdx = const_cast<void*>(subpart.m_materialIndexBase);
				Mem_Free(pMatIdx);
			}
			if (subpart.m_materialBase)
			{
				void* pMat = const_cast<void*>(static_cast<const void*>(subpart.m_materialBase));
				hkDeallocate(pMat);
			}
		}
		m_pMeshShape->removeReference();
		m_pMeshShape = 0;
	}
}







// Starts without any physics data; ImportHavokCollision() fills it in.
TMeshCollisionData::TMeshCollisionData() // FUNCTION: SHH 0x108b2b60
{
	m_ragdollInstance = 0;
	m_mapperAtoB = 0;
	m_mapperBtoA = 0;
	m_pPackfileData = 0;
	m_pPhysicsData = 0;
}
TMeshCollisionData::~TMeshCollisionData() // FUNCTION: SHH 0x108b2c00
{
	m_ragdollInstance = 0;
	m_mapperBtoA = 0;
	m_mapperAtoB = 0;
	if (m_pPackfileData)
	{
		m_pPackfileData->removeReference();
		m_pPackfileData = 0;
	}
	if (m_pPhysicsData)
	{
		delete[] m_pPhysicsData;
		m_pPhysicsData = 0;
	}
}
void physics::ResetLoader() // FUNCTION: SHH 0x108b2cc0
{
}





// Starts without shapes; ImportSceneSector() builds them.
inline TSectorCollisionData::TSectorCollisionData() // FUNCTION: SHH 0x108b38b0
{
	m_moppShape = 0;
	m_pMeshShape = 0;
}
// Always fails, because the reader does not support seeking.
inline hkResult TFileStreamReader::seek(int offset, SeekWhence whence) // FUNCTION: SHH 0x108b3cc0
{
	return HK_FAILURE;
}
// Tells Havok that this stream can only be read from front to back.
inline hkBool TFileStreamReader::seekTellSupported() const // FUNCTION: SHH 0x108b3ce0
{
	return false;
}





























































// Tells Havok that the write position of this file can be moved.
inline hkBool TFileStreamWriter::seekTellSupported() const // FUNCTION: SHH 0x108b3bc0
{
	return true;
}












// FUNCTION: SHH 0x108b3750 ?removeReference@hkReferencedObject@@QBEXXZ








// FUNCTION: SHH 0x108b37d0 ??_EhkBaseObject@@UAEPAXI@Z // The deleting destructor differs in the SDK base cleanup expansion.
// FUNCTION: SHH 0x108b3810 ??_GhkReferencedObject@@UAEPAXI@Z
// FUNCTION: SHH 0x108b3860 ??3hkReferencedObject@@SAXPAX@Z
// FUNCTION: SHH 0x108b3980 ??_ETCollisionDataBase@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x108b39c0 ??_ETSectorCollisionData@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x108b3a00 ??1TFileStreamReader@physics@@UAE@XZ
// FUNCTION: SHH 0x108b3a30 ??1TFaceContainer@physics@@QAE@XZ
// FUNCTION: SHH 0x108b3a50 ??1TFace@TFaceContainer@physics@@QAE@XZ
// FUNCTION: SHH 0x108b3b10 ?flush@hkStreamWriter@@UAEXXZ
// FUNCTION: SHH 0x108b3b20 ??_EhkStreamWriter@@UAEPAXI@Z
// FUNCTION: SHH 0x108b3b70 ??3hkStreamWriter@@SAXPAX@Z
// FUNCTION: SHH 0x108b3be0 ??_ETFileStreamWriter@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x108b3c20 ??_EhkStreamReader@@UAEPAXI@Z
// FUNCTION: SHH 0x108b3c70 ??3hkStreamReader@@SAXPAX@Z
// FUNCTION: SHH 0x108b3d00 ??_GTFileStreamReader@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x108b3d50 ??_GTMeshCollisionData@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x108b3d90 ??0?$TArray@M@@QAE@ABU0@@Z

// FUNCTION: SHH 0x108b3e60 ?SetLength@?$TArray@G@@QAEXHABG@Z

// FUNCTION: SHH 0x108b3f70 ??0?$TArray@PAVhkpPhysicsSystem@@@@QAE@XZ
// FUNCTION: SHH 0x108b3ff0 ??1?$TArray@PAVhkpPhysicsSystem@@@@UAE@XZ
// FUNCTION: SHH 0x108b40e0 ?OnHeapSwitch@?$TArray@PAVhkpPhysicsSystem@@@@UAEXXZ
// FUNCTION: SHH 0x108b4120 ?OnHeapReset@?$TArray@PAVhkpPhysicsSystem@@@@UAEXXZ
// FUNCTION: SHH 0x108b41e0 ?Add@?$TArray@PAVhkpPhysicsSystem@@@@QAEHABQAVhkpPhysicsSystem@@@Z

// FUNCTION: SHH 0x108b4340 ??1?$TArray@UTFace@TFaceContainer@physics@@@@UAE@XZ

// FUNCTION: SHH 0x108b4440 ?OnHeapSwitch@?$TArray@UTFace@TFaceContainer@physics@@@@UAEXXZ

// FUNCTION: SHH 0x108b4480 ?OnHeapReset@?$TArray@UTFace@TFaceContainer@physics@@@@UAEXXZ

// FUNCTION: SHH 0x108b4550 ?SetLength@?$TArray@UTFace@TFaceContainer@physics@@@@QAEXHABUTFace@TFaceContainer@physics@@@Z

// FUNCTION: SHH 0x108b46a0 ??$Instantiate@VhkpMeshShape@@@operator_new@@YAPAVhkpMeshShape@@XZ
// FUNCTION: SHH 0x108b4760 ??3hkpMeshShape@@SAXPAX@Z
// FUNCTION: SHH 0x108b47b0 ??$Instantiate@VhkpMoppBvTreeShape@@PAVhkpMeshShape@@PAVhkpMoppCode@@@operator_new@@YAPAVhkpMoppBvTreeShape@@AAPAVhkpMeshShape@@AAPAVhkpMoppCode@@@Z
// FUNCTION: SHH 0x108b4870 ??3hkpShape@@SAXPAX@Z
// FUNCTION: SHH 0x108b48c0 ??_E?$TArray@PAVhkpPhysicsSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108b4900 ??_G?$TArray@UTFace@TFaceContainer@physics@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108b4940 ?Add@?$TArray@M@@QAEXABU1@@Z

// FUNCTION: SHH 0x108b49d0 ?At@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QBEABUTFaceInformation@TMeshBoundInfo@@H@Z // Verify the const accessor and its assertion path.
// FUNCTION: SHH 0x108b4ac0 ?SetAllocLength@?$TArray@PAVhkpPhysicsSystem@@@@QAEXH@Z

// FUNCTION: SHH 0x108b4c70 ?Expand@?$TArray@PAVhkpPhysicsSystem@@@@AAEXH@Z

// FUNCTION: SHH 0x108b4d10 ?MoveToNewBuffer@?$TArray@PAVhkpPhysicsSystem@@@@AAEXXZ

// FUNCTION: SHH 0x108b4dc0 ?At@?$TArray@UTFace@TFaceContainer@physics@@@@QAEAAUTFace@TFaceContainer@physics@@H@Z
// FUNCTION: SHH 0x108b4eb0 ?Erase@?$TArray@UTFace@TFaceContainer@physics@@@@QAEXPAUTFace@TFaceContainer@physics@@0@Z

// FUNCTION: SHH 0x108b4f90 ?Expand@?$TArray@UTFace@TFaceContainer@physics@@@@AAEXH@Z

// FUNCTION: SHH 0x108b5030 ??$Destroy@PAUTFace@TFaceContainer@physics@@@opt@@YAXPAUTFace@TFaceContainer@physics@@0@Z

// FUNCTION: SHH 0x108b5090 ??$Add@PBM@?$TArray@M@@QAEXPBM0@Z

// FUNCTION: SHH 0x108b50d0 ?Erase@?$TArray@PAVhkpPhysicsSystem@@@@QAEXPAPAVhkpPhysicsSystem@@0@Z

// FUNCTION: SHH 0x108b51b0 ?Allocate@?$TArray@PAVhkpPhysicsSystem@@@@CAPAPAVhkpPhysicsSystem@@H@Z

// FUNCTION: SHH 0x108b5200 ?SetAllocLength@?$TArray@UTFace@TFaceContainer@physics@@@@QAEXH@Z

// FUNCTION: SHH 0x108b5370 ?Allocate@?$TArray@UTFace@TFaceContainer@physics@@@@CAPAUTFace@TFaceContainer@physics@@H@Z

// FUNCTION: SHH 0x108b53c0 ??$UninitializedCopy@PAUTFace@TFaceContainer@physics@@PAU123@@opt@@YAXPAUTFace@TFaceContainer@physics@@00@Z

// FUNCTION: SHH 0x108b5480 ??$MoveOpt@PAUTFace@TFaceContainer@physics@@PAU123@@detail@opt@@YAXPAUTFace@TFaceContainer@physics@@00U?$IsPODTag@$0A@@01@@Z



