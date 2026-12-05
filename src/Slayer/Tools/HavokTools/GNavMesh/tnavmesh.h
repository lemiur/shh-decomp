#ifndef TNAVMESH_H
#define TNAVMESH_H

#include "nm_types.h"
#include "nm_area.h"
#include "nm_flags.h"

struct TNMPathNodeManager;
struct TFileName;
struct TNMArea;
struct TNMFace;

struct TNavMesh
{
private:
	static TNavMesh* s_navmesh;

public:
	static TNavMesh* GetSingleton() { return s_navmesh; }
	TNMArea* GetArea(unsigned char areaidx);
	TNMFace* GetFace(const TNMFaceLocater& areaface);
private:
	static TNMPathNodeManager m_PathNodeMgr;
	TNMBlockerObjectMgr s_BlockerMgr;
public:
	TArray<TNMArea> m_AreaList;
	TNavFlags m_edgeFlagNames;
	TNavFlags m_faceFlagNames;
	static TNavMesh* GetInstance() { return s_navmesh; }
	static void* Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void Resource_Init(void* pData);
	static void Resource_Unload(void* pData);
	static TNavMesh* New();
	static void Delete();
	void LinkNavAreas();
	void CondenseAttributes();
	void CacheBounds();
	unsigned int RegisterBlocker(IObject* pObj) { return s_BlockerMgr.RegisterBlocker(pObj); }
	void UnregisterBlocker(unsigned int id) { s_BlockerMgr.UnregisterBlocker(id); }
	unsigned int GetBlockerID(IObject*);
	bool FindAreaAndSector(TVector& pos, unsigned char& areaidx, unsigned short& sector);
	void GetNearestFace(const TVector& location, TNMFaceLocater& nearestface, float& fnearestdist, const TVector& vUpVector, bool bStrict);
	void GetNearestEdge(const TVector& location, TNMEdgeLocater& nearestedge, float& fnearestdist);
	void FindNearestFace(const TVector& location, TNMFaceLocater& nearestface, float& fnearestdist);
	unsigned int GetTotalFaces();
	unsigned int GetTotalEdges();
	bool EdgesMatch(TVector& Va1, TVector& Va2, TVector& Vb1, TVector& Vb2);
	TNMArea* GetArea(const TNMFaceLocater& areaface);
	TNMArea* GetArea(const TNMEdgeLocater& areaedge);
	TNMFaceAtr* GetFaceAttribute(const TNMFaceLocater& areaface);
	void GetFaceVerts(const TNMFaceLocater& areaface, TArray<TVector>& dVerts);
	void GetUniqueFaceVerts(const TNMFaceLocater& areaface, TArray<TVector>& dVerts);
	void GetUniqueFaceVerts(const TNMFaceLocater& areaface, unsigned int* pVerts);
	bool IsFaceBlocked(const TNMFaceLocater& areaface);
	bool IsBlocker(const TNMFaceLocater& areaface, unsigned int objid);
	IObject* GetBlocker(const TNMFaceLocater& areaface, unsigned char i);
	void BlockFace(const TNMFaceLocater& areaface, unsigned int objid);
	void UnBlockFace(const TNMFaceLocater& areaface, unsigned int objid);
	void GetFaceBoundBox(const TNMFaceLocater& areaface, TBoundBox& boundbox);
	void GetFaceCenter(const TNMFaceLocater& areaface, TVector& center);
	unsigned char GetNumConnectedFaces(const TNMFaceLocater& areaface);
	void GetConnectedFaces(const TNMFaceLocater& areaface, TArray<TNMFaceLocater>& dFaceList);
	void GetConnectedFace(const TNMFaceLocater& areaface, unsigned char iFaceEdge, TNMFaceLocater& face);
	void GetFaceEdgesAndConnectedFaces(const TNMFaceLocater& areaface, TLineSegment* pEdges, unsigned short* pEdgeIdxs, TNMFaceLocater* pFacesIdxs);
	bool PointInFace(const TNMFaceLocater& areaface, const TVector& point, float& dist);
	TNMEdge* GetEdge(const TNMEdgeLocater& areaedge);
	TNMEdgeAtr* GetEdgeAttribute(const TNMEdgeLocater& areaedge);
	bool IsEdgeBlocked(const TNMEdgeLocater& areaedge);
	static void LoadFromFile(const char* name);
	static void LoadFromArchive(TArchive& archive);
private:
	static void LoadFromArchiveLatestVersion(TArchive& archive);
	void CondenseFaceAttributes();
	void CondenseEdgeAttributes();
	void SaveToArchiveLatestVersion(TArchive& archive);
public:
	void SetFlagNames(TArray<TSurfaceOptions>& surfaceOptions, TArray<TEdgeOptions>& edgeOptions);
	void AddSceneSectorForExport(const TArray<TVector>& vertices, TArray<TSurfaceOptions>& surfaceOptions, TArray<TEdgeOptions>& edgeOptions);
	bool HasValidData();
	bool SaveToFile(const char* name);
	void SaveToArchive(TArchive& archive);
};

#endif
