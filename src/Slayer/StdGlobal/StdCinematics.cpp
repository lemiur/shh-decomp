#include "StdCinematics.h"
#include "EGInterface.h"
#include "StdGlobalResource.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdMathMatrix.h"
#include "../Standard/StdSimple.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdFile.h"
#include "../Standard/StdTextReader.h"
#include "../Standard/StdTime.h"
#include <stdlib.h>

int TAnimatedCinematicData::s_iLoadStack;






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

static float S_GetNext_Float(const TFileName& filename, TTextReader& reader, int& index) // FUNCTION: SHH 0x10eecc40 static S_GetNext_Float
{
	if (static_cast<unsigned int>(index) >= reader.nStrings)
		Abort(TErrorString("Cinematic '%s', was expecting a float, but found end of file!", filename.GetFilePath(KEEP_EXT)));
	return TOpCharArray::ToFloat(reader.GetString(index++));
}

static const char* S_GetNext_String(const TFileName& filename, TTextReader& reader, int& index) // FUNCTION: SHH 0x10eecd00 static S_GetNext_String
{
	if (static_cast<unsigned int>(index) >= reader.nStrings)
		Abort(TErrorString("Cinematic '%s', was expecting a string, but found end of file!", filename.GetFilePath(KEEP_EXT)));
	return reader.GetString(index++);
}






bool TAnimatedCinematicData::TCinematicObject::LoadAnims() // STUB: SHH 0x10eeb040 // Resource validity, locking and cleanup order differ.
{
	ASSERT(m_dAnimationFilename.Length());
	ASSERT(!m_dAnimationData.Length());

	bool bResult = true;
	for (int i = 0; i < m_dAnimationFilename.Length(); ++i)
	{
		if (m_dAnimationFilename[i].Length())
		{
			TResource<HavokAnimationAPI::THavokAnimData> handle;
			TFileName filename(m_dAnimationFilename[i], LOWERCASE);
			handle.m_pResBase = IStandard->base.pIF->Res()->GetResource(TIDString(filename.GetFile(REMOVE_EXT)), RESOURCETYPE_SKELETON_ANIM);
			IStandard->base.pIF->Res()->Lock(handle.GetResourceBase(), 0);
			m_dAnimationData.Add(handle);
			if (!handle.IsPtrValid())
			{
				Warning(WARNING_Cinematics, TString("Unable to load cinematic anim component file %s", *m_dAnimationFilename[i]));
				bResult = false;
			}
		}
		else
			m_dAnimationData.Add(TResource<HavokAnimationAPI::THavokAnimData>());
	}

	return bResult;
}


void TAnimatedCinematicData::TCinematicObject::FreeAnims() // STUB: SHH 0x10eeb340 // Resource validity accessor expansion changes the loop and temporary frame.
{
	for (int i = 0; i < m_dAnimationData.Length(); ++i)
	{
		if (m_dAnimationData[i].IsPtrValid())
			IStandard->base.pIF->Res()->Unlock(m_dAnimationData[i].GetResourceBase(), false, false);
	}

	m_dAnimationData.Reset();
}

// STUB: SHH 0x10eeb3f0 ?GetAnimSize@TCinematicObject@TAnimatedCinematicData@@QAEHXZ // The retail resource-manager memory-size query needs the PC class layout.



































TAnimatedCinematicData::TCinematicObject::~TCinematicObject() // STUB: SHH 0x10eeb640 // The inlined FreeAnims loop still differs.
{
	for (int i = 0; i < m_dAnimationData.Length(); ++i)
		if (m_dAnimationData[i].IsPtrValid())
			IStandard->base.pIF->Res()->Unlock(m_dAnimationData[i].GetResourceBase(), false, false);


}








TAnimatedCinematicData::TAnimatedCinematicData() // FUNCTION: SHH 0x10eeb760
	: m_duration(0.0f), m_pCamera(0), m_IsAnimationLoaded(false)
{
}

TAnimatedCinematicData::~TAnimatedCinematicData() // FUNCTION: SHH 0x10eeb830
{
	delete m_pCamera;
	ClearAndDelete(m_dObject);
}


bool TAnimatedCinematicData::GetObjectShotStartingPos(int objectIndex, int shotIndex, TVector& position, TQuat& rotation) // FUNCTION: SHH 0x10eeb900
{
	position = m_dObject[objectIndex]->m_dStartingTransform[shotIndex].m_translation;
	rotation = m_dObject[objectIndex]->m_dStartingTransform[shotIndex].m_rotation;
	return true;
}


bool TAnimatedCinematicData::GetObjectShotStartingPos(int objectIndex, int shotIndex, TMatrix4& transform) // FUNCTION: SHH 0x10eeb9b0
{
	transform = MMatrixFromQuat(m_dObject[objectIndex]->m_dStartingTransform[shotIndex].m_rotation);
	transform.GetTranslation() = m_dObject[objectIndex]->m_dStartingTransform[shotIndex].m_translation;
	return true;
}



bool TAnimatedCinematicData::IsObjectVisible(int index, float time) const // FUNCTION: SHH 0x10eeba80
{
	return true;
}


int TAnimatedCinematicData::GetShotIndex(float time) const // FUNCTION: SHH 0x10eeba90
{
	for (int i = 0; i < m_dShot.Length(); ++i)
	{
		if (time >= m_dShot[i].m_startTime && time < m_dShot[i].m_endTime)
			return i;
	}

	return m_dShot.Length() - 1;

}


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

void TAnimatedCinematicData::FreeAnims() // FUNCTION: SHH 0x10eebc10
{
	if (m_pCamera)
		m_pCamera->FreeAnims();

	for (int i = 0; i < m_dObject.Length(); ++i)
		m_dObject[i]->FreeAnims();

	m_IsAnimationLoaded = false;
}

int TAnimatedCinematicData::GetAnimSize() const // FUNCTION: SHH 0x10eebc90
{

	int nSize = 0;
	if (m_pCamera)
		nSize += m_pCamera->GetAnimSize();

	for (int i = 0; i < m_dObject.Length(); ++i)
		nSize += m_dObject[i]->GetAnimSize();

	return nSize;
}


void* TAnimatedCinematicData::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // STUB: SHH 0x10eebd20 // Parser control flow and cleanup differ, including camera, bone and transform handling.
{
	TAnimatedCinematicData* pDst = new TAnimatedCinematicData;

	TTextReader reader(archive, archiveLength, TTextReaderParams(" ", "'\"", " \t", "#"));
	int scanIndex = 0;
	S_GetNext(filename, "Version", reader, scanIndex);
	int version = S_GetNext_Int(filename, reader, scanIndex);
	if (version != 1)
		Abort(TErrorString("Cinematic %s claims version number %d, but only version 1 is supported!", filename.GetFilePath(KEEP_EXT), version));

	S_GetNext(filename, "Time", reader, scanIndex);
	pDst->m_duration = S_GetNext_Float(filename, reader, scanIndex);
	pDst->m_duration = static_cast<float>(TTickTime::TimeToTicks(pDst->m_duration));



	ASSERTMSG(pDst->m_duration > 0 && pDst->m_duration < 30000, TErrorString("Cinematic %s, duration is claimed to be %.3f, but this is not a valid number!", filename.GetFilePath(KEEP_EXT), pDst->m_duration));

	if (S_IsNext(filename, "Nextsegment", reader, scanIndex))
	{
		pDst->m_nameOfNextShot.Set("%s", S_GetNext_String(filename, reader, scanIndex));
		TString justFilename(filename.GetFile(KEEP_EXT));
		justFilename.Path_GetName();
		justFilename.ToUpper();
		TString nextShotUpper(pDst->m_nameOfNextShot);
		nextShotUpper.ToUpper();
		ASSERTMSG(!(nextShotUpper == justFilename), TErrorString("Cinematic %s points to itself for the NextSegment!  Circular references are not allowed!", filename.GetFilePath(KEEP_EXT)));
	}

	while (static_cast<unsigned int>(scanIndex) != reader.nStrings)
	{
		const char* pAnim = S_GetNext_String(filename, reader, scanIndex);
		S_GetNext(filename, ":", reader, scanIndex);
		const char* pMesh = S_GetNext_String(filename, reader, scanIndex);
		S_GetNext(filename, ":", reader, scanIndex);

		ASSERTMSG(!StrNICmp(pAnim, filename.GetFile(KEEP_EXT), StrLen(filename.GetFile(KEEP_EXT))), TErrorString("Cinematic %s, object name %s doesn't follow the convention...the anim name must start with the HKC name", filename.GetFilePath(KEEP_EXT), pAnim));
		const char* pEntity = pAnim + StrLen(filename.GetFile(KEEP_EXT));
		if (*pEntity == '_')
			++pEntity;

		TCinematicObject* pObject = new TCinematicObject;
		pObject->m_boneCount = -1;
		pObject->m_entityName = TString("%s", pEntity);
		pObject->m_meshName = pMesh;
		pObject->m_meshName.Path_StripExt();
		pObject->m_entityName.Path_StripExt();

		TString animFile("%s", pAnim);
		animFile.Path_StripExt();
		pObject->m_dAnimationFilename.Add(animFile);

		bool bCamera = false;
		if (S_IsNext(filename, "camera", reader, scanIndex))
		{

			ASSERTMSG(!pDst->m_pCamera, TErrorString("Cinematic %s has more than one camera!", filename.GetFilePath(KEEP_EXT)));

			pObject->m_meshName.Set("");
			pDst->m_pCamera = pObject;
			bCamera = true;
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
			Abort(TErrorString("Cinematic %s, object name %s is given a type of '%s', but the only valid values are skinned, unskinned, and camera", filename.GetFilePath(KEEP_EXT), pAnim, S_GetNext_String(filename, reader, scanIndex)));
		}

		if (!bCamera)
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
	pDst->m_dShotNameList.Add(TString(filename.GetFile(REMOVE_EXT)));

	return pDst;
}














// STUB: SHH 0x10eecdb0 ?Resource_Init@TAnimatedCinematicData@@SAXPAX@Z // The resource-manager call needs the PC class layout and virtual declaration.





























void TAnimatedCinematicData::Resource_Unload(void* pData) // FUNCTION: SHH 0x10eecf90
{
	TAnimatedCinematicData* pCinematic = static_cast<TAnimatedCinematicData*>(pData);
	delete pCinematic;
}

void TAnimatedCinematicData::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // STUB: SHH 0x10eecfe0 // Dependency parser token branches and their temporary lifetimes differ.
{
	TTextReader reader(archive, archive.Length(), TTextReaderParams(" ", "'\"", " \t", "#"));
	TString filename(archive.GetName());
	int scanIndex = 0;

	S_GetNext(TFileName(filename, LOWERCASE), "Version", reader, scanIndex);
	S_GetNext_Int(TFileName(filename, LOWERCASE), reader, scanIndex);
	S_GetNext(TFileName(filename, LOWERCASE), "Time", reader, scanIndex);
	S_GetNext_Float(TFileName(filename, LOWERCASE), reader, scanIndex);

	if (S_IsNext(TFileName(filename, LOWERCASE), "Nextsegment", reader, scanIndex))
	{
		const char* pNextShot = S_GetNext_String(TFileName(filename, LOWERCASE), reader, scanIndex);
		TFileDependency& dependency = fileDependencies[fileDependencies.Add(TFileDependency())];
		dependency.m_strFileName = TIDString(pNextShot);
		dependency.m_iFileType = RESOURCETYPE_CINEMATIC;
		dependency.m_iStreamGroup = IStandard->base.pIF->Res()->QueryStreamingGroup();
	}

	while (static_cast<unsigned int>(scanIndex) != reader.nStrings)
	{
		TString strAnim(S_GetNext_String(TFileName(filename, LOWERCASE), reader, scanIndex));

		if (strAnim.Length())
		{
			TFileDependency& dependency = fileDependencies[fileDependencies.Add(TFileDependency())];
			strAnim.Path_StripExt();
			dependency.m_strFileName = TIDString(strAnim);
			dependency.m_iFileType = RESOURCETYPE_SKELETON_ANIM;
			dependency.m_iStreamGroup = IStandard->base.pIF->Res()->QueryStreamingGroup();
		}

		S_GetNext(TFileName(filename, LOWERCASE), ":", reader, scanIndex);
		TString strModel(S_GetNext_String(TFileName(filename, LOWERCASE), reader, scanIndex));
		S_GetNext(TFileName(filename, LOWERCASE), ":", reader, scanIndex);

		bool bCamera = S_IsNext(TFileName(filename, LOWERCASE), "camera", reader, scanIndex);
		if (!bCamera && !S_IsNext(TFileName(filename, LOWERCASE), "skinned", reader, scanIndex)
			&& !S_IsNext(TFileName(filename, LOWERCASE), "unskinned", reader, scanIndex))
		{
			Abort(TErrorString("Cinematic %s, object name %s is given a type of '%s', but the only valid values are skinned, unskinned, and camera", *filename, *strAnim, S_GetNext_String(TFileName(filename, LOWERCASE), reader, scanIndex)));
		}

		if (!bCamera)
		{
			S_GetNext(TFileName(filename, LOWERCASE), ":", reader, scanIndex);
			S_GetNext_Float(TFileName(filename, LOWERCASE), reader, scanIndex);
			S_GetNext_Float(TFileName(filename, LOWERCASE), reader, scanIndex);
			S_GetNext_Float(TFileName(filename, LOWERCASE), reader, scanIndex);
			S_GetNext_Float(TFileName(filename, LOWERCASE), reader, scanIndex);
			S_GetNext_Float(TFileName(filename, LOWERCASE), reader, scanIndex);
			S_GetNext_Float(TFileName(filename, LOWERCASE), reader, scanIndex);
			S_GetNext_Float(TFileName(filename, LOWERCASE), reader, scanIndex);
		}
	}
}






























void TAnimatedCinematicData::IntegrateSequentialShot(TAnimatedCinematicData* pNextShot) // STUB: SHH 0x10eed7d0 // Sequential shot integration differs in array insertion and transform copy paths.
{
	ASSERTMSG((m_pCamera == NULL) == (pNextShot->m_pCamera == NULL), TErrorString("You have a chain of cinematics (%s), but some have cameras while others don't.  They must either all have cameras or none have cameras.", m_filename.GetFilePath(KEEP_EXT)));

	int nOriginalShots = m_dShot.Length();
	m_dShotNameList.Add(pNextShot->m_dShotNameList);
	m_dShot.Add(pNextShot->m_dShot);
	for (int i = nOriginalShots; i < m_dShot.Length(); ++i)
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
	identity.m_translation.pad = 1.0f;
	identity.m_rotation.Set(0.0f, 0.0f, 0.0f, 1.0f);

	for (int i = 0; i < pNextShot->m_dObject.Length(); ++i)
	{
		bool bFound = false;
		for (int j = 0; j < m_dObject.Length(); ++j)
		{
			if (StrICmp(*pNextShot->m_dObject[i]->m_entityName, *m_dObject[j]->m_entityName) == 0)
			{
				m_dObject[j]->m_dAnimationFilename.Add(pNextShot->m_dObject[i]->m_dAnimationFilename);
				m_dObject[j]->m_dAnimationData.Add(pNextShot->m_dObject[i]->m_dAnimationData);
				m_dObject[j]->m_dStartingTransform.Add(pNextShot->m_dObject[i]->m_dStartingTransform);
				bFound = true;
				break;
			}
		}

		if (!bFound)
		{
			TCinematicObject* pDst = new TCinematicObject;
			*pDst = *pNextShot->m_dObject[i];
			for (int j = 0; j < nOriginalShots; ++j)
			{
				pDst->m_dAnimationFilename.InsertAtIndex(0, TString(""));
				if (pDst->m_dAnimationData.Length())
					pDst->m_dAnimationData.InsertAtIndex(0, TResource<HavokAnimationAPI::THavokAnimData>());
				if (pDst->m_dStartingTransform.Length())
					pDst->m_dStartingTransform.InsertAtIndex(0, identity);
			}
			m_dObject.Add(pDst);
		}
	}

	for (int i = 0; i < m_dObject.Length(); ++i)
	{
		while (m_dObject[i]->m_dAnimationFilename.Length() < m_dShot.Length())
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
// STUB: SHH 0x10ef00c0 ??0TInitialTransform@TAnimatedCinematicData@@QAE@ABU01@@Z // The initial transform copy needs the original vector and quaternion copy behavior.
// FUNCTION: SHH 0x10ef0160 ??_E?$TArray@UTShot@TAnimatedCinematicData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef01a0 ??_E?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@UAEPAXI@Z

template void TArray<TString>::InsertAtIndex(int, const TString&);
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::InsertAtIndex(int, const TResource<HavokAnimationAPI::THavokAnimData>&);
// FUNCTION: SHH 0x10eeedb0 ?InsertAtIndex@?$TArray@UTString@@@@QAEXHABUTString@@@Z
// FUNCTION: SHH 0x10eeeeb0 ?InsertAtIndex@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEXHABU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@Z
// FUNCTION: SHH 0x10eeefb0 ??0?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAE@XZ
// STUB: SHH 0x10eef030 ??1?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@UAE@XZ // Shared array cleanup emits a different erase path or referent.
// STUB: SHH 0x10eef140 ??4?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEAAU0@ABU0@@Z // Shared array assignment uses a different clearing and copy path.
// FUNCTION: SHH 0x10eef220 ?OnHeapSwitch@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@UAEXXZ
// STUB: SHH 0x10eef260 ?OnHeapReset@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@UAEXXZ // Shared array cleanup emits a different erase path or referent.
// STUB: SHH 0x10eef340 ?Add@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXABU1@@Z // Shared array growth, element construction and exception cleanup differ.
// STUB: SHH 0x10eef3d0 ?Add@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEHABUTInitialTransform@TAnimatedCinematicData@@@Z // Shared array growth, element construction and exception cleanup differ.
// FUNCTION: SHH 0x10eef630 ?InsertAtIndex@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXHABUTInitialTransform@TAnimatedCinematicData@@@Z
// FUNCTION: SHH 0x10eef730 ??0?$TArray@UTShot@TAnimatedCinematicData@@@@QAE@XZ
// STUB: SHH 0x10eef7b0 ??1?$TArray@UTShot@TAnimatedCinematicData@@@@UAE@XZ // Shared array cleanup emits a different erase path or referent.
// FUNCTION: SHH 0x10eef8c0 ?OnHeapSwitch@?$TArray@UTShot@TAnimatedCinematicData@@@@UAEXXZ
// STUB: SHH 0x10eef900 ?OnHeapReset@?$TArray@UTShot@TAnimatedCinematicData@@@@UAEXXZ // Shared array cleanup emits a different erase path or referent.
// STUB: SHH 0x10eef9e0 ?Add@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEXABU1@@Z // Shared array growth, element construction and exception cleanup differ.
// STUB: SHH 0x10eefa70 ?Add@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEHABUTShot@TAnimatedCinematicData@@@Z // Shared array growth, element construction and exception cleanup differ.
// FUNCTION: SHH 0x10eefbd0 ??0?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAE@XZ
// STUB: SHH 0x10eefc50 ??1?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@UAE@XZ // Shared array cleanup emits a different erase path or referent.
// FUNCTION: SHH 0x10eefd40 ?OnHeapSwitch@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@UAEXXZ
// STUB: SHH 0x10eefd80 ?OnHeapReset@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@UAEXXZ // Shared array cleanup emits a different erase path or referent.
// STUB: SHH 0x10eefe40 ?Add@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAEHABQAUTCinematicObject@TAnimatedCinematicData@@@Z // Shared array growth, element construction and exception cleanup differ.
// FUNCTION: SHH 0x10eeffa0 ??$ClearAndDelete@U?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@@@YAXAAU?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@@Z
// STUB: SHH 0x10ef01e0 ?Insert@?$TArray@UTString@@@@QAEPAUTString@@PAU2@ABU2@@Z // The shared pointer-position TArray::Insert overload still needs its definition.
// STUB: SHH 0x10ef04a0 ?Insert@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@PAU2@ABU2@@Z // The shared pointer-position TArray::Insert overload still needs its definition.
// STUB: SHH 0x10ef0770 ?Reset@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXXZ // Shared array cleanup emits a different erase path or referent.
// FUNCTION: SHH 0x10ef0840 ?At@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEAAUTInitialTransform@TAnimatedCinematicData@@H@Z
// STUB: SHH 0x10ef0930 ?Insert@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEPAUTInitialTransform@TAnimatedCinematicData@@PAU23@ABU23@@Z // The shared pointer-position TArray::Insert overload still needs its definition.
// FUNCTION: SHH 0x10ef0cc0 ?Erase@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXPAUTInitialTransform@TAnimatedCinematicData@@0@Z
// FUNCTION: SHH 0x10ef0dc0 ?Expand@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@AAEXH@Z
// STUB: SHH 0x10ef0e60 ?MoveToNewBuffer@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@AAEXXZ // Shared array buffer movement uses a different copy or erase referent.
// FUNCTION: SHH 0x10ef0ee0 ??$Add@PBUTInitialTransform@TAnimatedCinematicData@@@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXPBUTInitialTransform@TAnimatedCinematicData@@0@Z
// FUNCTION: SHH 0x10ef0f20 ?At@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEAAUTShot@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x10ef1010 ?Expand@?$TArray@UTShot@TAnimatedCinematicData@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef10b0 ?MoveToNewBuffer@?$TArray@UTShot@TAnimatedCinematicData@@@@AAEXXZ
// FUNCTION: SHH 0x10ef1190 ??$Add@PBUTShot@TAnimatedCinematicData@@@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEXPBUTShot@TAnimatedCinematicData@@0@Z
// FUNCTION: SHH 0x10ef11d0 ?Clear@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAEXXZ
// FUNCTION: SHH 0x10ef1250 ?At@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAEAAPAUTCinematicObject@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x10ef1340 ?Expand@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef13e0 ?MoveToNewBuffer@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@AAEXXZ
// STUB: SHH 0x10ef1490 ?SetAllocLength@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@QAEXH@Z // Buffer relocation and exception cleanup differ in the shared array implementation.
// STUB: SHH 0x10ef15f0 ?Allocate@?$TArray@UTInitialTransform@TAnimatedCinematicData@@@@CAPAUTInitialTransform@TAnimatedCinematicData@@H@Z // Shared array allocation emits different level-heap routing.
// STUB: SHH 0x10ef1640 ??$UninitializedCopy@PAUTInitialTransform@TAnimatedCinematicData@@PAU12@@opt@@YAXPAUTInitialTransform@TAnimatedCinematicData@@00@Z // Initial-transform copy construction emits a different helper call set.
// STUB: SHH 0x10ef1700 ?SetAllocLength@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEXH@Z // Buffer relocation and exception cleanup differ in the shared array implementation.
// STUB: SHH 0x10ef1930 ?Allocate@?$TArray@UTShot@TAnimatedCinematicData@@@@CAPAUTShot@TAnimatedCinematicData@@H@Z // Shared array allocation emits different level-heap routing.
// STUB: SHH 0x10ef1980 ?SetAllocLength@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAEXH@Z // Buffer relocation and exception cleanup differ in the shared array implementation.
// STUB: SHH 0x10ef1b30 ?Allocate@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@CAPAPAUTCinematicObject@TAnimatedCinematicData@@H@Z // Shared array allocation emits different level-heap routing.
// STUB: SHH 0x10ef1b80 ??$MoveBackwardsOpt@PAUTString@@PAU1@@detail@opt@@YAXPAUTString@@00U?$IsPODTag@$0A@@01@@Z // The backward-move instance is emitted by the missing pointer-position Insert overload.
// STUB: SHH 0x10ef1c40 ??$Move@PAUTInitialTransform@TAnimatedCinematicData@@PAU12@@opt@@YAXPAUTInitialTransform@TAnimatedCinematicData@@00@Z // The inlined initial-transform copy and floating-point fields differ.
// FUNCTION: SHH 0x10ef1d00 ?Erase@?$TArray@UTShot@TAnimatedCinematicData@@@@QAEXPAUTShot@TAnimatedCinematicData@@0@Z
// FUNCTION: SHH 0x10ef1e00 ?Erase@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QAEXPAPAUTCinematicObject@TAnimatedCinematicData@@0@Z
// STUB: SHH 0x10ef1ee0 ??$placement_new@UTInitialTransform@TAnimatedCinematicData@@U12@@@YAPAUTInitialTransform@TAnimatedCinematicData@@PAXABU01@@Z // The initial-transform placement copy still differs in member initialization.
