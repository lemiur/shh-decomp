#include "RenderAPI.h"
#include "RndProcTextureAgent.h"
#include "Material/RndTextureProcedureManager.h"



TRndDynamicTextureAgent::TRndDynamicTextureAgent() // FUNCTION: SHH 0x11123050
{
	InitLists(1, 0, 1);
}


TRndDynamicTextureAgent::~TRndDynamicTextureAgent() // FUNCTION: SHH 0x111230b0
{
}




void TRndDynamicTextureAgent::ExecuteProcedure(TRndTextureProcedure* pProcedure) // FUNCTION: SHH 0x111230d0
{
}



















void TRndDynamicTextureAgent::ProcessProcedureList(TRndTextureProcedureList* pProcedureList, TRndRenderable* pRenderable, TRndTextureProcedureSharingType sharingLevel) // FUNCTION: SHH 0x111230e0
{
}









































void TRndDynamicTextureAgent::ProcessProceduralTexturesForMaterial(TRndMaterial* pMaterial, TRndRenderable* pRenderable) // FUNCTION: SHH 0x111230f0
{
}











void TRndDynamicTextureAgent::ProcessProceduralTextures(TRndMeshStatic* pMesh) // FUNCTION: SHH 0x11123100
{
}
























void TRndDynamicTextureAgent::ProcessProceduralTextures(TRndModel* pModel) // FUNCTION: SHH 0x11123110
{
}




















void TRndDynamicTextureAgent::Execute() // FUNCTION: SHH 0x11123120
{
	TRndTextureProcedureManager::Update();
}



























































// FUNCTION: SHH 0x11123180
