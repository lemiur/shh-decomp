#include "StdFileState.h"
#include "StdAssert.h"
#include "StdFileSystem.h"
#include "StdMem_Helper.h"

enum { MAX_STATES = 32 };































TFileState::TFileState() // FUNCTION: SHH 0x100baab0
{
	Reset();
}





void TFileState::Reset() // FUNCTION: SHH 0x100baad0
{
	m_filename[0] = 0;
	m_AsyncOp = AsyncFileOperationUnknown;
	m_lastError = 0;
	m_lastWriteTime = 0;
	m_fileAttributes = 0;
	m_dirty = false;
	m_ready = false;
	m_isDangling = false;
	m_pAsyncFileData = 0;
	m_referenceId = 0;
	m_fileSize = 0;
	m_fileOffset = 0;
	m_packSize = 0;
	m_packOffset = 0;
	m_bResetForCompressedFile = false;
	m_ucFileSize = 0;
	m_ucFilePosStart = 0;
	m_ucFilePosEnd = 0;
	m_ucBlockOffset = 0;
	m_ucBufferOffset = 0;
	m_CompressionType = COMP_NONE;

	m_nextBlockFileOffset = 0;
	m_blockSize = 0;
	m_availableNext = 0;
	m_currBlockStart = 0;
	m_currBlockOffset = 0;
	m_currBlockAvailBytes = 0;
	m_dataPreloaded = false;

	m_backBufferIdx = 1;
	m_pBuffers[0] = 0;
	m_pBuffers[1] = 0;
	m_pCurrBuffer = 0;
	m_bufferId[0] = -1;
	m_bufferId[1] = -1;



}





void TFileState::Initialize(unsigned int referenceId, const char* pFilename, TAsyncFileData* pAsyncFileData) // FUNCTION: SHH 0x100bac80
{


	m_referenceId = referenceId;
	if (pFilename) {
		ASSERTMSG(StrLen(pFilename)<MAX_FILENAME_LENGTH, "Filename to TFileState::Initialize() is too long!");
		StrCpy(m_filename, pFilename);
	}



	m_pAsyncFileData = pAsyncFileData;
	m_dirty = true;
	m_ready = false;
	m_isDangling = false;
	m_bRetainState = false;
	m_bPollResult = false;
	m_AsyncOp = AsyncFileOperationUnknown;
	m_Access = ReadAccess;
	m_SeekDirection = SeekDirectionNone;
	m_fileSize = 0;
	m_fileOffset = 0;
	m_bPreloadStarted = false;
	m_bDoubleBufferReads = false;
	m_packSize = 0;
	m_packOffset = 0;
	m_callback = 0;
	m_pCallbackData = 0;
	m_bResetForCompressedFile = false;
	m_ucFileSize = 0;
	m_ucFilePosStart = 0;
	m_ucFilePosEnd = 0;
	m_ucBlockOffset = 0;
	m_ucBufferOffset = 0;
	m_CompressionType = COMP_NONE;
}




void TFileState::SetReadParams(unsigned int buffSize, unsigned char* pBuff1, unsigned char* pBuff2) // FUNCTION: SHH 0x100bae70
{
	m_nextBlockFileOffset = 0;
	m_blockSize = buffSize;
	m_availableNext = 0;
	m_currBlockStart = 0;
	m_currBlockOffset = 0;
	m_currBlockAvailBytes = 0;
	m_dataPreloaded = false;
	m_pBuffers[0] = pBuff1;
	m_pBuffers[1] = pBuff2;
	m_pCurrBuffer = m_pBuffers[!m_backBufferIdx];



}





unsigned int TFileState::VirtualOffset() // FUNCTION: SHH 0x100baf10
{
	if (m_Access == ReadAccess)
	{
		return m_currBlockStart + m_currBlockOffset;
	}
	else
	{
		return m_fileOffset;
	}
}





unsigned char*& TFileState::FrontSerializeBuffer() // FUNCTION: SHH 0x100baf50
{
	return m_pCurrBuffer;
}





unsigned char*& TFileState::BackSerializeBuffer() // FUNCTION: SHH 0x100baf70
{
	return m_pBuffers[m_backBufferIdx];
}





void TFileState::SwapBuffers() // FUNCTION: SHH 0x100baf90
{
	m_pCurrBuffer = m_pBuffers[m_backBufferIdx];
	m_backBufferIdx ^= 1;
}





int& TFileState::FrontSerializeBufferId() // FUNCTION: SHH 0x100bafd0
{
	return m_bufferId[!m_backBufferIdx];
}





int& TFileState::BackSerializeBufferId() // FUNCTION: SHH 0x100bb000
{
	return m_bufferId[m_backBufferIdx];
}






TFileStateTable::TFileStateTable() // FUNCTION: SHH 0x100bb020
{

	TFileState* pState = m_entries;
	for (int i = 0; i < MAX_STATES; i++, pState++)
	{
		pState->m_dirty = false;
	}
}





TFileState& TFileStateTable::operator[](unsigned int idx) // FUNCTION: SHH 0x100bb0a0
{
	ASSERTMSG(idx<MAX_STATES, "Invalid index passed to TFileStateTable::operator[]!");
	return m_entries[idx];
}





void TFileStateTable::Insert(unsigned int referenceId, const char* pFilename, TAsyncFileData* pAsyncFileData) // FUNCTION: SHH 0x100bb150
{
	ASSERTMSG(FindEntry(referenceId)==-1, "Entry passed to TFileStateTable::Insert() already exists in state table!");

	int idx = FindNextFreeSlot();
	ASSERTMSG(idx!=-1, "Could not find a free entry in file state table!");

	TFileState& state = m_entries[idx];
	state.Initialize(referenceId, pFilename, pAsyncFileData);
}





void TFileStateTable::Remove(unsigned int referenceId) // FUNCTION: SHH 0x100bb2d0
{
	int idx = FindEntry(referenceId);
	ASSERTMSG(idx!=-1, TString("Cound not find file state with referenceId %d!", referenceId));

	m_entries[idx].Reset();
}





void TFileStateTable::CleanDanglingStates() // FUNCTION: SHH 0x100bb3d0
{
	TFileState* pState = m_entries;
	for (int i = 0; i < MAX_STATES; i++, pState++)
	{
		if (pState->m_isDangling)
			pState->Reset();
	}


}





bool TFileStateTable::IsBusy(unsigned int referenceId) // FUNCTION: SHH 0x100bb420
{
	int idx = FindEntry(referenceId);
	return idx != -1 && !m_entries[idx].m_ready;
}





int TFileStateTable::FindEntry(unsigned int referenceId) // FUNCTION: SHH 0x100bb470
{
	TFileState* pState = m_entries;
	for (int i = 0; i < MAX_STATES; i++, pState++)
	{
		if (pState->m_dirty && pState->m_referenceId == referenceId)
			return i;
	}

	return -1;


}







inline int TFileStateTable::FindNextFreeSlot()
{
	TFileState* pState = m_entries;
	for (int i = 0; i < MAX_STATES; i++, pState++)
	{
		if (!pState->m_dirty)
			return i;
	}

	return -1;
}
