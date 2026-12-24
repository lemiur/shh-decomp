#include "StdFileState.h"
#include "StdAssert.h"
#include "StdFileSystem.h"
#include "StdMem_Helper.h"

enum { MAX_STATES = 32 };






























// Starts as a free entry that does not belong to a file.
TFileState::TFileState() // FUNCTION: SHH 0x100baab0
{
	Reset();
}




// Makes the entry free again and clears its data. Read buffers are not given back to their pool here.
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



// Takes the entry into use for a file that has yet to be opened. The file counts as busy until its first
// request is finished.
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


// Sets the block size and the one or two read buffers, and starts again at the first block. The second buffer
// is null when nothing is read ahead.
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



// Returns the position in the file. When reading, that is the position inside the current block, not the end of
// what was loaded from disk. When writing it is always 0, because nothing moves m_fileOffset then.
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




// Returns the buffer with the block that is being read now; the caller may change the pointer.
unsigned char*& TFileState::FrontSerializeBuffer() // FUNCTION: SHH 0x100baf50
{
	return m_pCurrBuffer;
}



// Returns the buffer for reading the next block ahead. It is always null, because m_bDoubleBufferReads is never
// set.
unsigned char*& TFileState::BackSerializeBuffer() // FUNCTION: SHH 0x100baf70
{
	return m_pBuffers[m_backBufferIdx];
}




// Makes the block that was read ahead the current one; the old buffer becomes free for the next block.
void TFileState::SwapBuffers() // FUNCTION: SHH 0x100baf90
{
	m_pCurrBuffer = m_pBuffers[m_backBufferIdx];
	m_backBufferIdx ^= 1;
}




// Returns the buffer pool's id for the current read buffer, or -1 when there is none.
int& TFileState::FrontSerializeBufferId() // FUNCTION: SHH 0x100bafd0
{
	return m_bufferId[!m_backBufferIdx];
}




// Returns the buffer pool's id for the buffer used to read ahead, or -1 when there is none.
int& TFileState::BackSerializeBufferId() // FUNCTION: SHH 0x100bb000
{
	return m_bufferId[m_backBufferIdx];
}





// Marks all 32 entries as free, so at most 32 asynchronous files can be in use at the same time.
TFileStateTable::TFileStateTable() // FUNCTION: SHH 0x100bb020
{

	TFileState* pState = m_entries;
	for (int i = 0; i < MAX_STATES; i++, pState++)
	{
		pState->m_dirty = false;
	}
}




// Returns the entry with this index, whether or not it is in use. FindEntry() gives the index of a file.
TFileState& TFileStateTable::operator[](unsigned int idx) // FUNCTION: SHH 0x100bb0a0
{
	ASSERTMSG(idx<MAX_STATES, "Invalid index passed to TFileStateTable::operator[]!");
	return m_entries[idx];
}



// Takes a free entry into use for the file with this reference id. Asserts when the file has an entry already
// or when all entries are in use.
void TFileStateTable::Insert(unsigned int referenceId, const char* pFilename, TAsyncFileData* pAsyncFileData) // FUNCTION: SHH 0x100bb150
{
	ASSERTMSG(FindEntry(referenceId)==-1, "Entry passed to TFileStateTable::Insert() already exists in state table!");

	int idx = FindNextFreeSlot();
	ASSERTMSG(idx!=-1, "Could not find a free entry in file state table!");

	TFileState& state = m_entries[idx];
	state.Initialize(referenceId, pFilename, pAsyncFileData);
}




// Frees the entry of the file with this reference id; the file must have one.
void TFileStateTable::Remove(unsigned int referenceId) // FUNCTION: SHH 0x100bb2d0
{
	int idx = FindEntry(referenceId);
	ASSERTMSG(idx!=-1, TString("Cound not find file state with referenceId %d!", referenceId));

	m_entries[idx].Reset();
}




// Frees the entries of all files that could not be opened.
void TFileStateTable::CleanDanglingStates() // FUNCTION: SHH 0x100bb3d0
{
	TFileState* pState = m_entries;
	for (int i = 0; i < MAX_STATES; i++, pState++)
	{
		if (pState->m_isDangling)
			pState->Reset();
	}


}



// Returns true while the file's current request is not finished. Returns false for a file that is not in the
// table.
bool TFileStateTable::IsBusy(unsigned int referenceId) // FUNCTION: SHH 0x100bb420
{
	int idx = FindEntry(referenceId);
	return idx != -1 && !m_entries[idx].m_ready;
}




// Returns the index of the file with this reference id, or -1 when it has no entry.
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






// Returns the index of the first free entry, or -1 when all are in use.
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
