#ifndef ICLOTHMESH_H
#define ICLOTHMESH_H

#include "StdDynArray.h"

struct IClothMesh;
struct TRndMeshStatic;
struct TClothMeshInitInfo;
struct TClothMesh {
protected:
	IClothMesh* m_pParent; /* +0x000 */
	TRndMeshStatic* m_pRndMesh; /* +0x004 */
	TArray<bool> m_dbReleasedVertexList; /* +0x008 */
	int m_numberOfVerticesReleased; /* +0x028 */
	float m_numberOfVerticesToAlterPerSecond; /* +0x02C */
public:
	TClothMesh(); // iclothmesh.cpp:288
	TClothMesh(const TClothMesh& other); // iclothmesh.cpp:293
	bool Init(const TClothMeshInitInfo& initInfo); // iclothmesh.cpp:301
	void Tick(float elapsed); // iclothmesh.cpp:316
	void Trigger(bool bEnable); // iclothmesh.cpp:407
	void Untrigger(bool bDisable); // iclothmesh.cpp:428
	void Reset(); // iclothmesh.cpp:441
	unsigned int GetNumberOfVertices(); // iclothmesh.cpp:453
protected:
	void Enable(bool bEnable); // iclothmesh.cpp:477
	void ReleaseVertex(unsigned int vertex); // iclothmesh.cpp:459
	void BindVertex(unsigned int vertex); // iclothmesh.cpp:465
	void ResetVertices(); // iclothmesh.cpp:471
}; // sizeof 0x30

#endif
