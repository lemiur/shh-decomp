#ifndef RNDPROCGEOMETRYAGENT_H
#define RNDPROCGEOMETRYAGENT_H

#include "RndAgent.h"
#include "RndScene.h"

struct TRndSceneList;
template <class T> struct THashMulti;
struct TRndRenderable;
struct TProcessedSkinnedRenderable;
struct TRndProcGeometryVtxBank;
struct D3DVertexBuffer;
struct TRndGeometry;
struct TRndMesh;
struct TRndMeshStatic;
struct TMatrix4;
struct TRndProcGeometryAgent : public TRndAgent
{
private:
	unsigned int m_currentIndex;
	unsigned int m_maxIndex;
	TRndSceneList* m_copiedInputLists;
	static unsigned int s_numInstances;
	static unsigned int s_currentFrameID;
	static THashMulti<TRndRenderable *>* s_pRenderablesProcessed;
	static THashMulti<TProcessedSkinnedRenderable>* s_pSkinnedRenderablesProcessed;
	static unsigned int s_numBuffers;
	static unsigned int s_bufferSize;
	static unsigned int s_currentBufferID;
	static unsigned int s_numBanks;
	static TRndProcGeometryVtxBank s_pBanks[32];
	static bool AddBank();
	static bool AllocateScratchSpace(unsigned int sizeToAllocate, D3DVertexBuffer** resultHandle, unsigned int& resultOffset);
	bool PrepareGeometryBuffers(TRndGeometry* pGeometry);
	bool ProcessMeshBlendShapes(TRndMesh* pMesh);
	void ProcessSkinning(TRndMeshStatic* pMesh);
	void ProcessDeferredSkinning();
	void ResetMeshVertexBuffers(TRndMesh* pMesh);
	void ProcessClothMesh(TRndMeshStatic* pMesh);
	void UpdateClothRenderableData();
	void ProcessSkinnedRenderable(TRndRenderable*);
	void ProcessCapsules(TRndRenderable* pRenderable);
public:
	TRndProcGeometryAgent();
	virtual ~TRndProcGeometryAgent();
	void ResetLists();
	void AddList(TRndSceneList* pList);
	virtual void Execute();
	static TProcessedSkinnedRenderable GetSkinningMatrixVertexBuffer(TRndRenderable* renderable);
	static bool MakeTemporarySkinningMatrixVertexBuffer(TProcessedSkinnedRenderable& resultBuffer, const TMatrix4* matrices, const unsigned int* indices, int size, int copyCount);
	static void WriteMatricesIntoSkinningMatrixVertexBuffer(TProcessedSkinnedRenderable& buffer, const TMatrix4* matrices, const unsigned int* indices, int count, int offset);
	static bool CheckProcessed(TRndRenderable* pRenderable);
	static void OnMapUnload();
	static void BeginFrame();
	static void EndFrame();
};

#endif
