#include "HavokSystem.h"
#include "HavokFactory.h"
#include "../../Standard/StdAssert.h"
#include "../../Standard/StdMem_Track.h"
#include "../../Standard/StdSimple.h"
#include <stdio.h>
#include "HavokStream.h"
// The log argument and its destruction share a source line at both sites. The macro name is inferred.
#define LOG_HAVOK_MESSAGE(buffer) { TErrorString output(buffer); Log(output); }

namespace physics
{
int g_nFinalPoolSizeMB;
void* g_pHavokStack = 0;
void* g_pHavokFixedMem = 0;
THavokMemoryManager* g_pHavokMemoryManager = 0;
hkFixedMemoryBlockServer* g_pHavokMemoryBlockServer = 0;
hkThreadMemory* g_pHavokThreadMemory = 0;
THavokMemoryListener* g_pHavokLowMemoryListener = 0;

enum { HAVOK_ALIGNMENT = 16, HAVOK_OUTPUT_BUFFER = 2048 };































// Allocates memory for Havok from the engine's allocator. Installed as hkSystemMalloc.
void* HavokSystemMallocOverride(int size, int align) // FUNCTION: SHH 0x108b5550
{
	void* p;
	p = __Mem_Allocate(size, align, __FILE__, __LINE__);
	return p;
}

// Returns Havok's memory to the engine's allocator; 0 is ignored. Installed as hkSystemFree.
void HavokSystemFreeOverride(void* p) // FUNCTION: SHH 0x108b5580
{
	if (p)
		Mem_Free(p);
}















































// Not supported: asserts and returns 0. Havok gets its memory through the chunk functions instead.
inline void* THavokMemoryManager::allocateRuntimeBlock(int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b6f50
{
	ASSERT(0);
	return 0;
}
// Asserts, because there can't be a runtime block to free.
inline void THavokMemoryManager::deallocateRuntimeBlock(void* p, int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b6fa0
{
	ASSERT(0);
}
// Asserts, because memory can't be reserved in advance.
inline void THavokMemoryManager::preAllocateRuntimeBlock(int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b6ff0
{
	ASSERT(0);
}
// Asserts, because the manager does not take memory from outside.
inline void THavokMemoryManager::provideRuntimeBlock(void* p, int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b7040
{
	ASSERT(0);
}
// Asserts, because the manager has no runtime blocks.
inline void THavokMemoryManager::freeRuntimeBlocks() // FUNCTION: SHH 0x108b7090
{
	ASSERT(0);
}
// Prints nothing.
inline void THavokMemoryManager::printStatistics(hkOstream* stream) // FUNCTION: SHH 0x108b70e0
{
}
// Does nothing: stats keeps the values it had, so Havok's memory use is never reported.
inline void THavokMemoryManager::calculateStatistics(hkMemoryStatistics& stats) // FUNCTION: SHH 0x108b70f0
{
}




// Allocates nblocks separate blocks of nbytes each, all aligned to 16 bytes.
inline void THavokMemoryManager::allocateChunkBatch(void** blocksOut, int nblocks, int nbytes) // FUNCTION: SHH 0x108b6e40
{
	for (int i = 0; i < nblocks; ++i)
		blocksOut[i] = HavokSystemMallocOverride(nbytes, HAVOK_ALIGNMENT);
}
inline void THavokMemoryManager::deallocateChunkBatch(void** blocks, int nblocks, int nbytes) // FUNCTION: SHH 0x108b6ea0
{
	for (int i = 0; i < nblocks; ++i) { void* p = blocks[i]; HavokSystemFreeOverride(p); }
}
inline void* THavokMemoryManager::allocateChunk(int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b6f00
{
	return HavokSystemMallocOverride(nbytes, HAVOK_ALIGNMENT);
}

// Returns one block to the engine's allocator.
inline void THavokMemoryManager::deallocateChunk(void* p, int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b6f30
{
	HavokSystemFreeOverride(p);
}






























// Does nothing.
void CheckMemoryHealth() // FUNCTION: SHH 0x108b55a0
{
}






// Logs a message from Havok with the prefix "HAVOK: ". str is the format, and vargs its only argument.
void HavokOutput(const char* str, void* vargs) // FUNCTION: SHH 0x108b55b0
{
	char buffer[HAVOK_OUTPUT_BUFFER];
	sprintf(buffer, "HAVOK: ");




	ASSERT(StrLen( buffer ) + StrLen( str ) < HAVOK_OUTPUT_BUFFER);
	sprintf(buffer + StrLen(buffer), str, vargs);
	LOG_HAVOK_MESSAGE(buffer)
}
// Has no effect, because the low memory listener that would keep the callback is never created.
void SetLowMemoryCallback(void (*callback)()) // FUNCTION: SHH 0x108b56b0
{
	if (g_pHavokLowMemoryListener)
		g_pHavokLowMemoryListener->m_pLowMemCallback = callback;
}
// Asks Havok to free its cached memory when a map is unloaded. No effect, as Havok is set to cache none.
void OnMapUnload() // FUNCTION: SHH 0x108b56d0
{
	if (g_pHavokThreadMemory)
		g_pHavokThreadMemory->releaseCachedMemory();
	if (g_pHavokMemoryManager)
		g_pHavokMemoryManager->optimize();
}





// Starts up Havok: sends its memory requests to the engine's allocator, gives the calling thread a stack area
// of 768 KB for Havok's calculations, and installs the engine's error handler. Disabling two message IDs there
// does not silence their warnings or errors. Aborts the game if Havok can't start.
void InitializeBaseSystem() // FUNCTION: SHH 0x108b5710
{
	Mem_PushCategory("Havok_System", MEMORYGROUP_PROGRAMMING);
	hkSystemMalloc = HavokSystemMallocOverride;
	hkSystemFree = HavokSystemFreeOverride;
	const float fMeg = 1024.0f * 1024.0f;
	const float fHardLimit = fMeg * 15.0;
	const float fCriticalLimit = fMeg * 1.0;

	g_pHavokMemoryManager = factory::InstantiateHavokClass<THavokMemoryManager>();
	int maxNumElemsOnFreeList = 0;
	g_pHavokThreadMemory = factory::InstantiateHavokClass<hkThreadMemory>(g_pHavokMemoryManager, maxNumElemsOnFreeList);
	if (hkBaseSystem::init(g_pHavokMemoryManager, g_pHavokThreadMemory, HavokOutput, 0) == HK_FAILURE)
		Abort("Havok hkBaseSystem::init failed.");
	g_pHavokMemoryManager->removeReference();
	enum { HAVOK_STACK_SIZE = 768 * 1024 };
	g_pHavokStack = hkThreadMemory::getInstancePtr()->alignedAllocate(HAVOK_ALIGNMENT, HAVOK_STACK_SIZE, HK_MEMORY_CLASS_BASE);
	hkThreadMemory::getInstancePtr()->setStackArea(g_pHavokStack, HAVOK_STACK_SIZE);
	hkError::replaceInstance(factory::InstantiateHavokClass<TErrorHandler>());
	hkError::getInstance().setEnabled(0x2a2cde91, false);
	hkError::getInstance().setEnabled(0x38f1276d, false);
	ClearAllocationMark();
	Mem_PopCategory("Havok_System");
}




























































// Always returns 0, because calculateStatistics() of the memory manager is empty.
unsigned int GetTotalMemInUse() // FUNCTION: SHH 0x108b5930
{
	if (g_pHavokMemoryManager)
	{
		hkMemoryStatistics stats;
		MemSet(&stats, 0, sizeof(stats));
		g_pHavokMemoryManager->calculateStatistics(stats);
		return stats.m_used;
	}
	return 0;
}
















// Fills in Havok's memory statistics and logs them if bLog is set. All numbers are 0, because
// calculateStatistics() of the memory manager is empty and there is no fixed memory pool.
void GetFixedMemoryStats(TPhysicsMemoryStats& memStats, bool bLog) // FUNCTION: SHH 0x108b5980
{
	if (g_pHavokMemoryManager)
	{
		hkMemoryStatistics stats;
		MemSet(&stats, 0, sizeof(stats));
		g_pHavokMemoryManager->calculateStatistics(stats);
		if (bLog)
			Log(TString((char*)"Used: %d, Free %d, Largest Block: %d", stats.m_used, stats.m_totalAvailable, stats.m_largestBlock));
		memStats.nNumCategories = 0;
		memStats.nUsedBytes = stats.m_used;
		memStats.nFreeBytes = stats.m_totalAvailable;
		memStats.nLargestBlockBytes = stats.m_largestBlock;
		memStats.nFixedMemSizeBytes = g_nFinalPoolSizeMB * 1024 * 1024;
		memStats.nFreeBytes = 0; // The PC path clears both availability statistics after logging them.
		memStats.nLargestBlockBytes = 0;
	}
}














































































// Shuts Havok down and frees its stack area and memory objects.
void ReleaseBaseSystem() // FUNCTION: SHH 0x108b5ac0
{
	hkThreadMemory::getInstancePtr()->setStackArea(0, 0);
	hkDeallocate(g_pHavokStack);
	g_pHavokThreadMemory->removeReference();
	hkBaseSystem::quit();

	delete g_pHavokMemoryBlockServer;
	delete g_pHavokLowMemoryListener;
	delete (char*)g_pHavokFixedMem;
	g_pHavokMemoryManager = 0;
	g_pHavokThreadMemory = 0;
	g_pHavokMemoryBlockServer = 0;
	g_pHavokLowMemoryListener = 0;
	g_pHavokFixedMem = 0;
	g_pHavokStack = 0;
}























// Shows a coordinate system as three arrows in Havok's debug display: the first axis red, the second green, the
// third blue.
void DebugDisplayCoordSystem(const hkMatrix3& coordsys, const hkVector4& pos) // FUNCTION: SHH 0x108b5bd0
{
	hkVector4 right, up, dir;
	coordsys.getCols(right, up, dir);
	hkDebugDisplay::getInstance().displayArrow(pos, right, 0xffff0000, 0);
	hkDebugDisplay::getInstance().displayArrow(pos, up, 0xff008000, 0);
	hkDebugDisplay::getInstance().displayArrow(pos, dir, 0xff0000ff, 0); }


// Logs a message from Havok's error handling. str is the format, and vargs its only argument.
void DebugOutput(const char* str, void* vargs) // FUNCTION: SHH 0x108b5c50
{
	char buffer[HAVOK_OUTPUT_BUFFER];
	sprintf(buffer, str, vargs);
	LOG_HAVOK_MESSAGE(buffer) }







// Does nothing; the mark is not stored.
void SetAllocationMark(int eMark) // FUNCTION: SHH 0x108b5ce0
{
}








// Does nothing, as there is never a mark to clear.
void ClearAllocationMark() // FUNCTION: SHH 0x108b5cf0
{
}















// Starts as Havok's default error handler, with DebugOutput() for its text.
TErrorHandler::TErrorHandler() : hkDefaultError(DebugOutput, 0) {} // FUNCTION: SHH 0x108b5d00

// Passes Havok messages on to the engine, even for a disabled ID: warnings are logged, asserts raise an engine
// assert and errors abort the game. The other kinds go to the default handler of Havok.
int TErrorHandler::message(hkError::Message msg, int id, const char* description, const char* file, int line) // FUNCTION: SHH 0x108b5d30
{
	char hexId[12];
	hkString::sprintf(hexId, "0x%x", id);
	TString output((char*)"%s(%d): [%s] %s", file, line, hexId, description);
	if (msg == hkError::MESSAGE_WARNING)
		Warning(WARNING_Programming, output);
	else if (msg == hkError::MESSAGE_ASSERT || msg == hkError::MESSAGE_ERROR)
	{
		if (msg == hkError::MESSAGE_ASSERT)
		{















			ASSERTMSG(FALSE, output);
		}
		else
			Abort(output);
		return 1;
	}
	else
		hkDefaultError::message(msg, id, description, file, line);
	return 0;
}
}

// FUNCTION: SHH 0x108b61c0 ?removeReference@hkMemory@@QAEXXZ
inline void hkMatrix3::getCols(hkVector4& r0, hkVector4& r1, hkVector4& r2) const // FUNCTION: SHH 0x108b6230
{
	r0 = getColumn(0);
	r1 = getColumn(1);
	r2 = getColumn(2);
}
// FUNCTION: SHH 0x108b6320 ??0hkDefaultError@@QAE@P6AXPBDPAX@Z1@Z





// FUNCTION: SHH 0x108b64e0 ?message@hkDefaultError@@UAEHW4Message@hkError@@HPBD1H@Z
// FUNCTION: SHH 0x108b6670 ?showMessage@hkDefaultError@@IAEXPBDH00HVhkBool@@@Z


// FUNCTION: SHH 0x108b6940 ??_EhkDefaultError@@UAEPAXI@Z
// FUNCTION: SHH 0x108b69f0 ??1hkError@@UAE@XZ
// FUNCTION: SHH 0x108b6a20 ??1?$hkPointerMap@HH@@QAE@XZ
// FUNCTION: SHH 0x108b6a40 ??_EhkError@@UAEPAXI@Z
// FUNCTION: SHH 0x108b6a90 ??_ETErrorHandler@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x108b6b40 ??3?$hkSingleton@VhkError@@@@SAXPAX@Z
// FUNCTION: SHH 0x108b6b90 ??_E?$hkSingleton@VhkError@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108b6be0 ?pushBack@?$hkArray@H@@QAEXABH@Z

// FUNCTION: SHH 0x108b6c50 ??$InstantiateHavokClass@UTHavokMemoryManager@physics@@@factory@physics@@YAPAUTHavokMemoryManager@1@XZ
// FUNCTION: SHH 0x108b6cf0 ??3hkMemory@@SAXPAX@Z
// FUNCTION: SHH 0x108b6d10 ?reservePagesFromSystemMemory@hkMemory@@UAEXH@Z
// FUNCTION: SHH 0x108b6d20 ?garbageCollect@hkMemory@@UAEXXZ
// FUNCTION: SHH 0x108b6d30 ?optimize@hkMemory@@UAEXXZ
// FUNCTION: SHH 0x108b6d40 ?releaseUnusedPagesToSystemMemory@hkMemory@@UAEXXZ
// FUNCTION: SHH 0x108b6d50 ?isDebugMemory@hkMemory@@UAE_NXZ
// FUNCTION: SHH 0x108b6d60 ?setMemoryHardLimit@hkMemory@@UAEXI@Z
// FUNCTION: SHH 0x108b6d70 ?getMemoryHardLimit@hkMemory@@UAEIXZ
// FUNCTION: SHH 0x108b6d80 ?setMemorySoftLimit@hkMemory@@UAEXI@Z
// FUNCTION: SHH 0x108b6d90 ?getMemorySoftLimit@hkMemory@@UAEIXZ
// FUNCTION: SHH 0x108b6da0 ?setLimitedMemoryListener@hkMemory@@UAEXPAVhkLimitedMemoryListener@@@Z
// FUNCTION: SHH 0x108b6db0 ?getLimitedMemoryListener@hkMemory@@UAEPAVhkLimitedMemoryListener@@XZ
// FUNCTION: SHH 0x108b6dc0 ?hasMemoryAvailable@hkMemory@@UAE?AVhkBool@@I@Z
// FUNCTION: SHH 0x108b6de0 ?findBaseAddress@hkMemory@@UAEPAXPAXH@Z
// FUNCTION: SHH 0x108b6e00 ?lockBlock@hkMemory@@UAEXPAX@Z
// FUNCTION: SHH 0x108b6e10 ?unlockBlock@hkMemory@@UAEXPAX@Z
// FUNCTION: SHH 0x108b6e20 ?walkMemory@hkMemory@@UAE?AW4hkResult@@P6AXPAXIVhkBool@@H0@Z0@Z
// FUNCTION: SHH 0x108b7100 ??_ETHavokMemoryManager@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x108b7140 ??$InstantiateHavokClass@VhkThreadMemory@@PAUTHavokMemoryManager@physics@@H@factory@physics@@YAPAVhkThreadMemory@@AAPAUTHavokMemoryManager@1@AAH@Z
// FUNCTION: SHH 0x108b71e0 ??3hkThreadMemory@@SAXPAX@Z
// FUNCTION: SHH 0x108b7200 ??$InstantiateHavokClass@UTErrorHandler@physics@@@factory@physics@@YAPAUTErrorHandler@1@XZ
// FUNCTION: SHH 0x108b72b0 ?releaseMemory@?$hkArray@H@@IAEXXZ

// Does nothing; hkDefaultError is the class that keeps track of sections.
inline void hkError::sectionBegin(int id, const char* sectionName) // FUNCTION: SHH 0x108b6410
{
}
// Does nothing, like sectionBegin().
inline void hkError::sectionEnd() // FUNCTION: SHH 0x108b6420
{
}
// Switches messages with this ID on or off.
inline void hkDefaultError::setEnabled(int id, hkBool enabled) // FUNCTION: SHH 0x108b6430
{
	if (enabled)
	{
		m_disabledAssertIds.remove(id);
	}
	else
	{
		m_disabledAssertIds.insert(id, 1);
	}
}
// Returns true unless messages with this ID were switched off.
inline hkBool hkDefaultError::isEnabled(int id) // FUNCTION: SHH 0x108b6480
{
	return m_disabledAssertIds.getWithDefault(id, 0) == 0;
}
// Switches all messages back on.
inline void hkDefaultError::enableAll() // FUNCTION: SHH 0x108b64c0
{
	m_disabledAssertIds.clear();
}
// Begins a section. Messages without an ID of their own get the ID of the section.
inline void hkDefaultError::sectionBegin(int id, const char* sectionName) // FUNCTION: SHH 0x108b68e0
{
	m_sectionIds.pushBack(id);
}
// Ends the section that was begun last.
inline void hkDefaultError::sectionEnd() // FUNCTION: SHH 0x108b6910
{
	m_sectionIds.popBack();
}

#include "HavokRegisteredClasses.h"

// GLOBAL: SHH 0x116a81c8
const char HK_KEYCODE[] = "CLIENT.XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"; // Havok licence keycode: a placeholder of the same length; retail's is not published.
// GLOBAL: SHH 0x116a8204
const unsigned int HK_KEYVALUE = 0; // Placeholder for the licence key value.

// GLOBAL: SHH 0x116a8208
const hkTypeInfo* const hkBuiltinTypeRegistry::StaticLinkedTypeInfos[] =
{
	&hkBaseObjectTypeInfo,
	&hkReferencedObjectTypeInfo,
	&hkBaseObjectTypeInfo,
	&hkReferencedObjectTypeInfo,
	&hkaDefaultAnimatedReferenceFrameTypeInfo,
	&hkaDeltaCompressedSkeletalAnimationTypeInfo,
	&hkaInterleavedSkeletalAnimationTypeInfo,
	&hkaSkeletonMapperTypeInfo,
	&hkaWaveletSkeletalAnimationTypeInfo,
	&hkpBoxShapeTypeInfo,
	&hkpBvShapeTypeInfo,
	&hkpCapsuleShapeTypeInfo,
	&hkpCollisionFilterListTypeInfo,
	&hkpConvexListShapeTypeInfo,
	&hkpConvexPieceMeshShapeTypeInfo,
	&hkpConvexTransformShapeTypeInfo,
	&hkpConvexTranslateShapeTypeInfo,
	&hkpConvexVerticesShapeTypeInfo,
	&hkpCylinderShapeTypeInfo,
	&hkpDefaultConvexListFilterTypeInfo,
	&hkpExtendedMeshShapeTypeInfo,
	&hkpFastMeshShapeTypeInfo,
	&hkpGroupFilterTypeInfo,
	&hkpListShapeTypeInfo,
	&hkpMeshShapeTypeInfo,
	&hkpMoppBvTreeShapeTypeInfo,
	&hkpMoppEmbeddedShapeTypeInfo,
	&hkpMultiRayShapeTypeInfo,
	&hkpMultiSphereShapeTypeInfo,
	&hkpNullCollisionFilterTypeInfo,
	&hkpPackedConvexVerticesShapeTypeInfo,
	&hkpPlaneShapeTypeInfo,
	&hkpRemoveTerminalsMoppModifierTypeInfo,
	&hkpSimpleMeshShapeTypeInfo,
	&hkpSingleShapeContainerTypeInfo,
	&hkpSphereShapeTypeInfo,
	&hkpStorageExtendedMeshShapeTypeInfo,
	&hkpStorageExtendedMeshShapeMeshSubpartStorageTypeInfo,
	&hkpStorageExtendedMeshShapeShapeSubpartStorageTypeInfo,
	&hkpStorageMeshShapeTypeInfo,
	&hkpStorageMeshShapeSubpartStorageTypeInfo,
	&hkpStorageSampledHeightFieldShapeTypeInfo,
	&hkpTransformShapeTypeInfo,
	&hkpTriSampledHeightFieldBvTreeShapeTypeInfo,
	&hkpTriSampledHeightFieldCollectionTypeInfo,
	&hkpTriangleShapeTypeInfo,
	&hkpAabbPhantomTypeInfo,
	&hkpBallAndSocketConstraintDataTypeInfo,
	&hkpBallSocketChainDataTypeInfo,
	&hkpBoxMotionTypeInfo,
	&hkpBreakableConstraintDataTypeInfo,
	&hkpCachingShapePhantomTypeInfo,
	&hkpCallbackConstraintMotorTypeInfo,
	&hkpCharacterMotionTypeInfo,
	&hkpConstraintChainInstanceTypeInfo,
	&hkpConstraintChainInstanceActionTypeInfo,
	&hkpConstraintInstanceTypeInfo,
	&hkpEntityTypeInfo,
	&hkpFakeRigidBodyDeactivatorTypeInfo,
	&hkpFixedRigidMotionTypeInfo,
	&hkpGenericConstraintDataTypeInfo,
	&hkpHingeConstraintDataTypeInfo,
	&hkpHingeLimitsDataTypeInfo,
	&hkpKeyframedRigidMotionTypeInfo,
	&hkpLimitedHingeConstraintDataTypeInfo,
	&hkpLinearParametricCurveTypeInfo,
	&hkpMalleableConstraintDataTypeInfo,
	&hkpMaxSizeMotionTypeInfo,
	&hkpPhysicsSystemTypeInfo,
	&hkpPointToPathConstraintDataTypeInfo,
	&hkpPointToPlaneConstraintDataTypeInfo,
	&hkpPositionConstraintMotorTypeInfo,
	&hkpPoweredChainDataTypeInfo,
	&hkpPrismaticConstraintDataTypeInfo,
	&hkpPulleyConstraintDataTypeInfo,
	&hkpRagdollConstraintDataTypeInfo,
	&hkpRagdollLimitsDataTypeInfo,
	&hkpRigidBodyTypeInfo,
	&hkpRotationalConstraintDataTypeInfo,
	&hkpSimpleShapePhantomTypeInfo,
	&hkpSimulationTypeInfo,
	&hkpSpatialRigidBodyDeactivatorTypeInfo,
	&hkpSphereMotionTypeInfo,
	&hkpSpringDamperConstraintMotorTypeInfo,
	&hkpStabilizedBoxMotionTypeInfo,
	&hkpStabilizedSphereMotionTypeInfo,
	&hkpStiffSpringChainDataTypeInfo,
	&hkpStiffSpringConstraintDataTypeInfo,
	&hkpThinBoxMotionTypeInfo,
	&hkpVelocityConstraintMotorTypeInfo,
	&hkpWheelConstraintDataTypeInfo,
	&hkpWorldTypeInfo,
	&hkpWorldCinfoTypeInfo,
	&hkpConvexPieceStreamDataTypeInfo,
	&hkpMoppCodeTypeInfo,
	&hkaRagdollInstanceTypeInfo,
	&hkpAngularDashpotActionTypeInfo,
	&hkpConstrainedSystemFilterTypeInfo,
	&hkpDashpotActionTypeInfo,
	&hkpDisableEntityCollisionFilterTypeInfo,
	&hkpGroupCollisionFilterTypeInfo,
	&hkpMotorActionTypeInfo,
	&hkpMouseSpringActionTypeInfo,
	&hkpPairwiseCollisionFilterTypeInfo,
	&hkpPhysicsDataTypeInfo,
	&hkpPhysicsSystemWithContactsTypeInfo,
	&hkpPoweredChainMapperTypeInfo,
	&hkpReorientActionTypeInfo,
	&hkpSerializedAgentNnEntryTypeInfo,
	&hkpSerializedDisplayMarkerTypeInfo,
	&hkpSerializedDisplayMarkerListTypeInfo,
	&hkpSerializedDisplayRbTransformsTypeInfo,
	&hkpSpringActionTypeInfo,
	&hkAabbTypeInfo,
	&hkAabbUint32TypeInfo,
	&hkBitFieldTypeInfo,
	&hkClassTypeInfo,
	&hkClassEnumTypeInfo,
	&hkClassEnumItemTypeInfo,
	&hkClassMemberTypeInfo,
	&hkContactPointTypeInfo,
	&hkContactPointMaterialTypeInfo,
	&hkCustomAttributesTypeInfo,
	&hkCustomAttributesAttributeTypeInfo,
	&hkMonitorStreamFrameInfoTypeInfo,
	&hkMonitorStreamStringMapTypeInfo,
	&hkMonitorStreamStringMapStringMapTypeInfo,
	&hkMotionStateTypeInfo,
	&hkMultiThreadCheckTypeInfo,
	&hkRangeInt32AttributeTypeInfo,
	&hkRangeRealAttributeTypeInfo,
	&hkSphereTypeInfo,
	&hkSweptTransformTypeInfo,
	&hkPackfileHeaderTypeInfo,
	&hkPackfileSectionHeaderTypeInfo,
	&hkRootLevelContainerTypeInfo,
	&hkRootLevelContainerNamedVariantTypeInfo,
	&hkAabbTypeInfo,
	&hkAabbUint32TypeInfo,
	&hkBitFieldTypeInfo,
	&hkClassTypeInfo,
	&hkClassEnumTypeInfo,
	&hkClassEnumItemTypeInfo,
	&hkClassMemberTypeInfo,
	&hkContactPointTypeInfo,
	&hkContactPointMaterialTypeInfo,
	&hkCustomAttributesTypeInfo,
	&hkCustomAttributesAttributeTypeInfo,
	&hkMonitorStreamFrameInfoTypeInfo,
	&hkMonitorStreamStringMapTypeInfo,
	&hkMonitorStreamStringMapStringMapTypeInfo,
	&hkMotionStateTypeInfo,
	&hkMultiThreadCheckTypeInfo,
	&hkRangeInt32AttributeTypeInfo,
	&hkRangeRealAttributeTypeInfo,
	&hkSphereTypeInfo,
	&hkSweptTransformTypeInfo,
	&hkPackfileHeaderTypeInfo,
	&hkPackfileSectionHeaderTypeInfo,
	&hkRootLevelContainerTypeInfo,
	&hkRootLevelContainerNamedVariantTypeInfo,
	&hkaAnimationBindingTypeInfo,
	&hkaAnimationContainerTypeInfo,
	&hkaAnnotationTrackTypeInfo,
	&hkaAnnotationTrackAnnotationTypeInfo,
	&hkaBoneTypeInfo,
	&hkaBoneAttachmentTypeInfo,
	&hkaDeltaCompressedSkeletalAnimationQuantizationFormatTypeInfo,
	&hkaMeshBindingTypeInfo,
	&hkaMeshBindingMappingTypeInfo,
	&hkaSkeletonTypeInfo,
	&hkaSkeletonMapperDataTypeInfo,
	&hkaSkeletonMapperDataChainMappingTypeInfo,
	&hkaSkeletonMapperDataSimpleMappingTypeInfo,
	&hkaWaveletSkeletalAnimationCompressionParamsTypeInfo,
	&hkaWaveletSkeletalAnimationQuantizationFormatTypeInfo,
	&hkxAnimatedFloatTypeInfo,
	&hkxAnimatedMatrixTypeInfo,
	&hkxAnimatedQuaternionTypeInfo,
	&hkxAnimatedVectorTypeInfo,
	&hkxAttributeTypeInfo,
	&hkxAttributeGroupTypeInfo,
	&hkxAttributeHolderTypeInfo,
	&hkxCameraTypeInfo,
	&hkxEdgeSelectionChannelTypeInfo,
	&hkxEnvironmentTypeInfo,
	&hkxEnvironmentVariableTypeInfo,
	&hkxIndexBufferTypeInfo,
	&hkxLightTypeInfo,
	&hkxMaterialTypeInfo,
	&hkxMaterialEffectTypeInfo,
	&hkxMaterialTextureStageTypeInfo,
	&hkxMeshTypeInfo,
	&hkxMeshSectionTypeInfo,
	&hkxMeshUserChannelInfoTypeInfo,
	&hkxNodeTypeInfo,
	&hkxNodeAnnotationDataTypeInfo,
	&hkxNodeSelectionSetTypeInfo,
	&hkxSceneTypeInfo,
	&hkxSkinBindingTypeInfo,
	&hkxSparselyAnimatedBoolTypeInfo,
	&hkxSparselyAnimatedEnumTypeInfo,
	&hkxSparselyAnimatedIntTypeInfo,
	&hkxSparselyAnimatedStringTypeInfo,
	&hkxSparselyAnimatedStringStringTypeTypeInfo,
	&hkxTextureFileTypeInfo,
	&hkxTextureInplaceTypeInfo,
	&hkxTriangleSelectionChannelTypeInfo,
	&hkxVertexBufferTypeInfo,
	&hkxVertexFloatDataChannelTypeInfo,
	&hkxVertexFormatTypeInfo,
	&hkxVertexIntDataChannelTypeInfo,
	&hkxVertexP4N4C1T2TypeInfo,
	&hkxVertexP4N4T4B4C1T2TypeInfo,
	&hkxVertexP4N4T4B4W4I4C1Q2TypeInfo,
	&hkxVertexP4N4T4B4W4I4Q4TypeInfo,
	&hkxVertexP4N4W4I4C1Q2TypeInfo,
	&hkxVertexSelectionChannelTypeInfo,
	&hkxVertexVectorDataChannelTypeInfo,
	&hkpCdBodyTypeInfo,
	&hkpCollidableTypeInfo,
	&hkpCollidableBoundingVolumeDataTypeInfo,
	&hkpConvexVerticesShapeFourVectorsTypeInfo,
	&hkpExtendedMeshShapeShapesSubpartTypeInfo,
	&hkpExtendedMeshShapeSubpartTypeInfo,
	&hkpExtendedMeshShapeTrianglesSubpartTypeInfo,
	&hkpListShapeChildInfoTypeInfo,
	&hkpMeshMaterialTypeInfo,
	&hkpMeshShapeSubpartTypeInfo,
	&hkpMultiRayShapeRayTypeInfo,
	&hkpPackedConvexVerticesShapeFourVectorsTypeInfo,
	&hkpPackedConvexVerticesShapeVector4IntWTypeInfo,
	&hkpShapeRayCastInputTypeInfo,
	&hkpSimpleMeshShapeTriangleTypeInfo,
	&hkpTypedBroadPhaseHandleTypeInfo,
	&hkpWeldingUtilityTypeInfo,
	&hkpBallAndSocketConstraintDataAtomsTypeInfo,
	&hkpBallSocketChainDataConstraintInfoTypeInfo,
	&hkpEntityExtendedListenersTypeInfo,
	&hkpEntitySmallArraySerializeOverrideTypeTypeInfo,
	&hkpEntitySpuCollisionCallbackTypeInfo,
	&hkpGenericConstraintDataSchemeTypeInfo,
	&hkpGenericConstraintDataSchemeConstraintInfoTypeInfo,
	&hkpHingeConstraintDataAtomsTypeInfo,
	&hkpHingeLimitsDataAtomsTypeInfo,
	&hkpLimitedHingeConstraintDataAtomsTypeInfo,
	&hkpMaterialTypeInfo,
	&hkpPointToPlaneConstraintDataAtomsTypeInfo,
	&hkpPoweredChainDataConstraintInfoTypeInfo,
	&hkpPrismaticConstraintDataAtomsTypeInfo,
	&hkpPropertyTypeInfo,
	&hkpPropertyValueTypeInfo,
	&hkpPulleyConstraintDataAtomsTypeInfo,
	&hkpRagdollConstraintDataAtomsTypeInfo,
	&hkpRagdollLimitsDataAtomsTypeInfo,
	&hkpRotationalConstraintDataAtomsTypeInfo,
	&hkpSimpleShapePhantomCollisionDetailTypeInfo,
	&hkpSpatialRigidBodyDeactivatorSampleTypeInfo,
	&hkpStiffSpringChainDataConstraintInfoTypeInfo,
	&hkpStiffSpringConstraintDataAtomsTypeInfo,
	&hkpWheelConstraintDataAtomsTypeInfo,
	&hkp2dAngConstraintAtomTypeInfo,
	&hkpAngConstraintAtomTypeInfo,
	&hkpAngFrictionConstraintAtomTypeInfo,
	&hkpAngLimitConstraintAtomTypeInfo,
	&hkpAngMotorConstraintAtomTypeInfo,
	&hkpBallSocketConstraintAtomTypeInfo,
	&hkpBridgeAtomsTypeInfo,
	&hkpBridgeConstraintAtomTypeInfo,
	&hkpConeLimitConstraintAtomTypeInfo,
	&hkpConstraintAtomTypeInfo,
	&hkpLinConstraintAtomTypeInfo,
	&hkpLinFrictionConstraintAtomTypeInfo,
	&hkpLinLimitConstraintAtomTypeInfo,
	&hkpLinMotorConstraintAtomTypeInfo,
	&hkpLinSoftConstraintAtomTypeInfo,
	&hkpMassChangerModifierConstraintAtomTypeInfo,
	&hkpModifierConstraintAtomTypeInfo,
	&hkpMovingSurfaceModifierConstraintAtomTypeInfo,
	&hkpOverwritePivotConstraintAtomTypeInfo,
	&hkpPulleyConstraintAtomTypeInfo,
	&hkpRagdollMotorConstraintAtomTypeInfo,
	&hkpSetLocalRotationsConstraintAtomTypeInfo,
	&hkpSetLocalTransformsConstraintAtomTypeInfo,
	&hkpSetLocalTranslationsConstraintAtomTypeInfo,
	&hkpSimpleContactConstraintAtomTypeInfo,
	&hkpSimpleContactConstraintDataInfoTypeInfo,
	&hkpSoftContactModifierConstraintAtomTypeInfo,
	&hkpStiffSpringConstraintAtomTypeInfo,
	&hkpTwistLimitConstraintAtomTypeInfo,
	&hkpViscousSurfaceModifierConstraintAtomTypeInfo,
	&hkpAgent1nSectorTypeInfo,
	&hkpBroadPhaseHandleTypeInfo,
	&hkpLinkedCollidableTypeInfo,
	&hkpMoppCodeCodeInfoTypeInfo,
	&hkpMoppCodeReindexedTerminalTypeInfo,
	&hkaKeyFrameHierarchyUtilityTypeInfo,
	&hkaKeyFrameHierarchyUtilityControlDataTypeInfo,
	&hkxAnimatedFloatTypeInfo,
	&hkxAnimatedMatrixTypeInfo,
	&hkxAnimatedQuaternionTypeInfo,
	&hkxAnimatedVectorTypeInfo,
	&hkxAttributeTypeInfo,
	&hkxAttributeGroupTypeInfo,
	&hkxAttributeHolderTypeInfo,
	&hkxCameraTypeInfo,
	&hkxEdgeSelectionChannelTypeInfo,
	&hkxEnvironmentTypeInfo,
	&hkxEnvironmentVariableTypeInfo,
	&hkxIndexBufferTypeInfo,
	&hkxLightTypeInfo,
	&hkxMaterialTypeInfo,
	&hkxMaterialEffectTypeInfo,
	&hkxMaterialTextureStageTypeInfo,
	&hkxMeshTypeInfo,
	&hkxMeshSectionTypeInfo,
	&hkxMeshUserChannelInfoTypeInfo,
	&hkxNodeTypeInfo,
	&hkxNodeAnnotationDataTypeInfo,
	&hkxNodeSelectionSetTypeInfo,
	&hkxSceneTypeInfo,
	&hkxSkinBindingTypeInfo,
	&hkxSparselyAnimatedBoolTypeInfo,
	&hkxSparselyAnimatedEnumTypeInfo,
	&hkxSparselyAnimatedIntTypeInfo,
	&hkxSparselyAnimatedStringTypeInfo,
	&hkxSparselyAnimatedStringStringTypeTypeInfo,
	&hkxTextureFileTypeInfo,
	&hkxTextureInplaceTypeInfo,
	&hkxTriangleSelectionChannelTypeInfo,
	&hkxVertexBufferTypeInfo,
	&hkxVertexFloatDataChannelTypeInfo,
	&hkxVertexFormatTypeInfo,
	&hkxVertexIntDataChannelTypeInfo,
	&hkxVertexP4N4C1T2TypeInfo,
	&hkxVertexP4N4T4B4C1T2TypeInfo,
	&hkxVertexP4N4T4B4W4I4C1Q2TypeInfo,
	&hkxVertexP4N4T4B4W4I4Q4TypeInfo,
	&hkxVertexP4N4W4I4C1Q2TypeInfo,
	&hkxVertexSelectionChannelTypeInfo,
	&hkxVertexVectorDataChannelTypeInfo,
	&hkpCharacterProxyCinfoTypeInfo,
	&hkpDisplayBindingDataTypeInfo,
	&hkpPairwiseCollisionFilterCollisionPairTypeInfo,
	&hkpPhysicsSystemDisplayBindingTypeInfo,
	&hkpPoweredChainMapperLinkInfoTypeInfo,
	&hkpPoweredChainMapperTargetTypeInfo,
	&hkpRigidBodyDisplayBindingTypeInfo,
	&hkpSerializedDisplayRbTransformsDisplayTransformPairTypeInfo,
	&hkpSerializedSubTrack1nInfoTypeInfo,
	&hkpSerializedTrack1nInfoTypeInfo,
	0
};

// GLOBAL: SHH 0x116a8788
const hkClass* const hkBuiltinTypeRegistry::StaticLinkedClasses[] =
{
	&hkBaseObjectClass,
	&hkReferencedObjectClass,
	&hkBaseObjectClass,
	&hkReferencedObjectClass,
	&hkaDefaultAnimatedReferenceFrameClass,
	&hkaDeltaCompressedSkeletalAnimationClass,
	&hkaInterleavedSkeletalAnimationClass,
	&hkaSkeletonMapperClass,
	&hkaWaveletSkeletalAnimationClass,
	&hkpBoxShapeClass,
	&hkpBvShapeClass,
	&hkpCapsuleShapeClass,
	&hkpCollisionFilterListClass,
	&hkpConvexListShapeClass,
	&hkpConvexPieceMeshShapeClass,
	&hkpConvexTransformShapeClass,
	&hkpConvexTranslateShapeClass,
	&hkpConvexVerticesShapeClass,
	&hkpCylinderShapeClass,
	&hkpDefaultConvexListFilterClass,
	&hkpExtendedMeshShapeClass,
	&hkpFastMeshShapeClass,
	&hkpGroupFilterClass,
	&hkpListShapeClass,
	&hkpMeshShapeClass,
	&hkpMoppBvTreeShapeClass,
	&hkpMoppEmbeddedShapeClass,
	&hkpMultiRayShapeClass,
	&hkpMultiSphereShapeClass,
	&hkpNullCollisionFilterClass,
	&hkpPackedConvexVerticesShapeClass,
	&hkpPlaneShapeClass,
	&hkpRemoveTerminalsMoppModifierClass,
	&hkpSimpleMeshShapeClass,
	&hkpSingleShapeContainerClass,
	&hkpSphereShapeClass,
	&hkpStorageExtendedMeshShapeClass,
	&hkpStorageExtendedMeshShapeMeshSubpartStorageClass,
	&hkpStorageExtendedMeshShapeShapeSubpartStorageClass,
	&hkpStorageMeshShapeClass,
	&hkpStorageMeshShapeSubpartStorageClass,
	&hkpStorageSampledHeightFieldShapeClass,
	&hkpTransformShapeClass,
	&hkpTriSampledHeightFieldBvTreeShapeClass,
	&hkpTriSampledHeightFieldCollectionClass,
	&hkpTriangleShapeClass,
	&hkpAabbPhantomClass,
	&hkpBallAndSocketConstraintDataClass,
	&hkpBallSocketChainDataClass,
	&hkpBoxMotionClass,
	&hkpBreakableConstraintDataClass,
	&hkpCachingShapePhantomClass,
	&hkpCallbackConstraintMotorClass,
	&hkpCharacterMotionClass,
	&hkpConstraintChainInstanceClass,
	&hkpConstraintChainInstanceActionClass,
	&hkpConstraintInstanceClass,
	&hkpEntityClass,
	&hkpFakeRigidBodyDeactivatorClass,
	&hkpFixedRigidMotionClass,
	&hkpGenericConstraintDataClass,
	&hkpHingeConstraintDataClass,
	&hkpHingeLimitsDataClass,
	&hkpKeyframedRigidMotionClass,
	&hkpLimitedHingeConstraintDataClass,
	&hkpLinearParametricCurveClass,
	&hkpMalleableConstraintDataClass,
	&hkpMaxSizeMotionClass,
	&hkpPhysicsSystemClass,
	&hkpPointToPathConstraintDataClass,
	&hkpPointToPlaneConstraintDataClass,
	&hkpPositionConstraintMotorClass,
	&hkpPoweredChainDataClass,
	&hkpPrismaticConstraintDataClass,
	&hkpPulleyConstraintDataClass,
	&hkpRagdollConstraintDataClass,
	&hkpRagdollLimitsDataClass,
	&hkpRigidBodyClass,
	&hkpRotationalConstraintDataClass,
	&hkpSimpleShapePhantomClass,
	&hkpSimulationClass,
	&hkpSpatialRigidBodyDeactivatorClass,
	&hkpSphereMotionClass,
	&hkpSpringDamperConstraintMotorClass,
	&hkpStabilizedBoxMotionClass,
	&hkpStabilizedSphereMotionClass,
	&hkpStiffSpringChainDataClass,
	&hkpStiffSpringConstraintDataClass,
	&hkpThinBoxMotionClass,
	&hkpVelocityConstraintMotorClass,
	&hkpWheelConstraintDataClass,
	&hkpWorldClass,
	&hkpWorldCinfoClass,
	&hkpConvexPieceStreamDataClass,
	&hkpMoppCodeClass,
	&hkaRagdollInstanceClass,
	&hkpAngularDashpotActionClass,
	&hkpConstrainedSystemFilterClass,
	&hkpDashpotActionClass,
	&hkpDisableEntityCollisionFilterClass,
	&hkpGroupCollisionFilterClass,
	&hkpMotorActionClass,
	&hkpMouseSpringActionClass,
	&hkpPairwiseCollisionFilterClass,
	&hkpPhysicsDataClass,
	&hkpPhysicsSystemWithContactsClass,
	&hkpPoweredChainMapperClass,
	&hkpReorientActionClass,
	&hkpSerializedAgentNnEntryClass,
	&hkpSerializedDisplayMarkerClass,
	&hkpSerializedDisplayMarkerListClass,
	&hkpSerializedDisplayRbTransformsClass,
	&hkpSpringActionClass,
	&hkAabbClass,
	&hkAabbUint32Class,
	&hkBitFieldClass,
	&hkClassClass,
	&hkClassEnumClass,
	&hkClassEnumItemClass,
	&hkClassMemberClass,
	&hkContactPointClass,
	&hkContactPointMaterialClass,
	&hkCustomAttributesClass,
	&hkCustomAttributesAttributeClass,
	&hkMonitorStreamFrameInfoClass,
	&hkMonitorStreamStringMapClass,
	&hkMonitorStreamStringMapStringMapClass,
	&hkMotionStateClass,
	&hkMultiThreadCheckClass,
	&hkRangeInt32AttributeClass,
	&hkRangeRealAttributeClass,
	&hkSphereClass,
	&hkSweptTransformClass,
	&hkPackfileHeaderClass,
	&hkPackfileSectionHeaderClass,
	&hkRootLevelContainerClass,
	&hkRootLevelContainerNamedVariantClass,
	&hkAabbClass,
	&hkAabbUint32Class,
	&hkBitFieldClass,
	&hkClassClass,
	&hkClassEnumClass,
	&hkClassEnumItemClass,
	&hkClassMemberClass,
	&hkContactPointClass,
	&hkContactPointMaterialClass,
	&hkCustomAttributesClass,
	&hkCustomAttributesAttributeClass,
	&hkMonitorStreamFrameInfoClass,
	&hkMonitorStreamStringMapClass,
	&hkMonitorStreamStringMapStringMapClass,
	&hkMotionStateClass,
	&hkMultiThreadCheckClass,
	&hkRangeInt32AttributeClass,
	&hkRangeRealAttributeClass,
	&hkSphereClass,
	&hkSweptTransformClass,
	&hkPackfileHeaderClass,
	&hkPackfileSectionHeaderClass,
	&hkRootLevelContainerClass,
	&hkRootLevelContainerNamedVariantClass,
	&hkaAnimationBindingClass,
	&hkaAnimationContainerClass,
	&hkaAnnotationTrackClass,
	&hkaAnnotationTrackAnnotationClass,
	&hkaBoneClass,
	&hkaBoneAttachmentClass,
	&hkaDeltaCompressedSkeletalAnimationQuantizationFormatClass,
	&hkaMeshBindingClass,
	&hkaMeshBindingMappingClass,
	&hkaSkeletonClass,
	&hkaSkeletonMapperDataClass,
	&hkaSkeletonMapperDataChainMappingClass,
	&hkaSkeletonMapperDataSimpleMappingClass,
	&hkaWaveletSkeletalAnimationCompressionParamsClass,
	&hkaWaveletSkeletalAnimationQuantizationFormatClass,
	&hkxAnimatedFloatClass,
	&hkxAnimatedMatrixClass,
	&hkxAnimatedQuaternionClass,
	&hkxAnimatedVectorClass,
	&hkxAttributeClass,
	&hkxAttributeGroupClass,
	&hkxAttributeHolderClass,
	&hkxCameraClass,
	&hkxEdgeSelectionChannelClass,
	&hkxEnvironmentClass,
	&hkxEnvironmentVariableClass,
	&hkxIndexBufferClass,
	&hkxLightClass,
	&hkxMaterialClass,
	&hkxMaterialEffectClass,
	&hkxMaterialTextureStageClass,
	&hkxMeshClass,
	&hkxMeshSectionClass,
	&hkxMeshUserChannelInfoClass,
	&hkxNodeClass,
	&hkxNodeAnnotationDataClass,
	&hkxNodeSelectionSetClass,
	&hkxSceneClass,
	&hkxSkinBindingClass,
	&hkxSparselyAnimatedBoolClass,
	&hkxSparselyAnimatedEnumClass,
	&hkxSparselyAnimatedIntClass,
	&hkxSparselyAnimatedStringClass,
	&hkxSparselyAnimatedStringStringTypeClass,
	&hkxTextureFileClass,
	&hkxTextureInplaceClass,
	&hkxTriangleSelectionChannelClass,
	&hkxVertexBufferClass,
	&hkxVertexFloatDataChannelClass,
	&hkxVertexFormatClass,
	&hkxVertexIntDataChannelClass,
	&hkxVertexP4N4C1T2Class,
	&hkxVertexP4N4T4B4C1T2Class,
	&hkxVertexP4N4T4B4W4I4C1Q2Class,
	&hkxVertexP4N4T4B4W4I4Q4Class,
	&hkxVertexP4N4W4I4C1Q2Class,
	&hkxVertexSelectionChannelClass,
	&hkxVertexVectorDataChannelClass,
	&hkpCdBodyClass,
	&hkpCollidableClass,
	&hkpCollidableBoundingVolumeDataClass,
	&hkpConvexVerticesShapeFourVectorsClass,
	&hkpExtendedMeshShapeShapesSubpartClass,
	&hkpExtendedMeshShapeSubpartClass,
	&hkpExtendedMeshShapeTrianglesSubpartClass,
	&hkpListShapeChildInfoClass,
	&hkpMeshMaterialClass,
	&hkpMeshShapeSubpartClass,
	&hkpMultiRayShapeRayClass,
	&hkpPackedConvexVerticesShapeFourVectorsClass,
	&hkpPackedConvexVerticesShapeVector4IntWClass,
	&hkpShapeRayCastInputClass,
	&hkpSimpleMeshShapeTriangleClass,
	&hkpTypedBroadPhaseHandleClass,
	&hkpWeldingUtilityClass,
	&hkpBallAndSocketConstraintDataAtomsClass,
	&hkpBallSocketChainDataConstraintInfoClass,
	&hkpEntityExtendedListenersClass,
	&hkpEntitySmallArraySerializeOverrideTypeClass,
	&hkpEntitySpuCollisionCallbackClass,
	&hkpGenericConstraintDataSchemeClass,
	&hkpGenericConstraintDataSchemeConstraintInfoClass,
	&hkpHingeConstraintDataAtomsClass,
	&hkpHingeLimitsDataAtomsClass,
	&hkpLimitedHingeConstraintDataAtomsClass,
	&hkpMaterialClass,
	&hkpPointToPlaneConstraintDataAtomsClass,
	&hkpPoweredChainDataConstraintInfoClass,
	&hkpPrismaticConstraintDataAtomsClass,
	&hkpPropertyClass,
	&hkpPropertyValueClass,
	&hkpPulleyConstraintDataAtomsClass,
	&hkpRagdollConstraintDataAtomsClass,
	&hkpRagdollLimitsDataAtomsClass,
	&hkpRotationalConstraintDataAtomsClass,
	&hkpSimpleShapePhantomCollisionDetailClass,
	&hkpSpatialRigidBodyDeactivatorSampleClass,
	&hkpStiffSpringChainDataConstraintInfoClass,
	&hkpStiffSpringConstraintDataAtomsClass,
	&hkpWheelConstraintDataAtomsClass,
	&hkp2dAngConstraintAtomClass,
	&hkpAngConstraintAtomClass,
	&hkpAngFrictionConstraintAtomClass,
	&hkpAngLimitConstraintAtomClass,
	&hkpAngMotorConstraintAtomClass,
	&hkpBallSocketConstraintAtomClass,
	&hkpBridgeAtomsClass,
	&hkpBridgeConstraintAtomClass,
	&hkpConeLimitConstraintAtomClass,
	&hkpConstraintAtomClass,
	&hkpLinConstraintAtomClass,
	&hkpLinFrictionConstraintAtomClass,
	&hkpLinLimitConstraintAtomClass,
	&hkpLinMotorConstraintAtomClass,
	&hkpLinSoftConstraintAtomClass,
	&hkpMassChangerModifierConstraintAtomClass,
	&hkpModifierConstraintAtomClass,
	&hkpMovingSurfaceModifierConstraintAtomClass,
	&hkpOverwritePivotConstraintAtomClass,
	&hkpPulleyConstraintAtomClass,
	&hkpRagdollMotorConstraintAtomClass,
	&hkpSetLocalRotationsConstraintAtomClass,
	&hkpSetLocalTransformsConstraintAtomClass,
	&hkpSetLocalTranslationsConstraintAtomClass,
	&hkpSimpleContactConstraintAtomClass,
	&hkpSimpleContactConstraintDataInfoClass,
	&hkpSoftContactModifierConstraintAtomClass,
	&hkpStiffSpringConstraintAtomClass,
	&hkpTwistLimitConstraintAtomClass,
	&hkpViscousSurfaceModifierConstraintAtomClass,
	&hkpAgent1nSectorClass,
	&hkpBroadPhaseHandleClass,
	&hkpLinkedCollidableClass,
	&hkpMoppCodeCodeInfoClass,
	&hkpMoppCodeReindexedTerminalClass,
	&hkaKeyFrameHierarchyUtilityClass,
	&hkaKeyFrameHierarchyUtilityControlDataClass,
	&hkxAnimatedFloatClass,
	&hkxAnimatedMatrixClass,
	&hkxAnimatedQuaternionClass,
	&hkxAnimatedVectorClass,
	&hkxAttributeClass,
	&hkxAttributeGroupClass,
	&hkxAttributeHolderClass,
	&hkxCameraClass,
	&hkxEdgeSelectionChannelClass,
	&hkxEnvironmentClass,
	&hkxEnvironmentVariableClass,
	&hkxIndexBufferClass,
	&hkxLightClass,
	&hkxMaterialClass,
	&hkxMaterialEffectClass,
	&hkxMaterialTextureStageClass,
	&hkxMeshClass,
	&hkxMeshSectionClass,
	&hkxMeshUserChannelInfoClass,
	&hkxNodeClass,
	&hkxNodeAnnotationDataClass,
	&hkxNodeSelectionSetClass,
	&hkxSceneClass,
	&hkxSkinBindingClass,
	&hkxSparselyAnimatedBoolClass,
	&hkxSparselyAnimatedEnumClass,
	&hkxSparselyAnimatedIntClass,
	&hkxSparselyAnimatedStringClass,
	&hkxSparselyAnimatedStringStringTypeClass,
	&hkxTextureFileClass,
	&hkxTextureInplaceClass,
	&hkxTriangleSelectionChannelClass,
	&hkxVertexBufferClass,
	&hkxVertexFloatDataChannelClass,
	&hkxVertexFormatClass,
	&hkxVertexIntDataChannelClass,
	&hkxVertexP4N4C1T2Class,
	&hkxVertexP4N4T4B4C1T2Class,
	&hkxVertexP4N4T4B4W4I4C1Q2Class,
	&hkxVertexP4N4T4B4W4I4Q4Class,
	&hkxVertexP4N4W4I4C1Q2Class,
	&hkxVertexSelectionChannelClass,
	&hkxVertexVectorDataChannelClass,
	&hkpCharacterProxyCinfoClass,
	&hkpDisplayBindingDataClass,
	&hkpPairwiseCollisionFilterCollisionPairClass,
	&hkpPhysicsSystemDisplayBindingClass,
	&hkpPoweredChainMapperLinkInfoClass,
	&hkpPoweredChainMapperTargetClass,
	&hkpRigidBodyDisplayBindingClass,
	&hkpSerializedDisplayRbTransformsDisplayTransformPairClass,
	&hkpSerializedSubTrack1nInfoClass,
	&hkpSerializedTrack1nInfoClass,
	&hkaAnimatedReferenceFrameClass,
	&hkaSkeletalAnimationClass,
	&hkMoppBvTreeShapeBaseClass,
	&hkpBvTreeShapeClass,
	&hkpCollidableCollidableFilterClass,
	&hkpCollisionFilterClass,
	&hkpConvexListFilterClass,
	&hkpConvexShapeClass,
	&hkpHeightFieldShapeClass,
	&hkpPhantomCallbackShapeClass,
	&hkpRayCollidableFilterClass,
	&hkpRayShapeCollectionFilterClass,
	&hkpSampledHeightFieldShapeClass,
	&hkpShapeClass,
	&hkpShapeCollectionClass,
	&hkpShapeCollectionFilterClass,
	&hkpShapeContainerClass,
	&hkpSphereRepShapeClass,
	&hkWorldMemoryAvailableWatchDogClass,
	&hkpActionClass,
	&hkpArrayActionClass,
	&hkpBinaryActionClass,
	&hkpConstraintChainDataClass,
	&hkpConstraintDataClass,
	&hkpConstraintMotorClass,
	&hkpEntityDeactivatorClass,
	&hkpLimitedForceConstraintMotorClass,
	&hkpMotionClass,
	&hkpParametricCurveClass,
	&hkpPhantomClass,
	&hkpRigidBodyDeactivatorClass,
	&hkpShapePhantomClass,
	&hkpUnaryActionClass,
	&hkpWorldObjectClass,
	0
};

// GLOBAL: SHH 0x118e99c8
const hkVersionRegistry::Updater* hkVersionRegistry::StaticLinkedUpdaters[] =
{
	&hkCompat_hk300_hk310::hkVersionUpdater,
	&hkCompat_hk310_hk320::hkVersionUpdater,
	&hkCompat_hk320_hk330a2::hkVersionUpdater,
	&hkCompat_hk330a2_hk330b1::hkVersionUpdater,
	&hkCompat_hk330b1_hk330b2::hkVersionUpdater,
	&hkCompat_hk330b2_hk330r1::hkVersionUpdater,
	&hkCompat_hk330r1_hk400b1::hkVersionUpdater,
	&hkCompat_hk400b1_hk400b2::hkVersionUpdater,
	&hkCompat_hk400b2_hk400r1::hkVersionUpdater,
	&hkCompat_hk400r1_hk402r1::hkVersionUpdater,
	&hkCompat_hk402r1_hk403r1::hkVersionUpdater,
	&hkCompat_hk403r1_hk410b1::hkVersionUpdater,
	&hkCompat_hk410b1_hk410r1::hkVersionUpdater,
	&hkCompat_hk410r1_hk450b1::hkVersionUpdater,
	&hkCompat_hk450b1_hk450r1::hkVersionUpdater,
	&hkCompat_hk450r1_hk451r1::hkVersionUpdater,
	&hkCompat_hk451r1_hk452r1::hkVersionUpdater,
	&hkCompat_hk452r1_hk460b1::hkVersionUpdater,
	&hkCompat_hk460b1_hk460b2::hkVersionUpdater,
	&hkCompat_hk460b2_hk460r1::hkVersionUpdater,
	&hkCompat_hk460r1_hk461r1::hkVersionUpdater,
	&hkCompat_hk461r1_hk500b1::hkVersionUpdater,
	&hkCompat_hk500b1_hk500r1::hkVersionUpdater,
	&hkCompat_hk500r1_hk510r1::hkVersionUpdater,
	0
};

// GLOBAL: SHH 0x118e9a30
hkVersionRegistry::ClassList hkVersionRegistry::StaticLinkedClassList[] =
{
	{ hkHavok300Classes::VersionString, hkHavok300Classes::Classes, 1, 0 },
	{ hkHavok310Classes::VersionString, hkHavok310Classes::Classes, 3, 0 },
	{ hkHavok320Classes::VersionString, hkHavok320Classes::Classes, 3, 0 },
	{ hkHavok330a2Classes::VersionString, hkHavok330a2Classes::Classes, 3, 0 },
	{ hkHavok330b1Classes::VersionString, hkHavok330b1Classes::Classes, 3, 0 },
	{ hkHavok330b2Classes::VersionString, hkHavok330b2Classes::Classes, 3, 0 },
	{ hkHavok330r1Classes::VersionString, hkHavok330r1Classes::Classes, 3, 0 },
	{ hkHavok400b1Classes::VersionString, hkHavok400b1Classes::Classes, 3, 0 },
	{ hkHavok400b2Classes::VersionString, hkHavok400b2Classes::Classes, 3, 0 },
	{ hkHavok400r1Classes::VersionString, hkHavok400r1Classes::Classes, 4, 0 },
	{ hkHavok402r1Classes::VersionString, hkHavok402r1Classes::Classes, 4, 0 },
	{ hkHavok403r1Classes::VersionString, hkHavok403r1Classes::Classes, 4, 0 },
	{ hkHavok410b1Classes::VersionString, hkHavok410b1Classes::Classes, 4, 0 },
	{ hkHavok410r1Classes::VersionString, hkHavok410r1Classes::Classes, 4, 0 },
	{ hkHavok450b1Classes::VersionString, hkHavok450b1Classes::Classes, 4, 0 },
	{ hkHavok450r1Classes::VersionString, hkHavok450r1Classes::Classes, 4, 0 },
	{ hkHavok451r1Classes::VersionString, hkHavok451r1Classes::Classes, 4, 0 },
	{ hkHavok452r1Classes::VersionString, hkHavok452r1Classes::Classes, 4, 0 },
	{ hkHavok460b1Classes::VersionString, hkHavok460b1Classes::Classes, 4, 0 },
	{ hkHavok460b2Classes::VersionString, hkHavok460b2Classes::Classes, 4, 0 },
	{ hkHavok460r1Classes::VersionString, hkHavok460r1Classes::Classes, 4, 0 },
	{ hkHavok461r1Classes::VersionString, hkHavok461r1Classes::Classes, 4, 0 },
	{ hkHavok500b1Classes::VersionString, hkHavok500b1Classes::Classes, 5, 0 },
	{ hkHavok500r1Classes::VersionString, hkHavok500r1Classes::Classes, 5, 0 },
	{ "Havok-5.1.0-r1", const_cast<hkClass* const*>(hkBuiltinTypeRegistry::StaticLinkedClasses), -1, 1 },
	{ 0, 0, 0, 0 }
};
