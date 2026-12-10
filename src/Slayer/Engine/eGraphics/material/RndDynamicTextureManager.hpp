#ifndef RNDDYNAMICTEXTUREMANAGER_HPP
#define RNDDYNAMICTEXTUREMANAGER_HPP

#include "RndDynamicTextureManager.h"
#include "StdAssert.h"
#include "StdMem_Track.h"

struct TProcTextureNode
{
	TProcTextureNode() : pProcTexture(0) { pNext = 0; pPrev = 0; }


	TProcTextureNode(TRndTexture* pTexture, bool internalTextureShared, TRndDynamicTextureMaskChannel textureChannel)
	{
		pProcTexture = new TRndDynamicTexture(pTexture, RND_PROCTEXTURETYPE_DISPOSABLE);
		ASSERT(pProcTexture != 0);
		pProcTexture->m_bInternalTextureShared = internalTextureShared;
		pProcTexture->m_TextureMaskChannel = textureChannel;
		pProcTexture->__pProcTextureNode = this;
		pNext = this;
		pPrev = this;
	}


	~TProcTextureNode()
	{
		if (pProcTexture)
		{
			ASSERT(pProcTexture->GetType() != RND_PROCTEXTURETYPE_EXTERNAL);
			delete pProcTexture;
		}
	}

	TProcTextureNode* pPrev;
	TProcTextureNode* pNext;
	TRndTexture* GetTRndTexture() { if (pProcTexture) return pProcTexture->GetTexture(); return 0; }
	TRndDynamicTexture* GetDynamicTexture() { return pProcTexture; }
private:
	TRndDynamicTexture* pProcTexture;
};

struct TRndDynamicTexturePool
{
private:
	TRndTexture* CreateInternalTexture(TRndDynamicTextureFormat format);
	TProcTextureNode* CreateNewNode(TRndTexture*, bool, TRndDynamicTextureMaskChannel);
	void AddToList(TProcTextureNode* sentinal, TProcTextureNode* node);
	void RemoveFromList(TProcTextureNode* node);
	void AddToFreeList(TProcTextureNode* node);
	void AddToUsedList(TProcTextureNode* node);
	void RemoveFromFreeList(TProcTextureNode* node);
	void RemoveFromUsedList(TProcTextureNode* node);
	TProcTextureNode* GetTopOfFreeList() { return m_HeadFreeListSentinal.pNext; }
	TProcTextureNode* GetTopOfUsedList() { return m_HeadUsedListSentinal.pNext; }

public:
	~TRndDynamicTexturePool() { Deallocate(); }
	void Deallocate();
	TRndDynamicTexture* AcquireTexture(TRndDynamicTexture* pTextureToExclude);
	void ReleaseTexture(TRndDynamicTexture* pProcTexture);
	void OnMapUnload();


	TRndDynamicTexturePool(TRndDynamicTextureFormat textureFormat, bool internalTexturesSharedAmongstProcTextures, unsigned int numChannelsPerInternalTexture)
		: m_TextureFormat(textureFormat), m_NumOfFree(0), m_NumOfUsed(0)
	{
		ASSERTMSG(numChannelsPerInternalTexture <= RND_PROCTEXTUREMASKCHANNEL_NUMTYPES, "Invalid number of texture channels!");
		for (int i = 0; i < MaximumTrackableInternalTextures; ++i)
			m_AllocatedInternalTexturesList[i] = 0;
		m_bInternalTexturesSharedAmongstProcTextures = internalTexturesSharedAmongstProcTextures;
		m_NumChannelsPerInternalTexture = numChannelsPerInternalTexture;
	}

private:
	TRndDynamicTextureFormat m_TextureFormat;
	static const int MaximumTrackableInternalTextures = 64;
	TRndTexture* m_AllocatedInternalTexturesList[MaximumTrackableInternalTextures];
	bool m_bInternalTexturesSharedAmongstProcTextures;
	unsigned int m_NumChannelsPerInternalTexture;
	unsigned int m_NumOfFree;
	unsigned int m_NumOfUsed;
	TProcTextureNode m_HeadFreeListSentinal;
	TProcTextureNode m_HeadUsedListSentinal;
};





inline void TRndDynamicTexturePool::Deallocate()
{
	while (m_NumOfFree > 0)
	{
		TProcTextureNode* node = GetTopOfFreeList();
		RemoveFromFreeList(node);
		delete node;
	}
	while (m_NumOfUsed > 0)
	{
		TProcTextureNode* node = GetTopOfUsedList();
		RemoveFromUsedList(node);
		delete node;
	}
	m_HeadFreeListSentinal.pPrev = m_HeadFreeListSentinal.pNext = &m_HeadFreeListSentinal;
	m_HeadUsedListSentinal.pPrev = m_HeadUsedListSentinal.pNext = &m_HeadUsedListSentinal;
	for (int i = 0; i < MaximumTrackableInternalTextures; ++i)
	{
		if (m_AllocatedInternalTexturesList[i])
		{
			m_AllocatedInternalTexturesList[i]->Deallocate();
			delete m_AllocatedInternalTexturesList[i];
			m_AllocatedInternalTexturesList[i] = 0;
		}
	}
}









inline TRndDynamicTexture* TRndDynamicTexturePool::AcquireTexture(TRndDynamicTexture* pTextureToExclude)
{
	bool bCreateNewNode = false;
	TProcTextureNode* pNode = 0;
	if (pTextureToExclude)
	{
		bCreateNewNode = true;
		TProcTextureNode* pSearchNode = GetTopOfFreeList();
		while (pSearchNode != &m_HeadFreeListSentinal)
		{
			if (pSearchNode->GetTRndTexture() != pTextureToExclude->GetTexture())
			{
				pNode = pSearchNode;
				bCreateNewNode = false;
				break;
			}
			pSearchNode = pSearchNode->pNext;
		}
	}
	if (m_NumOfFree > 0 && !bCreateNewNode)
		pNode = GetTopOfFreeList();
	else
		bCreateNewNode = true;
	if (bCreateNewNode)
	{
		TRndTexture* pTexture = CreateInternalTexture(m_TextureFormat);
		if (m_bInternalTexturesSharedAmongstProcTextures)
		{
			for (unsigned int i = 0; i < m_NumChannelsPerInternalTexture; ++i)
				pNode = CreateNewNode(pTexture, true, static_cast<TRndDynamicTextureMaskChannel>(i));
		}
		else
			pNode = CreateNewNode(pTexture, false, RND_PROCTEXTUREMASKCHANNEL_NUMTYPES);
	}
	RemoveFromFreeList(pNode);
	AddToUsedList(pNode);
	return pNode->GetDynamicTexture();
}



































inline void TRndDynamicTexturePool::ReleaseTexture(TRndDynamicTexture* pProcTexture)
{

	ASSERT(m_NumOfUsed > 0);



	ASSERT(pProcTexture->__pProcTextureNode != NULL);
	TProcTextureNode* node = pProcTexture->__pProcTextureNode;
	RemoveFromUsedList(node);
	AddToFreeList(node);
}







inline void TRndDynamicTexturePool::OnMapUnload()
{
	TProcTextureNode* node = GetTopOfUsedList();
	while (node)
	{
		TProcTextureNode* next = node->pNext;
		if (!Mem_DataIsInGlobalHeap(node))
		{
			RemoveFromUsedList(node);
			delete node;
		}
		node = next;
	}
	node = GetTopOfFreeList();
	while (node)
	{
		TProcTextureNode* next = node->pNext;
		if (!Mem_DataIsInGlobalHeap(node))
		{
			RemoveFromFreeList(node);
			delete node;
		}
		node = next;
	}
	for (int i = 0; i < MaximumTrackableInternalTextures; ++i)
	{
		if (m_AllocatedInternalTexturesList[i] && !Mem_DataIsInGlobalHeap(m_AllocatedInternalTexturesList[i]))
		{
			m_AllocatedInternalTexturesList[i]->Deallocate();
			delete m_AllocatedInternalTexturesList[i];
			m_AllocatedInternalTexturesList[i] = 0;
		}
	}
}















inline TRndTexture* TRndDynamicTexturePool::CreateInternalTexture(TRndDynamicTextureFormat format)
{
	TRndTexture* pTRndTexture = new TRndTexture;
	// TEXTURE, COLORBUFFER, NORELEASEONDEACTIVATE and DISABLETILING.
	enum { NORELEASEONDEACTIVATE = 1u << 3, DISABLETILING = 1u << 24 };
	pTRndTexture->Allocate("_PRC_RT_", TRndDynamicTexture::GetWidthOfFormat(format), TRndDynamicTexture::GetHeightOfFormat(format),
		0, ST_TEXTUREDIMENSION_2D, TRndDynamicTexture::GetInternalPixelFormat(format), RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_COLORBUFFER | NORELEASEONDEACTIVATE | DISABLETILING, 1);
	bool stored = false;
	for (int i = 0; i < MaximumTrackableInternalTextures; ++i)
	{
		if (!m_AllocatedInternalTexturesList[i])
		{
			m_AllocatedInternalTexturesList[i] = pTRndTexture;
			stored = true;
			break;
		}
	}


	ASSERTMSG(stored, "Dynamic Texture Manager ran out of slots to keep track of textures in");
	return pTRndTexture;
}


inline TProcTextureNode* TRndDynamicTexturePool::CreateNewNode(TRndTexture* pTRndTexture, bool internalTextureShared, TRndDynamicTextureMaskChannel textureChannel)
{
	TProcTextureNode* node = new TProcTextureNode(pTRndTexture, internalTextureShared, textureChannel);
	AddToFreeList(node);
	return node;
}










inline void TRndDynamicTexturePool::AddToList(TProcTextureNode* sentinal, TProcTextureNode* node)
{

	ASSERT(node != NULL);
	ASSERT(node != sentinal);
	if (sentinal->pNext)
		sentinal->pNext->pPrev = node;
	node->pNext = sentinal->pNext;
	node->pPrev = sentinal;
	sentinal->pNext = node;
}









inline void TRndDynamicTexturePool::RemoveFromList(TProcTextureNode* node)
{

	ASSERT(node != NULL);
	ASSERT(node != &m_HeadFreeListSentinal);
	ASSERT(node != &m_HeadUsedListSentinal);
	if (node->pPrev)
		node->pPrev->pNext = node->pNext;
	if (node->pNext)
		node->pNext->pPrev = node->pPrev;
	node->pNext = 0;
	node->pPrev = 0;
}




inline void TRndDynamicTexturePool::AddToFreeList(TProcTextureNode* node)
{
	AddToList(&m_HeadFreeListSentinal, node);
	++m_NumOfFree;
}

inline void TRndDynamicTexturePool::AddToUsedList(TProcTextureNode* node)
{
	AddToList(&m_HeadUsedListSentinal, node);
	++m_NumOfUsed;
}

inline void TRndDynamicTexturePool::RemoveFromFreeList(TProcTextureNode* node)
{

	ASSERT(m_NumOfFree > 0);

	RemoveFromList(node);
	--m_NumOfFree;
}

inline void TRndDynamicTexturePool::RemoveFromUsedList(TProcTextureNode* node)
{

	ASSERT(m_NumOfUsed > 0);

	RemoveFromList(node);
	--m_NumOfUsed;
}

#endif
