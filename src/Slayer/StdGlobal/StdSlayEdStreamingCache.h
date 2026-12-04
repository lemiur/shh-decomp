// StdSlayEdStreamingCache.h -- the editor's streaming-cache hook that TResourceManager hands out in SlayEd.
// The PDB records no home file for this interface; only the editor implements it.
#ifndef STDSLAYEDSTREAMINGCACHE_H
#define STDSLAYEDSTREAMINGCACHE_H

struct TIDString;

struct TSlayEdStreamingCacheManager
{
	virtual void SetPreCachedAsset(const TIDString&, unsigned int, int&) = 0; // vtbl slot 0
	virtual void PushArtificialGroup(const char*) = 0; // vtbl slot 1
	virtual void PopArtificialGroup() = 0; // vtbl slot 2
}; // sizeof 0x4

#endif
