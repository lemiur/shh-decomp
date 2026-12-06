#include "StdTrivialMesh.h"
#include "../Standard/StdFileName.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdMathMatrix.h"
#include "../Standard/PC/StdMathMatrix_pc.hpp"
#include "../Standard/StdMem_Track.h"
#include "../Standard/StdMemory.h"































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





void TTrivialMeshRenderList::SetRenderList(int nMatrix, TMatrix4* dMatrix, TVector2* dBiasUV, bool bAddMode) // FUNCTION: SHH 0x10f42c40
{
	m_nMatrix = nMatrix;
	m_dMatrix = dMatrix;
	m_dBiasUV = dBiasUV;
	m_bAddMode = bAddMode;


}




void TTrivialMeshRenderList::SetLighting_SingleAmbient(TRGBA* ambient) // FUNCTION: SHH 0x10f42c80
{
	m_dAmbient = ambient;
	m_lightingMethod &= ~PerMatrixAmbient;
}



void TTrivialMeshRenderList::SetLighting_PerMatrixAmbient(TRGBA* dAmbient) // FUNCTION: SHH 0x10f42cb0
{
	m_dAmbient = dAmbient;
	m_lightingMethod |= PerMatrixAmbient;
}



void TTrivialMeshRenderList::SetLighting_StaticLightingHandles(int* dStaticLightingHandles) // FUNCTION: SHH 0x10f42ce0
{
	m_lightingMethod |= StaticLighting;
	m_dStaticLightingHandles = dStaticLightingHandles;
}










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




TTrivialMeshRenderManagedList::TTrivialMeshRenderManagedList(int numToAllocate, unsigned int lightingFlags, bool bAddMode, bool bUsesBias) // STUB: SHH 0x10f42e50 // Complete body; blocked by TMatrix4::operator= (retail copies 4 TVector rows instead of rep movsd).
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
		m_dMatrix[i] = TMatrix4(true);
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



TTrivialMeshRenderManagedList::~TTrivialMeshRenderManagedList() // STUB: SHH 0x10f43500 // Body matches retail; blocked by StdMem_Track.h operator delete[] lacking throw() (causes EH frame).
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




void TTrivialMeshRenderManagedList::SetLighting_SingleAmbient(TRGBA* ambient) // FUNCTION: SHH 0x10f43610
{
	*m_dAmbient = *ambient;
	m_lightingMethod &= ~PerMatrixAmbient;
}



void TTrivialMeshRenderManagedList::SetLighting_PerMatrixAmbient(TRGBA* dAmbient) // FUNCTION: SHH 0x10f43650
{
	ASSERTMSG(m_nMatrix <= m_numAllocated, "Overrun");
	MemCpy(m_dAmbient, dAmbient, m_nMatrix * sizeof(TRGBA));
	m_lightingMethod |= PerMatrixAmbient;
}



void TTrivialMeshRenderManagedList::SetLighting_StaticLightingHandles(int* dStaticLightingHandles) // FUNCTION: SHH 0x10f43720
{
	ASSERTMSG(m_nMatrix <= m_numAllocated, "Overrun");
	MemCpy(m_dStaticLightingHandles, dStaticLightingHandles, m_nMatrix * sizeof(int));
	m_lightingMethod |= StaticLighting;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f43be0 ??_ETTrivialMeshRenderList@@UAEPAXI@Z
// FUNCTION: SHH 0x10f43c20 ??_GTTrivialMeshRenderManagedList@@UAEPAXI@Z
