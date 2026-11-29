// StdGlobalResource.h -- the resource manager and the handles to its entries. Partial: TResourceManager has only
// the functions this tree calls, and most bodies of TResource (stdglobalresource.h:507-627) are not recovered yet.
#ifndef STDGLOBALRESOURCE_H
#define STDGLOBALRESOURCE_H

#include "../Standard/StdFileName.h"
#include "../Standard/StdIDString.hpp"

enum RESOURCETYPE {
	RESOURCETYPE_RENDERSCENE = 0,
	RESOURCETYPE_SECTOR = 1,
	RESOURCETYPE_MODEL = 2,
	RESOURCETYPE_MATERIAL = 3,
	RESOURCETYPE_TEXTURE = 4,
	RESOURCETYPE_GIN = 5,
	RESOURCETYPE_PINTEXT = 6,
	RESOURCETYPE_WAVEBANK = 7,
	RESOURCETYPE_SOUNDBANK = 8,
	RESOURCETYPE_CSVFILE = 9,
	RESOURCETYPE_BONEANIM = 10,
	RESOURCETYPE_DIALOGUE = 11,
	RESOURCETYPE_STANDARDTEXT = 12,
	RESOURCETYPE_CINEMATIC = 13,
	RESOURCETYPE_CINEMATIC_DYNAMICLOAD = 14,
	RESOURCETYPE_STRINGTABLE = 15,
	RESOURCETYPE_PARTICLE_TEMPLATE = 16,
	RESOURCETYPE_PARTICLE_GROUP = 17,
	RESOURCETYPE_PARTICLE_MODULATORTABLES = 18,
	RESOURCETYPE_PHONEME_PACKFILE = 19,
	RESOURCETYPE_MESHFX_TEMPLATE = 20,
	RESOURCETYPE_XML = 21,
	RESOURCETYPE_GAT = 22,
	RESOURCETYPE_CAP = 23,
	RESOURCETYPE_FOOTSTEP_RULES = 24,
	RESOURCETYPE_XMLDATA = 25,
	RESOURCETYPE_LOCALTEXTTABLE = 26,
	RESOURCETYPE_PACKAGE = 27,
	RESOURCETYPE_SKELETON_MODEL = 28,
	RESOURCETYPE_SKELETON_ANIM = 29,
	RESOURCETYPE_HAVOK_COLLISION = 30,
	RESOURCETYPE_SLAYEDSCENE = 31,
	RESOURCETYPE_SOUNDXGS = 32,
	RESOURCETYPE_STREAMED_WAVEBANK = 33,
	RESOURCETYPE_HAVOK_DATA = 34,
	RESOURCETYPE_NAVMESH_DATA = 35,
	RESOURCETYPE_PAKLIST = 36,
	RESOURCETYPE_STRIPFX_TEMPLATE = 37,
	RESOURCETYPE_BINK_MOVIE = 38,
	RESOURCETYPE_OGG_VORBIS = 39,
	RESOURCETYPE_AUDIO_CONFIGURATION = 40,
	RESOURCETYPE_BINARY_XML = 41,
	RESOURCETYPE_BINARY_GAT = 42,
	RESOURCETYPE_BINARY_CAP = 43,
	RESOURCETYPE_BINARY_FOOTSTEP_RULES = 44,
	RESOURCETYPE_COUNT = 45,
}; // sizeof 0x4 // sizeof 0x4

















struct TResource_Base
{

	TResource_Base(); // stdglobalresource.h:77







	const TIDString& GetName() const; // stdglobalresource.h:85
	unsigned short GetType() const; // stdglobalresource.h:86

	TFileName m_resourceManagerFilename; /* +0x000 */
	TIDString m_filename; /* +0x040 */
	unsigned short m_type; /* +0x04C */
	unsigned short m_lockCount; /* +0x04E */
	int m_streamGroup; /* +0x050 */
	unsigned int m_flags; /* +0x054 */
	void* m_pData; /* +0x058 */
	void* m_pStreamedData; /* +0x05C */
	float m_origSize; /* +0x060 */
	int m_fileSize; /* +0x064 */
	unsigned int m_pakFilePos; /* +0x068 */
	unsigned int m_unCompressedSize; /* +0x06C */
	unsigned short m_untrackedBytes[5]; /* +0x070 */
	int m_refinementCategory; /* +0x07C */
	bool m_hasBeenLoaded; /* +0x080 */
}; // sizeof 0x84

// Partial: only the functions this tree calls so far. The class has a virtual destructor and about 1.25 MB of
// members (m_resources[9500]); nothing here may depend on its layout.
struct TArchiveReadFile;
struct TFileDependency
{
	TIDString m_strFileName;
	unsigned short m_iFileType;
	short m_iStreamGroup;
};
struct TTextReaderParams;
template <class T> struct TArray;

struct TResourceManager
{
	virtual ~TResourceManager();
	void Tick(float& elapse, unsigned int& flags);
	static bool s_bUseResourceManager;
	typedef void* (*AssetSerializeFunc)(TArchive&, int, const TFileName&, void*);
	typedef void (*AssetFreeFunc)(void*);
	typedef const char* (*AssetNameFunc)(void*, int, int, char*);
	typedef void (*AssetDependenciesFunc)(TArchiveReadFile&, TArray<TFileDependency>&);

	static bool RegisterAssetType(unsigned int type, bool unk1, AssetSerializeFunc serialize, AssetFreeFunc unk3,
		AssetFreeFunc freeAsset, AssetNameFunc getName, AssetDependenciesFunc getDependencies, AssetFreeFunc unk7);
	TResource_Base* GetResource(const TIDString& filename, unsigned int type);
	bool QueryResourceExists(const TFileName& filename, unsigned int type);
	bool Lock(TResource_Base* resource, TTextReaderParams* readerParams);
	TResource_Base* PreCache(const TFileName& filename, unsigned int type, unsigned int flags); // stdglobalresource.cpp:999
	TResource_Base* PreCache(const TIDString& filename, unsigned int type, unsigned int flags); // stdglobalresource.cpp:1044
	bool Unlock(TResource_Base* resource, bool unlockAll, bool unloadEvenIfPersistent); // stdglobalresource.cpp:1704
	bool Unlock(void* pData); // stdglobalresource.cpp:3787
	bool QueryPath(const char* filename, unsigned int type, TFileName& path);
	const char* QueryResourceTypeExtension(unsigned int type);
	int QueryStreamingGroup();
};




































































































































































































































































































































































































template <class T>
struct TResource
{
	TResource_Base* m_pResBase; /* +0x000 */

	TResource(TResource_Base* pData = 0) : m_pResBase(pData) {} // emitted out of line at 0x1118d880

	bool IsPtrValid() const { return m_pResBase && m_pResBase->m_pData; }

protected:


	bool IsMemoryValid() const; // stdglobalresource.h:514
public:






	bool CanBeStreamed() const; // stdglobalresource.h:522
	bool IsLoaded() const; // stdglobalresource.h:523


	bool IsResourceValid() const; // stdglobalresource.h:526







	T* operator->(); // stdglobalresource.h:534

















	bool operator==(const TResource<T>& other) const; // stdglobalresource.h:552
	bool operator!=(const TResource<T>& other) const; // stdglobalresource.h:553

	T* GetPtr(); // stdglobalresource.h:555
	const T* GetPtr() const; // stdglobalresource.h:556
	T* GetNonConstPtr() const;

	const T* operator->() const; // stdglobalresource.h:559
	T& operator*(); // stdglobalresource.h:560

	TResource_Base* GetResourceBase() { return m_pResBase; } // stdglobalresource.h:562


	void InvalidateMemory(); // stdglobalresource.h:565


	void SetPtr(T* pData); // stdglobalresource.h:568









	bool Allocate(T* data, RESOURCETYPE resourceType); // stdglobalresource.h:578














	bool Allocate(RESOURCETYPE resourceType); // stdglobalresource.h:593














	bool Free(bool onlyFreeBase); // stdglobalresource.h:608



















	static const TResource<T> Null;
}; // sizeof 0x4

template <class T>
inline void TResource<T>::SetPtr(T* pData)
{
	m_pResBase->m_pData = pData;
}

template <class T>
inline T* TResource<T>::GetPtr()
{
	return IsPtrValid() ? static_cast<T*>(m_pResBase->m_pData) : 0;
}

template <class T>
inline bool TResource<T>::operator==(const TResource<T>& other) const
{
	return m_pResBase == other.m_pResBase;
}

template <class T>
inline bool TResource<T>::operator!=(const TResource<T>& other) const
{
	return m_pResBase != other.m_pResBase;
}

template <>
struct TResource<void>
{
	TResource_Base* m_pResBase;

	TResource(TResource_Base* pData = 0) : m_pResBase(pData) {}
	bool IsPtrValid() const { return m_pResBase && m_pResBase->m_pData; }
};

#endif
