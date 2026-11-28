// StdGlobalResource.h -- handles to the resource manager's entries. Partial: the layout and interface of
// TResource; the bodies (stdglobalresource.h:507-550) are not recovered yet.
#ifndef STDGLOBALRESOURCE_H
#define STDGLOBALRESOURCE_H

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

struct TResource_Base;

template <class T>
struct TResource {
	TResource_Base* m_pResBase; /* +0x000 */
	TResource(TResource_Base* pData); // stdglobalresource.h:507
	bool IsPtrValid() const; // stdglobalresource.h:509
protected:
	bool IsMemoryValid() const;
public:
	bool CanBeStreamed() const;
	bool IsLoaded() const;
	bool IsResourceValid() const;
	const T* operator->() const;
	T* operator->(); // stdglobalresource.h:534
	bool operator==(const TResource<T>&) const;
	bool operator!=(const TResource<T>&) const;
	const T* GetPtr() const;
	T* GetPtr();
	T* GetNonConstPtr() const;
	T& operator*();
	TResource_Base* GetResourceBase();
	void InvalidateMemory();
	void SetPtr(T*);
	bool Allocate(RESOURCETYPE);
	bool Allocate(T*, RESOURCETYPE);
	bool Free(bool);
	static const TResource<T> Null;
}; // sizeof 0x4

#endif
