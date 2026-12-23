#include "RenderAPI.h"
#include "ITextureSwap.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include <limits.h>
INSTANCE_IMPLEMENT(ITextureSwap, IEntity) // FUNCTION: SHH 0x10381fc0 // FUNCTION: SHH 0x10381fd0 // FUNCTION: SHH 0x10381fe0 // FUNCTION: SHH 0x10381ff0 // FUNCTION: SHH 0x10382000
// include: c:\slayer\pc\slayer\engine\egraphics
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "Material/RndMaterial.h"
#include "../../GMesh/GMMesh.h"
#include "RndModel.hpp"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
static inline TResourceManager* IResource() { return StdGetInterface()->base.pIF->pRes; }
ITextureSwap::ITextureSwap() : m_TextureName(""), m_TextureNdx(0), m_MaterialNdx(0), m_MeshNdx(0), m_TextureHandle(0) // FUNCTION: SHH 0x10382040
{
}
ITextureSwap::~ITextureSwap() // FUNCTION: SHH 0x10382120
{
	if (m_TextureHandle.IsPtrValid())
		IResource()->Unlock(m_TextureHandle.m_pResBase, false, false);
}
#include "XMLHeader.h"
bool ITextureSwap::Init() // FUNCTION: SHH 0x10382200
{
	TFileName fileName(m_TextureName.GetBufPtr());
	m_TextureHandle = TRndTexture::CreateFromAsset(fileName.GetFile(REMOVE_EXT));
	if (!m_TextureHandle.IsPtrValid())
	{
		Warning((TWarningCategory)2, TString("ITextureSwap (%d): texture \"%s\" does not exist!", GetID(), m_TextureName.GetBufPtr()).GetBufPtr());
		return false;
	}
	return true;
}
// Requests the replacement texture.
void ITextureSwap::PreCache() // FUNCTION: SHH 0x10382370
{
	StdGetInterface()->base.pIF->pRes->PreCache(m_TextureName, RESOURCETYPE_TEXTURE, 0);
}
// Exposes the object, the new texture, and which mesh, material and texture slot to replace.
void ITextureSwap::Prop_Serialize() // FUNCTION: SHH 0x103823e0
{
	Parent::Prop_Serialize();

	TScriptDef* pScriptDef = GetClassScriptDef();

	TProperty* pProp = pScriptDef->Prop_AddInstPtr("Object", m_pObject, 0);

	pProp->SetHelpText("Swap the texture on this object.");
	pProp->nSlayEdPropType = 2;
	pProp = pScriptDef->Prop_AddStr("Texture Name", m_TextureName, 0);
	pProp->SetHelpText("Name of new texture to apply.");

	pProp = pScriptDef->Prop_AddIDStr("Mesh Name", m_meshName, 0);
	pProp->SetHelpText("Name of mesh that is currently in the object. If assigned this overrides any assigned Mesh Index.");


	pProp = pScriptDef->Prop_AddShrtInt("Mesh Index", m_MeshNdx, 0, 0, SHRT_MAX);
	pProp->SetHelpText("Index of mesh that is currently in the object. Can use this value instead of assigning a Mesh Name.");

	pProp = pScriptDef->Prop_AddIDStr("Material Name", m_materialName, 0);
	pProp->SetHelpText("Index of material that is currently on the object. If assigned this overrides any assigned Material Index.");

	pProp = pScriptDef->Prop_AddShrtInt("Material Index", m_MaterialNdx, 0, 0, SHRT_MAX);
	pProp->SetHelpText("Index of material that is currently on the object.  Can use this value instead of assigning a Material Name.");

	pProp = pScriptDef->Prop_AddShrtInt("Texture Index", m_TextureNdx, 0, 0, SHRT_MAX);
	pProp->SetHelpText("Index of texture that is currently on the object. This one will be swapped out when triggered.");
}
// Names the icon that the editor draws for a texture swap.
const char* ITextureSwap::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10382560
{
	return "textureswap";
}
// Adds an editor line to the object whose texture will be swapped.
void ITextureSwap::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10382570
{
	Parent::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataLink(this, m_pObject.GetPtr(), g_colorBlue, true, 1.0f, false));
}


















// Puts the new texture into the chosen slot of the object's material. The mesh and material are found by name
// if one is given, or by index. If either is missing, it only gives a warning.
void ITextureSwap::Trigger() // FUNCTION: SHH 0x10382700
{
	if (!m_TextureHandle.IsPtrValid() || m_pObject.GetPtr() == 0)
		return;

	IObject* pObj = m_pObject;
	TGMMesh* pMesh = m_pObject->Mesh();
	if (!pMesh)
	{
		Warning((TWarningCategory)2, TString("TCinEvent_TextureSwap: object \"%s\" has no mesh!", m_pObject->GetName()));
		return;
	}

	TRndMeshStatic* mesh = 0;
	if (!m_meshName.IsEmpty())
	{
		unsigned short index;
		if (pMesh->m_pModel->GetMesh(m_meshName, index))
		{
			mesh = pMesh->m_pModel->GetMesh(index);
		}
		else
		{
			Warning((TWarningCategory)2, TString("TCinEvent_TextureSwap: object \"%s\" has no mesh %s!", m_pObject->GetName(), m_meshName.ToCharPtr()));
			return;
		}
	}
	else
	{
		mesh = pMesh->m_pModel->GetMesh(m_MeshNdx);
		if (!mesh)
		{
			Warning((TWarningCategory)2, TString("TCinEvent_TextureSwap: object \"%s\" has no mesh #%d!", m_pObject->GetName(), m_MeshNdx));
			return;
		}
	}

	TResource<TRndMaterial> mat(0);
	ASSERT(mesh);
	if (!m_materialName.IsEmpty())
	{
		for (int i = 0; i < mesh->GetNumGeometries(); ++i)
		{
			TIDString name = mesh->GetMaterial(i)->GetNameID();
			if (name == m_materialName)
			{
				mat = mesh->GetMaterial(i);
			}
		}
		if (!mat.IsPtrValid())
		{
			Warning((TWarningCategory)2, TString("TCinEvent_TextureSwap: mesh %d of object \"%s\" has no material %s!", m_MeshNdx, m_pObject->GetName(), m_materialName.ToCharPtr()));
			return;
		}
	}
	else
	{
		mat = mesh->GetMaterial(m_MaterialNdx);
		if (!mat.IsPtrValid())
		{
			Warning((TWarningCategory)2, TString("TCinEvent_TextureSwap: mesh %d of object \"%s\" has no material %d!", m_MeshNdx, m_pObject->GetName(), m_MaterialNdx));
			return;
		}
	}

	ASSERT(mat.IsPtrValid());
	mat->SetTexture(m_TextureNdx, m_TextureHandle);
}






// Compiler-generated in this object:
// FUNCTION: SHH 0x10383590 ??_GITextureSwap@@UAEPAXI@Z
// FUNCTION: SHH 0x10383a50 ??_E?$TScriptDefTemplate@UITextureSwap@@@@UAEPAXI@Z
