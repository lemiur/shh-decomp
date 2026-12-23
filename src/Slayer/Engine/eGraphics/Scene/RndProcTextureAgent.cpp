#include "RenderAPI.h"
#include "RndProcTextureAgent.h"
#include "Material/RndTextureProcedureManager.h"


// Reserves one input list and no output lists.
TRndDynamicTextureAgent::TRndDynamicTextureAgent() // FUNCTION: SHH 0x11123050
{
	InitLists(1, 0, 1);
}

// Nothing to release beyond the members.
TRndDynamicTextureAgent::~TRndDynamicTextureAgent() // FUNCTION: SHH 0x111230b0
{
}



// Does nothing.
void TRndDynamicTextureAgent::ExecuteProcedure(TRndTextureProcedure* pProcedure) // FUNCTION: SHH 0x111230d0
{
}


















// Does nothing; all three arguments are ignored.
void TRndDynamicTextureAgent::ProcessProcedureList(TRndTextureProcedureList* pProcedureList, TRndRenderable* pRenderable, TRndTextureProcedureSharingType sharingLevel) // FUNCTION: SHH 0x111230e0
{
}








































// Does nothing; the material's procedural textures are not touched.
void TRndDynamicTextureAgent::ProcessProceduralTexturesForMaterial(TRndMaterial* pMaterial, TRndRenderable* pRenderable) // FUNCTION: SHH 0x111230f0
{
}










// Does nothing for a single mesh.
void TRndDynamicTextureAgent::ProcessProceduralTextures(TRndMeshStatic* pMesh) // FUNCTION: SHH 0x11123100
{
}























// Does nothing for a whole model.
void TRndDynamicTextureAgent::ProcessProceduralTextures(TRndModel* pModel) // FUNCTION: SHH 0x11123110
{
}


















// Updates all procedural textures for this frame through the texture procedure manager. The input list is
// ignored.
void TRndDynamicTextureAgent::Execute() // FUNCTION: SHH 0x11123120
{
	TRndTextureProcedureManager::Update();
}



























































// FUNCTION: SHH 0x11123180
