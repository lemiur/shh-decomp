#ifndef AINAVMESHFLOODFILLER_H
#define AINAVMESHFLOODFILLER_H

struct TVector;
struct TNMFaceLocater;
struct IObject;
struct TAIAStarGetNeighborCallback;
struct TAIAStarNodeNavMesh;
struct TAIAStarNavMesh;
struct TAIAStarMapNavMesh;
struct TAIAStarStorageNavMesh;
struct TAIAStarGoalNavMesh;
struct TAIAStarNodeNavMeshFace;
struct TAIAStarNavMeshFace;
struct TAIAStarMapNavMeshFace;
struct TAIAStarStorageNavMeshFace;
struct TAIAStarGoalNavMeshFace;

struct TAINavMeshFloodFiller
{
	TAINavMeshFloodFiller();
	~TAINavMeshFloodFiller();
	TAIAStarNodeNavMesh* FloodFill(const TVector& vStartPos, float fRadius);
	static void OnMapUnload();
protected:
	int GetClosestNode(const TVector& vPos);
	void PrepareForAStar(int startNode, float fRadius);
	static void Create();
	static TAIAStarNavMesh* s_pAStar;
	static TAIAStarMapNavMesh* s_pAStarMap;
	static TAIAStarStorageNavMesh* s_pAStarStorage;
	static TAIAStarGoalNavMesh* s_pAStarGoal;
}; // sizeof 0x1

struct TAINavMeshFaceFloodFiller
{
	TAINavMeshFaceFloodFiller();
	~TAINavMeshFaceFloodFiller();
	TAIAStarNodeNavMeshFace* FloodFill(const TNMFaceLocater& areaface, float fRadius);
	TAIAStarNodeNavMeshFace* FloodFill(const TVector& vStartPos, float fRadius);
	void MapSetCallback(void (*pCallback)(TAIAStarNodeNavMeshFace*, void*), void* pData);
	void MapSetObject(IObject* pObj);
	void MapSetNeighborCallback(TAIAStarGetNeighborCallback* pCallback);
	TAIAStarNavMeshFace* GetAStar() { return s_pAStar; }
	static void OnMapUnload();
protected:
	static void Create();
	int GetClosestNode(const TVector& vPos);
	void PrepareForAStar(int startNode, float fRadius);
	static TAIAStarNavMeshFace* s_pAStar;
	static TAIAStarMapNavMeshFace* s_pAStarMap;
	static TAIAStarStorageNavMeshFace* s_pAStarStorage;
	static TAIAStarGoalNavMeshFace* s_pAStarGoal;
}; // sizeof 0x1

#endif
