// A pointer in .data to a static in .bss (compare.h). The destructor reaches s_pFirstResource only through
// s_ppLastResource, whose retail value has no bytes behind it; ReleaseManaged reads s_pFirstResource directly and
// places it. SHH_TEST_OTHER_STATIC points s_ppLastResource at a static no function reads, SHH_TEST_STATIC_OFFSET at
// another offset of the placed one: both must fail.
void Mem_Free(void* pData);

inline void operator delete[](void* pMem)
{
	Mem_Free(pMem);
}

struct TRndResource
{
protected:
	virtual ~TRndResource();
	virtual int Restore() = 0;
	virtual void Release() = 0;

	unsigned int m_length;
	unsigned int m_usage;
	unsigned int m_pool;
	unsigned char* m_pLocalCopy;
	unsigned int m_lockOffset;
	unsigned int m_lockSize;
	void* m_pLockedData;
	TRndResource** m_ppPrev;
	TRndResource* m_pNext;

public:
	static void ReleaseManaged();
};

#if defined(SHH_TEST_STATIC_OFFSET)
static TRndResource* s_pResources[2];
#define s_pFirstResource s_pResources[0]
static TRndResource** s_ppLastResource = &s_pResources[1];
#elif defined(SHH_TEST_OTHER_STATIC)
static TRndResource* s_pFirstResource;
static TRndResource* s_pOtherResource;
static TRndResource** s_ppLastResource = &s_pOtherResource;
#else
static TRndResource* s_pFirstResource;
static TRndResource** s_ppLastResource = &s_pFirstResource;
#endif

TRndResource::~TRndResource() // STUB: SHH 0x1116f2e0
{
	if (m_ppPrev)
	{
		*m_ppPrev = m_pNext;
		if (m_pNext)
			m_pNext->m_ppPrev = m_ppPrev;
		else
			s_ppLastResource = m_ppPrev;
	}
	if (m_pLocalCopy)
		delete[] m_pLocalCopy;
}

void TRndResource::ReleaseManaged() // STUB: SHH 0x1116f350
{
	TRndResource* pResource = s_pFirstResource;
	while (pResource)
	{
		pResource->Release();
		pResource = pResource->m_pNext;
	}
}
