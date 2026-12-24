#include "RenderAPI.h"
#include "TInstRenderData.h"

// Describes a mesh to draw by its path and name, without loading it. Only the pointer to the texture set suffix
// is kept, so its text must stay valid.
TInstRenderDataMesh::TInstRenderDataMesh(const TString& _path, const TString& _name, bool _nobackface, const char* _pTextureSetSuffix) // FUNCTION: SHH 0x103283c0
	: TInstRenderData(RENDER_DEFAULT)
{
	path = _path;
	relName = _name;
	valid = false;
	nobackface = _nobackface;
	preTransform.Identity();
	pTextureSetSuffix = _pTextureSetSuffix;
	loadFromLevelDir = false;
	bCanBeBuffered = true;
	pRndModel = 0;
	pRndTemplate = 0;




































}
// Nothing to release beyond the members.
TInstRenderDataMesh::~TInstRenderDataMesh() // FUNCTION: SHH 0x103284f0
{
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x103285d0 ?GetTypeInfo@TInstRenderDataMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10328600 ?IsTypeOf@TInstRenderDataMesh@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10328680 ?GetParentTypeInfo@TInstRenderDataMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103286b0 ?GetTypeName@TInstRenderDataMesh@@UAEPBDXZ
// FUNCTION: SHH 0x103286d0 ??_GTInstRenderDataMesh@@UAEPAXI@Z
