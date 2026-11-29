#ifndef STDFILESYSTEM_H
#define STDFILESYSTEM_H

#include "StdFileHandle.h"
#include "StdFileRequest.h"
#include "StdFileState.h"
#include "StdFilePlatformData.h"

struct TSynchronizationEvent;

enum { MAX_ROOT_LENGTH = 260, MAX_FILENAME_LENGTH = 256 };

struct TFileSystem
{
	TFileSystem();
	~TFileSystem();
	void Init();
	void Destroy();
	void SetRoot(const char* pRoot);
	const char* GetRoot() const { return m_root; }
	void ConstructFullFilename(char* pBuffer, const char* pName, bool bHDD);
	void DoAsyncWork();
	inline void SetDoingAsyncWork(bool doingWork) { m_bDoingAsyncWork = doingWork; }
	inline const bool& IsDoingAsyncWork() const { return m_bDoingAsyncWork; }

	char m_root[MAX_ROOT_LENGTH];
	TFileHandleMgr m_fileHandleMgr;
	TFileRequestTable m_requestTable;
	TFileStateTable m_stateTable;
	TPlatformDataFactory m_platformDataFactory;
	TSynchronizationEvent* m_pWorkEvent;
	TSynchronizationEvent* m_pTerminateEvent;
	TSynchronizationEvent* m_pDiscAccessThreadResumeWork;
	bool m_bDoingAsyncWork; // Name inferred from DoAsyncWork.
};

TFileSystem& SlayerFileSystem();

#endif
