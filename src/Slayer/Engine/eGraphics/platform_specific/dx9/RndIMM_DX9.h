#ifndef RNDIMM_DX9_H
#define RNDIMM_DX9_H

struct TRndPool;
struct TMutex;
struct TRndVertexBufferResource;
struct TRndIndexBufferResource;

struct TRndImmPlatformStream
{
protected:
	unsigned char* m_pBuffer;
	unsigned char m_breakStrip;
	unsigned char m_idxUnedited;
	unsigned char m_idxEdited;
	unsigned short* m_pIndex;
	unsigned short m_index;
	unsigned short m_indexIncrement;
	unsigned short* m_pIndexBase;
	unsigned int m_maxVertexEditable;
	unsigned int m_minVertexEditable;
	unsigned int m_maxVertexEdited;
	unsigned short m_maxIndexEdited;
	unsigned short m_maxIndexEditable;
	unsigned short m_minIndexEditable;
	unsigned char* m_pEditableBase;
	unsigned char m_updateBuffer;
	unsigned char* m_pBufferBase;
	TRndVertexBufferResource* m_pD3DVB;
	TRndIndexBufferResource* m_pD3DIB;
	TRndPool* m_pVBPool;
	TRndPool* m_pIBPool;
	unsigned short m_bufferStart;
	unsigned short m_indexStart;
	unsigned short m_numIndicesAllocated;
	void* (*CreateVertexBuffer)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&, TMutex**);
	void* (*CreateIndexBuffer)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&);
	void (*DestroyVertexBuffer)(void*, TRndPool*);
	void (*DestroyIndexBuffer)(void*, TRndPool*);
};

#endif
