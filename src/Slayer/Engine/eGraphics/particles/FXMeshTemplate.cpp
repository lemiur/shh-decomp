// FXMeshTemplate.cpp -- mesh effect resource and modifiers
#include "RenderAPI.h"
#include "FXMeshTemplate.h"
#include "StdSimple.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdFile.h"
#include "StdDynArray.hpp"
#include <string.h>
#include "TOptionsList.h"
#include "TOption.h"
float TFXMeshTemplate::sm_nMatrixCount; // GLOBAL: SHH 0x11dfd370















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




// Reads or writes the mesh name, lifetime and all modulated attributes except distortion. When writing, it also
// adds a dependency list that names the model and bone animation files.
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

// Lists the files a mesh effect needs from its stored dependency chunk, without loading the effect. Adds
// nothing for archives older than version 0xb0015.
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






// Exposes the model file, lifetime, opacity, colour, scale, offset, rotation and texture scrolling to the
// effects editor.
void TFXMeshTemplate::GetTemplateOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x11012590
{
	aOptionsList.Opt_AddFile("Mesh Filename", m_strMeshName, "mdl", "Model Files (*.mdl)|*.mdl|All Files (*.*)|*.*||", "C:\\slayer\\assets\\shv\\engine\\Effects\\Mesh\\Resources\\", 0)->SetHelpText(
		"The name of the .mdl file for this mesh template.  Path and extension are not required.");
	aOptionsList.Opt_AddFloat("Lifetime", m_fLifetime, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The number of seconds that this mesh template lives for.");
	aOptionsList.Opt_AddMod("Opacity", m_anOpacity, 0.0f, 1.0f, "%0.2f", 0)->SetHelpText(
		"The opacity, or transparency, of the model.");

	aOptionsList.Opt_AddGroupPush("Color", 0)->SetHelpText(
		"The color modifier to apply over the model.");
	aOptionsList.Opt_AddMod("Red", m_aColor.r, 0.0f, 1.0f, "%0.2f", 0)->SetHelpText(
		"The color modifier to apply over the model.");
	aOptionsList.Opt_AddMod("Green", m_aColor.g, 0.0f, 1.0f, "%0.2f", 0)->SetHelpText(
		"The color modifier to apply over the model.");
	aOptionsList.Opt_AddMod("Blue", m_aColor.b, 0.0f, 1.0f, "%0.2f", 0)->SetHelpText(
		"The color modifier to apply over the model.");
	aOptionsList.Opt_AddGroupPop("Color", 0);

	aOptionsList.Opt_AddGroupPush("Scale", 0)->SetHelpText(
		"The amount to multiply the size of the model by.");
	aOptionsList.Opt_AddMod("X", m_aScale.x, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The amount to multiply the size of the model by.");
	aOptionsList.Opt_AddMod("Y", m_aScale.y, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The amount to multiply the size of the model by.");
	aOptionsList.Opt_AddMod("Z", m_aScale.z, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The amount to multiply the size of the model by.");
	aOptionsList.Opt_AddGroupPop("Scale", 0);

	aOptionsList.Opt_AddGroupPush("Offset", 0)->SetHelpText(
		"The offset of the model's center from the mesh template's center.");
	aOptionsList.Opt_AddMod("X", m_aOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The offset of the model's center from the mesh template's center.");
	aOptionsList.Opt_AddMod("Y", m_aOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The offset of the model's center from the mesh template's center.");
	aOptionsList.Opt_AddMod("Z", m_aOffset.z, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The offset of the model's center from the mesh template's center.");
	aOptionsList.Opt_AddGroupPop("Offset", 0);

	aOptionsList.Opt_AddGroupPush("Rotation", 0)->SetHelpText(
		"The rotation of the model relative to the mesh template's origin.");
	aOptionsList.Opt_AddMod("X", m_aRotation.x, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The rotation of the model relative to the mesh template's origin.");
	aOptionsList.Opt_AddMod("Y", m_aRotation.y, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The rotation of the model relative to the mesh template's origin.");
	aOptionsList.Opt_AddMod("Z", m_aRotation.z, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The rotation of the model relative to the mesh template's origin.");
	aOptionsList.Opt_AddGroupPop("Rotation", 0);

	aOptionsList.Opt_AddGroupPush("Texture Scrolling", 0)->SetHelpText(
		"Put curves in here to control the horizontal (U) and vertical (V) scrolling of the texture.");
	aOptionsList.Opt_AddMod("U", m_aTextureCoords.u, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddMod("V", m_aTextureCoords.v, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddGroupPop("Texture Scrolling", 0);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11013ec0 ??_GTFXMeshTemplate@@UAEPAXI@Z

