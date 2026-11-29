#ifndef RNDRESOURCEMANAGER_H
#define RNDRESOURCEMANAGER_H

struct TRndVertexBufferResource;

namespace TRndResourceManager
{
	void Destroy(TRndVertexBufferResource* pResource);
	void Shutdown();
}

#endif
