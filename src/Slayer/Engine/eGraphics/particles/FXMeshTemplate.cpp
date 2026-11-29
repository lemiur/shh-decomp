// FXMeshTemplate.cpp -- mesh effect resource and modifiers

#include "FXMeshTemplate.h"
#include "StdSimple.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "../../../StdGlobal/EGInterface.h"






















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
bool TFXMeshTemplate::PreCache() // STUB: SHH 0x11011b60 // The filename lifetimes and resource-cache argument setup differ.
{
	Mem_PushCategory("FXMesh", MEMORYGROUP_FX_UI);
	IStandard->base.pIF->pRes->PreCache(TFileName(*m_strMeshName, LOWERCASE), RESOURCETYPE_MODEL, 0);
	m_pModelTemplate.m_pResBase = IStandard->base.pIF->pRes->GetResource(TIDString(TFileName(*m_strMeshName, LOWERCASE).GetFile(REMOVE_EXT)), RESOURCETYPE_MODEL);
	IStandard->base.pIF->pRes->Lock(m_pModelTemplate.m_pResBase, 0);
	Mem_PopCategory("FXMesh");
	return m_pModelTemplate.IsPtrValid();
}






// STUB: SHH 0x11011d10 // void TFXMeshTemplate::Serialize(TArchive& aArchive) // The archive version and editor option branches are unresolved.




























































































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



// STUB: SHH 0x11012370 // void TFXMeshTemplate::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // The archive reader and file-dependency array element types are unresolved.







































// STUB: SHH 0x11012590 (no PDB evidence: ?GetTemplateOptions@TFXMeshTemplate@@UAEXAAUTOptionsList@@@Z) // The PC options-list operations are unresolved.


// Compiler-generated in this object:
// FUNCTION: SHH 0x11013ec0 ??_GTFXMeshTemplate@@UAEPAXI@Z

