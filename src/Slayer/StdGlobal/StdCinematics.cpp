#include "StdCinematics.h"
#include "EGInterface.h"
#include "StdGlobalResource.h"
#include "StdDynArray.hpp"
#include "../Standard/StdMathMatrix.h"
#include "../Standard/StdSimple.h"
#include "../Standard/StdAssert.h"
#include "StdFile.h"
#include "../Standard/StdTextReader.h"
#include "../Standard/StdTime.h"
#include <stdlib.h>
#include "StdGlobalParams.h"
int TAnimatedCinematicData::s_iLoadStack;




// Tests whether the next token of the cinematic file is the given word, ignoring case. Skips the token and
// returns true if it is; otherwise the position stays where it was.
static bool S_IsNext(const TFileName& filename, const char* pValue, TTextReader& reader, int& index) // FUNCTION: SHH 0x10eec980 static S_IsNext
{
	if (static_cast<unsigned int>(index) >= reader.nStrings)
		return false;
	if (StrICmp(reader.GetString(index), pValue) == 0)
	{
		++index;
		return true;
	}
	return false;
}
static void S_GetNext(const TFileName& filename, const char* pValue, TTextReader& reader, int& index) // FUNCTION: SHH 0x10eec9d0 static S_GetNext
{
	if (static_cast<unsigned int>(index) >= reader.nStrings)
		Abort(TErrorString("Cinematic '%s', was expecting token %s, but found end of file!", filename.GetFilePath(KEEP_EXT), pValue));
	if (StrICmp(reader.GetString(index), pValue) != 0)
	{
		if (index)
			Abort(TErrorString("Cinematic '%s', after token %s was expecting token %s, but instead found %s", filename.GetFilePath(KEEP_EXT), reader.GetString(index - 1), pValue, reader.GetString(index)));
		else
			Abort(TErrorString("Cinematic '%s', first token is %s, but was expecting %s", filename.GetFilePath(KEEP_EXT), reader.GetString(0), pValue));
	}
	++index;
}
static int S_GetNext_Int(const TFileName& filename, TTextReader& reader, int& index) // FUNCTION: SHH 0x10eecb80 static S_GetNext_Int
{
	if (static_cast<unsigned int>(index) >= reader.nStrings)
		Abort(TErrorString("Cinematic '%s', was expecting an int, but found end of file!", filename.GetFilePath(KEEP_EXT)));
	return atoi(reader.GetString(index++));
}
// Returns the next token as a float and moves past it. Aborts at the end of the file.
static float S_GetNext_Float(const TFileName& filename, TTextReader& reader, int& index) // FUNCTION: SHH 0x10eecc40 static S_GetNext_Float
{
	if (static_cast<unsigned int>(index) >= reader.nStrings)
		Abort(TErrorString("Cinematic '%s', was expecting a float, but found end of file!", filename.GetFilePath(KEEP_EXT)));
	return TOpCharArray::ToFloat(reader.GetString(index++));
}
// Returns the next token as text and moves past it. Aborts at the end of the file.
static const char* S_GetNext_String(const TFileName& filename, TTextReader& reader, int& index) // FUNCTION: SHH 0x10eecd00 static S_GetNext_String
{
	if (static_cast<unsigned int>(index) >= reader.nStrings)
		Abort(TErrorString("Cinematic '%s', was expecting a string, but found end of file!", filename.GetFilePath(KEEP_EXT)));
	return reader.GetString(index++);
}




// Loads and locks this object's animation for every shot. Shots without a file name get an empty entry. Returns
// false if any file could not be loaded; the others stay loaded.
bool TAnimatedCinematicData::TCinematicObject::LoadAnims() // FUNCTION: SHH 0x10eeb040
{
	ASSERT(m_dAnimationFilename.Length());
	ASSERT(!m_dAnimationData.Length());
	bool status = true;
	for (int i = 0; i < m_dAnimationFilename.Length(); ++i)
	{
		if (m_dAnimationFilename[i].Length())
		{
			TResource<HavokAnimationAPI::THavokAnimData> handle;
			IStandard->base.pIF->pRes->GetResource(handle, m_dAnimationFilename[i], RESOURCETYPE_SKELETON_ANIM);
			IStandard->base.pIF->Res()->Lock(handle.m_pResBase, 0);
			m_dAnimationData.Add(handle);
			if (!handle.IsPtrValid())
			{
				Warning(WARNING_Cinematics, TString("Unable to load cinematic anim component file %s", *m_dAnimationFilename[i]));
				status = false;
			}
		}
		else
			m_dAnimationData.Add(TResource<HavokAnimationAPI::THavokAnimData>());
	}

	return status;


}

// Unlocks this object's animations and empties the list, so LoadAnims() can load them again.
void TAnimatedCinematicData::TCinematicObject::FreeAnims() // FUNCTION: SHH 0x10eeb340
{
	for (int i = 0; i < m_dAnimationData.Length(); ++i)
	{
		if (m_dAnimationData[i].IsPtrValid())
			IStandard->base.pIF->Res()->Unlock(m_dAnimationData[i].m_pResBase, false, false);
	}

	m_dAnimationData.Reset();
}
// Returns the memory in bytes that this object's animations need: each file's size plus 16.
int TAnimatedCinematicData::TCinematicObject::GetAnimSize() // FUNCTION: SHH 0x10eeb3f0
{
	int fileSize = 0;
	TFileName fullPath;
	for (int i = 0; i < m_dAnimationFilename.Length(); ++i)
	{
		if (m_dAnimationFilename[i].Length())
		{
			if (IStandard->base.pIF->pStaticParams->setPackMode)
			{
				TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(*m_dAnimationFilename[i], RESOURCETYPE_SKELETON_ANIM);
				if (pRes)
					fileSize += pRes->m_unCompressedSize + 16;

			}
			else if (IStandard->base.pIF->pRes->QueryPath(*m_dAnimationFilename[i], RESOURCETYPE_SKELETON_ANIM, fullPath))
			{
				const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, fullPath.GetFilePath(KEEP_EXT), false);
				if (!StdFile::GetError(fileHandle))
					fileSize += StdFile::Length(fileHandle) + 16;
				StdFile::Close(fileHandle);
			}
		}
	}
	return fileSize;
}









// Unlocks the animations that are still loaded.
TAnimatedCinematicData::TCinematicObject::~TCinematicObject() // FUNCTION: SHH 0x10eeb640
{
	for (int i = 0; i < m_dAnimationData.Length(); ++i)
		if (m_dAnimationData[i].IsPtrValid())
			IStandard->base.pIF->Res()->Unlock(m_dAnimationData[i].m_pResBase, false, false);


}







// Starts as a cinematic of zero length with no camera, no objects and no loaded animations.
TAnimatedCinematicData::TAnimatedCinematicData() // FUNCTION: SHH 0x10eeb760
	: m_duration(0.0f), m_pCamera(0), m_IsAnimationLoaded(false)
{
}
// Deletes the camera and all objects, which unlocks their animations.
TAnimatedCinematicData::~TAnimatedCinematicData() // FUNCTION: SHH 0x10eeb830
{
	delete m_pCamera;
	ClearAndDelete(m_dObject);
}

// Returns where an object stands at the start of a shot. Always returns true; the indices are not checked.
bool TAnimatedCinematicData::GetObjectShotStartingPos(int objectIndex, int shotIndex, TVector& position, TQuat& rotation) // FUNCTION: SHH 0x10eeb900
{
	position = m_dObject[objectIndex]->m_dStartingTransform[shotIndex].m_translation;
	rotation = m_dObject[objectIndex]->m_dStartingTransform[shotIndex].m_rotation;
	return true;
}

// Same as above, but returns the object's start position and rotation as one matrix.
bool TAnimatedCinematicData::GetObjectShotStartingPos(int objectIndex, int shotIndex, TMatrix4& transform) // FUNCTION: SHH 0x10eeb9b0
{
	transform = MMatrixFromQuat(m_dObject[objectIndex]->m_dStartingTransform[shotIndex].m_rotation);
	transform.GetTranslation() = m_dObject[objectIndex]->m_dStartingTransform[shotIndex].m_translation;
	return true;
}


// Always returns true: objects are never hidden at any time of the cinematic.
bool TAnimatedCinematicData::IsObjectVisible(int index, float time) const // FUNCTION: SHH 0x10eeba80
{
	return true;
}

// Returns the shot that is playing at the given time in ticks, or the last shot if no shot covers it.
int TAnimatedCinematicData::GetShotIndex(float time) const // FUNCTION: SHH 0x10eeba90
{
	for (int i = 0; i < m_dShot.Length(); ++i)
	{
		if (time >= m_dShot[i].m_startTime && time < m_dShot[i].m_endTime)
			return i;
	}

	return m_dShot.Length() - 1;

}

// Loads the animations of the camera and of every object that has none yet. Returns false if any failed.
bool TAnimatedCinematicData::LoadAnims() // FUNCTION: SHH 0x10eebb30
{

	bool bResult = true;
	if (m_pCamera && m_pCamera->m_dAnimationData.Length() == 0)
		bResult &= m_pCamera->LoadAnims();

	for (int i = 0; i < m_dObject.Length(); ++i)
		if (m_dObject[i]->m_dAnimationData.Length() == 0)
			bResult &= m_dObject[i]->LoadAnims();

	m_IsAnimationLoaded = bResult;

	return bResult;
}
// Unlocks the animations of the camera and of all objects.
void TAnimatedCinematicData::FreeAnims() // FUNCTION: SHH 0x10eebc10
{
	if (m_pCamera)
		m_pCamera->FreeAnims();

	for (int i = 0; i < m_dObject.Length(); ++i)
		m_dObject[i]->FreeAnims();

	m_IsAnimationLoaded = false;
}
// Returns the memory in bytes that the animations of the camera and all objects need.
int TAnimatedCinematicData::GetAnimSize() const // FUNCTION: SHH 0x10eebc90
{

	int nSize = 0;
	if (m_pCamera)
		nSize += m_pCamera->GetAnimSize();

	for (int i = 0; i < m_dObject.Length(); ++i)
		nSize += m_dObject[i]->GetAnimSize();

	return nSize;
}

// Parses a cinematic text file: duration, next segment, camera, and the objects with their start poses.
void* TAnimatedCinematicData::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x10eebd20
{
	TAnimatedCinematicData* pDst = new TAnimatedCinematicData;

	TTextReader reader(archive, archiveLength, TTextReaderParams(" ", "'\"", " \t", "#"));

	int scanIndex = 0;
	S_GetNext(filename, "Version", reader, scanIndex);
	int ver;

	if ((ver = S_GetNext_Int(filename, reader, scanIndex)) != 1)
		Abort(TErrorString("Cinematic %s claims version number %d, but only version 1 is supported!", ver)); // The original passes only the version for this format: its %s gets the number.

	S_GetNext(filename, "Time", reader, scanIndex);

	pDst->m_duration = S_GetNext_Float(filename, reader, scanIndex);
	pDst->m_duration = Floor(pDst->m_duration * TTickTime::m_tps + 0.5f);
	ASSERTMSG(pDst->m_duration > 0 && pDst->m_duration < 30000.0f, TErrorString("Cinematic %s, duration is claimed to be %.3f, but this is not a valid number!", filename.GetFilePath(), pDst->m_duration));

	if (S_IsNext(filename, "Nextsegment", reader, scanIndex))
	{
		pDst->m_nameOfNextShot.Set("%s", S_GetNext_String(filename, reader, scanIndex));

		TString justFilename(filename.GetFile());
		justFilename.Path_GetName();
		justFilename.ToUpper();
		TString nextShotUpper(pDst->m_nameOfNextShot);
		nextShotUpper.ToUpper();

		ASSERTMSG(nextShotUpper != justFilename, TErrorString("Cinematic %s points to itself for the NextSegment!  Circular references are not allowed!", filename.GetFilePath()));
	}

	for (;;)
	{
		if (scanIndex == reader.nStrings)
			break;

		const char* pAnim = S_GetNext_String(filename, reader, scanIndex);
		S_GetNext(filename, ":", reader, scanIndex);
		const char* pModel = S_GetNext_String(filename, reader, scanIndex);
		S_GetNext(filename, ":", reader, scanIndex);

		ASSERTMSG(!StrNICmp(pAnim, filename.GetFile(), StrLen(filename.GetFile())), TErrorString("Cinematic %s, object name %s doesn't follow the convention...the anim name must start with the HKC name", filename.GetFilePath(), pAnim));

		const char* pEntity = pAnim + StrLen(filename.GetFile());
		if (*pEntity == '_')
			pEntity++;

		TCinematicObject* pObject = new TCinematicObject;
		pObject->m_boneCount = -1;
		pObject->m_entityName = TString("%s", pEntity);
		pObject->m_skinned = false;
		pObject->m_meshName = pModel;
		pObject->m_meshName.Path_StripExt();
		pObject->m_entityName.Path_StripExt();
		TString animFile("%s", pAnim);
		animFile.Path_StripExt();
		pObject->m_dAnimationFilename.Add(animFile);


		bool cameraEntry = false;
		if (S_IsNext(filename, "camera", reader, scanIndex))
		{
			ASSERTMSG(!pDst->m_pCamera, TErrorString("Cinematic %s has more than one camera!", filename.GetFilePath()));
			pObject->m_meshName.Set("");
			pDst->m_pCamera = pObject;
			cameraEntry = true;
		}
		else if (S_IsNext(filename, "skinned", reader, scanIndex))
		{
			pObject->m_skinned = true;
			pDst->m_dObject.Add(pObject);
		}
		else if (S_IsNext(filename, "unskinned", reader, scanIndex))
		{
			pDst->m_dObject.Add(pObject);
		}
		else
		{
			Abort(TErrorString("Cinematic %s, object name %s is given a type of '%s', but the only valid values are skinned, unskinned, and camera", filename.GetFilePath(), pAnim, S_GetNext_String(filename, reader, scanIndex)));
		}

		if (!cameraEntry)
		{

			S_GetNext(filename, ":", reader, scanIndex);

			TInitialTransform transform;
			transform.m_translation.x = S_GetNext_Float(filename, reader, scanIndex);
			transform.m_translation.y = S_GetNext_Float(filename, reader, scanIndex);
			transform.m_translation.z = S_GetNext_Float(filename, reader, scanIndex);
			transform.m_rotation.x = S_GetNext_Float(filename, reader, scanIndex);
			transform.m_rotation.y = S_GetNext_Float(filename, reader, scanIndex);
			transform.m_rotation.z = S_GetNext_Float(filename, reader, scanIndex);
			transform.m_rotation.w = S_GetNext_Float(filename, reader, scanIndex);

			pObject->m_dStartingTransform.Add(transform);
		}
	}

	pDst->m_filename = filename;

	TShot shot;
	shot.m_startTime = 0.0f;
	shot.m_endTime = pDst->m_duration;
	pDst->m_dShot.Add(shot);

	pDst->m_dShotNameList.Add(filename.GetFile());

	return pDst;
}


// Joins a chain of cinematics into one: loads the file named as the next segment, which loads its own next
// segment in turn, and appends its shots to this one. Asserts and stops at 200 nested files, which would mean
// that the files refer to each other in a circle.
void TAnimatedCinematicData::Resource_Init(void* pData) // FUNCTION: SHH 0x10eecdb0
{
	TAnimatedCinematicData* pCin = static_cast<TAnimatedCinematicData*>(pData);
	if (!pCin->m_nameOfNextShot.Length())
		return;
	++s_iLoadStack;
	const int maxShots = 200;

	ASSERTMSG(s_iLoadStack < maxShots, TString("More than 30 shots detected in Cinematic %s!  Possible circular reference!", *pCin->m_nameOfNextShot));
	Mem_PushCategory("Cinematic", MEMORYGROUP_CINEMATIC);
	TAnimatedCinematicData* pNext = 0;
	if (s_iLoadStack < maxShots)
		pNext = static_cast<TAnimatedCinematicData*>(IStandard->base.pIF->pRes->Lock(*pCin->m_nameOfNextShot, RESOURCETYPE_CINEMATIC, 0));
	Mem_PopCategory("Cinematic");
	--s_iLoadStack;
	if (!pNext)
		return;
	pCin->IntegrateSequentialShot(pNext);
	if (!IStandard->base.pIF->pStaticParams || !IStandard->base.pIF->pStaticParams->setPackMode)
		IStandard->base.pIF->pRes->Unlock(pNext);
}








// Deletes the cinematic with its camera and objects.
void TAnimatedCinematicData::Resource_Unload(void* pData) // FUNCTION: SHH 0x10eecf90
{
	TAnimatedCinematicData* pCinematic = static_cast<TAnimatedCinematicData*>(pData);
	delete pCinematic;
}
// Lists the files a cinematic needs: the next segment and every animation. The models are not listed.
void TAnimatedCinematicData::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x10eecfe0
{
	TTextReader reader(archive, archive.Length(), TTextReaderParams(" ", "'\"", " \t", "#"));
	TString filename(archive.GetName());
	int scanIndex = 0;

	S_GetNext(filename, "Version", reader, scanIndex);
	S_GetNext_Int(filename, reader, scanIndex);
	S_GetNext(filename, "Time", reader, scanIndex);
	S_GetNext_Float(filename, reader, scanIndex);

	if (S_IsNext(filename, "Nextsegment", reader, scanIndex))
	{
		const char* pNextShotName = S_GetNext_String(filename, reader, scanIndex);
		TFileDependency& fileDep = fileDependencies.AddAndGet(TFileDependency());
		fileDep.m_strFileName = TIDString(pNextShotName);
		fileDep.m_iFileType = RESOURCETYPE_CINEMATIC;
		fileDep.m_iStreamGroup = IStandard->base.pIF->pRes->QueryStreamingGroup();
	}

	for (;;)
	{
		if (static_cast<unsigned int>(scanIndex) == reader.nStrings)
			break;

		TString strAnim(S_GetNext_String(filename, reader, scanIndex));

		if (strAnim.Length())
		{
			TFileDependency& fileDep = fileDependencies.AddAndGet(TFileDependency());
			strAnim.Path_StripExt();
			fileDep.m_strFileName = TIDString(strAnim);
			fileDep.m_iFileType = RESOURCETYPE_SKELETON_ANIM;
			fileDep.m_iStreamGroup = IStandard->base.pIF->pRes->QueryStreamingGroup();
		}

		S_GetNext(filename, ":", reader, scanIndex);
		TString strModel(S_GetNext_String(filename, reader, scanIndex));
		S_GetNext(filename, ":", reader, scanIndex);

		bool bCamera = false;
		if (S_IsNext(filename, "camera", reader, scanIndex))
		{
			bCamera = true;
		}
		else if (S_IsNext(filename, "skinned", reader, scanIndex))
		{
			// Valid object types; they add no dependency.
		}
		else if (S_IsNext(filename, "unskinned", reader, scanIndex))
		{
		}
		else
		{
			Abort(TErrorString("Cinematic %s, object name %s is given a type of '%s', but the only valid values are skinned, unskinned, and camera", filename, strAnim, S_GetNext_String(filename, reader, scanIndex)));
		}

		if (!bCamera)
		{
			S_GetNext(filename, ":", reader, scanIndex);
			S_GetNext_Float(filename, reader, scanIndex);
			S_GetNext_Float(filename, reader, scanIndex);
			S_GetNext_Float(filename, reader, scanIndex);
			S_GetNext_Float(filename, reader, scanIndex);
			S_GetNext_Float(filename, reader, scanIndex);
			S_GetNext_Float(filename, reader, scanIndex);
			S_GetNext_Float(filename, reader, scanIndex);
		}
	}
}
















// Appends the shots of the next cinematic to this one and adds the durations. Objects are matched by name,
// ignoring case; an object that is missing from some shots gets empty animation names for them. Either both
// cinematics have a camera or neither has one.
void TAnimatedCinematicData::IntegrateSequentialShot(TAnimatedCinematicData* pNextShot) // FUNCTION: SHH 0x10eed7d0
{
	ASSERTMSG((m_pCamera == NULL) == (pNextShot->m_pCamera == NULL), TErrorString("You have a chain of cinematics (%s), but some have cameras while others don't.  They must either all have cameras or none have cameras.", m_filename.GetFilePath(KEEP_EXT)));

	m_dShotNameList.Add(pNextShot->m_dShotNameList);
	m_dShot.Add(pNextShot->m_dShot);
	for (int i = 1; i < m_dShot.Length(); ++i)
	{
		m_dShot[i].m_startTime += m_duration;
		m_dShot[i].m_endTime += m_duration;
	}

	if (m_pCamera)
	{
		m_pCamera->m_dAnimationFilename.Add(pNextShot->m_pCamera->m_dAnimationFilename);
		m_pCamera->m_dAnimationData.Add(pNextShot->m_pCamera->m_dAnimationData);
	}

	TInitialTransform identity;
	identity.m_translation.Set(0.0f, 0.0f, 0.0f);
	identity.m_rotation.Identity();

	for (int i = 0; i < pNextShot->m_dObject.Length(); ++i)
	{
		const char* pSearch = pNextShot->m_dObject[i]->m_entityName.GetBufPtr();
		bool match = false;
		for (int j = 0; j < m_dObject.Length(); ++j)
		{
			if (StrICmp(pSearch, *m_dObject[j]->m_entityName) == 0)
			{
				match = true;
				m_dObject[j]->m_dAnimationFilename.Add(pNextShot->m_dObject[i]->m_dAnimationFilename);
				m_dObject[j]->m_dAnimationData.Add(pNextShot->m_dObject[i]->m_dAnimationData);
				m_dObject[j]->m_dStartingTransform.Add(pNextShot->m_dObject[i]->m_dStartingTransform);
				break;
			}
		}

		if (!match)
		{
			TCinematicObject* pDst = new TCinematicObject;
			*pDst = *pNextShot->m_dObject[i];
			pDst->m_dAnimationFilename.InsertAtIndex(0, TString(""));
			if (pDst->m_dAnimationData.Length())
				pDst->m_dAnimationData.InsertAtIndex(0, TResource<HavokAnimationAPI::THavokAnimData>());
			if (pDst->m_dStartingTransform.Length())
				pDst->m_dStartingTransform.InsertAtIndex(0, identity);
			m_dObject.Add(pDst);
		}
	}

	for (int i = 0; i < m_dObject.Length(); ++i)
	{
		while (m_dObject[i]->m_dAnimationFilename.Length() != m_dShot.Length())
		{
			m_dObject[i]->m_dAnimationFilename.Add(TString(""));
			if (m_dObject[i]->m_dAnimationData.Length())
				m_dObject[i]->m_dAnimationData.Add(TResource<HavokAnimationAPI::THavokAnimData>());
			if (m_dObject[i]->m_dStartingTransform.Length())
				m_dObject[i]->m_dStartingTransform.Add(identity);
		}
	}
	m_duration += pNextShot->m_duration;
}



















// Compiler-generated in this object:
// FUNCTION: SHH 0x10eeec70 ??0TCinematicObject@TAnimatedCinematicData@@QAE@XZ
// FUNCTION: SHH 0x10eeed10 ??4TCinematicObject@TAnimatedCinematicData@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10ef0080 ??_G?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef00c0 ??0TInitialTransform@TAnimatedCinematicData@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10ef0160 ??_E?$TArray@UTShot@TAnimatedCinematicData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef01a0 ??_E?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@UAEPAXI@Z



// FUNCTION: SHH 0x10eeedb0 ?InsertAtIndex@?$TArray@UTString@@@@QAEXHABUTString@@@Z
// FUNCTION: SHH 0x10eeeeb0 ?InsertAtIndex@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEXHABU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@Z
// FUNCTION: SHH 0x10eeefb0 ??0?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAE@XZ
// FUNCTION: SHH 0x10eef030 ??1?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@UAE@XZ
// FUNCTION: SHH 0x10eef140 ??4?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEAAU0@ABU0@@Z // Shared array assignment uses a different clearing and copy path.
// FUNCTION: SHH 0x10eef220 ?OnHeapSwitch@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@UAEXXZ
// FUNCTION: SHH 0x10eef260 ?OnHeapReset@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@UAEXXZ
// FUNCTION: SHH 0x10eef340 ?Add@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXABU1@@Z // Shared array growth, element construction and exception cleanup differ.
// FUNCTION: SHH 0x10eef3d0 ?Add@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEHABUTInitialTransform@TAnimatedCinematicData@@@Z
// FUNCTION: SHH 0x10eef630 ?InsertAtIndex@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXHABUTInitialTransform@TAnimatedCinematicData@@@Z
// FUNCTION: SHH 0x10eef730 ??0?$TArray@UTShot@TAnimatedCinematicData@@@@QAE@XZ
// FUNCTION: SHH 0x10eef7b0 ??1?$TArray@UTShot@TAnimatedCinematicData@@@@UAE@XZ
// FUNCTION: SHH 0x10eef8c0 ?OnHeapSwitch@?$TArray@UTShot@TAnimatedCinematicData@@@@UAEXXZ
// FUNCTION: SHH 0x10eef900 ?OnHeapReset@?$TArray@UTShot@TAnimatedCinematicData@@@@UAEXXZ
// FUNCTION: SHH 0x10eef9e0 ?Add@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEXABU1@@Z // Shared array growth, element construction and exception cleanup differ.
// FUNCTION: SHH 0x10eefa70 ?Add@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEHABUTShot@TAnimatedCinematicData@@@Z
// FUNCTION: SHH 0x10eefbd0 ??0?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAE@XZ
// FUNCTION: SHH 0x10eefc50 ??1?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@UAE@XZ
// FUNCTION: SHH 0x10eefd40 ?OnHeapSwitch@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@UAEXXZ
// FUNCTION: SHH 0x10eefd80 ?OnHeapReset@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@UAEXXZ
// FUNCTION: SHH 0x10eefe40 ?Add@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAEHABQAUTCinematicObject@TAnimatedCinematicData@@@Z
// FUNCTION: SHH 0x10eeffa0 ??$ClearAndDelete@U?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@@@YAXAAU?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@@Z
// FUNCTION: SHH 0x10ef01e0 ?Insert@?$TArray@UTString@@@@QAEPAUTString@@PAU2@ABU2@@Z
// FUNCTION: SHH 0x10ef04a0 ?Insert@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@PAU2@ABU2@@Z
// FUNCTION: SHH 0x10ef0770 ?Reset@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXXZ
// FUNCTION: SHH 0x10ef0840 ?At@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEAAUTInitialTransform@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x10ef0930 ?Insert@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEPAUTInitialTransform@TAnimatedCinematicData@@PAU23@ABU23@@Z // The shared pointer-position TArray::Insert overload still needs its definition.
// FUNCTION: SHH 0x10ef0cc0 ?Erase@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXPAUTInitialTransform@TAnimatedCinematicData@@0@Z
// FUNCTION: SHH 0x10ef0dc0 ?Expand@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef0e60 ?MoveToNewBuffer@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@AAEXXZ
// FUNCTION: SHH 0x10ef0ee0 ??$Add@PBUTInitialTransform@TAnimatedCinematicData@@@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXPBUTInitialTransform@TAnimatedCinematicData@@0@Z
// FUNCTION: SHH 0x10ef0f20 ?At@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEAAUTShot@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x10ef1010 ?Expand@?$TArray@UTShot@TAnimatedCinematicData@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef10b0 ?MoveToNewBuffer@?$TArray@UTShot@TAnimatedCinematicData@@@@AAEXXZ
// FUNCTION: SHH 0x10ef1190 ??$Add@PBUTShot@TAnimatedCinematicData@@@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEXPBUTShot@TAnimatedCinematicData@@0@Z
// FUNCTION: SHH 0x10ef11d0 ?Clear@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAEXXZ
// FUNCTION: SHH 0x10ef1250 ?At@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAEAAPAUTCinematicObject@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x10ef1340 ?Expand@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef13e0 ?MoveToNewBuffer@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@AAEXXZ
// FUNCTION: SHH 0x10ef1490 ?SetAllocLength@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXH@Z // Buffer relocation and exception cleanup differ in the shared array implementation.
// FUNCTION: SHH 0x10ef15f0 ?Allocate@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@CAPAUTInitialTransform@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x10ef1640 ??$UninitializedCopy@PAUTInitialTransform@TAnimatedCinematicData@@PAU12@@opt@@YAXPAUTInitialTransform@TAnimatedCinematicData@@00@Z
// FUNCTION: SHH 0x10ef1700 ?SetAllocLength@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEXH@Z
// FUNCTION: SHH 0x10ef1930 ?Allocate@?$TArray@UTShot@TAnimatedCinematicData@@@@CAPAUTShot@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x10ef1980 ?SetAllocLength@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAEXH@Z
// FUNCTION: SHH 0x10ef1b30 ?Allocate@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@CAPAPAUTCinematicObject@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x10ef1b80 ??$MoveBackwardsOpt@PAUTString@@PAU1@@detail@opt@@YAXPAUTString@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10ef1c40 ??$Move@PAUTInitialTransform@TAnimatedCinematicData@@PAU12@@opt@@YAXPAUTInitialTransform@TAnimatedCinematicData@@00@Z
// FUNCTION: SHH 0x10ef1d00 ?Erase@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEXPAUTShot@TAnimatedCinematicData@@0@Z
// FUNCTION: SHH 0x10ef1e00 ?Erase@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAEXPAPAUTCinematicObject@TAnimatedCinematicData@@0@Z
// FUNCTION: SHH 0x10ef1ee0 ??$placement_new@UTInitialTransform@TAnimatedCinematicData@@U12@@@YAPAUTInitialTransform@TAnimatedCinematicData@@PAXABU01@@Z
