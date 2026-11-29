#include "FXGroupTemplate.h"
#include "FXEventMapper.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "StdAssert.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include "StdMathTrig.h"
#include "StdSimple.h"

#include "StdFile.h"








// GLOBAL: SHH 0x11dfd348
TArray<TString> TFXGroupTemplate::m_strFadeDistance;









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

void TFXGroupTemplate::SetName(const char* strName) // FUNCTION: SHH 0x1100eaf0
{
	m_strName.Set("%s", strName);
}

const char* TFXGroupTemplate::GetName() // FUNCTION: SHH 0x1100eb20
{
	return *m_strName;
}

TFXEventMapper* TFXGroupTemplate::GetEventMapper(int nIndex) // STUB: SHH 0x1100eb40 // The retail mapper lookup contains an additional initialized local.
{

	TFXEventMapper* pEventMapper = 0;

	if (nIndex >= 0 && nIndex < m_dEventArray.Length())
	{
		pEventMapper = m_dEventArray[nIndex];
	}

	return pEventMapper;
}

int TFXGroupTemplate::GetEventMapperCount() // FUNCTION: SHH 0x1100eb90
{
	return m_dEventArray.Length();
}

TFXEventMapper* TFXGroupTemplate::AppendEventMapper() // FUNCTION: SHH 0x1100ebb0
{
	m_dEventArray.Add(new TFXEventMapper);

	return m_dEventArray[m_dEventArray.Length() - 1];
}

bool TFXGroupTemplate::DeleteEventMapper(int nIndex) // STUB: SHH 0x1100ec60 // The shared array removal expands in this caller where retail makes a call.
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

void TFXGroupTemplate::DeleteEventMappersWithParent(TFXEventMapper* pEventMapper) // STUB: SHH 0x1100ef00 // The recursive parent-name matching and deletion loop still need reconstruction.
{

















}

void TFXGroupTemplate::SetRenderMode(EParticleGroupRenderMode nRenderMode) // FUNCTION: SHH 0x1100f120
{
	m_nRenderMode = nRenderMode;
}

EParticleGroupRenderMode TFXGroupTemplate::GetRenderMode() // FUNCTION: SHH 0x1100f140
{
	return static_cast<EParticleGroupRenderMode>(m_nRenderMode);
}

void TFXGroupTemplate::SetBoundingRadius(float fRadius) // FUNCTION: SHH 0x1100f160
{
	m_fBoundingRadius = fRadius;
}

float TFXGroupTemplate::GetBoundingRadius() // FUNCTION: SHH 0x1100f180
{
	return m_fBoundingRadius;
}

void TFXGroupTemplate::SetFadeDistance(int nFade) // FUNCTION: SHH 0x1100f1a0
{
	m_nFadeDistance = static_cast<EParticleFadeDistance>(nFade);
}

int TFXGroupTemplate::GetFadeDistance() // FUNCTION: SHH 0x1100f1c0
{
	return m_nFadeDistance;
}

void TFXGroupTemplate::SetPullDistance(float fDistance) // STUB: SHH 0x1100f1e0 // The clamp expands with different conditional branches and temporary homes.
{
	m_fCamPullPercentage = MMin(MMax(fDistance * 0.01f, 0.0f), 1.0f);
}

float TFXGroupTemplate::GetPullDistance() // FUNCTION: SHH 0x1100f270
{
	return m_fCamPullPercentage;
}

void TFXGroupTemplate::EnableFlags(int nRemove, int nAdd) // FUNCTION: SHH 0x1100f290
{
	m_flgFlags |= nAdd;
	m_flgFlags &= ~nRemove;
}

bool TFXGroupTemplate::IsFlagged(int nFlag) // FUNCTION: SHH 0x1100f2c0
{
	return (m_flgFlags & nFlag) != 0;
}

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

bool TFXGroupTemplate::ContainsTemplate(const char* pszTemplateName) // STUB: SHH 0x1100f4e0 // The main body compares exactly and the two TString unwind funclets still differ.
{

	TFXEventMapper* pMapper = 0;
	TString strTemplateName(pszTemplateName);
	TString strMapName;
	int nCount = GetEventMapperCount();
	for (int i = 0; i < nCount; ++i)
	{
		pMapper = GetEventMapper(i);
		if (pMapper)
		{
			strMapName = pMapper->GetTemplateName();
			if (StrICmp(*strTemplateName, *strMapName) == 0)
			{
				return true;
			}
		}
	}



	return false;

}

bool TFXGroupTemplate::Serialize(TArchive& aArchive, TString& strError) // STUB: SHH 0x1100f5f0 // The legacy and current particle-group archive layouts still need reconstruction.
{






























































































































































	return false;
}

void* TFXGroupTemplate::ResourceSerialize(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData) // STUB: SHH 0x1100fc10 // The EIFF loader still needs its particle dependency and error path reconstructed.
{





























































	return 0;
}

void TFXGroupTemplate::ResourceFree(void* pData) // FUNCTION: SHH 0x1100fed0
{
	delete static_cast<TFXGroupTemplate*>(pData);
}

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

void TFXGroupTemplate::Setup() // FUNCTION: SHH 0x11010140
{
	TResourceManager::RegisterAssetType(RESOURCETYPE_PARTICLE_GROUP, false, ResourceSerialize, 0, ResourceFree, 0, Resource_GetDependencies, 0);
}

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

void TFXGroupTemplate::GetOptionsList(TOptionsList&) // STUB: SHH 0x110102a0 // The PC editor options need the canonical TOptionsList declarations.
{
}
// Compiler-generated in this object:
// FUNCTION: SHH 0x11011240 ??_E?$TArray@PAUTFXEventMapper@@@@UAEPAXI@Z

// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11010d80 ??0?$TArray@PAUTFXEventMapper@@@@QAE@XZ
// STUB: SHH 0x11010e00 ??1?$TArray@PAUTFXEventMapper@@@@UAE@XZ // The shared TArray body compiles with different locals or unwind data for this instance.
// FUNCTION: SHH 0x11010ef0 ?Clear@?$TArray@PAUTFXEventMapper@@@@QAEXXZ
// FUNCTION: SHH 0x11010f70 ?OnHeapSwitch@?$TArray@PAUTFXEventMapper@@@@UAEXXZ
// STUB: SHH 0x11010fb0 ?OnHeapReset@?$TArray@PAUTFXEventMapper@@@@UAEXXZ // The shared TArray body compiles with different locals or unwind data for this instance.
// STUB: SHH 0x11011070 ?Add@?$TArray@PAUTFXEventMapper@@@@QAEHABQAUTFXEventMapper@@@Z // The shared TArray body compiles with different locals or unwind data for this instance.
// STUB: SHH 0x110111d0 ?Remove@?$TArray@PAUTFXEventMapper@@@@QAE_NH@Z // The unrecovered caller path still needs to emit this TArray instance.
// FUNCTION: SHH 0x11011280 ?At@?$TArray@PAUTFXEventMapper@@@@QAEAAPAUTFXEventMapper@@H@Z
// FUNCTION: SHH 0x11011370 ?Erase@?$TArray@PAUTFXEventMapper@@@@QAEXPAPAUTFXEventMapper@@0@Z
// FUNCTION: SHH 0x11011450 ?Expand@?$TArray@PAUTFXEventMapper@@@@AAEXH@Z
// FUNCTION: SHH 0x110114f0 ?MoveToNewBuffer@?$TArray@PAUTFXEventMapper@@@@AAEXXZ
// STUB: SHH 0x110115a0 ?SetAllocLength@?$TArray@PAUTFXEventMapper@@@@QAEXH@Z // The shared TArray body compiles with different locals or unwind data for this instance.
// STUB: SHH 0x11011750 ?Allocate@?$TArray@PAUTFXEventMapper@@@@CAPAPAUTFXEventMapper@@H@Z // The shared TArray body compiles with different locals or unwind data for this instance.
