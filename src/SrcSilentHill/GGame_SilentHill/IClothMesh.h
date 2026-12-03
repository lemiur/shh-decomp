#ifndef ICLOTHMESH_H
#define ICLOTHMESH_H

#include "StdDynArray.h"
#include "../../SrcCore/GCore/GObjects/IMesh.h"

struct IClothMesh;
struct TRndMeshStatic;
struct TRndModel;
struct TClothMeshInitInfo
{
	IClothMesh* m_pParent;
	TRndMeshStatic* m_pRndMesh;
	bool m_bEnable;
};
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

struct IClothMesh : public IMesh
{
protected:
	bool m_bReleaseVertsRandomly;
	bool m_bAttachVertsRamdomly;
	float m_releaseTime;
	float m_attachTime;
	TArray<bool> m_dbReleasedVertexList;
	TArray<TString> m_dSubMeshNames;
	TArray<TClothMesh> m_dClothMeshes;
	bool m_bTriggered;
	IInstancePtr<IObject> m_pLinkedObject;
	bool m_bEnableAtStartup;
	bool m_bEnableWhenTriggered;
	bool m_bDisableWhenUntriggered;
	bool m_bAttachVertsOnUntrigger;
	bool m_bReleaseVertsOnTrigger;
	TArray<TString> unk40C; // PC editor's list of cloth submesh names.
public:
	INSTANCE_DECLARE(IClothMesh, IMesh, true)
	IClothMesh(); // iclothmesh.cpp:17
	virtual ~IClothMesh(); // iclothmesh.cpp:218
	virtual bool Init(); // iclothmesh.cpp:90
	virtual void Trigger(); // iclothmesh.cpp:33
	virtual void UnTrigger(); // iclothmesh.cpp:44
	virtual void Tick(const TGTickParams& params); // iclothmesh.cpp:54
	virtual void Prop_Serialize(); // iclothmesh.cpp:63
	static bool IsClothMesh(TRndMeshStatic* pRndMesh); // iclothmesh.cpp:170
	static TRndMeshStatic* FindRndClothMeshByName(const TRndModel* pRndModel, const TString& meshName); // iclothmesh.cpp:205
	float GetReleaseTime() { return m_releaseTime; } // iclothmesh.h:77
	float GetAttachTime() { return m_attachTime; }
	bool GetReleaseVertsRandomly() { return m_bReleaseVertsRandomly; } // iclothmesh.h:81
	bool GetAttachVertsRandomly() { return m_bAttachVertsRamdomly; } // iclothmesh.h:83
	bool Triggered() { return m_bTriggered; } // iclothmesh.h:85
	bool ReleaseVerts() { return m_bReleaseVertsOnTrigger; } // iclothmesh.h:87
	bool AttachVerts() { return m_bAttachVertsOnUntrigger; } // iclothmesh.h:89
	virtual void SetupMeshes(); // iclothmesh.cpp:224
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void DeleteMeshes(); // iclothmesh.cpp:281
};

#endif
