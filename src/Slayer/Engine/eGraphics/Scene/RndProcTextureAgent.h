#ifndef RNDPROCTEXTUREAGENT_H
#define RNDPROCTEXTUREAGENT_H

#include "RndAgent.h"

enum TRndTextureProcedureSharingType
{
	RND_TEXTUREPROCEDURE_SHARING_NONE = 0,
	RND_TEXTUREPROCEDURE_SHARING_GLOBAL = 1,
	RND_TEXTUREPROCEDURE_SHARING_MATERIAL = 2,
	RND_TEXTUREPROCEDURE_SHARING_MODEL = 3,
	RND_TEXTUREPROCEDURE_SHARING_MESH = 4,
};

class TRndTextureProcedure;
struct TRndTextureProcedureList;
struct TRndRenderable;
struct TRndMaterial;
struct TRndMeshStatic;
struct TRndModel;
struct TRndDynamicTextureAgent : public TRndAgent
{
	TRndDynamicTextureAgent();
	virtual ~TRndDynamicTextureAgent();
	virtual void Execute();
	void ExecuteProcedure(TRndTextureProcedure* pProcedure);
	void ProcessProcedureList(TRndTextureProcedureList* pProcedureList, TRndRenderable* pRenderable, TRndTextureProcedureSharingType sharingLevel);
	void ProcessProceduralTexturesForMaterial(TRndMaterial* pMaterial, TRndRenderable* pRenderable);
	void ProcessProceduralTextures(TRndMeshStatic* pMesh);
	void ProcessProceduralTextures(TRndModel* pModel);
};

#endif
