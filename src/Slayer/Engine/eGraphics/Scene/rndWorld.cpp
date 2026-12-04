#include "rndWorld.h"
#include "RndSector.h"
#include "RndReflectionPlane.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdSimple.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMem_Track.h"

TResource<TRndWorld> TRndWorld::s_world; // GLOBAL: SHH 0x11e0da90








TRndWorld::TRndWorld() // STUB: SHH 0x110ff750 // The PC renderable state flag names and initialization sequence need verification.
{
	m_nSectors = 0;
	m_sectors = 0;
	m_bWorldIsDirty = true;
	m_pSectorIsValid = 0;
	m_type = RND_RENDERABLE_WORLD;
	AddStateFlag(0x80, 0);
	AddStateFlag(0x1000000, 0);
}




TRndWorld::~TRndWorld() // STUB: SHH 0x110ff850 // Sector resource unlock expansion needs verification.
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		if (m_sectors[i].GetResourceBase())
			IStandard->base.pIF->Res()->Unlock(m_sectors[i].GetResourceBase(), true, false);
	}
	delete[] m_pSectorIsValid;
	delete[] m_sectors;
	m_pSectorIsValid = 0;
	m_sectors = 0;
}






void* TRndWorld::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // STUB: SHH 0x110ff990 // World archive chunk handling and allocation need reconstruction.
{
	return 0;
}





















































































































void TRndWorld::Resource_Init(void* pData) // STUB: SHH 0x110ffdd0 // Sector initialization, reflection metadata and streaming calls need reconstruction.
{
}









































void TRndWorld::Resource_InitTool(void* pData) // STUB: SHH 0x111001e0 // Tool-world setup and sector streaming need reconstruction.
{
}

















void TRndWorld::Resource_Unload(void* pData) // FUNCTION: SHH 0x11100510
{
	TRndWorld* pWorld = static_cast<TRndWorld*>(pData);
	if (pWorld)
		TRndDeviceManager::AddDeadRenderable(pWorld);
	s_world.m_pResBase = 0;
}








void TRndWorld::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // STUB: SHH 0x11100540 // Archive traversal and dependency collection need reconstruction.
{
}
















































TResource<TRndSector> TRndWorld::GetSector(unsigned int nIndex, bool bIncludeUnloaded) // FUNCTION: SHH 0x111007b0
{
	ASSERT(nIndex < m_nSectors);
	if (bIncludeUnloaded || m_pSectorIsValid[nIndex])
		return m_sectors[nIndex];
	return TResource<TRndSector>::Null;
}




const TString& TRndWorld::GetSectorFileName(unsigned int nIndex) // STUB: SHH 0x11100840 // The assert and array lookup agree at source level, with a different stack frame.
{
	ASSERT(nIndex < m_nSectors);
	return m_sectorNames.At(nIndex);

}


const TIDString& TRndWorld::GetSectorName(unsigned int nIndex) // FUNCTION: SHH 0x111008a0 // The return-through-sector lookup emits an extra frame slot in retail.
{
	return GetSector(nIndex, false)->m_name;
}


TResource<TRndSector> TRndWorld::GetSectorByName(const TIDString& name) // FUNCTION: SHH 0x111008d0
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pSector && m_pSectorIsValid[i] && pSector->m_name == name)
			return m_sectors[i];
	}
	return TResource<TRndSector>::Null;
}






TResource<TRndSector> TRndWorld::GetSectorByFileName(const TIDString& name) // STUB: SHH 0x111009c0 // The inlined 64-bit ID comparison and parameter staging differ.
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pSector && TIDString(pSector->GetFileName()) == name)
			return m_sectors[i];
	}
	return TResource<TRndSector>::Null;
}







void TRndWorld::SynchronizeForMultiThreading() // FUNCTION: SHH 0x11100b40
{
}
















void TRndWorld::SectorIsInvalid(TRndSector* pInvalidSector) // FUNCTION: SHH 0x11100b50
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pInvalidSector == pSector)
		{
			m_pSectorIsValid[i] = false;
			break;
		}
	}
	SectorValidityHasChanged();
}





void TRndWorld::SectorIsValid(TRndSector* pValidSector) // FUNCTION: SHH 0x11100c00
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pValidSector == pSector)
		{
			m_pSectorIsValid[i] = true;
			break;
		}
	}
	SectorValidityHasChanged();
}





void TRndWorld::PrepareForRendering() // STUB: SHH 0x11100cb0 // Sector readiness, portal cache and bounds rebuilding need reconstruction.
{
}
































































void TRndWorld::ConstructOcclusionGeometry() // FUNCTION: SHH 0x11100fb0
{
}



















































































































































































































































void TRndWorld::CalculateLODAndBlendScale(const TMatrix4& camMtx, float verticalScale) // FUNCTION: SHH 0x11100fc0
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pSector)
			pSector->CalculateLODAndBlendScale(camMtx, verticalScale);
	}
}






TRndWorld* TRndWorld::LoadFromFileForTool(const char* fileName, bool setGlobal) // STUB: SHH 0x11101070 // The tool archive, resource and temporary-directory paths need reconstruction.
{
	return 0;
}

























































TRndReflectionPlane* TRndWorld::GetReflectionPlane(const TIDString& name) // FUNCTION: SHH 0x11101590 // The resource and validity predicates leave a different stack frame.
{
	for (unsigned int i = 0; i < GetNumOfSectors(); ++i)
	{
		TResource<TRndSector> sector = GetSector(i, false);
		if (sector.IsPtrValid())
		{
			TRndReflectionPlane* pPlane = sector->GetReflectionPlane(name);
			if (pPlane)
				return pPlane;
		}
	}
	return 0;
}
void TRndWorld::SetReflectionPlaneMatrix(const TIDString& name, const TMatrix4& orientation) // STUB: SHH 0x11101630 // The sector search and plane Setup call agree at source level, with a different frame layout.
{
	for (unsigned int i = 0; i < GetNumOfSectors(); ++i)
	{
		TResource<TRndSector> sector = GetSector(i, false);
		if (sector.IsPtrValid())
		{
			TRndReflectionPlane* pPlane = sector->GetReflectionPlane(name);
			if (pPlane)
				pPlane->Setup(orientation, pPlane->m_width, pPlane->m_height);
		}
	}
}













TMatrix4 TRndWorld::GetReflectionPlaneMatrix(const TIDString& name) // STUB: SHH 0x11101700 // The sector search and identity fallback agree at source level, with a different frame layout.
{
	for (unsigned int i = 0; i < GetNumOfSectors(); ++i)
	{
		TResource<TRndSector> sector = GetSector(i, false);
		if (sector.IsPtrValid())
		{
			TRndReflectionPlane* pPlane = sector->GetReflectionPlane(name);
			if (pPlane)
				return pPlane->m_matrix;
		}
	}
	return TMatrix4::IDENTITY;
}














void TRndWorld::ClearTemporaryFlags() // FUNCTION: SHH 0x111017c0
{
	unsigned int nSectors = m_nSectors;
	for (unsigned int i = 0; i < nSectors; ++i)
	{
		TRndSector* pSector = GetSector(i, false).GetPtr();
		if (pSector)
			pSector->ClearTemporaryFlags();
	}
}




// FUNCTION: SHH 0x111020b0
// STUB: SHH 0x111020f0 // The reflection plane's inline setup and PC matrix fields need reconstruction.
// STUB: SHH 0x11102600 // The TResource<TRndWorld> allocation instance needs a natural call in world load.
// STUB: SHH 0x11102740 // The TResource<TRndWorld> release instance needs a natural call in world load.
