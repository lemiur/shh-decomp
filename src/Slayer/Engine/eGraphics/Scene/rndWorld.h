#ifndef RNDWORLD_H
#define RNDWORLD_H

#include "../Geometry/RndRenderable.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "../../../Standard/StdFileName.h"
#include "../../../Standard/StdDynArray.h"

template <class T> struct TResource;
struct TRndSector;
struct TString;
struct TMatrix4;
struct TIDString;
struct TRndReflectionPlane;
struct TArchive;
struct TArchiveReadFile;
struct TFileDependency;
struct TRndWorld : public TRndStaticRenderable
{
private:
	TFileName m_loadedFilename;
	unsigned int m_nSectors;
	TResource<TRndSector>* m_sectors;
	bool* m_pSectorIsValid;
	TArray<TString> m_sectorNames;
	bool m_bWorldIsDirty;
	static TResource<TRndWorld> s_world;
	void ConstructOcclusionGeometry();
	virtual void CalculateLODAndBlendScale(const TMatrix4& camMtx, float verticalScale);
public:
	void SectorIsInvalid(TRndSector* pInvalidSector);
	void SectorIsValid(TRndSector* pValidSector);
	TRndReflectionPlane* GetReflectionPlane(const TIDString& name);
	virtual void ClearTemporaryFlags();
	TRndWorld();
	virtual ~TRndWorld();
	virtual void SynchronizeForMultiThreading();
	void PrepareForRendering();
	void SectorValidityHasChanged() { m_bWorldIsDirty = true; }
	const TFileName& GetFilename();
	unsigned int GetNumOfSectors() { return m_nSectors; }
	TResource<TRndSector> GetSector(unsigned int nIndex, bool bIncludeUnloaded = false);
	TResource<TRndSector> GetSectorByName(const TIDString& name);
	TResource<TRndSector> GetSectorByFileName(const TIDString& name);
	const TString& GetSectorFileName(unsigned int nIndex);
	const TIDString& GetSectorName(unsigned int nIndex);
	const TArray<TString>& GetSectorFileNames() const { return m_sectorNames; }
	void SetReflectionPlaneMatrix(const TIDString& name, const TMatrix4& orientation);
	TMatrix4 GetReflectionPlaneMatrix(const TIDString& name);
	static TResource<TRndWorld>& GetWorld() { return s_world; }
	static void SetWorldResource(TResource<TRndWorld>& world);
	static void* Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void Resource_Init(void* pData);
	static void Resource_InitTool(void* pData);
	static void Resource_Unload(void* pData);
	static void Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies);
	static TRndWorld* LoadFromFileForTool(const char* fileName, bool setGlobal);
};

#endif
