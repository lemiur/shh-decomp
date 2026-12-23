#include "RenderAPI.h"
#include "RndRenderTargetGroup.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMem_Track.h"
TRndRenderTargetGroup* TRndRenderTargetGroup::s_pRenderTargetGroups;
TRndRenderTargetGroup** TRndRenderTargetGroup::s_ppNextRenderTargetGroup;

enum
{
	RND_MAX_GROUPRENDERTARGETS = 32,
	RND_TEXTURE_PREALLOCATED = 0x2000
};

static TRndTexture* s_ppRenderTargets[RND_MAX_GROUPRENDERTARGETS];
static unsigned int s_numRenderTargets;



// Starts with an empty list of render target groups.
void TRndRenderTargetGroup::Init() // FUNCTION: SHH 0x11154ac0
{
	s_pRenderTargetGroups = 0;
	s_ppNextRenderTargetGroup = &s_pRenderTargetGroups;
	s_numRenderTargets = 0;
}


// Deletes all render target groups together with their textures.
void TRndRenderTargetGroup::Shutdown() // FUNCTION: SHH 0x11154af0
{
	while (s_pRenderTargetGroups)
	{
		TRndRenderTargetGroup* pNext = s_pRenderTargetGroups->m_pNext;
		delete s_pRenderTargetGroups;
		s_pRenderTargetGroups = pNext;
	}
	DeallocateSharedMemory();



}


// Creates an empty group. CreateAndOpen puts it in the list.
TRndRenderTargetGroup::TRndRenderTargetGroup() // FUNCTION: SHH 0x11154b60
{
	m_numTextures = 0;
	m_ppTextures = 0;
	m_pNext = 0;
	m_ppThis = 0;
}

// Deletes the group's textures and takes the group off the list. The list's end pointer is not moved back, so
// it dangles after the last group is deleted.
TRndRenderTargetGroup::~TRndRenderTargetGroup() // FUNCTION: SHH 0x11154ba0
{
	for (unsigned int i = 0; i < m_numTextures; ++i)
		delete m_ppTextures[i];
	delete[] m_ppTextures;
	*m_ppThis = m_pNext;
	if (m_pNext)
		m_pNext->m_ppThis = m_ppThis;









}
TRndRenderTargetGroup* TRndRenderTargetGroup::CreateAndOpen() // FUNCTION: SHH 0x11154c40
{
	TRndRenderTargetGroup* pGroup = new TRndRenderTargetGroup;
	pGroup->m_ppThis = s_ppNextRenderTargetGroup;
	*s_ppNextRenderTargetGroup = pGroup;
	s_ppNextRenderTargetGroup = &pGroup->m_pNext;
	return pGroup;
}
TRndTexture* TRndRenderTargetGroup::PreAllocate(const char* name, unsigned short width, unsigned short height, unsigned short depth, TImageDimensionType dimType, TRndPixelFormat pixelFormat, unsigned int usageFlags, unsigned short mipLevels) // FUNCTION: SHH 0x11154ce0
{
	ASSERTMSG(s_numRenderTargets < RND_MAX_GROUPRENDERTARGETS, "Too many render targets in group! Increase this cap.");
	TRndTexture* pTexture = new TRndTexture;
	if (pTexture)
	{
		s_ppRenderTargets[s_numRenderTargets] = pTexture;
		++s_numRenderTargets;
		pTexture->Allocate(name, width, height, depth, dimType, pixelFormat, usageFlags | RND_TEXTURE_PREALLOCATED, mipLevels);
	}
	return pTexture;






}
void TRndRenderTargetGroup::Close() // FUNCTION: SHH 0x11154e20
{
	ASSERTMSG(m_numTextures==0, "Render Target group already closed!");

	if (s_numRenderTargets)
	{
		m_numTextures = s_numRenderTargets;
		m_ppTextures = new TRndTexture*[s_numRenderTargets];
		for (unsigned int i = 0; i < s_numRenderTargets; ++i)
			m_ppTextures[i] = s_ppRenderTargets[i];
		s_numRenderTargets = 0;
	}


}
