#ifndef STDTRIVIALMESH_H
#define STDTRIVIALMESH_H

#include "../Standard/StdColor.h"

struct TMeshAttachmentInfo;
struct TFileName;
struct TString;
struct TTrivialMesh {
	char path[24];
	void* handle[2];
	TTrivialMesh* pAppNext;
	int appData;
	const TMeshAttachmentInfo* m_pAttachmentInfo;
	TTrivialMesh();
	static TString PathNameFromMeshFilename(const TFileName& file); // stdtrivialmesh.cpp:40
}; // sizeof 0x2C
struct TMatrix4;
struct TVector2;
struct TRLight;
struct TTrivialMeshRenderList {
private:
	TRGBA m_singleAmbient;
public:
	int m_nMatrix;
	bool m_bAddMode;
	unsigned int m_lightingMethod;
	TMatrix4* m_dMatrix;
	TRGBA* m_dAmbient;
	int* m_dStaticLightingHandles;
	TVector2* m_dBiasUV;
	bool* m_dClip;
	void** m_projector;
	int m_nStandardLight;
	TRLight* m_dStandardLight;
	enum { PerMatrixAmbient = 1, StaticLighting = 2 };
	TTrivialMeshRenderList(); // stdtrivialmesh.h:104
	TTrivialMeshRenderList(const TTrivialMeshRenderList&);
	virtual ~TTrivialMeshRenderList(); // vtbl slot 0, stdtrivialmesh.h:119
	TTrivialMeshRenderList& operator=(const TTrivialMeshRenderList&);
	void SetRenderList(int nMatrix, TMatrix4* dMatrix, TVector2* dBiasUV, bool bAddMode); // stdtrivialmesh.cpp:61
	virtual void SetLighting_SingleAmbient(TRGBA* ambient); // vtbl slot 1, stdtrivialmesh.cpp:74
	virtual void SetLighting_PerMatrixAmbient(TRGBA* dAmbient); // vtbl slot 2, stdtrivialmesh.cpp:82
	virtual void SetLighting_StaticLightingHandles(int* dStaticLightingHandles); // vtbl slot 3, stdtrivialmesh.cpp:90
	TRGBA& GetFirstAmbientColor() const;
	void BuildSubList(const TTrivialMeshRenderList& srcList, int offset, int numToRender); // stdtrivialmesh.cpp:105
}; // sizeof 0x40
struct TRGBA;
struct TTrivialMeshRenderManagedList : public TTrivialMeshRenderList {
private:
	int m_numAllocated;
	TTrivialMeshRenderManagedList(const TTrivialMeshRenderManagedList&);
public:
	TTrivialMeshRenderManagedList(int numToAllocate, unsigned int lightingFlags, bool bAddMode, bool bUsesBias); // stdtrivialmesh.cpp:135
private:
	TTrivialMeshRenderManagedList& operator=(const TTrivialMeshRenderManagedList&);
public:
	virtual ~TTrivialMeshRenderManagedList(); // override, stdtrivialmesh.cpp:182
	int GetAllocLength() const;
	virtual void SetLighting_SingleAmbient(TRGBA* ambient); // override, stdtrivialmesh.cpp:225
	virtual void SetLighting_PerMatrixAmbient(TRGBA* dAmbient); // override, stdtrivialmesh.cpp:233
	virtual void SetLighting_StaticLightingHandles(int* dStaticLightingHandles); // override, stdtrivialmesh.cpp:242
}; // sizeof 0x44
// Starts empty: no instances, no lighting and no lights.
inline TTrivialMeshRenderList::TTrivialMeshRenderList() // FUNCTION: SHH 0x10f43b10
{
	m_nMatrix = 0;
	m_bAddMode = false;
	m_lightingMethod = 0;
	m_dMatrix = 0;
	m_dAmbient = 0;
	m_dStaticLightingHandles = 0;
	m_dBiasUV = 0;
	m_dClip = 0;
	m_projector = 0;
	m_nStandardLight = 0;
	m_dStandardLight = 0;
}
// Frees nothing; the arrays belong to whoever set them.
inline TTrivialMeshRenderList::~TTrivialMeshRenderList() // FUNCTION: SHH 0x10f43bc0
{
}

#endif
