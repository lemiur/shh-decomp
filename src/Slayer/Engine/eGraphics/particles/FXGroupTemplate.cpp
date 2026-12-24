#include "RenderAPI.h"
#include "FXGroupTemplate.h"
#include "FXEventMapper.h"
#include "StdGlobalResource.h"
#include "StdAssert.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include "StdMathTrig.h"
#include "StdSimple.h"
#include "StdFile.h"
#include "../../../StdGlobal/EGInterface.h"
#include <string.h>
#include "TOptionsList.h"
#include "TOption.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }



// GLOBAL: SHH 0x11dfd348
TArray<TString> TFXGroupTemplate::m_strFadeDistance;







// Starts without effects and without fading. The camera pull is set to 5 percent, but it is turned off. The
// first template also fills the list of names for the fade distances.
TFXGroupTemplate::TFXGroupTemplate() // FUNCTION: SHH 0x1100e850
	: m_nRenderMode(EPR_Auto), m_nFadeDistance(EPF_None), m_fBoundingRadius(0.0f),
	  m_bTickOffScreen(false), m_bUseUIList(false), m_fCamPullPercentage(0.05f), m_flgFlags(0), m_flgOptions(0)
{
	if (m_strFadeDistance.IsEmpty())
	{
		m_strFadeDistance.Add("-");
		m_strFadeDistance.Add("None");
		m_strFadeDistance.Add("Near");
		m_strFadeDistance.Add("Medium");
		m_strFadeDistance.Add("Far");
	}
}
TFXGroupTemplate::~TFXGroupTemplate() // FUNCTION: SHH 0x1100e9f0
{
	Clear();
}
// Deletes all event mappers of the group.
void TFXGroupTemplate::Clear() // FUNCTION: SHH 0x1100ea50
{
	for (int i = 0; i < m_dEventArray.Length(); ++i)
	{
		if (m_dEventArray[i])
		{
			delete m_dEventArray[i];
		}
	}

	m_dEventArray.Clear();
}
// Sets the name of the group.
void TFXGroupTemplate::SetName(const char* strName) // FUNCTION: SHH 0x1100eaf0
{
	m_strName.Set("%s", strName);
}
// Returns the name of the group.
const char* TFXGroupTemplate::GetName() // FUNCTION: SHH 0x1100eb20
{
	return *m_strName;
}
// Returns the event mapper at an index, or 0 when the index is out of range.
TFXEventMapper* TFXGroupTemplate::GetEventMapper(int nIndex) // FUNCTION: SHH 0x1100eb40
{
	int nCount = 0; // The original initializes the count and reads the array length directly in the test.
	TFXEventMapper* pReturn = 0;

	if (nIndex >= 0 && nIndex < m_dEventArray.Length())
	{
		pReturn = m_dEventArray[nIndex];
	}

	return pReturn;
}
// Returns the number of event mappers, which is the number of effects in the group.
int TFXGroupTemplate::GetEventMapperCount() // FUNCTION: SHH 0x1100eb90
{
	return m_dEventArray.Length();
}
// Adds a new, empty event mapper to the end of the group and returns it. The group owns it.
TFXEventMapper* TFXGroupTemplate::AppendEventMapper() // FUNCTION: SHH 0x1100ebb0
{
	m_dEventArray.Add(new TFXEventMapper);

	return m_dEventArray[m_dEventArray.Length() - 1];
}
// Deletes the event mapper at an index. Returns false when the index is out of range.
bool TFXGroupTemplate::DeleteEventMapper(int nIndex) // FUNCTION: SHH 0x1100ec60
{
	bool bResult = false;

	if (nIndex >= 0 && nIndex < m_dEventArray.Length())
	{
		if (m_dEventArray[nIndex])
		{
			delete m_dEventArray[nIndex];
		}

		bResult = m_dEventArray.Remove(nIndex);
	}

	return bResult;
}
// Deletes the given event mapper. Returns false when it does not belong to this group.
bool TFXGroupTemplate::DeleteEventMapperObject(TFXEventMapper* pEventMapper) // FUNCTION: SHH 0x1100ed00
{


	bool bResult = false;

	int nIndex = FindEventMapperObject(pEventMapper);
	if (nIndex >= 0)
	{
		bResult = DeleteEventMapper(nIndex);
	}
	return bResult;
}
// Returns the index of the given event mapper, or -1 when it does not belong to this group.
int TFXGroupTemplate::FindEventMapperObject(TFXEventMapper* pEventMapper) // FUNCTION: SHH 0x1100ed40
{
	for (int i = 0; i < m_dEventArray.Length(); ++i)
	{
		if (m_dEventArray[i] == pEventMapper)
		{
			return i;
		}
	}

	return -1;
}
// Returns the index of the first mapper with this template name (ignoring case) and type, or -1.
int TFXGroupTemplate::FindEventMapperNamed(const TString& strName, TFXType aType) // FUNCTION: SHH 0x1100eda0
{
	for (int i = 0; i < m_dEventArray.Length(); ++i)
	{
		if (m_dEventArray[i]->GetTemplateType() == aType)
		{
			if (StrICmp(*strName, *m_dEventArray[i]->GetTemplateName()) == 0)
			{
				return i;
			}
		}
	}
	return -1;

}
// Stores the index of each event mapper's parent mesh, found by name, or -1. Nothing reads the index.
void TFXGroupTemplate::BindMappersToParents() // FUNCTION: SHH 0x1100ee50
{
	for (int i = 0, numMappers = m_dEventArray.Length(); i < numMappers; ++i)
	{
		int nParentIndex = FindEventMapperNamed(m_dEventArray[i]->GetParentMeshName(), FXMESH);

		if (nParentIndex >= 0)
		{
			m_dEventArray[i]->m_nParentIndex = nParentIndex;
		}
		else
		{
			m_dEventArray[i]->m_nParentIndex = -1;
		}
	}
}
// Deletes all event mappers whose parent mesh is the given one; that one itself stays.
void TFXGroupTemplate::DeleteEventMappersWithParent(TFXEventMapper* pEventMapper) // FUNCTION: SHH 0x1100ef00
{
	int i = 0;
	ASSERT(pEventMapper);

	while (i < m_dEventArray.Length())
	{
		ASSERT(m_dEventArray[i]);
		if (StrICmp(*pEventMapper->GetTemplateName(), *m_dEventArray[i]->GetParentMeshName()) == 0)
		{
			ASSERTMSG(pEventMapper != m_dEventArray[i], TString("Tried deleting an Event Mapper that is parented to itself!"));
			delete m_dEventArray[i];
			m_dEventArray.Remove(i);
		}
		else
		{
			++i;
		}
	}
}
// Sets the render mode (automatic, additive or mixed). It is saved with the group, but drawing ignores it.
void TFXGroupTemplate::SetRenderMode(EParticleGroupRenderMode nRenderMode) // FUNCTION: SHH 0x1100f120
{
	m_nRenderMode = nRenderMode;
}
// Returns the render mode; see SetRenderMode().
EParticleGroupRenderMode TFXGroupTemplate::GetRenderMode() // FUNCTION: SHH 0x1100f140
{
	return static_cast<EParticleGroupRenderMode>(m_nRenderMode);
}
// Sets the bounding radius. In the game, only groups on an attachment point take their bounding sphere from it.
void TFXGroupTemplate::SetBoundingRadius(float fRadius) // FUNCTION: SHH 0x1100f160
{
	m_fBoundingRadius = fRadius;
}
// Returns the bounding radius that is saved with the group.
float TFXGroupTemplate::GetBoundingRadius() // FUNCTION: SHH 0x1100f180
{
	return m_fBoundingRadius;
}
// Sets at which distance from the camera the group fades out; takes an EParticleFadeDistance value.
void TFXGroupTemplate::SetFadeDistance(int nFade) // FUNCTION: SHH 0x1100f1a0
{
	m_nFadeDistance = static_cast<EParticleFadeDistance>(nFade);
}
// Returns the fade distance setting as an EParticleFadeDistance value.
int TFXGroupTemplate::GetFadeDistance() // FUNCTION: SHH 0x1100f1c0
{
	return m_nFadeDistance;
}
// Sets how far the group is moved towards the camera, in percent of the distance, from 0 to 100.
void TFXGroupTemplate::SetPullDistance(float fDistance) // FUNCTION: SHH 0x1100f1e0
{
	m_fCamPullPercentage = MClamp(fDistance * 0.01f, 0.0f, 1.0f);
}
// Returns the camera pull as a fraction of the distance: 0.05 means 5 percent.
float TFXGroupTemplate::GetPullDistance() // FUNCTION: SHH 0x1100f270
{
	return m_fCamPullPercentage;
}
// Sets the bits in nAdd and clears those in nRemove; a bit that is in both ends up cleared.
void TFXGroupTemplate::EnableFlags(int nRemove, int nAdd) // FUNCTION: SHH 0x1100f290
{
	m_flgFlags |= nAdd;
	m_flgFlags &= ~nRemove;
}
// Returns whether any of the given flag bits is set.
bool TFXGroupTemplate::IsFlagged(int nFlag) // FUNCTION: SHH 0x1100f2c0
{
	return (m_flgFlags & nFlag) != 0;
}
// Exchanges two event mappers by index. Returns false when both indices are the same.
bool TFXGroupTemplate::Swap(int nIdx1, int nIdx2) // FUNCTION: SHH 0x1100f2e0
{
	bool bResult = false;

	ASSERT((nIdx1 >= 0) && (nIdx1 < m_dEventArray.Length()));
	ASSERT((nIdx2 >= 0) && (nIdx2 < m_dEventArray.Length()));

	if (nIdx1 != nIdx2)
	{
		TFXEventMapper* pMap = m_dEventArray[nIdx1];
		m_dEventArray[nIdx1] = m_dEventArray[nIdx2];
		m_dEventArray[nIdx2] = pMap;

		bResult = true;
	}

	return bResult;
}
// Exchanges two event mappers. Both must belong to this group.
bool TFXGroupTemplate::Swap(TFXEventMapper* pMap1, TFXEventMapper* pMap2) // FUNCTION: SHH 0x1100f3e0
{
	ASSERT(pMap1);
	ASSERT(pMap2);




	int nIdx1 = -1;

	int nIdx2 = -1;

	for (int i = 0; i < m_dEventArray.Length(); ++i)
	{
		if (pMap1 == m_dEventArray[i])
		{
			nIdx1 = i;
		}
		if (pMap2 == m_dEventArray[i]) { nIdx2 = i; }
	}
	return Swap(nIdx1, nIdx2);
}
// Returns whether any effect of the group uses the template with this name, ignoring case.
bool TFXGroupTemplate::ContainsTemplate(const char* pszTemplateName) // FUNCTION: SHH 0x1100f4e0
{

	TFXEventMapper* pMap = 0;
	TString strTemplateName(pszTemplateName);
	TString strMapName;
	int nCount = GetEventMapperCount();
	for (int i = 0; i < nCount; ++i)
	{
		pMap = GetEventMapper(i);
		if (pMap)
		{
			strMapName = pMap->GetTemplateName();
			if (StrICmp(*strTemplateName, *strMapName) == 0)
			{
				return true;
			}
		}
	}



	return false;

}
// Reads or writes the group; older files get defaults. Returns false if the file has no particle group tag.
bool TFXGroupTemplate::Serialize(TArchive& aArchive, TString& strError) // FUNCTION: SHH 0x1100f5f0
{
	bool bReturn = true;

	aArchive.LabelBegin("ParticleGroup");
	unsigned int nFileLength = aArchive.SizePush();

	if (aArchive.IsReading())
	{
		if (aArchive.Tag("GroupVer"))
		{
			int nVer;
			aArchive << nVer;
			aArchive << m_strName;
			if (nVer >= 2)
			{
				aArchive << m_nRenderMode;
				aArchive << m_flgFlags;
			}
			else
			{
				m_nRenderMode = EPR_Auto;
				m_flgFlags = 0;
			}
			if (nVer >= 3)
			{
				aArchive << m_fBoundingRadius;
			}
			else
			{
				m_fBoundingRadius = 100.0f;
			}
			if (nVer >= 4)
			{
				aArchive << m_bTickOffScreen;
			}
			else
			{
				m_bTickOffScreen = true;
			}
			if (nVer >= 5)
			{
				int nFade;
				aArchive << nFade;
				m_nFadeDistance = static_cast<EParticleFadeDistance>(nFade);
			}
			else
			{
				m_nFadeDistance = EPF_None;
			}
			if (nVer < 6)
			{
				m_flgFlags = 0;
			}
			if (nVer >= 7)
			{
				aArchive << m_fCamPullPercentage;
			}
			else
			{
				m_fCamPullPercentage = 0.05f;
			}
			if (nVer >= 8)
			{
				aArchive << m_bUseUIList;
			}
			else
			{
				m_bUseUIList = false;
			}

			int nEventMapCount = m_dEventArray.Length();
			aArchive << nEventMapCount;

			TFXEventMapper* pfxMapper;
			for (int ii = 0; ii < nEventMapCount; ++ii)
			{
				pfxMapper = new TFXEventMapper;
				if (pfxMapper)
				{
					pfxMapper->Serialize(aArchive);
					m_dEventArray.Add(pfxMapper);
				}
			}
		}
		else if (aArchive.Tag("Group"))
		{
			if (IEngine()->pStaticParams)
			{
				TString msg("Loading particle group '%s', the version is obsolete - please close and reopen in the editor... (PACK MODE WILL NOT WORK)", aArchive.GetName());
				Abort(msg);
			}
			aArchive << m_strName;
			m_nRenderMode = EPR_Auto;
			m_flgFlags = 0;
			m_fBoundingRadius = 100.0f;

			int nEventMapCount;
			aArchive << nEventMapCount;

			TFXEventMapper* pfxMapper;
			for (int i = 0; i < nEventMapCount; ++i)
			{
				pfxMapper = new TFXEventMapper;
				if (pfxMapper)
				{
					pfxMapper->Serialize(aArchive);
					m_dEventArray.Add(pfxMapper);
				}
			}
		}
		else
		{
			strError.Set("Particle Group '%s' Tag not found!", aArchive.GetName());
			bReturn = false;
		}
	}
	else
	{
		aArchive.Tag("GroupVer");
		int nVer = 8;
		aArchive << nVer;
		aArchive << m_strName;
		aArchive << m_nRenderMode;
		aArchive << m_flgFlags;
		aArchive << m_fBoundingRadius;
		aArchive << m_bTickOffScreen;
		int nFade = m_nFadeDistance;
		aArchive << nFade;
		aArchive << m_fCamPullPercentage;
		aArchive << m_bUseUIList;

		int nEventMapCount = m_dEventArray.Length();
		aArchive << nEventMapCount;

		for (int i = 0; i < nEventMapCount; ++i)
		{
			if (m_dEventArray[i])
			{
				m_dEventArray[i]->Serialize(aArchive);
			}
		}
	}

	aArchive.LabelEnd();
	aArchive.SizePop();

	return bReturn;
}












// Resource callback: creates a group template and loads it from a plain or a chunked (EIFF) file. The error
// text is dropped, so a file of an unknown format gives an empty group.
void* TFXGroupTemplate::ResourceSerialize(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData) // FUNCTION: SHH 0x1100fc10
{
	Mem_PushCategory("Particles", MEMORYGROUP_FX_UI);


	TFXGroupTemplate* pDst = new TFXGroupTemplate;
	ASSERT(pDst);
	TString strError;

	unsigned int savedPos = aArchive.Pos();


	TEIFFChunkHeader chunkHeader;
	aArchive.Serialize(&chunkHeader, sizeof(TEIFFChunkHeader));

	aArchive.SeekPosition(savedPos);

	bool bIsEIFF = StrICmp("EIFF", chunkHeader.achId) == 0;

	if (bIsEIFF)
	{
		aArchive.BeginEIFFMode();
		aArchive.ChunkBegin("PGPC", -1, 0xff, false);
	}

	pDst->Serialize(aArchive, strError);

	if (bIsEIFF)
	{
		aArchive.ChunkEnd("PGPC");
		if (!aArchive.IsReading())
		{
			aArchive.ChunkBegin("DPND", -1, 0xff, false);
			unsigned int numDependencies = pDst->GetEventMapperCount();
			aArchive << numDependencies;
			for (int i = 0; i < pDst->GetEventMapperCount(); ++i)
			{
				unsigned short resourceType = 0x10;
				aArchive << resourceType;
				TString filename = pDst->GetEventMapper(i)->m_strTemplateName;
				unsigned int filenameLength = strlen(*filename) + 1;
				aArchive << filenameLength;
				aArchive.Serialize(const_cast<char*>(*filename), filenameLength);
			}
			aArchive.ChunkEnd("DPND");
		}
		aArchive.EndEIFFMode();
	}

	Mem_PopCategory("Particles");

	return pDst;
}












// Resource callback: deletes a group template that ResourceSerialize() created.
void TFXGroupTemplate::ResourceFree(void* pData) // FUNCTION: SHH 0x1100fed0
{
	delete static_cast<TFXGroupTemplate*>(pData);
}
// Resource callback: lists the templates that a chunked file depends on; plain or older files list none.
void TFXGroupTemplate::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x1100ff20
{

	if (archive.IsFileEIFF())
	{
		archive.BeginEIFFMode();
		if (archive.version >= 0xB0015)
		{
			archive.ChunkBegin("PGPC", -1, 255, false);
			archive.ChunkEnd("PGPC");
			archive.ChunkBegin("DPND", -1, 255, false);
			unsigned int numDependencies = 0;
			archive << numDependencies;
			for (unsigned int i = 0; i < numDependencies; ++i)
			{
				unsigned short resourceType = 0xffff;
				archive << resourceType;
				char nameBuf[1024];
				unsigned int nameLength = 0;
				archive << nameLength;
				archive.Serialize(nameBuf, nameLength);
				TFileDependency& dependency = fileDependencies.AddAndGet(TFileDependency());
				dependency.m_iStreamGroup = -1;
				dependency.m_iFileType = resourceType;
				dependency.m_strFileName = TIDString(nameBuf);
			}
			archive.ChunkEnd("DPND");
		}
		archive.EndEIFFMode();
	}








}
// Registers particle groups as an asset type with the resource manager.
void TFXGroupTemplate::Setup() // FUNCTION: SHH 0x11010140
{
	TResourceManager::RegisterAssetType(RESOURCETYPE_PARTICLE_GROUP, false, ResourceSerialize, 0, ResourceFree, 0, Resource_GetDependencies, 0);
}
// Returns the group's name and the template names of its effects as text, one per line.
TString TFXGroupTemplate::toString() // FUNCTION: SHH 0x11010170
{
	TString str("+ %s\n", *m_strName);
	for (int i = 0; i < m_dEventArray.Length(); ++i)
	{
		if (m_dEventArray[i])
		{
			str += TString("+--- %s (%d)\n", *m_dEventArray[i]->GetTemplateName(), i);
		}
	}
	return str;
}
// Adds the group's settings to the option list. "Fade By Camera Angle" really turns the camera pull on or off.
void TFXGroupTemplate::GetOptionsList(TOptionsList& options) // FUNCTION: SHH 0x110102a0
{
	if (m_nFadeDistance > EPF_Far)
	{
		m_nFadeDistance = EPF_Far;
	}

	options.Opt_AddFloat("Bound Radius", m_fBoundingRadius, 0.0f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The render radius of a particle group.  All particles outside of this sphere will not render.  CURRENTLY DISABLED.");
	options.Opt_AddIntDropList("Fading Distance", reinterpret_cast<int&>(m_nFadeDistance), m_strFadeDistance, 0)->SetHelpText(
		"The distance, as a percentage of the bounding radius, at which particles will fade away so as not to obscure the camera.  Near: 10%-50%, Medium: 50%-150%, Far: 150%-300%");
	options.Opt_AddFloat("Camera Pull", m_fCamPullPercentage, 0.0f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"When enabled, particles in the group move directly toward the camera by the indicated percentage.");
	options.Opt_AddBool("Tick Offscreen", m_bTickOffScreen, 0)->SetHelpText(
		"When enabled, the group will continue to tick even if it is not on the screen.");
	options.Opt_AddBool("Camera Splat", m_bUseUIList, 0)->SetHelpText(
		"When enabled, the group system will render to the 2D render list.");
	options.Opt_AddFlagBit("Fade By Camera Angle", reinterpret_cast<unsigned int&>(m_flgFlags), 0x10, 0)->SetHelpText(
		"When enabled, particles in the group will fade based on the group's angle to the camera.");
	options.Opt_AddFlagBit("Ignore Z", reinterpret_cast<unsigned int&>(m_flgFlags), 0x04, 0)->SetHelpText(
		"When enabled, particles will ignore the Z buffer and appear in front of all geometry on the scene.");
}
// Compiler-generated in this object:
// FUNCTION: SHH 0x11011240 ??_E?$TArray@PAUTFXEventMapper@@@@UAEPAXI@Z

// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11010d80 ??0?$TArray@PAUTFXEventMapper@@@@QAE@XZ
// FUNCTION: SHH 0x11010e00 ??1?$TArray@PAUTFXEventMapper@@@@UAE@XZ
// FUNCTION: SHH 0x11010ef0 ?Clear@?$TArray@PAUTFXEventMapper@@@@QAEXXZ
// FUNCTION: SHH 0x11010f70 ?OnHeapSwitch@?$TArray@PAUTFXEventMapper@@@@UAEXXZ
// FUNCTION: SHH 0x11010fb0 ?OnHeapReset@?$TArray@PAUTFXEventMapper@@@@UAEXXZ
// FUNCTION: SHH 0x11011070 ?Add@?$TArray@PAUTFXEventMapper@@@@QAEHABQAUTFXEventMapper@@@Z
// FUNCTION: SHH 0x110111d0 ?Remove@?$TArray@PAUTFXEventMapper@@@@QAE_NH@Z
// FUNCTION: SHH 0x11011280 ?At@?$TArray@PAUTFXEventMapper@@@@QAEAAPAUTFXEventMapper@@H@Z
// FUNCTION: SHH 0x11011370 ?Erase@?$TArray@PAUTFXEventMapper@@@@QAEXPAPAUTFXEventMapper@@0@Z
// FUNCTION: SHH 0x11011450 ?Expand@?$TArray@PAUTFXEventMapper@@@@AAEXH@Z
// FUNCTION: SHH 0x110114f0 ?MoveToNewBuffer@?$TArray@PAUTFXEventMapper@@@@AAEXXZ
// FUNCTION: SHH 0x110115a0 ?SetAllocLength@?$TArray@PAUTFXEventMapper@@@@QAEXH@Z
// FUNCTION: SHH 0x11011750 ?Allocate@?$TArray@PAUTFXEventMapper@@@@CAPAPAUTFXEventMapper@@H@Z
