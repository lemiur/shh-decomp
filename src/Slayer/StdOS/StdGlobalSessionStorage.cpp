#include "pc\../StdGlobalSessionStorage.h"
#include "../Standard/StdAssert.h"
#include "StdFile.h"
#include "../Standard/StdFileHandle.h"
#include "../Standard/StdSimple.h"
#include "StdDynArray.hpp"
#include "../Standard/crc32.h"
namespace Sessions { enum { MAX_SAVE_GAME_HEADER_SIZE = 1024 }; }
// Fills in the header from the raw bytes at the start of a save file, at most 1024 of them.
void Sessions::TSaveGameHeader::ReadFromDataBuffer(const unsigned char* headerData, int headerSize) // FUNCTION: SHH 0x10c17850
{
	ASSERTMSG(headerSize <= MAX_SAVE_GAME_HEADER_SIZE, TString("Header size %d exceeds MAX_SAVE_GAME_HEADER_SIZE", headerSize));

	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, headerData, headerSize);
	TArchiveReadFile arch(fileHandle, false);
	Serialize(arch);
	StdFile::MemoryFileClose(fileHandle);
}


// Serializes the game data into the save buffer, computes the checksum of the result and stores that at the
// start of the buffer. Asserts if the data does not fit.
void Sessions::TSaveGameData::WriteToDataBuffer() // FUNCTION: SHH 0x10c179d0
{
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, m_dataSize);
	TArchiveWriteFile arch(fileHandle, false);
	Serialize(arch);

	unsigned int archiveLength = fileHandle->m_dMemoryFile.Length();
	ASSERTMSG(archiveLength <= m_dataSize, TString("Serialization data does not fit in Save Game Data."));


	MemCpy(m_gameData, StdFile::MemoryFileQueryData(fileHandle), archiveLength);


	m_crcHash = GetHash(m_gameData, m_dataSize);


	arch.SeekPosition(0);


	SerializeHash(arch);

	MemCpy(m_gameData, StdFile::MemoryFileQueryData(fileHandle), archiveLength);
	StdFile::MemoryFileClose(fileHandle);
}
// Restores the game data from the save buffer; the checksum is read but not verified here.
void Sessions::TSaveGameData::ReadFromDataBuffer() // FUNCTION: SHH 0x10c17c20
{
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, m_gameData, m_dataSize);
	TArchiveReadFile arch(fileHandle, false);
	Serialize(arch);
	StdFile::MemoryFileClose(fileHandle);
}
// Reads or writes the checksum of the save data. Returns false if the archive reports an error.
bool Sessions::TSaveGameData::SerializeHash(TArchive& arch) // FUNCTION: SHH 0x10c17ce0
{
	arch << m_crcHash;
	return arch.errorMessage == 0;
}
// Returns true if the save buffer still matches its stored checksum, so the save is not corrupt.
bool Sessions::TSaveGameData::VerifyHash() const // FUNCTION: SHH 0x10c17d10
{
	unsigned int hash = GetHash(m_gameData, m_dataSize);

	return hash == m_crcHash;
}
// Returns the CRC-32 of the save buffer without its first four bytes, which hold the checksum itself.
unsigned int Sessions::TSaveGameData::GetHash(const unsigned char* gameData, unsigned int dataSize) const // FUNCTION: SHH 0x10c17d50
{
	return memcrc32(gameData + sizeof(m_crcHash), dataSize - sizeof(m_crcHash));
}





// Starts without a storage manager; the derived class creates the one for its platform.
Sessions::TLoadSaveInterface::TLoadSaveInterface() // FUNCTION: SHH 0x10c17d80
{
	m_pSessionStorageManager = 0;


}
// Deletes the storage manager.
Sessions::TLoadSaveInterface::~TLoadSaveInterface() // FUNCTION: SHH 0x10c17db0
{
	delete m_pSessionStorageManager;
}
// Prepares the storage manager, which must have been created before this is called.
void Sessions::TLoadSaveInterface::Init() // FUNCTION: SHH 0x10c17de0
{
	m_pSessionStorageManager->Init();
}
// Advances the running save, load and delete jobs. Call it every frame.
void Sessions::TLoadSaveInterface::Tick() // FUNCTION: SHH 0x10c17e00
{
	m_pSessionStorageManager->Tick();
}
// Asks the platform to sign in the current user, if there is a storage manager.
void Sessions::TLoadSaveInterface::ForceUserSignIn() // FUNCTION: SHH 0x10c17e20
{
	if (m_pSessionStorageManager)
		m_pSessionStorageManager->SignInCurrentUser();
}
// Asks the platform to let the user choose a storage device, even if one is already selected.
void Sessions::TLoadSaveInterface::ForceSelectDevice(int userId, int bytesRequested) // FUNCTION: SHH 0x10c17e50
{
	if (m_pSessionStorageManager)
		m_pSessionStorageManager->SelectDevice(userId, bytesRequested, true);
}
// Tells the storage manager that the user has signed out.
void Sessions::TLoadSaveInterface::OnUserSignedOut(int userId) // FUNCTION: SHH 0x10c17e90
{
	if (m_pSessionStorageManager)
		m_pSessionStorageManager->OnUserSignedOut(userId);
}
// Returns true if the storage manager reports the user as signed in; false without a manager.
bool Sessions::TLoadSaveInterface::IsUserSignedIn(int userId) // FUNCTION: SHH 0x10c17ec0
{
	if (m_pSessionStorageManager)
		return m_pSessionStorageManager->IsUserSignedIn(userId);

	return false;
}
// Returns true if the storage device is available; false without a storage manager.
bool Sessions::TLoadSaveInterface::IsDeviceConnected(int deviceId) // FUNCTION: SHH 0x10c17f00
{
	if (m_pSessionStorageManager)
		return m_pSessionStorageManager->IsDeviceConnected(deviceId);

	return false;
}
// Fills in the current local date and time; dateTime is left unchanged without a storage manager.
void Sessions::TLoadSaveInterface::GetCurrentDateAndTime(Sessions::TSessionDateTime& dateTime) // FUNCTION: SHH 0x10c17f40
{
	if (m_pSessionStorageManager)
		m_pSessionStorageManager->GetCurrentDateAndTime(dateTime);
}
