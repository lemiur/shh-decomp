#ifndef RNDCLOTHMESHINTERFACE_H
#define RNDCLOTHMESHINTERFACE_H

template <class T> struct TSList;
template <class T> struct THashMulti;

struct TRndClothMeshInterface
{
	virtual void Reset() = 0;
	virtual void SetEnabled(bool) = 0;
	virtual bool GetEnabled() const = 0;
	virtual unsigned int GetNumberOfAttachmentBindings() const = 0;
	virtual void SetEnableAttachmentBinding(unsigned int, bool) = 0;
	static void SetEnabledAllClothMeshes(bool enable);
	static void EnableDebugDrawCollisionPrimitives(bool);
	void* AcquireSharedResource(void* pResource, bool bDeleteOnRelease);
	void ReleaseSharedResource(void* pResource);
	virtual void SynchronizeForMultithreading() = 0;
	TRndClothMeshInterface();
	virtual ~TRndClothMeshInterface();
	struct TRndClothSharedResource
	{
		TRndClothSharedResource() : m_refCount(0), m_pData(0), m_bDeleteOnRelease(true) {}
		TRndClothSharedResource(unsigned int refCount, void* pData, bool bDeleteOnRelease)
			: m_refCount(refCount), m_pData(pData), m_bDeleteOnRelease(bDeleteOnRelease) {}
		unsigned int m_refCount;
		void* m_pData;
		bool m_bDeleteOnRelease;
	};
	static void Init();
	static void Shutdown();
	static void OnMapUnload();
	static void SynchronizeAllForMultithreading();
	static bool GetEnabledAllClothMeshes();
	static void AddClothMeshToList(TRndClothMeshInterface* pClothMesh);
	static void RemoveClothMeshFromList(TRndClothMeshInterface* pClothMesh);
	static void ClearAllLists();
	static TSList<TRndClothMeshInterface *> m_currentListOfInterfaces;
	static bool m_bGlobalClothEnable[1];
	static THashMulti<TRndClothMeshInterface::TRndClothSharedResource> m_sharedResourcesHash;
protected:
	static bool m_bEnableRenderCollisionPrimitives;
};

#endif
