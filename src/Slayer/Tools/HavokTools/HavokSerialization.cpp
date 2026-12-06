#include "HavokSerialization.h"
#include "../../Standard/StdArchive.h"
#include "../../Standard/StdAssert.h"
#include "../../Standard/StdDynArray.hpp"
#include "../../Standard/StdMem_Track.h"
#include "../../Standard/StdSimple.h"
#include "../../StdGlobal/EGInterface.h"
#include "../../StdOS/StdThreading.h"
#include "../../../SrcCore/GCore/GObjects/GPhysicsData.h"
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

































































































































































































































































































































































































































































































































void physics::import::THavokDataLoader::Init() // FUNCTION: SHH 0x108b21a0
{
	for (unsigned short i = 0; i < TC_Count; ++i)
		m_currentType[i] = RES_Count;

	TResourceManager::RegisterAssetType(RESOURCETYPE_HAVOK_COLLISION, false, ResourceSerialize, 0, ResourceFree, 0, 0, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_HAVOK_DATA, false, ResourceSerialize, 0, ResourceFree, 0, 0, 0);
}


TResource<void> physics::import::THavokDataLoader::Lock(const TString& filename, TResType type, unsigned int flags) // STUB: SHH 0x108b2220 // The resource lock still differs in argument evaluation and resource-manager temporary layout.
{
	unsigned short iThreadContext = Threading_GetCurrentThreadIndex() != 0;
	m_currentType[iThreadContext] = type;
	TResource<void> resource;

	if (type != RES_HavokCollision)
	{
		TFileName filepath(filename, LOWERCASE);
		resource.m_pResBase = IStandard->base.pIF->Res()->GetResource(TIDString(filepath.GetFile(REMOVE_EXT)), RESOURCETYPE_HAVOK_COLLISION);
		IStandard->base.pIF->Res()->Lock(resource.m_pResBase, 0);
	}
	else
	{
		TFileName filepath(filename, LOWERCASE);
		resource.m_pResBase = IStandard->base.pIF->Res()->GetResource(TIDString(filepath.GetFile(REMOVE_EXT)), RESOURCETYPE_HAVOK_DATA);
		IStandard->base.pIF->Res()->Lock(resource.m_pResBase, 0);
	}
	return resource;
}
void physics::import::THavokDataLoader::Free(TResource<void>& data) // FUNCTION: SHH 0x108b23e0
{
	if (data.IsPtrValid())
		IStandard->base.pIF->Res()->Unlock(data.m_pResBase, false, false);
}


void physics::import::THavokDataLoader::Cleanup() // FUNCTION: SHH 0x108b2440
{
	for (unsigned short i = 0; i < TC_Count; ++i)
		m_currentType[i] = RES_Count;
}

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


const TResource<TSectorCollisionData> physics::import::ImportSceneSector(const TString& filepath) // FUNCTION: SHH 0x108b26b0
{
	return reinterpret_cast<const TResource<TSectorCollisionData>&>(THavokDataLoader::Lock(filepath, RES_SectorCollision, 0));
}

const TResource<TMeshCollisionData> physics::import::ImportHavokCollision(const TString& filepath) // FUNCTION: SHH 0x108b26e0
{
	return reinterpret_cast<const TResource<TMeshCollisionData>&>(THavokDataLoader::Lock(filepath, RES_HavokCollision, 0));
}

void physics::import::Init() // FUNCTION: SHH 0x108b2710
{
	THavokDataLoader::Init();
}

void physics::import::Cleanup() // FUNCTION: SHH 0x108b2720
{
	THavokDataLoader::Cleanup();
}

void physics::import::Shutdown() // FUNCTION: SHH 0x108b2730
{
}

































































TFileStreamReader::TFileStreamReader(TArchive& archive) : m_archive(archive) // FUNCTION: SHH 0x108b2900
{
}

hkBool TFileStreamReader::isOk() const // FUNCTION: SHH 0x108b2950
{
	return m_archive.IsReading();
}

int TFileStreamReader::read(void* buf, int bytes) // FUNCTION: SHH 0x108b2980
{
	m_archive.Serialize(buf, bytes);
	return bytes;
}

int TFileStreamReader::skip(int bytes) // FUNCTION: SHH 0x108b29b0
{
	int start = m_archive.Pos();
	m_archive.SeekPosition(bytes);
	return m_archive.Pos() - start;
}

int TFileStreamReader::tell() const // FUNCTION: SHH 0x108b2a10
{
	return m_archive.Pos();
}






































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

const char* physics::exporter::GetErrorString() // FUNCTION: SHH 0x108b08a0
{
	return errorString;
}

TSectorCollisionData::TSectorCollisionData() // FUNCTION: SHH 0x108b38b0
{
	m_moppShape = 0;
	m_pMeshShape = 0;
}

hkResult TFileStreamReader::seek(int offset, SeekWhence whence) // FUNCTION: SHH 0x108b3cc0
{
	return HK_FAILURE;
}

hkBool TFileStreamReader::seekTellSupported() const // FUNCTION: SHH 0x108b3ce0
{
	return false;
}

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
		FILE* m_file; // Descriptive name for the PC-only writer's stream.
	};
}

TFileStreamWriter::TFileStreamWriter(const TString& path) // FUNCTION: SHH 0x108b2740
{
	m_file = 0;
	m_file = fopen(*path, "wb");
}

TFileStreamWriter::~TFileStreamWriter() // STUB: SHH 0x108b27b0 // The writer destructor still emits a Havok stream-base call that retail inlines.
{
	if (m_file)
		fclose(m_file);
}

hkBool TFileStreamWriter::isOk() const // FUNCTION: SHH 0x108b27f0
{
	return m_file && !feof(m_file);
}

int TFileStreamWriter::write(const void* buf, int bytes) // FUNCTION: SHH 0x108b2840
{
	return fwrite(buf, bytes, 1, m_file);
}

void TFileStreamWriter::flush() // FUNCTION: SHH 0x108b2870
{
	fflush(m_file);
}

hkResult TFileStreamWriter::seek(int offset, SeekWhence whence) // FUNCTION: SHH 0x108b2890
{
	int origin = SEEK_CUR;
	if (whence == STREAM_SET)
		origin = SEEK_SET;
	else if (whence == STREAM_END)
		origin = SEEK_END;

	return static_cast<hkResult>(fseek(m_file, offset, origin) != 0);
}

int TFileStreamWriter::tell() const // FUNCTION: SHH 0x108b28e0
{
	return ftell(m_file);
}

hkBool TFileStreamWriter::seekTellSupported() const // FUNCTION: SHH 0x108b3bc0
{
	return true;
}


bool physics::exporter::ExportMeshCollision(const TString& outputFilename, TMeshBoundInfo& collisionData) // FUNCTION: SHH 0x108b08b0
{
	Warning(WARNING_MiscArt, "HCL collision for meshes is obsolete!");
	return false;
}

// STUB: SHH 0x108b03a0 ?CreateMeshShape@physics@@YAPAVhkpMeshShape@@ABU?$TArray@M@@ABU?$TArray@G@@PBUTMesh@TMeshBoundInfo@@PAUTFaceContainer@1@@Z // The mesh subpart layout and Havok material buffer ownership still need recovery.
// STUB: SHH 0x108b0940 ?ExportSceneSector@exporter@physics@@YA_NABUTString@@ABUTMesh@TMeshBoundInfo@@@Z // The sector archive writing and Havok MOPP ownership still need recovery.
// STUB: SHH 0x108b1430 ?ImportSceneSector@import@physics@@YAPAUTSectorCollisionData@2@AAUTArchive@@@Z // The sector archive format and Havok mesh reconstruction still need recovery.
// STUB: SHH 0x108b1c20 ?ImportHavokCollision@import@physics@@YAPAUTMeshCollisionData@2@AAUTArchive@@H@Z // The packfile import and native collision data ownership still need recovery.
// STUB: SHH 0x108b2a30 ??1TSectorCollisionData@physics@@UAE@XZ // The mesh subpart allocator and destruction order still need recovery.

// FUNCTION: SHH 0x108b3750 ?removeReference@hkReferencedObject@@QBEXXZ








// FUNCTION: SHH 0x108b37d0 ??_EhkBaseObject@@UAEPAXI@Z // The deleting destructor differs in the SDK base cleanup expansion.
// STUB: SHH 0x108b3810 ??_GhkReferencedObject@@UAEPAXI@Z // The deleting destructor differs in the SDK base cleanup expansion.
// STUB: SHH 0x108b3860 ??3hkReferencedObject@@SAXPAX@Z // The original helper and its emitting call site still need recovery.
// FUNCTION: SHH 0x108b3980 ??_ETCollisionDataBase@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x108b39c0 ??_ETSectorCollisionData@physics@@UAEPAXI@Z
// STUB: SHH 0x108b3a00 ??1TFileStreamReader@physics@@UAE@XZ // The constructor or destructor still needs its original class call site and compiler emission.
// STUB: SHH 0x108b3a30 ??1TFaceContainer@physics@@QAE@XZ // The constructor or destructor still needs its original class call site and compiler emission.
// STUB: SHH 0x108b3a50 ??1TFace@TFaceContainer@physics@@QAE@XZ // The constructor or destructor still needs its original class call site and compiler emission.
// FUNCTION: SHH 0x108b3b10 ?flush@hkStreamWriter@@UAEXXZ
// STUB: SHH 0x108b3b20 ??_EhkStreamWriter@@UAEPAXI@Z // The deleting destructor differs in the SDK base cleanup expansion.
// STUB: SHH 0x108b3b70 ??3hkStreamWriter@@SAXPAX@Z // The original helper and its emitting call site still need recovery.
// STUB: SHH 0x108b3be0 ??_ETFileStreamWriter@physics@@UAEPAXI@Z // The deleting destructor differs in the SDK base cleanup expansion.
// STUB: SHH 0x108b3c20 ??_EhkStreamReader@@UAEPAXI@Z // The deleting destructor differs in the SDK base cleanup expansion.
// STUB: SHH 0x108b3c70 ??3hkStreamReader@@SAXPAX@Z // The original helper and its emitting call site still need recovery.
// STUB: SHH 0x108b3d00 ??_GTFileStreamReader@physics@@UAEPAXI@Z // The deleting destructor differs in the SDK base cleanup expansion.
// FUNCTION: SHH 0x108b3d50 ??_GTMeshCollisionData@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x108b3d90 ??0?$TArray@M@@QAE@ABU0@@Z
template TArray<float>::TArray(const TArray<float>&);
// FUNCTION: SHH 0x108b3e60 ?SetLength@?$TArray@G@@QAEXHABG@Z
template void TArray<unsigned short>::SetLength(int, const unsigned short&);
// FUNCTION: SHH 0x108b3f70 ??0?$TArray@PAVhkpPhysicsSystem@@@@QAE@XZ
// FUNCTION: SHH 0x108b3ff0 ??1?$TArray@PAVhkpPhysicsSystem@@@@UAE@XZ
// FUNCTION: SHH 0x108b40e0 ?OnHeapSwitch@?$TArray@PAVhkpPhysicsSystem@@@@UAEXXZ
// FUNCTION: SHH 0x108b4120 ?OnHeapReset@?$TArray@PAVhkpPhysicsSystem@@@@UAEXXZ
// FUNCTION: SHH 0x108b41e0 ?Add@?$TArray@PAVhkpPhysicsSystem@@@@QAEHABQAVhkpPhysicsSystem@@@Z
template int TArray<hkpPhysicsSystem*>::Add(hkpPhysicsSystem* const&);
// FUNCTION: SHH 0x108b4340 ??1?$TArray@UTFace@TFaceContainer@physics@@@@UAE@XZ
template TArray<physics::TFaceContainer::TFace>::~TArray();
// FUNCTION: SHH 0x108b4440 ?OnHeapSwitch@?$TArray@UTFace@TFaceContainer@physics@@@@UAEXXZ
template void TArray<physics::TFaceContainer::TFace>::OnHeapSwitch();
// FUNCTION: SHH 0x108b4480 ?OnHeapReset@?$TArray@UTFace@TFaceContainer@physics@@@@UAEXXZ
template void TArray<physics::TFaceContainer::TFace>::OnHeapReset();
// FUNCTION: SHH 0x108b4550 ?SetLength@?$TArray@UTFace@TFaceContainer@physics@@@@QAEXHABUTFace@TFaceContainer@physics@@@Z
template void TArray<physics::TFaceContainer::TFace>::SetLength(int, const physics::TFaceContainer::TFace&);
// STUB: SHH 0x108b46a0 ??$Instantiate@VhkpMeshShape@@@operator_new@@YAPAVhkpMeshShape@@XZ // The Havok SDK declaration or inline allocation boundary still needs recovery.
// STUB: SHH 0x108b4760 ??3hkpMeshShape@@SAXPAX@Z // The original helper and its emitting call site still need recovery.
// STUB: SHH 0x108b47b0 ??$Instantiate@VhkpMoppBvTreeShape@@PAVhkpMeshShape@@PAVhkpMoppCode@@@operator_new@@YAPAVhkpMoppBvTreeShape@@AAPAVhkpMeshShape@@AAPAVhkpMoppCode@@@Z // The Havok SDK declaration or inline allocation boundary still needs recovery.
// STUB: SHH 0x108b4870 ??3hkpShape@@SAXPAX@Z // The original helper and its emitting call site still need recovery.
// FUNCTION: SHH 0x108b48c0 ??_E?$TArray@PAVhkpPhysicsSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108b4900 ??_G?$TArray@UTFace@TFaceContainer@physics@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108b4940 ?Add@?$TArray@M@@QAEXABU1@@Z
template void TArray<float>::Add(const TArray<float>&);
// FUNCTION: SHH 0x108b49d0 ?At@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QBEABUTFaceInformation@TMeshBoundInfo@@H@Z // Verify the const accessor and its assertion path.
template const TMeshBoundInfo::TFaceInformation& TArray<TMeshBoundInfo::TFaceInformation>::At(int) const;
// FUNCTION: SHH 0x108b4ac0 ?SetAllocLength@?$TArray@PAVhkpPhysicsSystem@@@@QAEXH@Z
template void TArray<hkpPhysicsSystem*>::SetAllocLength(int);
// FUNCTION: SHH 0x108b4c70 ?Expand@?$TArray@PAVhkpPhysicsSystem@@@@AAEXH@Z
template void TArray<hkpPhysicsSystem*>::Expand(int);
// FUNCTION: SHH 0x108b4d10 ?MoveToNewBuffer@?$TArray@PAVhkpPhysicsSystem@@@@AAEXXZ
template void TArray<hkpPhysicsSystem*>::MoveToNewBuffer();
// FUNCTION: SHH 0x108b4dc0 ?At@?$TArray@UTFace@TFaceContainer@physics@@@@QAEAAUTFace@TFaceContainer@physics@@H@Z
template physics::TFaceContainer::TFace& TArray<physics::TFaceContainer::TFace>::At(int);
// FUNCTION: SHH 0x108b4eb0 ?Erase@?$TArray@UTFace@TFaceContainer@physics@@@@QAEXPAUTFace@TFaceContainer@physics@@0@Z
template void TArray<physics::TFaceContainer::TFace>::Erase(physics::TFaceContainer::TFace*, physics::TFaceContainer::TFace*);
// FUNCTION: SHH 0x108b4f90 ?Expand@?$TArray@UTFace@TFaceContainer@physics@@@@AAEXH@Z
template void TArray<physics::TFaceContainer::TFace>::Expand(int);
// FUNCTION: SHH 0x108b5030 ??$Destroy@PAUTFace@TFaceContainer@physics@@@opt@@YAXPAUTFace@TFaceContainer@physics@@0@Z
template void opt::Destroy<physics::TFaceContainer::TFace*>(physics::TFaceContainer::TFace*, physics::TFaceContainer::TFace*);
// FUNCTION: SHH 0x108b5090 ??$Add@PBM@?$TArray@M@@QAEXPBM0@Z
template void TArray<float>::Add<const float*>(const float*, const float*);
// FUNCTION: SHH 0x108b50d0 ?Erase@?$TArray@PAVhkpPhysicsSystem@@@@QAEXPAPAVhkpPhysicsSystem@@0@Z
template void TArray<hkpPhysicsSystem*>::Erase(hkpPhysicsSystem**, hkpPhysicsSystem**);
// FUNCTION: SHH 0x108b51b0 ?Allocate@?$TArray@PAVhkpPhysicsSystem@@@@CAPAPAVhkpPhysicsSystem@@H@Z
template hkpPhysicsSystem** TArray<hkpPhysicsSystem*>::Allocate(int);
// FUNCTION: SHH 0x108b5200 ?SetAllocLength@?$TArray@UTFace@TFaceContainer@physics@@@@QAEXH@Z
template void TArray<physics::TFaceContainer::TFace>::SetAllocLength(int);
// FUNCTION: SHH 0x108b5370 ?Allocate@?$TArray@UTFace@TFaceContainer@physics@@@@CAPAUTFace@TFaceContainer@physics@@H@Z
template physics::TFaceContainer::TFace* TArray<physics::TFaceContainer::TFace>::Allocate(int);
// FUNCTION: SHH 0x108b53c0 ??$UninitializedCopy@PAUTFace@TFaceContainer@physics@@PAU123@@opt@@YAXPAUTFace@TFaceContainer@physics@@00@Z
template void opt::UninitializedCopy<physics::TFaceContainer::TFace*, physics::TFaceContainer::TFace*>(physics::TFaceContainer::TFace*, physics::TFaceContainer::TFace*, physics::TFaceContainer::TFace*);
// FUNCTION: SHH 0x108b5480 ??$MoveOpt@PAUTFace@TFaceContainer@physics@@PAU123@@detail@opt@@YAXPAUTFace@TFaceContainer@physics@@00U?$IsPODTag@$0A@@01@@Z
template void opt::detail::MoveOpt<physics::TFaceContainer::TFace*, physics::TFaceContainer::TFace*>(physics::TFaceContainer::TFace*, physics::TFaceContainer::TFace*, physics::TFaceContainer::TFace*, opt::detail::IsPODTag<false>);

void Error(const TErrorString& msg) // FUNCTION: SHH 0x108b3a70
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	IStandard->base.pError(msg.GetBuffer());
}
