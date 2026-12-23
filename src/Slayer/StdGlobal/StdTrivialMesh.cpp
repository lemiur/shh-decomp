#include "StdTrivialMesh.h"
#include "../Standard/StdFileName.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdMathMatrix.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "../Standard/StdMem_Track.h"
#include "../Standard/StdMemory.h"
#include <new>




























// Returns the mesh file's path below the "meshes" folder, adding the folder name when the path does not start
// with it.
TString TTrivialMesh::PathNameFromMeshFilename(const TFileName& file) // FUNCTION: SHH 0x10f42b80
{
	char strPath[128];

	const char* prefix = "\0";
	const char* pName = file.GetFilePath(KEEP_EXT);

	if (StrNICmp(pName, "Meshes", 6))
		prefix = *pName != '\\' && *pName != '/' ? "meshes\\" : "meshes";

	StrCpy(strPath, prefix);
	StrCat(strPath, pName);
	return TString(static_cast<const char*>(strPath));


}



// Points the list at one matrix per mesh instance and the matching texture offsets, which may be 0. Nothing is
// copied, so the arrays must outlive the list.
void TTrivialMeshRenderList::SetRenderList(int nMatrix, TMatrix4* dMatrix, TVector2* dBiasUV, bool bAddMode) // FUNCTION: SHH 0x10f42c40
{
	m_nMatrix = nMatrix;
	m_dMatrix = dMatrix;
	m_dBiasUV = dBiasUV;
	m_bAddMode = bAddMode;


}



// Lights all instances with one ambient color. Only the pointer is kept.
void TTrivialMeshRenderList::SetLighting_SingleAmbient(TRGBA* ambient) // FUNCTION: SHH 0x10f42c80
{
	m_dAmbient = ambient;
	m_lightingMethod &= ~PerMatrixAmbient;
}


// Gives each instance its own ambient color. The array holds one color per matrix and is not copied.
void TTrivialMeshRenderList::SetLighting_PerMatrixAmbient(TRGBA* dAmbient) // FUNCTION: SHH 0x10f42cb0
{
	m_dAmbient = dAmbient;
	m_lightingMethod |= PerMatrixAmbient;
}


// Gives each instance its own static lighting handle. The array is not copied.
void TTrivialMeshRenderList::SetLighting_StaticLightingHandles(int* dStaticLightingHandles) // FUNCTION: SHH 0x10f42ce0
{
	m_lightingMethod |= StaticLighting;
	m_dStaticLightingHandles = dStaticLightingHandles;
}








// Makes this list show numToRender instances of another list, starting at offset. The arrays are shared, not
// copied. Clip flags, projectors and standard lights are not taken over.
void TTrivialMeshRenderList::BuildSubList(const TTrivialMeshRenderList& srcList, int offset, int numToRender) // FUNCTION: SHH 0x10f42d10
{

	ASSERTMSG(( (offset + (numToRender-1)) < srcList.m_nMatrix), "trivial mesh render list overflow");

	m_dMatrix = srcList.m_dMatrix + offset;
	if (srcList.m_dBiasUV)
		m_dBiasUV = srcList.m_dBiasUV + offset;

	if (srcList.m_lightingMethod & PerMatrixAmbient)
		m_dAmbient = srcList.m_dAmbient + offset;
	else
		m_dAmbient = srcList.m_dAmbient;

	if (srcList.m_lightingMethod & StaticLighting)
		m_dStaticLightingHandles = srcList.m_dStaticLightingHandles + offset;

	m_nMatrix = numToRender;
	m_bAddMode = srcList.m_bAddMode;
	m_lightingMethod = srcList.m_lightingMethod;





}

// Allocates its own arrays for a fixed number of instances, with identity matrices and black ambient light. The
// lighting flags decide whether each instance gets its own ambient color and static lighting handle; bUsesBias
// adds texture offsets.
TTrivialMeshRenderManagedList::TTrivialMeshRenderManagedList(int numToAllocate, unsigned int lightingFlags, bool bAddMode, bool bUsesBias) // FUNCTION: SHH 0x10f42e50
{
	m_nMatrix = numToAllocate;
	m_numAllocated = numToAllocate;
	m_lightingMethod = lightingFlags;
	m_bAddMode = bAddMode;

	m_dMatrix = new TMatrix4[m_nMatrix];
	m_dClip = new bool[m_nMatrix];
	m_projector = new void*[m_nMatrix];

	for (int i = 0; i < m_nMatrix; ++i)
	{
		m_dMatrix[i].Set(TMatrix4(true));
		m_dClip[i] = true;
		m_projector[i] = 0;
	}

	if (bUsesBias)
	{
		m_dBiasUV = new TVector2[m_nMatrix];
		for (int i = 0; i < m_nMatrix; ++i)
			m_dBiasUV[i].Set(0.0f, 0.0f);
	}

	if (m_lightingMethod & PerMatrixAmbient)
	{
		m_dAmbient = new TRGBA[m_nMatrix];
		for (int i = 0; i < m_nMatrix; ++i)
			m_dAmbient[i].Set(1.0f, 0.0f, 0.0f, 0.0f);
	}
	else
	{
		m_dAmbient = new TRGBA[1];
		m_dAmbient->Set(1.0f, 0.0f, 0.0f, 0.0f);
	}

	if (m_lightingMethod & StaticLighting)
	{
		m_dStaticLightingHandles = new int[m_nMatrix];
		for (int i = 0; i < m_nMatrix; ++i)
			m_dStaticLightingHandles[i] = 0;
	}
}


// Frees all the arrays that the list allocated.
TTrivialMeshRenderManagedList::~TTrivialMeshRenderManagedList() // FUNCTION: SHH 0x10f43500
{
	if (m_dAmbient)
	{
		delete[] m_dAmbient;
		m_dAmbient = 0;
	}

	if (m_dStaticLightingHandles)
	{
		delete[] m_dStaticLightingHandles;
		m_dStaticLightingHandles = 0;
	}

	if (m_dMatrix)
	{
		delete[] m_dMatrix;
		m_dMatrix = 0;
	}

	if (m_dBiasUV)
	{
		delete[] m_dBiasUV;
		m_dBiasUV = 0;
	}

	if (m_dClip)
	{
		delete[] m_dClip;
		m_dClip = 0;
	}

	if (m_projector)
	{
		delete[] m_projector;
		m_projector = 0;
	}

}



// Copies one ambient color into the list and lights all instances with it.
void TTrivialMeshRenderManagedList::SetLighting_SingleAmbient(TRGBA* ambient) // FUNCTION: SHH 0x10f43610
{
	*m_dAmbient = *ambient;
	m_lightingMethod &= ~PerMatrixAmbient;
}

// Copies one ambient color per instance into the list. A list created without the PerMatrixAmbient flag has
// room for only one color, so the copy would overrun it.
void TTrivialMeshRenderManagedList::SetLighting_PerMatrixAmbient(TRGBA* dAmbient) // FUNCTION: SHH 0x10f43650
{
	ASSERTMSG(m_nMatrix <= m_numAllocated, "Overrun");
	MemCpy(m_dAmbient, dAmbient, m_nMatrix * sizeof(TRGBA));
	m_lightingMethod |= PerMatrixAmbient;
}

// Copies one static lighting handle per instance into the list, which must have been created with the
// StaticLighting flag: without it there is no array to copy to.
void TTrivialMeshRenderManagedList::SetLighting_StaticLightingHandles(int* dStaticLightingHandles) // FUNCTION: SHH 0x10f43720
{
	ASSERTMSG(m_nMatrix <= m_numAllocated, "Overrun");
	MemCpy(m_dStaticLightingHandles, dStaticLightingHandles, m_nMatrix * sizeof(int));
	m_lightingMethod |= StaticLighting;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f43be0 ??_ETTrivialMeshRenderList@@UAEPAXI@Z
// FUNCTION: SHH 0x10f43c20 ??_GTTrivialMeshRenderManagedList@@UAEPAXI@Z
