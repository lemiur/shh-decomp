#include "StdGlobalSessionStorage.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdFile.h"
#include "../Standard/StdFileHandle.h"
#include "../Standard/StdSimple.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/crc32.h"
namespace Sessions { enum { MAX_SAVE_GAME_HEADER_SIZE = 1024 }; }

void Sessions::TSaveGameHeader::ReadFromDataBuffer(const unsigned char* headerData, int headerSize) // FUNCTION: SHH 0x10c17850
{
	ASSERTMSG(headerSize <= MAX_SAVE_GAME_HEADER_SIZE, TString("Header size %d exceeds MAX_SAVE_GAME_HEADER_SIZE", headerSize));

	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, headerData, headerSize);
	TArchiveReadFile arch(fileHandle, false);
	Serialize(arch);
	StdFile::MemoryFileClose(fileHandle);
}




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

void Sessions::TSaveGameData::ReadFromDataBuffer() // FUNCTION: SHH 0x10c17c20
{
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, m_gameData, m_dataSize);
	TArchiveReadFile arch(fileHandle, false);
	Serialize(arch);
	StdFile::MemoryFileClose(fileHandle);
}

bool Sessions::TSaveGameData::SerializeHash(TArchive& arch) // FUNCTION: SHH 0x10c17ce0
{
	arch << m_crcHash;
	return arch.errorMessage == 0;
}

bool Sessions::TSaveGameData::VerifyHash() const // FUNCTION: SHH 0x10c17d10
{
	unsigned int hash = GetHash(m_gameData, m_dataSize);

	return hash == m_crcHash;
}

unsigned int Sessions::TSaveGameData::GetHash(const unsigned char* gameData, unsigned int dataSize) const // FUNCTION: SHH 0x10c17d50
{
	return memcrc32(gameData + sizeof(m_crcHash), dataSize - sizeof(m_crcHash));
}






Sessions::TLoadSaveInterface::TLoadSaveInterface() // FUNCTION: SHH 0x10c17d80
{
	m_pSessionStorageManager = 0;


}

Sessions::TLoadSaveInterface::~TLoadSaveInterface() // FUNCTION: SHH 0x10c17db0
{
	delete m_pSessionStorageManager;
}

void Sessions::TLoadSaveInterface::Init() // FUNCTION: SHH 0x10c17de0
{
	m_pSessionStorageManager->Init();
}

void Sessions::TLoadSaveInterface::Tick() // FUNCTION: SHH 0x10c17e00
{
	m_pSessionStorageManager->Tick();
}

void Sessions::TLoadSaveInterface::ForceUserSignIn() // FUNCTION: SHH 0x10c17e20
{
	if (m_pSessionStorageManager)
		m_pSessionStorageManager->SignInCurrentUser();
}

void Sessions::TLoadSaveInterface::ForceSelectDevice(int userId, int bytesRequested) // FUNCTION: SHH 0x10c17e50
{
	if (m_pSessionStorageManager)
		m_pSessionStorageManager->SelectDevice(userId, bytesRequested, true);
}

void Sessions::TLoadSaveInterface::OnUserSignedOut(int userId) // FUNCTION: SHH 0x10c17e90
{
	if (m_pSessionStorageManager)
		m_pSessionStorageManager->OnUserSignedOut(userId);
}

bool Sessions::TLoadSaveInterface::IsUserSignedIn(int userId) // FUNCTION: SHH 0x10c17ec0
{
	if (m_pSessionStorageManager)
		return m_pSessionStorageManager->IsUserSignedIn(userId);

	return false;
}

bool Sessions::TLoadSaveInterface::IsDeviceConnected(int deviceId) // FUNCTION: SHH 0x10c17f00
{
	if (m_pSessionStorageManager)
		return m_pSessionStorageManager->IsDeviceConnected(deviceId);

	return false;
}

void Sessions::TLoadSaveInterface::GetCurrentDateAndTime(Sessions::TSessionDateTime& dateTime) // FUNCTION: SHH 0x10c17f40
{
	if (m_pSessionStorageManager)
		m_pSessionStorageManager->GetCurrentDateAndTime(dateTime);
}
