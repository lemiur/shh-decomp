#include "StdFileSystem.h"
#include "StdAssert.h"
#include "StdDynArray.hpp"
#include "../StdOS/PC/StdThreading_PCXbox.h"
































// GLOBAL: SHH 0x11a558a8
static TFileSystem s_fileSystem;

TFileSystem& SlayerFileSystem() // FUNCTION: SHH 0x100bb760
{
	return s_fileSystem;
}





void TFileSystem::Init() // FUNCTION: SHH 0x100bb770
{
	m_root[0] = 0;
	if (!m_pWorkEvent)
		m_pWorkEvent = new TSynchronizationEvent(false, false);
	if (!m_pTerminateEvent)
		m_pTerminateEvent = new TSynchronizationEvent(false, false);
	if (!m_pDiscAccessThreadResumeWork)
		m_pDiscAccessThreadResumeWork = new TSynchronizationEvent(true, true);


	m_requestTable.Init();
}





void TFileSystem::Destroy() // FUNCTION: SHH 0x100bb8d0
{
	delete m_pWorkEvent;
	delete m_pTerminateEvent;
	delete m_pDiscAccessThreadResumeWork;

	m_pWorkEvent = 0;
	m_pTerminateEvent = 0;
	m_pDiscAccessThreadResumeWork = 0;

	m_requestTable.Destroy();
}





void TFileSystem::SetRoot(const char* pRoot) // FUNCTION: SHH 0x100bb9f0
{
	ASSERTMSG(StrLen(pRoot)<MAX_ROOT_LENGTH, "Name to TFileSystem::SetRoot() is too long!");
	StrCpy(m_root, pRoot);
}




















void TFileSystem::ConstructFullFilename(char* pBuffer, const char* pName, bool bHDD) // FUNCTION: SHH 0x100bbab0
{
	unsigned int nameLen = StrLen(pName);
	if (nameLen > 0)
	{
		bool relativePath = true;
		const char* pRoot = GetRoot();

























		for (const char* pCurrChar = pName; *pCurrChar; ++pCurrChar)
		{
			if (*pCurrChar == ':')
			{
				relativePath = false;
				break;
			}
		}






		if (relativePath)
		{
			unsigned int rootLen = StrLen(pRoot);


			ASSERTMSG(rootLen+nameLen<MAX_FILENAME_LENGTH, "Root+filename larger than MAX_FILENAME_LENGTH!");

			char* pRootPart = StrStr(pName, pRoot);
			if (!pRootPart || pRootPart != pName)
			{
				StrCpy(pBuffer, pRoot);
				StrCpy(pBuffer + rootLen, pName);
			}
			else
			{
				StrCpy(pBuffer, pName);
			}
		}
		else
		{
			StrCpy(pBuffer, pName);
		}
	}
}

// FUNCTION: SHH 0x100bbef0 ??1TPlatformDataFactory@@QAE@XZ

// FUNCTION: SHH 0x100bbf50 ?Clear@?$THash@UTDataEntry@TPlatformDataFactory@@@@QAEXXZ

// FUNCTION: SHH 0x100bbff0 ?FreeNode@?$THash@UTDataEntry@TPlatformDataFactory@@@@IAEXPAUTHashNode@1@@Z


inline TFileSystem::TFileSystem() // FUNCTION: SHH 0x100bbd60
{
	m_pWorkEvent = 0;
	m_pTerminateEvent = 0;
	m_pDiscAccessThreadResumeWork = 0;
	m_bDoingAsyncWork = false;
}

inline TFileSystem::~TFileSystem() // FUNCTION: SHH 0x100bbe60
{
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x100bbe40 ??1TFileHandleMgr@@QAE@XZ
