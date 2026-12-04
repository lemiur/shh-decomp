#ifndef RNDRESOURCEMANAGER_H
#define RNDRESOURCEMANAGER_H

struct TRndVertexBufferResource;
struct TRndIndexBufferResource;

namespace TRndResourceManager
{
	void Destroy(TRndVertexBufferResource* pResource);
	void Destroy(TRndIndexBufferResource* pResource);
	TRndVertexBufferResource* CreateVertexBuffer(unsigned int length, unsigned int usage, unsigned int pool, bool bMapLocal);
	TRndIndexBufferResource* CreateIndexBuffer(unsigned int length, unsigned int usage, unsigned int format, unsigned int pool, bool bMapLocal);
	void Shutdown();
	void OnMapUnload();
}

#endif
