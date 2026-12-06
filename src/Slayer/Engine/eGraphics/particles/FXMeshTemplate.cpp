// FXMeshTemplate.cpp -- mesh effect resource and modifiers

#include "FXMeshTemplate.h"
#include "StdSimple.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdFile.h"
#include "StdDynArray.hpp"
#include <string.h>


















// TFXMeshTemplate::TFXMeshTemplate
TFXMeshTemplate::TFXMeshTemplate() : m_fLifetime(5.0f), m_flgOptions(0), m_bRequiresMaterialOveride(false) // FUNCTION: SHH 0x110117a0
{
	m_aRotation.x = 0.0f;
	m_aRotation.y = 0.0f;
	m_aRotation.z = 0.0f;
	m_aOffset.x = 0.0f;
	m_aOffset.y = 0.0f;
	m_aOffset.z = 0.0f;
	m_aTextureCoords.u = 0.0f;
	m_aTextureCoords.v = 0.0f;
}
// TFXMeshTemplate::~TFXMeshTemplate
TFXMeshTemplate::~TFXMeshTemplate() // FUNCTION: SHH 0x11011a20
{
	TEInterface* pInterface = IStandard->base.pIF;
	if (pInterface->pStaticParams)
		IStandard->base.pIF->Res()->Unlock(m_pModelTemplate.m_pResBase, false, false);
}


// TFXMeshTemplate::Setup
void TFXMeshTemplate::Setup() // FUNCTION: SHH 0x11011b30
{
	TResourceManager::RegisterAssetType(RESOURCETYPE_MESHFX_TEMPLATE, false, ResourceSerialize, 0, ResourceFree, 0, Resource_GetDependencies, 0);
}
// TFXMeshTemplate::PreCache
bool TFXMeshTemplate::PreCache() // FUNCTION: SHH 0x11011b60
{
	Mem_PushCategory("FXMesh", MEMORYGROUP_FX_UI);
	IStandard->base.pIF->Res()->PreCache(*m_strMeshName, RESOURCETYPE_MODEL, 0);
	IStandard->base.pIF->Res()->GetResource(m_pModelTemplate, *m_strMeshName, RESOURCETYPE_MODEL);
	IStandard->base.pIF->Res()->Lock(m_pModelTemplate.m_pResBase, 0);
	Mem_PopCategory("FXMesh");
	return m_pModelTemplate.IsPtrValid();
}






void TFXMeshTemplate::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x11011d10
{
	if (aArchive.IsFileEIFF() || !aArchive.IsReading())
	{
		aArchive.BeginEIFFMode();
		aArchive.ChunkBegin("MTMC", -1, 0xff, false);
	}
	else if (aArchive.IsReading())
	{
		aArchive << aArchive.version;
	}

	aArchive << m_strMeshName;
	aArchive << m_strMeshFilename;
	aArchive << m_strBoneAnimFilename;
	aArchive << m_fLifetime;
	aArchive << m_aColor;
	aArchive << m_anOpacity;
	aArchive << m_aScale;
	aArchive << m_aOffset;
	aArchive << m_aRotation;
	aArchive << m_aTextureCoords;

	int nFlags = 0;
	if (aArchive.IsReading())
	{
		aArchive << nFlags;
		m_flgOptions = nFlags;
		aArchive.ChunkEnd("MTMC");
	}
	else
	{
		nFlags = m_flgOptions;
		aArchive << nFlags;
		aArchive.ChunkEnd("MTMC");

		aArchive.ChunkBegin("DPND", -1, 0xff, false);
		unsigned int numDependencies = 0;
		if (!m_strMeshFilename.IsEmpty())
			++numDependencies;
		if (!m_strBoneAnimFilename.IsEmpty())
			++numDependencies;
		aArchive << numDependencies;

		unsigned short resourceType = RESOURCETYPE_MODEL;
		unsigned int filenameLength = 0;
		if (!m_strMeshFilename.IsEmpty())
		{
			aArchive << resourceType;
			TString filename = m_strMeshFilename;
			filename.Path_GetName();
			filenameLength = strlen(*filename) + 1;
			aArchive << filenameLength;
			aArchive.Serialize(const_cast<char*>(*filename), filenameLength);
		}

		resourceType = 0xa;
		filenameLength = 0;
		if (!m_strBoneAnimFilename.IsEmpty())
		{
			aArchive << resourceType;
			TString filename = m_strBoneAnimFilename;
			filename.Path_GetName();
			filenameLength = strlen(*filename) + 1;
			aArchive << filenameLength;
			aArchive.Serialize(const_cast<char*>(*filename), filenameLength);
		}
		aArchive.ChunkEnd("DPND");
	}
	aArchive.EndEIFFMode();
}























// TFXMeshTemplate::toString
TString TFXMeshTemplate::toString() const // FUNCTION: SHH 0x110121a0
{
	return TString("TFXMeshTemplate = %s\nMesh = %s\nLifetime = %0.3f\n", *m_strMeshName, *m_strMeshFilename, m_fLifetime) + TFXTemplate::toString();
}
// TFXMeshTemplate::ResourceSerialize
void* TFXMeshTemplate::ResourceSerialize(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData) // FUNCTION: SHH 0x11012270
{
	Mem_PushCategory("Particles", MEMORYGROUP_FX_UI);
	TFXMeshTemplate* pTemplate = new TFXMeshTemplate;
	pTemplate->Serialize(aArchive);
	pTemplate->SetName("");
	Mem_PopCategory("Particles");
	return pTemplate;
}







// TFXMeshTemplate::ResourceFree
void TFXMeshTemplate::ResourceFree(void* pData) // FUNCTION: SHH 0x11012330
{ delete static_cast<TFXMeshTemplate*>(pData); }



void TFXMeshTemplate::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x11012370
{
	if (archive.IsFileEIFF())
	{
		archive.BeginEIFFMode();
		if (archive.version >= 0xb0015)
		{
			archive.ChunkBegin("MTMC", -1, 0xff, false);
			archive.ChunkEnd("MTMC");
			archive.ChunkBegin("DPND", -1, 0xff, false);
			unsigned int numDependencies = 0;
			archive << numDependencies;
			for (int i = 0; i < numDependencies; ++i)
			{
				unsigned short resourceType = 0xffff;
				archive << resourceType;
				unsigned int nameLength = 0;
				archive << nameLength;
				char nameBuf[1024];
				archive.Serialize(nameBuf, nameLength);
				TFileDependency& fileDependency = fileDependencies.AddAndGet(TFileDependency());
				fileDependency.m_iStreamGroup = -1;
				fileDependency.m_iFileType = resourceType;
				fileDependency.m_strFileName = TIDString(nameBuf);
			}
			archive.ChunkEnd("DPND");
		}
		archive.EndEIFFMode();
	}
}








// STUB: SHH 0x11012590 (no PDB evidence: ?GetTemplateOptions@TFXMeshTemplate@@UAEXAAUTOptionsList@@@Z) // The PC options-list operations are unresolved.


// Compiler-generated in this object:
// FUNCTION: SHH 0x11013ec0 ??_GTFXMeshTemplate@@UAEPAXI@Z

